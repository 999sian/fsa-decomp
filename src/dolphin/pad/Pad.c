#include "Dolphin/pad.h"
#include "Dolphin/si.h"
#include "Dolphin/os.h"

const char* __PADVersion = "<< Dolphin SDK - PAD\trelease build: Aug  6 2003 04:30:02 (0x2301) >>";

// forward declarations of static functions.
// Button bits in the upper half of the first word sent by controllers of the oldest specs
#define SPEC0_BUTTON_Y     0x0001
#define SPEC0_BUTTON_A     0x0008
#define SPEC0_BUTTON_START 0x0010
#define SPEC0_BUTTON_B     0x0020
#define SPEC0_BUTTON_X     0x0100

#define SPEC1_BUTTON_Y     0x0010
#define SPEC1_BUTTON_X     0x0020
#define SPEC1_BUTTON_A     0x0080
#define SPEC1_BUTTON_B     0x0100
#define SPEC1_BUTTON_START 0x0200

// How far a trigger has to be pulled on those controllers to count as a pressed button
#define SPEC01_TRIGGER_THRESHOLD 170

static void SPEC0_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static void SPEC2_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
static void PADTypeAndStatusCallback(s32 chan, u32 type);
static BOOL OnReset(BOOL final);

// static symbols.
static u32 Type[SI_MAX_CHAN];
static PADStatus Origin[SI_MAX_CHAN];
static u32 CmdProbeDevice[SI_MAX_CHAN];

static s32 ResettingChan                           = 32;
static u32 XPatchBits                              = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
static u32 AnalogMode                              = 0x00000300u;
static u32 Spec                                    = 5;
static void (*MakeStatus)(s32, PADStatus*, u32[2]) = SPEC2_MakeStatus;

static u32 CmdReadOrigin = 0x41 << 24;
static u32 CmdCalibrate  = 0x42 << 24;

static OSResetFunctionInfo ResetFunctionInfo = { OnReset, 127 };

static BOOL Initialized;

static u32 EnabledBits;
static u32 ResettingBits;
static u32 RecalibrateBits;
static u32 WaitingBits;
static u32 CheckingBits;
static u32 PendingBits;
static u32 BarrelBits;

static void (*SamplingCallback)(void);

// global symbols
u32 __PADSpec;

// useful macros
#define offsetof(type, memb) ((u32) & ((type*)0)->memb)

/**
 * @note Address: N/A
 * @note Size: 0x60
 */
static void PADEnable(s32 chan)
{
	u32 cmd;
	u32 chanBit;
	u32 data[2];

	chanBit = PAD_CHAN0_BIT >> chan;
	EnabledBits |= chanBit;
	SIGetResponse(chan, data);
	cmd = (0x40 << 16) | AnalogMode;
	SISetCommand(chan, cmd);
	SIEnablePolling(EnabledBits);
}

/**
 * @note Address: N/A
 * @note Size: 0xA4
 */
