#include "Dolphin/si.h"
#include "Dolphin/hw_regs.h"

char* __SIVersion = "<< Dolphin SDK - SI\trelease build: Apr 17 2003 12:33:19 (0x2301) >>";

static SIControl Si = { -1, 0, 0, nullptr, nullptr };
static SIPacket Packet[SI_MAX_CHAN];
static OSAlarm Alarm[SI_MAX_CHAN];
static u32 Type[SI_MAX_CHAN] = {
	SI_ERROR_NO_RESPONSE,
	SI_ERROR_NO_RESPONSE,
	SI_ERROR_NO_RESPONSE,
	SI_ERROR_NO_RESPONSE,
};
static OSTime TypeTime[SI_MAX_CHAN];
static OSTime XferTime[SI_MAX_CHAN];
static SITypeAndStatusCallback TypeCallback[SI_MAX_CHAN][4];
static __OSInterruptHandler RDSTHandler[4];
static BOOL InputBufferValid[SI_MAX_CHAN];
static u32 InputBuffer[SI_MAX_CHAN][2];
static vu32 InputBufferVcount[SI_MAX_CHAN];

u32 __PADFixBits;

// forward-declared static functions.
static BOOL __SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, SICallback callback);
static BOOL SIGetResponseRaw(s32 chan);
static void GetTypeCallback(s32 chan, u32 error, OSContext* context);

// useful macros.
#define ROUND(n, a) (((u32)(n) + (a) - 1) & ~((a) - 1))

/**
 * @note Address: 0x800F4EFC
 * @note Size: 0x20
 */
BOOL SIBusy()
{
	return Si.chan != -1 ? TRUE : FALSE;
}

/**
 * @note Address: 0x800F4F1C
 * @note Size: 0x3C
 */
BOOL SIIsChanBusy(s32 chan)
{
	return Packet[chan].chan != -1 || Si.chan == chan;
}

/**
 * @note Address: N/A
 * @note Size: 0x1C
 */
void SIClearTCInterrupt(void)
{
	u32 reg;

	reg = __SIRegs[SI_CC_STAT];
	reg |= 0x80000000;
	reg &= ~0x00000001;
	__SIRegs[SI_CC_STAT] = reg;
}

/**
 * Ends the current transfer: acknowledges its interrupt, copies the device's answer from the SI buffer to
 * the caller's and frees the bus. Returns the channel's SI_ERROR_* bits, 0 if the transfer went well
 * (or the whole status register if there was no transfer).
 */
static u32 CompleteTransfer(void)
{
	u32 sr;
	u32 i;
	u32 rLen;
	u8* input;

	sr = __SIRegs[SI_STAT];

	SIClearTCInterrupt();

	if (Si.chan != -1) {
		XferTime[Si.chan] = __OSGetSystemTime();

		// Whole words first, then the bytes left over.
		input = Si.input;
		rLen  = Si.inputBytes / 4;

		for (i = 0; i < rLen; i++) {
			*(u32*)input = __SIRegs[SI_IO_BUFFER + i];
			input += 4;
		}

		rLen = Si.inputBytes & 3;
		if (rLen) {
			u32 lastWord = __SIRegs[SI_IO_BUFFER + i];

			for (i = 0; i < rLen; i++) {
				*input++ = (u8)((lastWord >> ((3 - i) * 8)) & 0xff);
			}
		}

		if (__SIRegs[SI_CC_STAT] & SI_CC_STAT_COMERR) {
			// Each channel has a byte of the status, channel 0 the highest.
			sr >>= 8 * (3 - Si.chan);
			sr &= SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_COLLISION | SI_ERROR_NO_RESPONSE;

			// Nothing connected, unless its type is still being asked for.
			if ((sr & SI_ERROR_NO_RESPONSE) && !(Type[Si.chan] & SI_ERROR_BUSY)) {
				Type[Si.chan] = SI_ERROR_NO_RESPONSE;
			}

			if (sr == 0) {
				sr = SI_ERROR_COLLISION;
			}
		} else {
			TypeTime[Si.chan] = __OSGetSystemTime();
			sr                = 0;
		}

		Si.chan = -1;
	}
	return sr;
}

