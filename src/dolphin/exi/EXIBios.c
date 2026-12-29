#include "Dolphin/exi.h"

#pragma scheduling off

char* __EXIVersion = "<< Dolphin SDK - EXI\trelease build: Apr 17 2003 12:33:17 (0x2301) >>";

static EXIControl Ecb[EXI_MAX_CHAN];
static u32 IDSerialPort1;

/**
 * @note Address: 0x800DFB54
 * @note Size: 0xF4
 */
static void SetExiInterruptMask(s32 chan, EXIControl* exi)
{
	EXIControl* exi2;

	exi2 = &Ecb[2];
	switch (chan) {
	case 0:
		if ((exi->exiCallback == 0 && exi2->exiCallback == 0) || (exi->state & EXI_STATE_LOCKED)) {
			__OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
		} else {
			__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
		}
		break;
	case 1:
		if (exi->exiCallback == 0 || (exi->state & EXI_STATE_LOCKED)) {
			__OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
		} else {
			__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
		}
		break;
	case 2:
		if (__OSGetInterruptHandler(__OS_INTERRUPT_PI_DEBUG) == 0 || (exi->state & EXI_STATE_LOCKED)) {
			__OSMaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
		} else {
			__OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
		}
		break;
	}
}

/**
 * @note Address: N/A
 * @note Size: 0x154
 */
static void CompleteTransfer(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	u8* buf;
	u32 data;
	int i;
	int len;

	if (exi->state & EXI_STATE_BUSY) {
		if ((exi->state & EXI_STATE_IMM) && (len = exi->immLen)) {
			buf  = exi->immBuf;
			data = EXIREG(chan, 4);
			for (i = 0; i < len; i++) {
				*buf++ = (u8)((data >> ((3 - i) * 8)) & 0xff);
			}
		}
		exi->state &= ~EXI_STATE_BUSY;
	}
}

/**
 * Starts an immediate transfer of 1 to 4 bytes with the channel's selected device (type: EXI_READ or
 * EXI_WRITE). It ends later: `callback` is called if given, otherwise wait with EXISync. Returns FALSE if the
 * channel is busy or has no device selected.
 *
 * @note Address: 0x800DFC48
 * @note Size: 0x25C
 */
BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	exi->tcCallback = callback;
	if (exi->tcCallback) {
		EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
		__OSUnmaskInterrupts(EXI_CHAN_INTERRUPTMASK(OS_INTERRUPTMASK_EXI_0_TC, chan));
	}

	exi->state |= EXI_STATE_IMM;

	if (type != EXI_READ) {
		u32 data;
		int i;

		// pack the bytes into the register, the first one on top
		data = 0;
		for (i = 0; i < len; i++) {
			data |= ((u8*)buf)[i] << ((3 - i) * 8);
		}
		EXIREG(chan, EXI_REG_IMM) = data;
	}

	// CompleteTransfer copies the received bytes to buf
	exi->immBuf = buf;
	exi->immLen = (type != EXI_WRITE) ? len : 0;

	EXIREG(chan, EXI_REG_CONTROL) = EXI_0CR(1, 0, type, len - 1);

	OSRestoreInterrupts(enabled);

	return TRUE;
}

/**
 * @note Address: 0x800DFEA4
 * @note Size: 0xA0
 */
BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 mode)
{
	s32 xLen;

	while (len) {
		xLen = (len < 4) ? len : 4;
		if (!EXIImm(chan, buf, xLen, mode, NULL)) {
			return FALSE;
		}

		if (!EXISync(chan)) {
			return FALSE;
		}

		(u8*)buf += xLen;
		len -= xLen;
	}
	return TRUE;
}

/**
 * @note Address: 0x800DFF44
 * @note Size: 0xEC
 */
BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	exi->tcCallback = callback;
	if (exi->tcCallback) {
		EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
		__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_TC >> (3 * chan));
	}

	exi->state |= EXI_STATE_DMA;

	EXIREG(chan, 1) = (u32)buf & 0x3ffffe0;
	EXIREG(chan, 2) = (u32)len;
	EXIREG(chan, 3) = EXI_0CR(1, 1, type, 0);

	OSRestoreInterrupts(enabled);

	return TRUE;
}

/**
 * Waits for the channel's current transfer to end and finishes it (an immediate read's data goes to its buffer).
 *
 * @return FALSE if no device is selected, or if the transfer read the ID of a debugging device (USB adapter,
 *         IS viewer, ethernet viewer) on a machine that isn't meant to have one: the caller then sees an error.
 */
BOOL EXISync(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	BOOL rc         = FALSE;
	BOOL enabled;

	while (exi->state & EXI_STATE_SELECTED) {
		if (((EXIREG(chan, EXI_REG_CONTROL) & EXI_CONTROL_TSTART) >> 0) == 0) {
			enabled = OSDisableInterrupts();
			if (exi->state & EXI_STATE_SELECTED) {
				CompleteTransfer(chan);
				// An ID read is recognized by its 4 byte length, its 1 MHz clock and the value it got.
				// 0x8200 is the code of a disc drive (0x8000 | DriveInfo.deviceCode) that is let through.
				if (__OSGetDIConfig() != 0xff || ((OSGetConsoleType() & 0xF0000000) == OS_CONSOLE_TDEVKIT) || exi->immLen != 4
				    || (EXIREG(chan, EXI_REG_STAT) & EXI_CPR_CLK(7)) != EXI_CPR_CLK(EXI_FREQ_1M)
				    || (EXIREG(chan, EXI_REG_IMM) != EXI_USB_ADAPTER && EXIREG(chan, EXI_REG_IMM) != EXI_IS_VIEWER
				        && EXIREG(chan, EXI_REG_IMM) != EXI_ETHER_VIEWER)
				    || __OSDeviceCode == 0x8200) {
					rc = TRUE;
				}
			}
			OSRestoreInterrupts(enabled);
			break;
		}
	}
	return rc;
}

/**
 * @note Address: 0x800E027C
 * @note Size: 0x48
 */
int EXIClearInterrupts(s32 chan, BOOL exi, BOOL tc, BOOL ext)
{
	u32 cpr;
	u32 prev;

	prev = cpr = EXIREG(chan, 0);
	cpr &= 0x7f5;
	if (exi)
		cpr |= 2;
	if (tc)
		cpr |= 8;
	if (ext)
		cpr |= 0x800;
	EXIREG(chan, 0) = cpr;
	return prev;
}

/**
 * @note Address: 0x800E02C4
 * @note Size: 0x7C
 */
EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback)
{
	EXIControl* exi = &Ecb[chan];
	EXICallback prev;
	BOOL enabled;

	enabled          = OSDisableInterrupts();
	prev             = exi->exiCallback;
	exi->exiCallback = exiCallback;

	if (chan != 2) {
		SetExiInterruptMask(chan, exi);
	} else {
		SetExiInterruptMask(0, &Ecb[0]);
	}

	OSRestoreInterrupts(enabled);
	return prev;
}

/**
 * @note Address: N/A
 * @note Size: 0x4C
 */
void EXIProbeReset(void)
{
	__EXIProbeStartTime[0] = __EXIProbeStartTime[1] = 0;
	Ecb[0].idTime = Ecb[1].idTime = 0;
	__EXIProbe(0);
	__EXIProbe(1);
}

/**
 * @note Address: 0x800E0340
 * @note Size: 0x174
 */
