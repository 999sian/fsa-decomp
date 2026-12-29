#include "Dolphin/card.h"
#include "Dolphin/exi.h"
#include "types.h"

const char* __CARDVersion = "<< Dolphin SDK - CARD\trelease build: Apr 17 2003 12:34:19 (0x2301) >>";

CARDControl __CARDBlock[2];
DVDDiskID __CARDDiskNone;

static u16 __CARDEncode;

s32 __CARDReadStatus(s32 chan, u8* status);
s32 __CARDClearStatus(s32 chan);
void __CARDSetDiskID(const DVDDiskID* id);
static s32 Retry(s32 chan);
static BOOL OnReset(BOOL f);

static OSResetFunctionInfo ResetFunctionInfo = { OnReset, 127 };

// bit manip stuff for __CARDReadSegment, __CARDWritePage, __CARDEraseSector
#define AD1(x)   ((u8)(((x) >> 17) & 0x7f))
#define AD1EX(x) ((u8)(AD1(x) | 0x80));
#define AD2(x)   ((u8)(((x) >> 9) & 0xff))
#define AD3(x)   ((u8)(((x) >> 7) & 0x03))
#define BA(x)    ((u8)((x) & 0x7f))

/**
 * @note Address: 0x800D466C
 * @note Size: 0x4
 */
void __CARDDefaultApiCallback(s32 channel, s32 result)
{
}

/**
 * @note Address: 0x800D4670
 * @note Size: 0x34
 */
void __CARDSyncCallback(s32 channel, s32 result)
{
	OSWakeupThread(&__CARDBlock[channel].threadQueue);
}

/**
 * EXI's handler for a card being taken out of its slot. Marks the card as detached and ends the command it was
 * running, if any, with CARD_RESULT_NOCARD. The detach callback given to CARDMount is only called if the card had
 * been mounted completely.
 */
void __CARDExtHandler(s32 channel, OSContext* context)
{
	CARDControl* card;
	CARDCallback callback;

	card = &__CARDBlock[channel];
	if (card->attached) {
		card->attached = FALSE;
		EXISetExiCallback(channel, nullptr);
		OSCancelAlarm(&card->alarm);
		callback = card->exiCallback;

		if (callback) {
			card->exiCallback = nullptr;
			callback(channel, CARD_RESULT_NOCARD);
		}

		// While the card is busy, whoever is using it sets the result.
		if (card->result != CARD_RESULT_BUSY) {
			card->result = CARD_RESULT_NOCARD;
		}

		callback = card->extCallback;
		if (callback && CARD_MAX_MOUNT_STEP <= card->mountStep) {
			card->extCallback = nullptr;
			callback(channel, CARD_RESULT_NOCARD);
		}
	}
}

/**
 * EXI interrupt handler: the card has finished a write or an erase. Checks its status, sends the command again if it
 * failed and has retries left, and otherwise gives the result to card->exiCallback.
 */
void __CARDExiHandler(s32 channel, OSContext* context)
{

	CARDControl* card;
	CARDCallback callback;
	u8 status;
	s32 result;

	card = &__CARDBlock[channel];

	OSCancelAlarm(&card->alarm);

	if (!card->attached) {
		return;
	}

	if (!EXILock(channel, 0, 0)) {
		result = CARD_RESULT_FATAL_ERROR;
		goto finish;
	}

	if ((result = __CARDReadStatus(channel, &status)) < 0 || (result = __CARDClearStatus(channel)) < 0) {
		goto unlock;
	}

	if ((result = (status & (CARD_STATUS_ERASE_ERROR | CARD_STATUS_PROGRAM_ERROR)) ? CARD_RESULT_IOERROR : CARD_RESULT_READY)
	        == CARD_RESULT_IOERROR
	    && --card->retry > 0) {
		// Retry unlocks the channel itself
		result = Retry(channel);
		if (result >= 0) {
			return;
		}
		goto finish;
	}

unlock:
	EXIUnlock(channel);

finish:
	callback = card->exiCallback;
	if (callback) {
		card->exiCallback = nullptr;
		callback(channel, result);
	}
}

/**
 * @note Address: 0x800D4894
 * @note Size: 0xA8
 */
void __CARDTxHandler(s32 channel, OSContext* context)
{
	CARDControl* card;
	CARDCallback callback;
	BOOL err;

	card = &__CARDBlock[channel];
	err  = !EXIDeselect(channel);
	EXIUnlock(channel);
	callback = card->txCallback;
	if (callback) {
		card->txCallback = nullptr;
		callback(channel, (!err && EXIProbe(channel)) ? CARD_RESULT_READY : CARD_RESULT_NOCARD);
	}
}