/**
 * @note Address: N/A
 * @note Size: 0xF0
 */
void SITransferNext(s32 chan)
{
	int i;
	SIPacket* packet;

	for (i = 0; i < SI_MAX_CHAN; ++i) {
		++chan;
		chan %= SI_MAX_CHAN;
		packet = &Packet[chan];
		if (packet->chan != -1 && packet->fire <= __OSGetSystemTime()) {
			if (__SITransfer(packet->chan, packet->output, packet->outputBytes, packet->input, packet->inputBytes, packet->callback)) {
				OSCancelAlarm(&Alarm[chan]);
				packet->chan = -1;
			}
			break;
		}
	}
}

/**
 * Handles the serial interface interrupt.
 * Transfer complete: starts the next queued transfer, calls the finished one's callback and asks for the device
 * type again if it's still unknown. Read status: once every polled channel has answered, calls the polling handlers.
 */
static void SIInterruptHandler(__OSInterrupt interrupt, OSContext* context)
{
	u32 reg;

	reg = __SIRegs[SI_CC_STAT];

	if ((reg & (SI_CC_STAT_TCINT | SI_CC_STAT_TCINTMSK)) == (SI_CC_STAT_TCINT | SI_CC_STAT_TCINTMSK)) {
		s32 chan;
		u32 sr;
		SICallback callback;

		chan        = Si.chan;
		sr          = CompleteTransfer();
		callback    = Si.callback;
		Si.callback = 0;

		SITransferNext(chan);

		if (callback) {
			callback(chan, sr, context);
		}

		sr = __SIRegs[SI_STAT];
		sr &= SI_STAT_ERROR_MASK(chan);
		__SIRegs[SI_STAT] = sr;

		if (Type[chan] == SI_ERROR_BUSY && !SIIsChanBusy(chan)) {
			static u32 cmdTypeAndStatus = 0 << 24;
			SITransfer(chan, &cmdTypeAndStatus, 1, &Type[chan], 3, GetTypeCallback, OSMicrosecondsToTicks(65));
		}
	}

	if ((reg & (SI_CC_STAT_RDSTINT | SI_CC_STAT_RDSTINTMSK)) == (SI_CC_STAT_RDSTINT | SI_CC_STAT_RDSTINTMSK)) {

		int i;
		u32 vcount;
		u32 pollInterval; // in lines

		vcount       = VIGetCurrentLine() + 1;
		pollInterval = SI_POLL_X(Si.poll);

		for (i = 0; i < SI_MAX_CHAN; ++i) {
			if (SIGetResponseRaw(i)) {
				InputBufferVcount[i] = vcount;
			}
		}

		// Wait until every polled channel has a recent response.
		for (i = 0; i < SI_MAX_CHAN; ++i) {
			if (!(Si.poll & SI_POLL_EN_BIT(i))) {
				continue;
			}

			if (InputBufferVcount[i] == 0 || InputBufferVcount[i] + (pollInterval / 2) < vcount) {
				return;
			}
		}

		for (i = 0; i < SI_MAX_CHAN; ++i) {
			InputBufferVcount[i] = 0;
		}

		for (i = 0; i < 4; ++i) {
			if (RDSTHandler[i]) {
				RDSTHandler[i](interrupt, context);
			}
		}
	}
}

/**
 * @note Address: 0x800F5598
 * @note Size: 0x98
 */
static BOOL SIEnablePollingInterrupt(BOOL doEnable)
{
	BOOL enabled;
	BOOL rc;
	u32 reg;
	int i;

	enabled = OSDisableInterrupts();
	reg     = __SIRegs[SI_CC_STAT];
	rc      = (reg & 0x08000000) ? TRUE : FALSE;

	if (doEnable) {
		reg |= 0x08000000;
		for (i = 0; i < SI_MAX_CHAN; ++i) {
			InputBufferVcount[i] = 0;
		}

	} else {
		reg &= ~0x08000000;
	}

	reg &= ~0x80000001;
	__SIRegs[SI_CC_STAT] = reg;

	OSRestoreInterrupts(enabled);
	return rc;
}