static BOOL __EXIProbe(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;
	BOOL rc;
	u32 cpr;
	s32 t;

	if (chan == 2) {
		return TRUE;
	}

	rc      = TRUE;
	enabled = OSDisableInterrupts();
	cpr     = EXIREG(chan, 0);
	if (!(exi->state & EXI_STATE_ATTACHED)) {
		if (cpr & 0x00000800) {
			EXIClearInterrupts(chan, FALSE, FALSE, TRUE);
			__EXIProbeStartTime[chan] = exi->idTime = 0;
		}

		if (cpr & 0x00001000) {
			t = (s32)(OSTicksToMilliseconds(OSGetTime()) / 100) + 1;
			if (__EXIProbeStartTime[chan] == 0) {
				__EXIProbeStartTime[chan] = t;
			}
			if (t - __EXIProbeStartTime[chan] < 300 / 100) {
				rc = FALSE;
			}
		} else {
			__EXIProbeStartTime[chan] = exi->idTime = 0;
			rc                                      = FALSE;
		}
	} else if (!(cpr & 0x00001000) || (cpr & 0x00000800)) {
		__EXIProbeStartTime[chan] = exi->idTime = 0;
		rc                                      = FALSE;
	}
	OSRestoreInterrupts(enabled);

	return rc;
}

/**
 * @note Address: 0x800E04B4
 * @note Size: 0x80
 */
BOOL EXIProbe(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	BOOL rc;
	u32 id;

	rc = __EXIProbe(chan);
	if (rc && exi->idTime == 0) {
		rc = EXIGetID(chan, 0, &id) ? TRUE : FALSE;
	}
	return rc;
}

/**
 * @note Address: 0x800E0534
 * @note Size: 0xB4
 */
s32 EXIProbeEx(s32 chan)
{
	if (EXIProbe(chan)) {
		return 1;
	} else if (__EXIProbeStartTime[chan] != 0) {
		return 0;
	} else {
		return -1;
	}
}

/**
 * @note Address: N/A
 * @note Size: 0xD4
 */
static BOOL __EXIAttach(s32 chan, EXICallback extCallback)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if ((exi->state & EXI_STATE_ATTACHED) || __EXIProbe(chan) == FALSE) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	EXIClearInterrupts(chan, TRUE, FALSE, FALSE);

	exi->extCallback = extCallback;
	__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT >> (3 * chan));
	exi->state |= EXI_STATE_ATTACHED;
	OSRestoreInterrupts(enabled);

	return TRUE;
}

/**
 * @note Address: 0x800E05E8
 * @note Size: 0x10C
 */
BOOL EXIAttach(s32 chan, EXICallback extCallback)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;
	BOOL rc;

	EXIProbe(chan);

	enabled = OSDisableInterrupts();
	if (exi->idTime == 0) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}
	rc = __EXIAttach(chan, extCallback);
	OSRestoreInterrupts(enabled);
	return rc;
}

/**
 * @note Address: 0x800E06F4
 * @note Size: 0xBC
 */
BOOL EXIDetach(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if (!(exi->state & EXI_STATE_ATTACHED)) {
		OSRestoreInterrupts(enabled);
		return TRUE;
	}
	if ((exi->state & EXI_STATE_LOCKED) && exi->dev == 0) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	exi->state &= ~EXI_STATE_ATTACHED;
	__OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_0_EXI) >> (3 * chan));
	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: 0x800E07B0
 * @note Size: 0x12C
 */