static void PADDisable(s32 chan)
{
	BOOL enabled;
	u32 chanBit;

	enabled = OSDisableInterrupts();

	chanBit = PAD_CHAN0_BIT >> chan;
	SIDisablePolling(chanBit);
	EnabledBits &= ~chanBit;
	WaitingBits &= ~chanBit;
	CheckingBits &= ~chanBit;
	PendingBits &= ~chanBit;
	BarrelBits &= ~chanBit;
	OSSetWirelessID(chan, 0);

	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: N/A
 * @note Size: 0x70
 */
static void DoReset(void)
{
	u32 chanBit;

	ResettingChan = __cntlzw(ResettingBits);
	if (ResettingChan == 32) {
		return;
	}

	ASSERT(0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);

	chanBit = PAD_CHAN0_BIT >> ResettingChan;
	ResettingBits &= ~chanBit;

	memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
	SIGetTypeAsync(ResettingChan, (SITypeAndStatusCallback)PADTypeAndStatusCallback);
}

/**
 * Converts the origin (the controller's neutral position) just read from the controller on `chan` to the form
 * PADStatus uses: clears the low 4 bits of the inputs the current analog mode only sends 4 bits of, and makes
 * the sticks signed. While the X patch is on for the channel, a standard controller's main stick X origin
 * above 64 is taken as wrong and reset to 0.
 */
static void UpdateOrigin(s32 chan)
{
	PADStatus* origin;
	u32 chanBit = PAD_CHAN0_BIT >> chan;

	origin = &Origin[chan];
	switch (AnalogMode & PAD_ANALOG_MODE_MASK) {
	case PAD_ANALOG_MODE(PAD_MODE_0):
	case PAD_ANALOG_MODE(PAD_MODE_5):
	case PAD_ANALOG_MODE(PAD_MODE_6):
	case PAD_ANALOG_MODE(PAD_MODE_7):
		origin->triggerLeft &= ~15;
		origin->triggerRight &= ~15;
		origin->analogA &= ~15;
		origin->analogB &= ~15;
		break;
	case PAD_ANALOG_MODE(PAD_MODE_1):
		origin->substickX &= ~15;
		origin->substickY &= ~15;
		origin->analogA &= ~15;
		origin->analogB &= ~15;
		break;
	case PAD_ANALOG_MODE(PAD_MODE_2):
		origin->substickX &= ~15;
		origin->substickY &= ~15;
		origin->triggerLeft &= ~15;
		origin->triggerRight &= ~15;
		break;
	case PAD_ANALOG_MODE(PAD_MODE_3):
		break;
	case PAD_ANALOG_MODE(PAD_MODE_4):
		break;
	}

	origin->stickX -= 128;
	origin->stickY -= 128;
	origin->substickX -= 128;
	origin->substickY -= 128;

	if (XPatchBits & chanBit) {
		if (64 < origin->stickX && (SIGetType(chan) & 0xffff0000) == SI_GC_CONTROLLER) {
			origin->stickX = 0;
		}
	}
}

/**
 * @note Address: 0x800F36E4
 * @note Size: 0xC4
 */
static void PADOriginCallback(s32 chan, u32 error, OSContext* context)
{
	ASSERT(0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
	ASSERT(chan == ResettingChan);
	if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
		UpdateOrigin(ResettingChan);
		PADEnable(ResettingChan);
	}
	DoReset();
}

/**
 * Called when a controller has answered a request to read its origin (the neutral positions of its sticks and
 * triggers). Takes the new origin if the transfer had no error, and disables the port if nothing responded.
 */
static void PADOriginUpdateCallback(s32 chan, u32 error, OSContext* context)
{
	ASSERT(0 <= chan && chan < SI_MAX_CHAN);

	if (!(EnabledBits & (PAD_CHAN0_BIT >> chan))) {
		return;
	}

	if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
		UpdateOrigin(chan);
	}

	if (error & SI_ERROR_NO_RESPONSE) {
		PADDisable(chan);
	}
}

/**
 * Called when the probe of a WaveBird whose receiver hasn't heard from it yet is done. Unless the transfer failed,
 * enables the channel and marks it as waiting for the controller. Either way, moves on to the next channel to reset.
 */
static void PADProbeCallback(s32 chan, u32 error, OSContext* context)
{
	ASSERT(0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
	ASSERT(chan == ResettingChan);
	ASSERT((Type[chan] & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(Type[chan] & SI_WIRELESS_LITE));
	if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
		PADEnable(ResettingChan);
		WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
	}
	DoReset();
}

/**
 * Called with the type (and error bits) of the controller being reset. Remembers the type, then asks the
 * controller for its origin, or probes it if it's a WaveBird whose receiver hasn't heard from it yet; that
 * transfer's callback enables the controller. On an error, or if it isn't a standard GameCube controller,
 * moves on to the next channel to reset.
 */
static void PADTypeAndStatusCallback(s32 chan, u32 type)
{
	u32 chanBit;
	u32 recalibrate;
	BOOL transferStarted = TRUE;
	u32 error;

	ASSERT(0 <= ResettingChan && ResettingChan < SI_MAX_CHAN);
	ASSERT(chan == ResettingChan);

	chanBit     = PAD_CHAN0_BIT >> ResettingChan;
	error       = type & 0xFF; // the low byte holds the SI_ERROR_* bits
	recalibrate = RecalibrateBits & chanBit;
	RecalibrateBits &= ~chanBit;

	if (error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)) {
		DoReset();
		return;
	}

	type &= ~0xFF;

	Type[ResettingChan] = type;

	if ((type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_STANDARD)) {
		DoReset();
		return;
	}

	// The oldest controllers have no origin to read.
	if (Spec < PAD_SPEC_2) {
		PADEnable(ResettingChan);
		DoReset();
		return;
	}

	// The origin's answer is a PADStatus without its err.
	if (!(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
		if (recalibrate) {
			transferStarted = SITransfer(ResettingChan, &CmdCalibrate, 3, &Origin[ResettingChan], offsetof(PADStatus, err),
			                             (SICallback)PADOriginCallback, 0);
		} else {
			transferStarted = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], offsetof(PADStatus, err),
			                             (SICallback)PADOriginCallback, 0);
		}
	} else if ((type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(type & SI_WIRELESS_LITE)) {
		if (type & SI_WIRELESS_RECEIVED) {
			transferStarted = SITransfer(ResettingChan, &CmdReadOrigin, 1, &Origin[ResettingChan], offsetof(PADStatus, err),
			                             (SICallback)PADOriginCallback, 0);
		} else {
			transferStarted = SITransfer(ResettingChan, &CmdProbeDevice[ResettingChan], 3, &Origin[ResettingChan], 8,
			                             (SICallback)PADProbeCallback, 0);
		}
	}
	if (!transferStarted) {
		PendingBits |= chanBit;
		DoReset();
		return;
	}
}