/**
 * Adds a handler to call when the serial interface has polled new controller data (the RDST interrupt),
 * and turns that interrupt on. Returns TRUE if the handler is registered (or already was), FALSE if all
 * four slots are taken.
 */
BOOL SIRegisterPollingHandler(__OSInterruptHandler handler)
{
	BOOL enabled;
	int i;

	enabled = OSDisableInterrupts();

	for (i = 0; i < 4; ++i) {
		if (RDSTHandler[i] == handler) {
			OSRestoreInterrupts(enabled);
			return TRUE;
		}
	}

	for (i = 0; i < 4; ++i) {
		if (RDSTHandler[i] == NULL) {
			RDSTHandler[i] = handler;
			SIEnablePollingInterrupt(TRUE);
			OSRestoreInterrupts(enabled);
			return TRUE;
		}
	}

	OSRestoreInterrupts(enabled);
	return FALSE;
}

/**
 * Removes a handler added with SIRegisterPollingHandler, and turns the polling (RDST) interrupt off when
 * no handler is left. Returns FALSE if the handler wasn't registered.
 *
 * @note Address: 0x800F56FC
 * @note Size: 0xF4
 */
BOOL SIUnregisterPollingHandler(__OSInterruptHandler handler)
{
	BOOL enabled;
	int i;

	enabled = OSDisableInterrupts();

	for (i = 0; i < 4; ++i) {
		if (RDSTHandler[i] == handler) {
			RDSTHandler[i] = NULL;

			// Look for a handler that's still registered.
			for (i = 0; i < 4; ++i) {
				if (RDSTHandler[i]) {
					break;
				}
			}

			if (i == 4) {
				SIEnablePollingInterrupt(FALSE);
			}

			OSRestoreInterrupts(enabled);
			return TRUE;
		}
	}

	OSRestoreInterrupts(enabled);
	return FALSE;
}

/**
 * @note Address: 0x800F57F0
 * @note Size: 0xB4
 */
void SIInit(void)
{
	OSRegisterVersion(__SIVersion);

	Packet[0].chan = Packet[1].chan = Packet[2].chan = Packet[3].chan = -1;

	Si.poll = 0;
	SISetSamplingRate(0);

	while (__SIRegs[SI_CC_STAT] & 1) {
		;
	}

	__SIRegs[SI_CC_STAT] = 0x80000000;

	__OSSetInterruptHandler(__OS_INTERRUPT_PI_SI, SIInterruptHandler);
	__OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_SI);

	SIGetType(0);
	SIGetType(1);
	SIGetType(2);
	SIGetType(3);
}

/**
 * Starts a transfer with the device on channel `chan`: sends `outputBytes` bytes of `output`, then receives
 * `inputBytes` bytes (128 at most each). CompleteTransfer copies the answer to `input` at the end.
 * With a `callback`, the end of the transfer raises an interrupt, whose handler calls it.
 * Returns FALSE if another transfer is under way.
 */