BOOL EXISelect(s32 chan, u32 dev, u32 freq)
{
	EXIControl* exi = &Ecb[chan];
	u32 cpr;
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if ((exi->state & EXI_STATE_SELECTED)
	    || chan != 2
	           && (dev == 0 && !(exi->state & EXI_STATE_ATTACHED) && !__EXIProbe(chan) || !(exi->state & EXI_STATE_LOCKED)
	               || (exi->dev != dev))) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	exi->state |= EXI_STATE_SELECTED;
	cpr = EXIREG(chan, 0);
	cpr &= 0x405;
	cpr |= EXI_CPR_CS(dev) | EXI_CPR_CLK(freq);
	EXIREG(chan, 0) = cpr;

	if (exi->state & EXI_STATE_ATTACHED) {
		switch (chan) {
		case 0:
			__OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
			break;
		case 1:
			__OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
			break;
		}
	}

	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: 0x800E08DC
 * @note Size: 0x110
 */
BOOL EXIDeselect(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	u32 cpr;
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if (!(exi->state & EXI_STATE_SELECTED)) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}
	exi->state &= ~EXI_STATE_SELECTED;
	cpr             = EXIREG(chan, 0);
	EXIREG(chan, 0) = cpr & 0x405;

	if (exi->state & EXI_STATE_ATTACHED) {
		switch (chan) {
		case 0:
			__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
			break;
		case 1:
			__OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
			break;
		}
	}

	OSRestoreInterrupts(enabled);

	if (chan != 2 && (cpr & EXI_CPR_CS(0))) {
		return __EXIProbe(chan) ? TRUE : FALSE;
	}

	return TRUE;
}

/**
 * @note Address: 0x800E09EC
 * @note Size: 0xC8
 */
static void EXIIntrruptHandler(__OSInterrupt interrupt, OSContext* context)
{

	s32 chan;
	EXIControl* exi;
	EXICallback callback;

	chan = (interrupt - __OS_INTERRUPT_EXI_0_EXI) / 3;
	exi  = &Ecb[chan];
	EXIClearInterrupts(chan, TRUE, FALSE, FALSE);
	callback = exi->exiCallback;
	if (callback) {
		OSContext exceptionContext;

		OSClearContext(&exceptionContext);
		OSSetCurrentContext(&exceptionContext);

		callback(chan, context);

		OSClearContext(&exceptionContext);
		OSSetCurrentContext(context);
	}

	// needed for stack fixing
	{
		s32 dummy1;
		s32 dummy2;
	}
}

/**
 * Handles a channel's "transfer complete" interrupt: stores the data received by EXIImm and calls the
 * callback given to EXIImm or EXIDma, once. (The misspelt name is the SDK's own.)
 *
 * @note Address: 0x800E0AB4
 * @note Size: 0x218
 */
static void TCIntrruptHandler(__OSInterrupt interrupt, OSContext* context)
{
	OSContext exceptionContext;
	s32 chan;
	EXIControl* exi;
	EXICallback callback;

	// each channel has three interrupts: EXI, TC, EXT
	chan = (interrupt - __OS_INTERRUPT_EXI_0_TC) / 3;
	exi  = &Ecb[chan];
	__OSMaskInterrupts(OS_INTERRUPTMASK(interrupt));
	EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
	callback = exi->tcCallback;
	if (callback) {
		exi->tcCallback = 0;
		CompleteTransfer(chan);

		// run the callback in a context of its own, so it can't overwrite the interrupted one
		OSClearContext(&exceptionContext);
		OSSetCurrentContext(&exceptionContext);

		callback(chan, context);

		OSClearContext(&exceptionContext);
		OSSetCurrentContext(context);
	}

	// unused, but needed for the stack frame to match
	{
		s32 dummy1;
		s32 dummy2;
	}
}

/**
 * @note Address: 0x800E0CCC
 * @note Size: 0xD0
 */
static void EXTIntrruptHandler(__OSInterrupt interrupt, OSContext* context)
{
	s32 chan;
	EXIControl* exi;
	EXICallback callback;

	chan = (interrupt - __OS_INTERRUPT_EXI_0_EXT) / 3;
	__OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_0_EXI) >> (3 * chan));
	exi      = &Ecb[chan];
	callback = exi->extCallback;
	exi->state &= ~EXI_STATE_ATTACHED;
	if (callback) {
		OSContext exceptionContext;

		OSClearContext(&exceptionContext);
		OSSetCurrentContext(&exceptionContext);

		exi->extCallback = 0;
		callback(chan, context);

		OSClearContext(&exceptionContext);
		OSSetCurrentContext(context);
	}
}