/**
 * Called with the type (and error bits) of an enabled wireless controller whose receiver was being checked.
 * If it's a WaveBird its receiver has heard from, reads its origin; otherwise disables the channel.
 */
static void PADReceiveCheckCallback(s32 chan, u32 type)
{
	u32 error;
	u32 chanBit;

	chanBit = PAD_CHAN0_BIT >> chan;
	if (!(EnabledBits & chanBit)) {
		return;
	}

	error = type & 0xFF; // the low byte holds the SI_ERROR_* bits
	type &= ~0xFF;

	WaitingBits &= ~chanBit;
	CheckingBits &= ~chanBit;

	if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)) && (type & SI_GC_WIRELESS)
	    && (type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_RECEIVED) && !(type & SI_WIRELESS_IR)
	    && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(type & SI_WIRELESS_LITE)) {
		// The origin's answer is a PADStatus without its err.
		SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], offsetof(PADStatus, err), (SICallback)PADOriginUpdateCallback, 0);
	} else {
		PADDisable(chan);
	}
}

/**
 * Resets the controllers in mask (PAD_CHAN*_BIT), along with any whose reset was still pending. Channels that are
 * already waiting or being checked are left out. Polling stops for the others until their reset is done; the resets
 * run one channel at a time, so this only starts the first one if none is running. Always returns TRUE.
 */