/**
 * @note Address: 0x800D493C
 * @note Size: 0x84
 */
void __CARDUnlockedHandler(s32 channel, OSContext* context)
{
	CARDControl* card;
	CARDCallback callback;

	card     = &__CARDBlock[channel];
	callback = card->unlockCallback;
	if (callback) {
		card->unlockCallback = nullptr;
		callback(channel, EXIProbe(channel) ? CARD_RESULT_UNLOCKED : CARD_RESULT_NOCARD);
	}
}

/**
 * @note Address: 0x800D49C0
 * @note Size: 0xC0
 */
s32 __CARDEnableInterrupt(s32 channel, BOOL enable)
{
	BOOL err;
	u32 cmd;

	if (!EXISelect(channel, 0, 4)) {
		return CARD_RESULT_NOCARD;
	}

	cmd = enable ? 0x81010000 : 0x81000000;
	err = FALSE;
	err |= !EXIImm(channel, &cmd, 2, 1, nullptr);
	err |= !EXISync(channel);
	err |= !EXIDeselect(channel);
	return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * Reads the card's status byte (CARD_STATUS_*) into `status`. Returns CARD_RESULT_READY, or
 * CARD_RESULT_NOCARD if any of the EXI transfers fails.
 *
 * @note Address: 0x800D4A80
 * @note Size: 0xF0
 */
s32 __CARDReadStatus(s32 channel, u8* status)
{
	BOOL err;
	u32 cmd;

	if (!EXISelect(channel, 0, EXI_FREQ_16M)) {
		return CARD_RESULT_NOCARD;
	}

	cmd = CARD_CMD_READ_STATUS;
	err = FALSE;
	err |= !EXIImm(channel, &cmd, 2, EXI_WRITE, nullptr);
	err |= !EXISync(channel);
	err |= !EXIImm(channel, status, sizeof(*status), EXI_READ, nullptr);
	err |= !EXISync(channel);
	err |= !EXIDeselect(channel);
	return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * @note Address: 0x800D4B70
 * @note Size: 0xAC
 */
s32 __CARDClearStatus(s32 channel)
{
	BOOL err;
	u32 cmd;

	if (!EXISelect(channel, 0, 4)) {
		return CARD_RESULT_NOCARD;
	}

	cmd = 0x89000000;
	err = FALSE;
	err |= !EXIImm(channel, &cmd, 1, 1, nullptr);
	err |= !EXISync(channel);
	err |= !EXIDeselect(channel);

	return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

// /**
//  * @note Address: N/A
//  * @note Size: 0xAC
//  */
// void __CARDSleep(void)
// {
// 	// UNUSED FUNCTION
// }

// /**
//  * @note Address: N/A
//  * @note Size: 0xAC
//  */
// void __CARDWakeup(void)
// {
// 	// UNUSED FUNCTION
// }

/**
 * @note Address: 0x800D4C1C
 * @note Size: 0xA4
 */
void TimeoutHandler(OSAlarm* alarm, OSContext* context)
{
	s32 channel;
	CARDControl* card;
	CARDCallback callback;
	for (channel = 0; channel < 2; channel++) {
		card = &__CARDBlock[channel];
		if (alarm == &card->alarm) {
			break;
		}
	}

	if (!card->attached) {
		return;
	}

	EXISetExiCallback(channel, NULL);
	callback = card->exiCallback;
	if (callback) {
		card->exiCallback = nullptr;
		callback(channel, CARD_RESULT_IOERROR);
	}
}

/**
 * @note Address: N/A
 * @note Size: 0xF8
 */
void SetupTimeoutAlarm(CARDControl* card)
{
	OSCancelAlarm(&card->alarm);
	switch (card->cmd[0]) {
	case 0xF2:
		OSSetAlarm(&card->alarm, OSMillisecondsToTicks(100), TimeoutHandler);
		break;
	case 0xF3:
		break;
	case 0xF4:
	case 0xF1:
		OSSetAlarm(&card->alarm, OSSecondsToTicks((OSTime)2) * (card->sectorSize / 0x2000), TimeoutHandler);
		break;
	}
}

/**
 * Sends the card's current command (card->cmd) again, after an I/O error or once the EXI channel, busy when
 * the command was first issued, is free. The channel must be locked; it's unlocked here, except when a data
 * transfer starts: __CARDTxHandler does it at the end of the transfer.
 */
s32 Retry(s32 channel)
{
	CARDControl* card;
	card = &__CARDBlock[channel];

	if (!EXISelect(channel, 0, EXI_FREQ_16M)) {
		EXIUnlock(channel);
		return CARD_RESULT_NOCARD;
	}

	SetupTimeoutAlarm(card);

	if (!EXIImmEx(channel, card->cmd, card->cmdlen, EXI_WRITE)) {
		EXIDeselect(channel);
		EXIUnlock(channel);
		return CARD_RESULT_NOCARD;
	}

	// Before a read the card needs some time: send it `latency` bytes, whatever they are.
	if (card->cmd[0] == CARD_CMD_READ && !EXIImmEx(channel, card->workArea->header.buffer, card->latency, EXI_WRITE)) {
		EXIDeselect(channel);
		EXIUnlock(channel);
		return CARD_RESULT_NOCARD;
	}

	if (card->mode == CARD_MODE_NO_TRANSFER) {
		EXIDeselect(channel);
		EXIUnlock(channel);
		return CARD_RESULT_READY;
	}

	if (!EXIDma(channel, card->buffer, (s32)((card->cmd[0] == CARD_CMD_READ) ? CARD_SEG_SIZE : CARD_PAGE_SIZE), card->mode,
	            __CARDTxHandler)) {
		EXIDeselect(channel);
		EXIUnlock(channel);
		return CARD_RESULT_NOCARD;
	}

	return CARD_RESULT_READY;
}

/**
 * Called when the EXI channel a command was waiting for is free: locks it and sends the command again, or keeps
 * waiting if someone else was faster. If the wait or the command failed, tells the command's callback: a read's
 * is txCallback, a write's or an erase's is exiCallback.
 */
void UnlockedCallback(s32 channel, s32 result)
{
	CARDCallback callback;
	CARDControl* card;

	card = &__CARDBlock[channel];
	if (result >= 0) {
		card->unlockCallback = UnlockedCallback;
		if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
			result = CARD_RESULT_READY;
		} else {
			card->unlockCallback = nullptr;
			result               = Retry(channel);
		}
	}

	if (result < 0) {
		switch (card->cmd[0]) {
		case CARD_CMD_READ:
			callback = card->txCallback;
			if (callback) {
				card->txCallback = nullptr;
				callback(channel, result);
			}

			break;
		case CARD_CMD_WRITE_PAGE:
		case CARD_CMD_ERASE_CARD:
		case CARD_CMD_ERASE_SECTOR:
			callback = card->exiCallback;
			if (callback) {
				card->exiCallback = nullptr;
				callback(channel, result);
			}
			break;
		}
	}
}

/**
 * Begins a memory card command: installs the given callbacks (null keeps the current one), then locks and
 * selects the card's EXI channel and arms the timeout alarm. On CARD_RESULT_READY the card is left selected
 * for the caller to send its command. If the channel is locked by someone else it returns CARD_RESULT_BUSY,
 * and UnlockedCallback retries once the channel is free.
 */
s32 __CARDStart(s32 channel, CARDCallback txCallback, CARDCallback exiCallback)
{
	BOOL enabled;
	CARDControl* card;
	s32 result;

	enabled = OSDisableInterrupts();

	card = &__CARDBlock[channel];
	if (!card->attached) {
		result = CARD_RESULT_NOCARD;
	} else {

		if (txCallback) {
			card->txCallback = txCallback;
		}
		if (exiCallback) {
			card->exiCallback = exiCallback;
		}
		card->unlockCallback = UnlockedCallback;
		if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
			result = CARD_RESULT_BUSY;
		} else {
			card->unlockCallback = nullptr;

			if (!EXISelect(channel, 0, EXI_FREQ_16M)) {
				EXIUnlock(channel);
				result = CARD_RESULT_NOCARD;
			} else {
				SetupTimeoutAlarm(card);
				result = CARD_RESULT_READY;
			}
		}
	}

	OSRestoreInterrupts(enabled);
	return result;
}

/**
 * Starts reading one segment (CARD_SEG_SIZE bytes) at card->addr into card->buffer by DMA; callback gets the result
 * when it ends. If the EXI channel is locked by someone else, that's still CARD_RESULT_READY: UnlockedCallback sends
 * the command once the channel is free.
 */
s32 __CARDReadSegment(s32 channel, CARDCallback callback)
{
	CARDControl* card;
	s32 result;

	card         = &__CARDBlock[channel];
	card->cmd[0] = CARD_CMD_READ;
	card->cmd[1] = AD1(card->addr);
	card->cmd[2] = AD2(card->addr);
	card->cmd[3] = AD3(card->addr);
	card->cmd[4] = BA(card->addr);
	card->cmdlen = 5;
	card->mode   = EXI_READ;
	card->retry  = 0;

	result = __CARDStart(channel, callback, nullptr);
	if (result == CARD_RESULT_BUSY) {
		result = CARD_RESULT_READY;
	} else if (result >= 0) {
		// Between the command and the data, the card needs some time: send it `latency` bytes, whatever they are.
		if (!EXIImmEx(channel, card->cmd, card->cmdlen, EXI_WRITE)
		    || !EXIImmEx(channel, card->workArea->header.buffer, card->latency, EXI_WRITE)
		    || !EXIDma(channel, card->buffer, CARD_SEG_SIZE, card->mode, __CARDTxHandler)) {
			card->txCallback = nullptr;
			EXIDeselect(channel);
			EXIUnlock(channel);
			result = CARD_RESULT_NOCARD;
		} else {
			result = CARD_RESULT_READY;
		}
	}
	return result;
}

/**
 * Starts writing one page (CARD_PAGE_SIZE bytes) from card->buffer to card->addr by DMA; callback gets the result
 * once the card has finished writing. Returns CARD_RESULT_READY if the write started or waits for the EXI channel.
 */
s32 __CARDWritePage(s32 channel, CARDCallback callback)
{
	CARDControl* card;
	s32 result;

	card         = &__CARDBlock[channel];
	card->cmd[0] = CARD_CMD_WRITE_PAGE;
	card->cmd[1] = AD1(card->addr);
	card->cmd[2] = AD2(card->addr);
	card->cmd[3] = AD3(card->addr);
	card->cmd[4] = BA(card->addr);
	card->cmdlen = 5;
	card->mode   = EXI_WRITE;
	card->retry  = 3;

	result = __CARDStart(channel, nullptr, callback);
	if (result == CARD_RESULT_BUSY) {
		result = CARD_RESULT_READY;
	} else if (result >= 0) {
		if (!EXIImmEx(channel, card->cmd, card->cmdlen, EXI_WRITE)
		    || !EXIDma(channel, card->buffer, CARD_PAGE_SIZE, card->mode, __CARDTxHandler)) {
			card->exiCallback = nullptr;
			EXIDeselect(channel);
			EXIUnlock(channel);
			result = CARD_RESULT_NOCARD;
		} else {
			result = CARD_RESULT_READY;
		}
	}

	return result;
}

/**
 * Starts erasing the sector at card address addr; callback gets the result once the card has finished. Returns
 * CARD_RESULT_READY if the erase started or waits for the EXI channel.
 */
s32 __CARDEraseSector(s32 channel, u32 addr, CARDCallback callback)
{
	CARDControl* card;
	s32 result;

	card         = &__CARDBlock[channel];
	card->cmd[0] = CARD_CMD_ERASE_SECTOR;
	card->cmd[1] = AD1(addr);
	card->cmd[2] = AD2(addr);
	card->cmdlen = 3;
	card->mode   = CARD_MODE_NO_TRANSFER;
	card->retry  = 3;

	result = __CARDStart(channel, nullptr, callback);

	if (result == CARD_RESULT_BUSY) {
		result = CARD_RESULT_READY;
	} else if (result >= 0) {
		if (!EXIImmEx(channel, card->cmd, card->cmdlen, EXI_WRITE)) {
			card->exiCallback = nullptr;
			result            = CARD_RESULT_NOCARD;
		} else {
			result = CARD_RESULT_READY;
		}

		EXIDeselect(channel);
		EXIUnlock(channel);
	}
	return result;
}

/**
 * @note Address: 0x800D54E0
 * @note Size: 0xAC
 */
void CARDInit()
{
	s32 channel;

	if (__CARDBlock[0].diskID && __CARDBlock[1].diskID) {
		return;
	}

	__CARDEncode = OSGetFontEncode();

	OSRegisterVersion(__CARDVersion);

	DSPInit();
	OSInitAlarm();

	for (channel = 0; channel < 2; channel++) {
		CARDControl* card = &__CARDBlock[channel];

		card->result = CARD_RESULT_NOCARD;
		OSInitThreadQueue(&card->threadQueue);
		OSCreateAlarm(&card->alarm);
	}

	__CARDSetDiskID((DVDDiskID*)OSPhysicalToCached(0x0));

	OSRegisterResetFunction(&ResetFunctionInfo);
}

/**
 * @note Address: 0x800D558C
 * @note Size: 0x8
 */
u16 __CARDGetFontEncode()
{
	return __CARDEncode;
}

// /**
//  * @note Address: N/A
//  * @note Size: 0x28
//  */
// void __CARDSetFontEncode(void)
// {
// 	// UNUSED FUNCTION
// }

/**
 * @note Address: 0x800D5594
 * @note Size: 0x38
 */
void __CARDSetDiskID(const DVDDiskID* diskID)
{
	__CARDBlock[0].diskID = diskID ? diskID : &__CARDDiskNone;
	__CARDBlock[1].diskID = diskID ? diskID : &__CARDDiskNone;
}

// /**
//  * @note Address: N/A
//  * @note Size: 0x18
//  */
// void CARDGetDiskID(void)
// {
// 	// UNUSED FUNCTION
// }

// /**
//  * @note Address: N/A
//  * @note Size: 0x78
//  */
// void CARDSetDiskID(void)
// {
// 	// UNUSED FUNCTION
// }

/**
 * @note Address: 0x800D55CC
 * @note Size: 0xB8
 */
s32 __CARDGetControlBlock(s32 channel, CARDControl** card)
{
	BOOL enabled;
	s32 result;
	CARDControl* reqCard;

	reqCard = &__CARDBlock[channel];
	if (channel < 0 || channel >= 2 || reqCard->diskID == NULL) {
		return CARD_RESULT_FATAL_ERROR;
	}

	enabled = OSDisableInterrupts();
	if (!reqCard->attached) {
		result = CARD_RESULT_NOCARD;
	} else if (reqCard->result == CARD_RESULT_BUSY) {
		result = CARD_RESULT_BUSY;
	} else {
		reqCard->result      = CARD_RESULT_BUSY;
		result               = CARD_RESULT_READY;
		reqCard->apiCallback = nullptr;
		*card                = reqCard;
	}
	OSRestoreInterrupts(enabled);
	return result;
}

/**
 * @note Address: 0x800D5684
 * @note Size: 0x64
 */
s32 __CARDPutControlBlock(CARDControl* card, s32 result)
{
	BOOL enabled;

	enabled = OSDisableInterrupts();
	if (card->attached) {
		card->result = result;
	} else if (card->result == CARD_RESULT_BUSY) {
		card->result = result;
	}
	OSRestoreInterrupts(enabled);
	return result;
}

/**
 * @note Address: N/A
 * @note Size: 0x30
 */
s32 CARDGetResultCode(s32 channel)
{
	CARDControl* card;

	if (channel < 0 || channel >= 2) {
		return CARD_RESULT_FATAL_ERROR;
	}

	card = &__CARDBlock[channel];
	return card->result;
}

/**
 * Reports how much room is left on the memory card in the given slot: the free space in bytes and the number of
 * unused directory entries. Either output pointer may be null. Returns a CARD_RESULT_* code.
 */
s32 CARDFreeBlocks(s32 channel, s32* byteNotUsed, s32* filesNotUsed)
{
	CARDControl* card;
	s32 result;
	CARDFatBlock* fat;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	u16 fileNo;

	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}

	fat = __CARDGetFatBlock(card);
	dir = __CARDGetDirBlock(card);
	if (fat == nullptr || dir == nullptr) {
		return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
	}

	if (byteNotUsed) {
		*byteNotUsed = (s32)(card->sectorSize * fat->freeBlocks);
	}

	if (filesNotUsed) {
		*filesNotUsed = 0;
		for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
			entry = &dir->entries[fileNo];
			// Erased entries are filled with 0xff
			if (entry->fileName[0] == 0xff) {
				++*filesNotUsed;
			}
		}
	}

	return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