/**
 * Sets up the expansion bus (memory cards, serial ports): waits for running transfers to end, resets the three
 * channels, installs their interrupt handlers, then probes the memory card slots (in the boot ROM) or looks
 * for a Barnacle debug serial port (in a game).
 *
 * @note Address: 0x800E0D9C
 * @note Size: 0x1D4
 */
void EXIInit(void)
{
	u32 id;
	while (((EXIREG(0, EXI_REG_CONTROL) & EXI_CONTROL_TSTART) == 1) || ((EXIREG(1, EXI_REG_CONTROL) & EXI_CONTROL_TSTART) == 1)
	       || ((EXIREG(2, EXI_REG_CONTROL) & EXI_CONTROL_TSTART) == 1)) {
		continue;
	}

	__OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_TC | OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_1_EXI
	                   | OS_INTERRUPTMASK_EXI_1_TC | OS_INTERRUPTMASK_EXI_1_EXT | OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC);

	EXIREG(0, EXI_REG_STAT) = 0;
	EXIREG(1, EXI_REG_STAT) = 0;
	EXIREG(2, EXI_REG_STAT) = 0;

	EXIREG(0, EXI_REG_STAT) = EXI_STAT_ROM_DISABLE;

	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_EXI, EXIIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_TC, TCIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_EXT, EXTIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_EXI, EXIIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_TC, TCIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_EXT, EXTIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_2_EXI, EXIIntrruptHandler);
	__OSSetInterruptHandler(__OS_INTERRUPT_EXI_2_TC, TCIntrruptHandler);

	// remembered, so EXIGetID needn't ask serial port 1 again
	EXIGetID(0, 2, &IDSerialPort1);

	if (__OSInIPL) {
		EXIProbeReset();
	} else if (EXIGetID(0, 0, &id) && id == 0x07010000) {
		// this device (unidentified) in one memory card slot: look for the Barnacle on the other channel
		__OSEnableBarnacle(1, 0);
	} else if (EXIGetID(1, 0, &id) && id == 0x07010000) {
		__OSEnableBarnacle(0, 2);
	}

	OSRegisterVersion(__EXIVersion);
}

/**
 * @note Address: 0x800E0F70
 * @note Size: 0xF4
 */
BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;
	int i;

	enabled = OSDisableInterrupts();
	if (exi->state & EXI_STATE_LOCKED) {
		if (unlockedCallback) {
			for (i = 0; i < exi->items; i++) {
				if (exi->queue[i].dev == dev) {
					OSRestoreInterrupts(enabled);
					return FALSE;
				}
			}
			exi->queue[exi->items].callback = unlockedCallback;
			exi->queue[exi->items].dev      = dev;
			exi->items++;
		}
		OSRestoreInterrupts(enabled);
		return FALSE;
	}

	exi->state |= EXI_STATE_LOCKED;
	exi->dev = dev;
	SetExiInterruptMask(chan, exi);

	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: 0x800E1064
 * @note Size: 0xDC
 */