BOOL PADReset(u32 mask)
{
	BOOL enabled;
	u32 disableBits;

	ASSERTMSG((mask & ~(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT)) == 0, "PADReset(): invalid mask");

	enabled = OSDisableInterrupts();

	mask |= PendingBits;
	PendingBits = 0;
	mask &= ~(WaitingBits | CheckingBits);
	ResettingBits |= mask;
	disableBits = ResettingBits & EnabledBits;
	EnabledBits &= ~mask;
	BarrelBits &= ~mask;

	if (Spec == PAD_SPEC_4) {
		RecalibrateBits |= mask;
	}

	SIDisablePolling(disableBits);

	// 32: no channel is being reset
	if (ResettingChan == 32) {
		DoReset();
	}
	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * Resets the controllers in `mask` (PAD_CHAN*_BIT) like PADReset, and has each take the current position of its
 * sticks and triggers as its new origin, unless GameChoice turns that off. Channels whose wireless receiver is still
 * being waited for or checked are left out. The reset goes on in the background, one channel at a time; here only
 * the first is started if none is running.
 *
 * @return always TRUE.
 */
BOOL PADRecalibrate(u32 mask)
{
	BOOL enabled;
	u32 disableBits;

	ASSERTMSG((mask & ~(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT)) == 0, "PADReset(): invalid mask");
	enabled = OSDisableInterrupts();

	mask |= PendingBits;
	PendingBits = 0;
	mask &= ~(WaitingBits | CheckingBits);
	ResettingBits |= mask;
	disableBits = ResettingBits & EnabledBits;
	EnabledBits &= ~mask;
	BarrelBits &= ~mask;

	if (!(GameChoice & OS_GAMECHOICE_NO_RECALIBRATE)) {
		RecalibrateBits |= mask;
	}

	SIDisablePolling(disableBits);
	if (ResettingChan == 32) { // no reset is running
		DoReset();
	}
	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @brief Sets up the controller library, once: prepares each port's command for finding a wireless controller,
 * registers the reset function and starts resetting all four ports.
 *
 * @return TRUE if it was already set up; otherwise PADReset's result.
 */
BOOL PADInit(void)
{
	s32 chan;
	if (Initialized) {
		return TRUE;
	}

	OSRegisterVersion(__PADVersion);

	if (__PADSpec) {
		PADSetSpec(__PADSpec);
	}

	Initialized = TRUE;

	if (__PADFixBits != 0) {
		// Make a new 14-bit wireless ID for this console, by adding up the clock's four halfwords.
		OSTime time = OSGetTime();
		__OSWirelessPadFixMode
		    = (u16)((((time) & 0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff)) & 0x3fffu);
		RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
	}

	for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
		CmdProbeDevice[chan] = SI_COMMAND_PROBE_DEVICE | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
	}

	SIRefreshSamplingRate();
	OSRegisterResetFunction(&ResetFunctionInfo);
	return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}

/**
 * Reads the state of all four controllers into `status`, an array of PAD_MAX_CONTROLLERS.
 * Each entry's `err` says whether it's valid; when it isn't PAD_ERR_NONE the rest of the entry is cleared.
 * Returns the PAD_CHANn_BIT mask of the controllers that can rumble.
 */
u32 PADRead(PADStatus* status)
{
	BOOL enabled;
	s32 chan;
	u32 response[2];
	u32 chanBit;
	u32 siStatus;
	s32 chanShift;
	u32 motorBits;

	enabled = OSDisableInterrupts();

	motorBits = 0;
	for (chan = 0; chan < SI_MAX_CHAN; chan++, status++) {
		chanBit   = PAD_CHAN0_BIT >> chan;
		chanShift = 8 * (SI_MAX_CHAN - 1 - chan);

		if (PendingBits & chanBit) {
			PADReset(0);
			status->err = PAD_ERR_NOT_READY;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		if ((ResettingBits & chanBit) || ResettingChan == chan) {
			status->err = PAD_ERR_NOT_READY;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		if (!(EnabledBits & chanBit)) {
			status->err = (s8)PAD_ERR_NO_CONTROLLER;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		if (SIIsChanBusy(chan)) {
			status->err = PAD_ERR_TRANSFER;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		siStatus = SIGetStatus(chan);
		if (siStatus & SI_ERROR_NO_RESPONSE) {
			SIGetResponse(chan, response); // discarded

			if (WaitingBits & chanBit) {
				status->err = (s8)PAD_ERR_NONE;
				memset(status, 0, offsetof(PADStatus, err));

				if (!(CheckingBits & chanBit)) {
					CheckingBits |= chanBit;
					SIGetTypeAsync(chan, (SITypeAndStatusCallback)PADReceiveCheckCallback);
				}
				continue;
			}

			PADDisable(chan);

			status->err = (s8)PAD_ERR_NO_CONTROLLER;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
			motorBits |= chanBit;
		}

		if (!SIGetResponse(chan, response)) {
			status->err = PAD_ERR_TRANSFER;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		if (response[0] & 0x80000000) { // the response's error bit
			status->err = PAD_ERR_TRANSFER;
			memset(status, 0, offsetof(PADStatus, err));
			continue;
		}

		MakeStatus(chan, status, response);

		if (status->button & PAD_GET_ORIGIN) {
			status->err = PAD_ERR_TRANSFER;
			memset(status, 0, offsetof(PADStatus, err));

			// It's okay if this transfer fails: the controller keeps PAD_GET_ORIGIN set
			// until a read origin command completes.
			SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, (SICallback)PADOriginUpdateCallback, 0);
			continue;
		}

		status->err = PAD_ERR_NONE;

		// Not a button, so callers don't get to see it.
		status->button &= ~PAD_USE_ORIGIN;
	}

	OSRestoreInterrupts(enabled);
	return motorBits;
}

/**
 * @note Address: N/A
 * @note Size: 0xCC
 */
void PADControlAllMotors(u32* commandArray)
{
	BOOL enabled;
	s32 chan;
	u32 command;
	BOOL commit;
	u32 chanBit;

	enabled = OSDisableInterrupts();
	commit  = FALSE;
	for (chan = 0; chan < SI_MAX_CHAN; chan++, commandArray++) {
		chanBit = PAD_CHAN0_BIT >> chan;
		if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
			command = *commandArray;
			if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
				command = PAD_MOTOR_STOP;
			}

			SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
			commit = TRUE;
		}
	}
	if (commit) {
		SITransferCommands();
	}
	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800F442C
 * @note Size: 0xB8
 */
void PADControlMotor(s32 chan, u32 command)
{
	BOOL enabled;
	u32 chanBit;

	enabled = OSDisableInterrupts();
	chanBit = PAD_CHAN0_BIT >> chan;
	if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
		if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
			command = PAD_MOTOR_STOP;
		}
		if (GameChoice & 0x20) {
			command = PAD_MOTOR_STOP;
		}

		SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
		SITransferCommands();
	}
	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800F44E4
 * @note Size: 0x60
 */
void PADSetSpec(u32 spec)
{
	__PADSpec = 0;
	switch (spec) {
	case PAD_SPEC_0:
		MakeStatus = SPEC0_MakeStatus;
		break;
	case PAD_SPEC_1:
		MakeStatus = SPEC1_MakeStatus;
		break;
	case PAD_SPEC_2:
	case PAD_SPEC_3:
	case PAD_SPEC_4:
	case PAD_SPEC_5:
		MakeStatus = SPEC2_MakeStatus;
		break;
	}
	Spec = spec;
}

/**
 * @note Address: N/A
 * @note Size: 0x8
 */
u32 PADGetSpec(void)
{
	return Spec;
}

/**
 * Decodes the two words a spec 0 controller sends when polled into `status`: the buttons and triggers are in the
 * first word, the sticks in the second. These controllers have no digital trigger clicks, D-pad, Z button or
 * analog A/B here, so L and R count as pressed once their trigger is pulled far enough.
 */
static void SPEC0_MakeStatus(s32 chan, PADStatus* status, u32 data[2])
{
	status->button = 0;
	status->button |= ((data[0] >> 16) & SPEC0_BUTTON_A) ? PAD_BUTTON_A : 0;
	status->button |= ((data[0] >> 16) & SPEC0_BUTTON_B) ? PAD_BUTTON_B : 0;
	status->button |= ((data[0] >> 16) & SPEC0_BUTTON_X) ? PAD_BUTTON_X : 0;
	status->button |= ((data[0] >> 16) & SPEC0_BUTTON_Y) ? PAD_BUTTON_Y : 0;
	status->button |= ((data[0] >> 16) & SPEC0_BUTTON_START) ? PAD_BUTTON_START : 0;
	status->stickX       = (s8)(data[1] >> 16);
	status->stickY       = (s8)(data[1] >> 24);
	status->substickX    = (s8)(data[1]);
	status->substickY    = (s8)(data[1] >> 8);
	status->triggerLeft  = (u8)(data[0] >> 8);
	status->triggerRight = (u8)data[0];
	status->analogA      = 0;
	status->analogB      = 0;
	if (SPEC01_TRIGGER_THRESHOLD <= status->triggerLeft) {
		status->button |= PAD_TRIGGER_L;
	}
	if (SPEC01_TRIGGER_THRESHOLD <= status->triggerRight) {
		status->button |= PAD_TRIGGER_R;
	}
	// The controller sends 0 to 255 with 128 in the middle.
	status->stickX -= 128;
	status->stickY -= 128;
	status->substickX -= 128;
	status->substickY -= 128;
}

/**
 * Decodes the two words a spec 1 controller sends when polled into `status`. Same layout as spec 0, except for
 * which bit each button has; L and R again count as pressed once their trigger is pulled far enough.
 */
static void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2])
{
	status->button = 0;
	status->button |= ((data[0] >> 16) & SPEC1_BUTTON_A) ? PAD_BUTTON_A : 0;
	status->button |= ((data[0] >> 16) & SPEC1_BUTTON_B) ? PAD_BUTTON_B : 0;
	status->button |= ((data[0] >> 16) & SPEC1_BUTTON_X) ? PAD_BUTTON_X : 0;
	status->button |= ((data[0] >> 16) & SPEC1_BUTTON_Y) ? PAD_BUTTON_Y : 0;
	status->button |= ((data[0] >> 16) & SPEC1_BUTTON_START) ? PAD_BUTTON_START : 0;

	status->stickX    = (s8)(data[1] >> 16);
	status->stickY    = (s8)(data[1] >> 24);
	status->substickX = (s8)(data[1]);
	status->substickY = (s8)(data[1] >> 8);

	status->triggerLeft  = (u8)(data[0] >> 8);
	status->triggerRight = (u8)data[0];

	status->analogA = 0;
	status->analogB = 0;

	if (SPEC01_TRIGGER_THRESHOLD <= status->triggerLeft) {
		status->button |= PAD_TRIGGER_L;
	}
	if (SPEC01_TRIGGER_THRESHOLD <= status->triggerRight) {
		status->button |= PAD_TRIGGER_R;
	}

	// The controller sends 0 to 255 with 128 in the middle.
	status->stickX -= 128;
	status->stickY -= 128;
	status->substickX -= 128;
	status->substickY -= 128;
}

/**
 * @note Address: N/A
 * @note Size: 0x54
 */
static s8 ClampS8(s8 var, s8 org)
{
	if (0 < org) {
		s8 min = (s8)(-128 + org);
		if (var < min) {
			var = min;
		}
	} else if (org < 0) {
		s8 max = (s8)(127 + org);
		if (max < var) {
			var = max;
		}
	}
	return var -= org;
}

/**
 * @note Address: N/A
 * @note Size: 0x1C
 */
static u8 ClampU8(u8 var, u8 org)
{
	if (var < org) {
		var = org;
	}
	return var -= org;
}

/**
 * Decodes the two words a standard GameCube controller (spec 2 and later) sends when polled into `status`.
 * The analog mode decides how the second word is shared between the C stick, the triggers and the analog
 * A/B buttons: some get 8 bits, others only their upper 4, or nothing. Sticks and triggers are then made
 * relative to the controller's origin.
 */
static void SPEC2_MakeStatus(s32 chan, PADStatus* status, u32 data[2])
{
	PADStatus* origin;
	u32 type;

	status->button = (u16)((data[0] >> 16) & PAD_ALL);
	status->stickX = (s8)(data[0] >> 8);
	status->stickY = (s8)(data[0]);

	switch (AnalogMode & PAD_ANALOG_MODE_MASK) {
	case PAD_ANALOG_MODE(PAD_MODE_0):
	case PAD_ANALOG_MODE(PAD_MODE_5):
	case PAD_ANALOG_MODE(PAD_MODE_6):
	case PAD_ANALOG_MODE(PAD_MODE_7):
		status->substickX    = (s8)(data[1] >> 24);
		status->substickY    = (s8)(data[1] >> 16);
		status->triggerLeft  = (u8)(((data[1] >> 12) & 0x0f) << 4);
		status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
		status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
		status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
		break;
	case PAD_ANALOG_MODE(PAD_MODE_1):
		status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
		status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
		status->triggerLeft  = (u8)(data[1] >> 16);
		status->triggerRight = (u8)(data[1] >> 8);
		status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
		status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
		break;
	case PAD_ANALOG_MODE(PAD_MODE_2):
		status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
		status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
		status->triggerLeft  = (u8)(((data[1] >> 20) & 0x0f) << 4);
		status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
		status->analogA      = (u8)(data[1] >> 8);
		status->analogB      = (u8)(data[1] >> 0);
		break;
	case PAD_ANALOG_MODE(PAD_MODE_3):
		status->substickX    = (s8)(data[1] >> 24);
		status->substickY    = (s8)(data[1] >> 16);
		status->triggerLeft  = (u8)(data[1] >> 8);
		status->triggerRight = (u8)(data[1] >> 0);
		status->analogA      = 0;
		status->analogB      = 0;
		break;
	case PAD_ANALOG_MODE(PAD_MODE_4):
		status->substickX    = (s8)(data[1] >> 24);
		status->substickY    = (s8)(data[1] >> 16);
		status->triggerLeft  = 0;
		status->triggerRight = 0;
		status->analogA      = (u8)(data[1] >> 8);
		status->analogB      = (u8)(data[1] >> 0);
		break;
	}

	// The controller sends 0 to 255 with 128 in the middle.
	status->stickX -= 128;
	status->stickY -= 128;
	status->substickX -= 128;
	status->substickY -= 128;

	type = Type[chan];

	// A standard controller that doesn't use an origin is a barrel (the DK Bongos): it has no sticks.
	if (((Type[chan] & 0xffff0000) == SI_GC_CONTROLLER) && ((status->button & PAD_USE_ORIGIN) ^ PAD_USE_ORIGIN)) {
		BarrelBits |= (PAD_CHAN0_BIT >> chan);
		status->stickX    = 0;
		status->stickY    = 0;
		status->substickX = 0;
		status->substickY = 0;
		return;
	} else {
		BarrelBits &= ~(PAD_CHAN0_BIT >> chan);
	}

	origin               = &Origin[chan];
	status->stickX       = ClampS8(status->stickX, origin->stickX);
	status->stickY       = ClampS8(status->stickY, origin->stickY);
	status->substickX    = ClampS8(status->substickX, origin->substickX);
	status->substickY    = ClampS8(status->substickY, origin->substickY);
	status->triggerLeft  = ClampU8(status->triggerLeft, origin->triggerLeft);
	status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}

/**
 * @note Address: N/A
 * @note Size: 0x74
 */
BOOL PADGetType(s32 chan, u32* type)
{
	u32 chanBit;

	*type   = SIGetType(chan);
	chanBit = PAD_CHAN0_BIT >> chan;
	if ((ResettingBits & chanBit) || ResettingChan == chan || !(EnabledBits & chanBit)) {
		return FALSE;
	}
	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x64
 */
BOOL PADSync(void)
{
	return ResettingBits == 0 && ResettingChan == 32 && !SIBusy();
}

/**
 * @note Address: 0x800F4C9C
 * @note Size: 0x74
 */
void PADSetAnalogMode(u32 mode)
{
	BOOL enabled;
	u32 mask;

	enabled    = OSDisableInterrupts();
	AnalogMode = mode << 8;
	mask       = EnabledBits;

	EnabledBits &= ~mask;
	WaitingBits &= ~mask;
	CheckingBits &= ~mask;

	SIDisablePolling(mask);
	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800F4D10
 * @note Size: 0xBC
 */
static BOOL OnReset(BOOL f)
{
	static BOOL recalibrated = FALSE;
	BOOL sync;

	if (SamplingCallback) {
		PADSetSamplingCallback(NULL);
	}

	if (!f) {
		sync = PADSync();
		if (!recalibrated && sync) {
			recalibrated = PADRecalibrate(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
			return FALSE;
		}
		return sync;
	} else {
		recalibrated = FALSE;
	}

	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0xC
 */
void __PADDisableXPatch(void)
{
	XPatchBits = 0;
}

/**
 * @note Address: 0x800F4DCC
 * @note Size: 0x60
 */
static void SamplingHandler(__OSInterrupt interrupt, OSContext* context)
{
	OSContext exceptionContext;

	if (SamplingCallback) {
		OSClearContext(&exceptionContext);
		OSSetCurrentContext(&exceptionContext);
		SamplingCallback();
		OSClearContext(&exceptionContext);
		OSSetCurrentContext(context);
	}
}

/**
 * @note Address: 0x800F4E2C
 * @note Size: 0x54
 */
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback)
{
	PADSamplingCallback prev;

	prev             = SamplingCallback;
	SamplingCallback = callback;
	if (callback) {
		SIRegisterPollingHandler(SamplingHandler);
	} else {
		SIUnregisterPollingHandler(SamplingHandler);
	}
	return prev;
}

/**
 * @note Address: 0x800F4E80
 * @note Size: 0x7C
 */
BOOL __PADDisableRecalibration(BOOL disable)
{
	BOOL enabled;
	BOOL prev;

	enabled = OSDisableInterrupts();
	prev    = (GameChoice & 0x40) ? TRUE : FALSE;
	GameChoice &= ~0x40;
	if (disable) {
		GameChoice |= 0x40;
	}
	OSRestoreInterrupts(enabled);
	return prev;
}