static BOOL __SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, SICallback callback)
{
	BOOL enabled;
	u32 wordCount;
	u32 i;
	u32 sr;
	SIComm comcsr;

	enabled = OSDisableInterrupts();
	if (Si.chan != -1) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	// Clear the channel's old errors (writing a 1 clears the bit).
	sr = __SIRegs[SI_STAT];
	sr &= SI_STAT_ERROR_MASK(chan);
	__SIRegs[SI_STAT] = sr;

	Si.chan       = chan;
	Si.callback   = callback;
	Si.inputBytes = inputBytes;
	Si.input      = input;

	wordCount = ROUND(outputBytes, 4) / 4;
	for (i = 0; i < wordCount; i++) {
		__SIRegs[SI_IO_BUFFER + i] = ((u32*)output)[i];
	}

	comcsr.val            = __SIRegs[SI_CC_STAT];
	comcsr.flags.tcint    = 1;
	comcsr.flags.tcintmsk = callback ? 1 : 0;
	comcsr.flags.outlngth = (outputBytes == SI_MAX_COMCSR_OUTLNGTH) ? 0 : outputBytes;
	comcsr.flags.inlngth  = (inputBytes == SI_MAX_COMCSR_INLNGTH) ? 0 : inputBytes;
	comcsr.flags.channel  = chan;
	comcsr.flags.tstart   = 1;
	__SIRegs[SI_CC_STAT]  = comcsr.val;

	OSRestoreInterrupts(enabled);

	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x108
 */
u32 SISync(void)
{
	BOOL enabled;
	u32 sr;

	while (__SIRegs[SI_CC_STAT] & 1) {
		;
	}

	enabled = OSDisableInterrupts();
	sr      = CompleteTransfer();

	SITransferNext(SI_MAX_CHAN);

	OSRestoreInterrupts(enabled);

	return sr;
}

/**
 * @note Address: 0x800F5AB0
 * @note Size: 0x7C
 */
u32 SIGetStatus(s32 chan)
{
	BOOL enabled;
	u32 sr;
	s32 chanShift;

	enabled = OSDisableInterrupts();

	sr        = __SIRegs[SI_STAT];
	chanShift = 8 * (SI_MAX_CHAN - 1 - chan);
	sr >>= chanShift;
	if (sr & SI_ERROR_NO_RESPONSE) {
		if (!(Type[chan] & SI_ERROR_BUSY)) {
			Type[chan] = SI_ERROR_NO_RESPONSE;
		}
	}

	OSRestoreInterrupts(enabled);
	return sr;
}

/**
 * @note Address: 0x800F5B2C
 * @note Size: 0x14
 */
void SISetCommand(s32 chan, u32 command)
{
	__SIRegs[3 * chan] = command;
}

/**
 * @note Address: N/A
 * @note Size: 0x14
 */
u32 SIGetCommand(s32 chan)
{
	return __SIRegs[3 * chan];
}

/**
 * @note Address: 0x800F5B40
 * @note Size: 0x10
 */
void SITransferCommands(void)
{
	__SIRegs[SI_STAT] = 0x80000000;
}

/**
 * @note Address: 0x800F5B50
 * @note Size: 0x6C
 */
u32 SISetXY(u32 x, u32 y)
{
	u32 poll;
	BOOL enabled;

	poll = x << 16;
	poll |= y << 8;

	enabled = OSDisableInterrupts();

	Si.poll &= ~(0x03FF0000 | 0x0000FF00);
	Si.poll |= poll;
	poll              = Si.poll;
	__SIRegs[SI_POLL] = poll;

	OSRestoreInterrupts(enabled);
	return poll;
}

/**
 * @note Address: 0x800F5BBC
 * @note Size: 0x9C
 */
u32 SIEnablePolling(u32 poll)
{
	BOOL enabled;
	u32 en;

	if (poll == 0) {
		return Si.poll;
	}

	enabled = OSDisableInterrupts();

	poll >>= (31 - 7);
	en = poll & 0xF0;

	poll &= (en >> 4) | 0x03FFFFF0;

	poll &= ~0x03FFFF00;

	Si.poll &= ~(en >> 4);

	Si.poll |= poll;

	poll = Si.poll;

	SITransferCommands();

	__SIRegs[SI_POLL] = poll;

	OSRestoreInterrupts(enabled);

	return poll;
}

/**
 * @note Address: 0x800F5C58
 * @note Size: 0x6C
 */
u32 SIDisablePolling(u32 poll)
{
	BOOL enabled;

	if (poll == 0) {
		return Si.poll;
	}

	enabled = OSDisableInterrupts();

	poll >>= (31 - 7);
	poll &= 0xF0;

	poll = Si.poll & ~poll;

	__SIRegs[SI_POLL] = poll;
	Si.poll           = poll;

	OSRestoreInterrupts(enabled);
	return poll;
}

/**
 * If a new response has arrived from the controller on channel chan, copies its two words
 * from the serial interface registers to InputBuffer and marks them valid.
 * Returns whether there was a new response.
 */
static BOOL SIGetResponseRaw(s32 chan)
{
	u32 status;

	status = SIGetStatus(chan);
	if (status & SI_ERROR_RDST) {
		// Each channel has three registers: output, input high, input low
		InputBuffer[chan][0]   = __SIRegs[3 * chan + 1];
		InputBuffer[chan][1]   = __SIRegs[3 * chan + 2];
		InputBufferValid[chan] = TRUE;
		return TRUE;
	}
	return FALSE;
}

/**
 * @note Address: 0x800F5D98
 * @note Size: 0xC4
 */
BOOL SIGetResponse(s32 chan, void* data)
{
	BOOL rc;
	BOOL enabled;

	enabled = OSDisableInterrupts();
	SIGetResponseRaw(chan);
	rc                     = InputBufferValid[chan];
	InputBufferValid[chan] = FALSE;
	if (rc) {
		((u32*)data)[0] = InputBuffer[chan][0];
		((u32*)data)[1] = InputBuffer[chan][1];
	}
	OSRestoreInterrupts(enabled);
	return rc;
}

/**
 * @note Address: 0x800F5E5C
 * @note Size: 0x8C
 */
static void AlarmHandler(OSAlarm* alarm, OSContext* context)
{
	s32 chan;
	SIPacket* packet;

	chan   = alarm - Alarm;
	packet = &Packet[chan];
	if (packet->chan != -1) {
		if (__SITransfer(packet->chan, packet->output, packet->outputBytes, packet->input, packet->inputBytes, packet->callback)) {

			packet->chan = -1;
		}
	}
}

/**
 * Sends output to the device on a serial channel (a controller port) and reads its answer into input; callback is
 * called when it's done. The transfer starts at least delay ticks after the channel's last one: if that's still to
 * come, or another channel is transferring, it's kept in Packet and started later (AlarmHandler, SITransferNext).
 * Returns FALSE if the channel already has a transfer running or waiting.
 */
BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, SICallback callback, OSTime delay)
{
	BOOL enabled;
	SIPacket* packet = &Packet[chan];
	OSTime now;
	OSTime fire;

	enabled = OSDisableInterrupts();
	if (packet->chan != -1 || Si.chan == chan) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	now = __OSGetSystemTime();
	if (delay == 0) {
		fire = now;
	} else {
		fire = XferTime[chan] + delay;
	}
	if (now < fire) {
		// Too early: from here on, delay is the time left to wait.
		delay = fire - now;
		OSSetAlarm(&Alarm[chan], delay, AlarmHandler);
	} else if (__SITransfer(chan, output, outputBytes, input, inputBytes, callback)) {
		OSRestoreInterrupts(enabled);
		return TRUE;
	}

	// Not started yet: keep it for later.
	packet->chan        = chan;
	packet->output      = output;
	packet->outputBytes = outputBytes;
	packet->input       = input;
	packet->inputBytes  = inputBytes;
	packet->callback    = callback;
	packet->fire        = fire;

	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x78
 */
void CallTypeAndStatusCallback(s32 chan, u32 type)
{
	SITypeAndStatusCallback callback;
	int i;

	for (i = 0; i < 4; ++i) {
		callback = TypeCallback[chan][i];
		if (callback) {
			TypeCallback[chan][i] = 0;
			callback(chan, type);
		}
	}
}

/**
 * Called when a device has answered the type query (`error` is the transfer's SI_ERROR_* bits). Stores the
 * type and passes it to the waiting callbacks. A wireless controller must first be fixed to its receiver
 * with the ID kept in SRAM: if it isn't, sends that command, which answers with the type and comes back here.
 */
static void GetTypeCallback(s32 chan, u32 error, OSContext* context)
{
	static u32 cmdFixDevice[SI_MAX_CHAN];
	u32 type;
	u32 chanBit;
	BOOL fix;
	u32 id;

	Type[chan] &= ~SI_ERROR_BUSY;
	Type[chan] |= error;
	TypeTime[chan] = __OSGetSystemTime();

	type = Type[chan];

	chanBit = SI_CHAN0_BIT >> chan;
	fix     = (BOOL)(__PADFixBits & chanBit);
	__PADFixBits &= ~chanBit;

	// Not a wireless controller: forget the channel's ID.
	if ((error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))
	    || (type & SI_TYPE_MASK) != SI_TYPE_DOLPHIN || !(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
		OSSetWirelessID(chan, 0);
		CallTypeAndStatusCallback(chan, Type[chan]);
		return;
	}

	// SRAM keeps the middle 16 bits of the ID.
	id = (u32)(OSGetWirelessID(chan) << 8);

	// Asked to fix it again with the ID it had.
	if (fix && (id & SI_WIRELESS_FIX_ID)) {
		cmdFixDevice[chan] = SI_COMMAND_FIX_DEVICE | (id & SI_WIRELESS_TYPE_ID) | SI_WIRELESS_FIX_ID;
		Type[chan]         = SI_ERROR_BUSY;
		SITransfer(chan, &cmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
		return;
	}

	if (type & SI_WIRELESS_FIX_ID) {
		// Already fixed, but to another ID than ours: ours wins if we have one.
		if ((id & SI_WIRELESS_TYPE_ID) != (type & SI_WIRELESS_TYPE_ID)) {
			if (!(id & SI_WIRELESS_FIX_ID)) {
				id = type & SI_WIRELESS_TYPE_ID;
				id |= SI_WIRELESS_FIX_ID;
				OSSetWirelessID(chan, (u16)((id >> 8) & 0xffff));
			}

			cmdFixDevice[chan] = SI_COMMAND_FIX_DEVICE | id;
			Type[chan]         = SI_ERROR_BUSY;
			SITransfer(chan, &cmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
			return;
		}

	} else if (type & SI_WIRELESS_RECEIVED) {
		// The receiver has just heard from a new controller: fix it to that one.
		id = type & SI_WIRELESS_TYPE_ID;
		id |= SI_WIRELESS_FIX_ID;

		OSSetWirelessID(chan, (u16)((id >> 8) & 0xffff));

		cmdFixDevice[chan] = SI_COMMAND_FIX_DEVICE | id;
		Type[chan]         = SI_ERROR_BUSY;
		SITransfer(chan, &cmdFixDevice[chan], 3, &Type[chan], 3, GetTypeCallback, 0);
		return;
	} else {
		OSSetWirelessID(chan, 0);
	}

	CallTypeAndStatusCallback(chan, Type[chan]);
}

/**
 * Returns the type of the device on a serial port (controller, GBA...), or an SI_ERROR_* value.
 * A recent answer, or any answer on a port that's being polled, comes from the cache. Otherwise the
 * device is asked again: GetTypeCallback gets the reply, and until then the port's type is
 * SI_ERROR_BUSY. The previous type is still returned if it's at most 75 ms old and the port isn't polled.
 */
u32 SIGetType(s32 chan)
{
	static u32 cmdTypeAndStatus;
	BOOL enabled;
	u32 type;
	OSTime elapsed;

	enabled = OSDisableInterrupts();

	type    = Type[chan];
	elapsed = __OSGetSystemTime() - TypeTime[chan];
	if (Si.poll & (0x80 >> chan)) {
		if (type != SI_ERROR_NO_RESPONSE) {
			TypeTime[chan] = __OSGetSystemTime();
			OSRestoreInterrupts(enabled);
			return type;
		} else {
			type = Type[chan] = SI_ERROR_BUSY;
		}

	} else if (elapsed <= OSMillisecondsToTicks(50) && type != SI_ERROR_NO_RESPONSE) {
		OSRestoreInterrupts(enabled);
		return type;
	} else if (elapsed <= OSMillisecondsToTicks(75)) {
		Type[chan] = SI_ERROR_BUSY;
	} else {
		type = Type[chan] = SI_ERROR_BUSY;
	}

	TypeTime[chan] = __OSGetSystemTime();

	SITransfer(chan, &cmdTypeAndStatus, 1, &Type[chan], 3, GetTypeCallback, OSMicrosecondsToTicks(65));

	OSRestoreInterrupts(enabled);
	return type;
}

/**
 * Gets the type (and SI_ERROR_* bits) of the device on a port through a callback. If the type is known, callback is
 * called right away; if the device is still being asked, callback is queued (once) for when the reply comes in.
 * A port's queue holds 4 callbacks: when it's full, the new one is dropped. Returns what SIGetType returned.
 */
u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback callback)
{
	BOOL enabled;
	u32 type;

	enabled = OSDisableInterrupts();
	type    = SIGetType(chan);
	if (Type[chan] & SI_ERROR_BUSY) {
		int slot;

		for (slot = 0; slot < 4; ++slot) {
			if (TypeCallback[chan][slot] == callback) {
				break;
			}
			if (TypeCallback[chan][slot] == nullptr) {
				TypeCallback[chan][slot] = callback;
				break;
			}
		}
	} else {
		callback(chan, type);
	}
	OSRestoreInterrupts(enabled);
	return type;
}

/**
 * @brief Reduces the type word a serial port reports to one of the known device types.
 *
 * The low byte of type holds error bits. The rest identifies the device, along with details (such as a
 * WaveBird's wireless ID) that are dropped here.
 *
 * @return An SI_N64_*, SI_GBA or SI_GC_* device type, or SI_ERROR_NO_RESPONSE, SI_ERROR_UNKNOWN or SI_ERROR_BUSY.
 */
u32 SIDecodeType(u32 type)
{
	u32 error;

	error = type & 0xff;
	type &= ~0xff;

	if (error & SI_ERROR_NO_RESPONSE) {
		return SI_ERROR_NO_RESPONSE;
	}

	if (error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_COLLISION | SI_ERROR_UNKNOWN)) {
		return SI_ERROR_UNKNOWN;
	}

	// Any other error bit means the port is still being probed.
	if (error) {
		return SI_ERROR_BUSY;
	}

	// The GBA answers as a member of the N64 family.
	if ((type & SI_TYPE_MASK) == SI_TYPE_N64) {
		switch (type & 0xffff0000) {
		case SI_N64_CONTROLLER:
		case SI_N64_MIC:
		case SI_N64_KEYBOARD:
		case SI_N64_MOUSE:
		case SI_GBA:
			return type & 0xffff0000;
		}

		return SI_ERROR_UNKNOWN;
	}

	if ((type & SI_TYPE_MASK) != SI_TYPE_GC) {
		return SI_ERROR_UNKNOWN;
	}

	switch (type & 0xffff0000) {
	case SI_GC_CONTROLLER:
	case SI_GC_STEERING:
		return type & 0xffff0000;
	}

	if ((type & 0xffe00000) == SI_GC_KEYBOARD) {
		return SI_GC_KEYBOARD;
	}

	if ((type & SI_GC_WIRELESS) && !(type & SI_WIRELESS_IR)) {
		if ((type & SI_GC_WAVEBIRD) == SI_GC_WAVEBIRD) {
			return SI_GC_WAVEBIRD;

		} else if (!(type & SI_WIRELESS_STATE)) {
			// A WaveBird receiver that hasn't heard from its controller yet.
			return SI_GC_RECEIVER;
		}
	}

	// Anything else that has all of the standard controller's bits is treated as one.
	if ((type & SI_GC_CONTROLLER) == SI_GC_CONTROLLER) {
		return SI_GC_CONTROLLER;
	}

	return SI_ERROR_UNKNOWN;
}

/**
 * @note Address: 0x800F6738
 * @note Size: 0x24
 */
u32 SIProbe(s32 chan)
{
	return SIDecodeType(SIGetType(chan));
}

/**
 * @note Address: N/A
 * @note Size: 0x158
 */
char* SIGetTypeString(u32 type)
{
	switch (SIDecodeType(type)) {
	case SI_ERROR_NO_RESPONSE:
		return "No response";
	case SI_N64_CONTROLLER:
		return "N64 controller";
	case SI_N64_MIC:
		return "N64 microphone";
	case SI_N64_KEYBOARD:
		return "N64 keyboard";
	case SI_N64_MOUSE:
		return "N64 mouse";
	case SI_GBA:
		return "GameBoy Advance";
	case SI_GC_CONTROLLER:
		return "Standard controller";
	case SI_GC_RECEIVER:
		return "Wireless receiver";
	case SI_GC_WAVEBIRD:
		return "WaveBird controller";
	case SI_GC_KEYBOARD:
		return "Keyboard";
	case SI_GC_STEERING:
		return "Steering";
	}
}