BOOL EXIUnlock(s32 chan)
{
	EXIControl* exi = &Ecb[chan];
	BOOL enabled;
	EXICallback unlockedCallback;

	enabled = OSDisableInterrupts();
	if (!(exi->state & EXI_STATE_LOCKED)) {
		OSRestoreInterrupts(enabled);
		return FALSE;
	}
	exi->state &= ~EXI_STATE_LOCKED;
	SetExiInterruptMask(chan, exi);

	if (0 < exi->items) {
		unlockedCallback = exi->queue[0].callback;
		if (0 < --exi->items) {
			memmove(&exi->queue[0], &exi->queue[1], sizeof(exi->queue[0]) * exi->items);
		}
		unlockedCallback(chan, 0);
	}

	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: 0x800E1140
 * @note Size: 0x18
 */
u32 EXIGetState(s32 chan)
{
	EXIControl* exi = &Ecb[chan];

	return (u32)exi->state;
}

/**
 * @note Address: 0x800E1158
 * @note Size: 0x28
 */
static void UnlockedHandler(s32 chan, OSContext* context)
{
	u32 id;

	EXIGetID(chan, 0, &id);
}

/**
 * Reads the 32-bit ID of the device at (chan, dev) into *id.
 *
 * The ID of serial port 1 and the IDs of the memory card slots (device 0 of channels 0 and 1) are cached.
 * A slot's cached ID stays valid until its probe start time changes, i.e. until the card is swapped.
 *
 * @return 0 on failure; the probe start time for a memory card slot, 1 for any other device.
 */
s32 EXIGetID(s32 chan, u32 dev, u32* id)
{
	EXIControl* exi = &Ecb[chan];
	BOOL err;
	u32 cmd;
	s32 startTime;
	BOOL enabled;
	BOOL interrupt;

	if (chan == 0 && dev == 2 && IDSerialPort1) {
		*id = IDSerialPort1;
		return 1;
	}

	if (chan < 2 && dev == 0) {
		if (!__EXIProbe(chan)) {
			return 0;
		}

		// Same card as last time: use the cached ID.
		if (exi->idTime == __EXIProbeStartTime[chan]) {
			*id = exi->id;
			return exi->idTime;
		}

		if (!__EXIAttach(chan, NULL)) {
			return 0;
		}
		startTime = __EXIProbeStartTime[chan];
	}

	interrupt = OSDisableInterrupts();
	err       = !EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler : NULL);
	if (!err) {
		err = !EXISelect(chan, dev, EXI_FREQ_1M);
		if (!err) {
			// Command 0 asks the device for its ID.
			cmd = 0;
			err |= !EXIImm(chan, &cmd, 2, EXI_WRITE, NULL);
			err |= !EXISync(chan);
			err |= !EXIImm(chan, id, sizeof(*id), EXI_READ, NULL);
			err |= !EXISync(chan);
			err |= !EXIDeselect(chan);
		}
		EXIUnlock(chan);
	}
	OSRestoreInterrupts(interrupt);

	if (chan < 2 && dev == 0) {
		EXIDetach(chan);
		enabled = OSDisableInterrupts();
		// The ID is only good if the card wasn't swapped while reading it.
		err |= (startTime != __EXIProbeStartTime[chan]);
		if (!err) {
			exi->id     = *id;
			exi->idTime = startTime;
		}
		OSRestoreInterrupts(enabled);

		return err ? 0 : exi->idTime;
	}

	return err ? 0 : 1;
}

/**
 * @note Address: N/A
 * @note Size: 0x234
 */
char* EXIGetTypeString(u32 type)
{
	switch (type) {
	case EXI_MEMORY_CARD_59:
		return "Memory Card 59";
	case EXI_MEMORY_CARD_123:
		return "Memory Card 123";
	case EXI_MEMORY_CARD_251:
		return "Memory Card 251";
	case EXI_MEMORY_CARD_507:
		return "Memory Card 507";
	case EXI_MEMORY_CARD_1019:
		return "Memory Card 1019";
	case EXI_MEMORY_CARD_2043:
		return "Memory Card 2043";
	case EXI_USB_ADAPTER:
		return "USB Adapter";
	case 0x80000000 | EXI_MEMORY_CARD_59:
	case 0x80000000 | EXI_MEMORY_CARD_123:
	case 0x80000000 | EXI_MEMORY_CARD_251:
	case 0x80000000 | EXI_MEMORY_CARD_507:
		return "Net Card";
	case EXI_ETHER_VIEWER:
		return "Artist Ether";
	case EXI_MODEM:
		return "Broadband Adapter";
	case EXI_STREAM_HANGER:
		return "Stream Hanger";
	case EXI_IS_VIEWER:
		return "IS-DOL-VIEWER";
	}
}

#pragma scheduling reset