// /**
//  * @note Address: N/A
//  * @note Size: 0x88
//  */
// void CARDGetEncoding(void)
// {
// 	// UNUSED FUNCTION
// }

// /**
//  * @note Address: N/A
//  * @note Size: 0x84
//  */
// void CARDGetMemSize(void)
// {
// 	// UNUSED FUNCTION
// }

// /**
//  * @note Address: N/A
//  * @note Size: 0x84
//  */
// void CARDGetSectorSize(void)
// {
// 	// UNUSED FUNCTION
// }

/**
 * @note Address: 0x800D5838
 * @note Size: 0x98
 */
s32 __CARDSync(s32 channel)
{
	CARDControl* card;
	s32 result;
	BOOL enabled;

	card    = &__CARDBlock[channel];
	enabled = OSDisableInterrupts();

	while ((result = CARDGetResultCode(channel)) == CARD_RESULT_BUSY) {
		OSSleepThread(&card->threadQueue);
	}

	OSRestoreInterrupts(enabled);
	return result;
}

/**
 * @note Address: 0x800D58D0
 * @note Size: 0x50
 */
static BOOL OnReset(BOOL f)
{
	if (!f) {
		if (CARDUnmount(0) == CARD_RESULT_BUSY || CARDUnmount(1) == CARD_RESULT_BUSY) {
			return FALSE;
		}
	}

	return TRUE;
}
