#include "Dolphin/card.h"

static u32 SectorSizeTable[8] = {
	8 * 1024, 16 * 1024, 32 * 1024, 64 * 1024, 128 * 1024, 256 * 1024, 0, 0,
};

static u32 LatencyTable[8] = {
	4, 8, 16, 32, 64, 128, 256, 512,
};

void __CARDMountCallback(s32 channel, s32 result);
static void DoUnmount(s32 channel, s32 result);

/**
 * Whether the EXI ID of a connected device is that of a memory card the library can use: it has a known size (4 to
 * 128 megabits) and sector size, and at least 8 sectors.
 */
static BOOL IsCard(u32 id)
{
	u32 size; // in megabits
	s32 sectorSize;
	if (id & (0xFFFF0000) && (id != CARD_EXI_ID_VENDOR_SPECIFIC || __CARDVendorID == CARD_VENDOR_NONE)) {
		return FALSE;
	}

	if ((id & 3) != 0) {
		return FALSE;
	}

	size = CARD_EXI_ID_SIZE(id);
	switch (size) {
	case 4:
	case 8:
	case 16:
	case 32:
	case 64:
	case 128:
		break;
	default:
		return FALSE;
		break;
	}

	sectorSize = SectorSizeTable[CARD_EXI_ID_SECTOR_SIZE(id)];
	if (sectorSize == 0) {
		return FALSE;
	}

	if ((size * 1024 * 1024 / 8) / sectorSize < 8) {
		return FALSE;
	}

	return TRUE;
}

/**
 * @note Address: 0x800D8400
 * @note Size: 0x38
 */
BOOL CARDProbe(s32 channel)
{
	if (GameChoice & 0x80) {
		return CARD_RESULT_READY;
	}

	return EXIProbe(channel);
}

/**
 * Checks whether a memory card is in a slot, without mounting it. When the result is CARD_RESULT_READY, stores
 * its size in megabits and its sector size in bytes; either pointer can be NULL. CARD_RESULT_BUSY means the slot
 * can't tell yet, CARD_RESULT_WRONGDEVICE that something other than a memory card is connected.
 */
s32 CARDProbeEx(s32 channel, s32* memSize, s32* sectorSize)
{
	u32 id;
	CARDControl* card;
	BOOL enabled;
	s32 result;
	int probe;

	if (channel < 0 || 2 <= channel) {
		return CARD_RESULT_FATAL_ERROR;
	}

	if (GameChoice & OS_GAMECHOICE_NO_CARD) {
		return CARD_RESULT_NOCARD;
	}

	card    = &__CARDBlock[channel];
	enabled = OSDisableInterrupts();

	probe = EXIProbeEx(channel);
	if (probe == -1) {
		result = CARD_RESULT_NOCARD;
	} else if (probe == 0) {
		result = CARD_RESULT_BUSY;
	} else if (card->attached) {
		// Mounted, or being mounted: the sizes are known once the first step is done
		if (card->mountStep < 1) {
			result = CARD_RESULT_BUSY;
		} else {
			if (memSize) {
				*memSize = card->size;
			}
			if (sectorSize) {
				*sectorSize = card->sectorSize;
			}
			result = CARD_RESULT_READY;
		}
	} else if ((EXIGetState(channel) & EXI_STATE_ATTACHED)) {
		result = CARD_RESULT_WRONGDEVICE;
	} else if (!EXIGetID(channel, 0, &id)) {
		result = CARD_RESULT_BUSY;
	} else if (IsCard(id)) {
		if (memSize) {
			*memSize = (s32)CARD_EXI_ID_SIZE(id);
		}
		if (sectorSize) {
			*sectorSize = SectorSizeTable[CARD_EXI_ID_SECTOR_SIZE(id)];
		}
		result = CARD_RESULT_READY;
	} else {
		result = CARD_RESULT_WRONGDEVICE;
	}

	OSRestoreInterrupts(enabled);
	return result;
}

/**
 * Runs the next step of mounting the memory card in `channel`.
 * Step 0 identifies the card and unlocks it if needed, step 1 checks its vendor and turns its interrupt on, and
 * steps 2 and up each read one system block into the work area; __CARDMountCallback moves on to the next one.
 */
static s32 DoMount(s32 channel)
{
	CARDControl* card;
	u32 id;
	u8 status;
	s32 result;
	OSSramEx* sram;
	int i;
	u8 checkSum;
	int blockNo;

	card = &__CARDBlock[channel];

	if (card->mountStep == 0) {
		if (EXIGetID(channel, 0, &id) == 0) {
			result = CARD_RESULT_NOCARD;
		} else if (IsCard(id)) {
			result = CARD_RESULT_READY;
		} else {
			result = CARD_RESULT_WRONGDEVICE;
		}
		if (result < 0) {
			goto error;
		}

		card->cid = id;

		card->size       = (u16)CARD_EXI_ID_SIZE(id);
		card->sectorSize = SectorSizeTable[CARD_EXI_ID_SECTOR_SIZE(id)];
		card->cBlock     = (u16)((card->size * 1024 * 1024 / 8) / card->sectorSize);
		card->latency    = LatencyTable[CARD_EXI_ID_LATENCY(id)];

		result = __CARDClearStatus(channel);
		if (result < 0) {
			goto error;
		}
		result = __CARDReadStatus(channel, &status);
		if (result < 0) {
			goto error;
		}

		if (!EXIProbe(channel)) {
			result = CARD_RESULT_NOCARD;
			goto error;
		}

		if (!(status & CARD_STATUS_UNLOCKED)) {
			result = __CARDUnlock(channel, card->id);
			if (result < 0) {
				goto error;
			}

			// Remember the card's flash ID in SRAM.
			checkSum = 0;
			sram     = __OSLockSramEx();
			for (i = 0; i < 12; i++) {
				sram->flashID[channel][i] = card->id[i];
				checkSum += card->id[i];
			}
			sram->flashIDCheckSum[channel] = (u8)~checkSum;
			__OSUnlockSramEx(TRUE);

			return result;
		} else {
			card->mountStep = 1;

			// Already unlocked: the flash ID saved in SRAM must be intact.
			checkSum = 0;
			sram     = __OSLockSramEx();
			for (i = 0; i < 12; i++) {
				checkSum += sram->flashID[channel][i];
			}
			__OSUnlockSramEx(FALSE);
			if (sram->flashIDCheckSum[channel] != (u8)~checkSum) {
				result = CARD_RESULT_IOERROR;
				goto error;
			}
		}
	}

	if (card->mountStep == 1) {
		if (card->cid == CARD_EXI_ID_VENDOR_SPECIFIC) {
			u16 vendorID;

			sram     = __OSLockSramEx();
			vendorID = *(u16*)sram->flashID[channel];
			__OSUnlockSramEx(FALSE);

			if (__CARDVendorID == CARD_VENDOR_NONE || vendorID != __CARDVendorID) {
				result = CARD_RESULT_WRONGDEVICE;
				goto error;
			}
		}

		card->mountStep = 2;

		result = __CARDEnableInterrupt(channel, TRUE);
		if (result < 0) {
			goto error;
		}

		EXISetExiCallback(channel, __CARDExiHandler);
		EXIUnlock(channel);
		DCInvalidateRange(card->workArea, CARD_WORKAREA_SIZE);
	}

	blockNo = card->mountStep - 2;
	result  = __CARDRead(channel, (u32)card->sectorSize * blockNo, CARD_SYSTEM_BLOCK_SIZE,
	                     (u8*)card->workArea + (CARD_SYSTEM_BLOCK_SIZE * blockNo), __CARDMountCallback);
	if (result < 0) {
		__CARDPutControlBlock(card, result);
	}
	return result;

error:
	EXIUnlock(channel);
	DoUnmount(channel, result);
	return result;
}

/**
 * Carries on with mounting a memory card each time one of DoMount's steps ends. Runs the next step, or checks the
 * system blocks once they've all been read. When mounting is over, whether it worked or not, releases the card and
 * gives the result to the callback passed to CARDMountAsync.
 */
void __CARDMountCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;

	card = &__CARDBlock[channel];

	switch (result) {
	case CARD_RESULT_READY:
		if (++card->mountStep < CARD_MAX_MOUNT_STEP) {
			result = DoMount(channel);
			if (0 <= result) {
				return;
			}
		} else {
			result = __CARDVerify(card);
		}
		break;
	case CARD_RESULT_UNLOCKED:
		// The EXI channel is free now: lock it and run the current step. If it's been taken again, keep waiting.
		card->unlockCallback = __CARDMountCallback;
		if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
			return;
		}
		card->unlockCallback = nullptr;

		result = DoMount(channel);
		if (0 <= result) {
			return;
		}
		break;
	case CARD_RESULT_IOERROR:
	case CARD_RESULT_NOCARD:
		DoUnmount(channel, result);
		break;
	}

	callback          = card->apiCallback;
	card->apiCallback = nullptr;
	__CARDPutControlBlock(card, result);
	callback(channel, result);
}

/**
 * Starts mounting the memory card in `channel`: attaches to its EXI channel, resets its control block and runs
 * the first mount step. The remaining steps follow from callbacks and read the card's system blocks into
 * `workArea` (CARD_WORKAREA_SIZE bytes). `attachCallback` gets the final result; `detachCallback` is called if
 * the card is removed later. If the channel is locked, mounting starts once it's free.
 */
s32 CARDMountAsync(s32 channel, CARDMemoryCard* workArea, CARDCallback detachCallback, CARDCallback attachCallback)
{
	CARDControl* card;
	BOOL enabled;

	if (channel < 0 || 2 <= channel) {
		return CARD_RESULT_FATAL_ERROR;
	}
	if (GameChoice & OS_GAMECHOICE_NO_CARD) {
		return CARD_RESULT_NOCARD;
	}
	card = &__CARDBlock[channel];

	enabled = OSDisableInterrupts();
	if (card->result == CARD_RESULT_BUSY) {
		OSRestoreInterrupts(enabled);
		return CARD_RESULT_BUSY;
	}

	// Something other than the CARD library is attached to the channel.
	if (!card->attached && (EXIGetState(channel) & EXI_STATE_ATTACHED)) {
		OSRestoreInterrupts(enabled);
		return CARD_RESULT_WRONGDEVICE;
	}

	card->result      = CARD_RESULT_BUSY;
	card->workArea    = workArea;
	card->extCallback = detachCallback;
	card->apiCallback = attachCallback ? attachCallback : __CARDDefaultApiCallback;
	card->exiCallback = nullptr;

	if (!card->attached && !EXIAttach(channel, __CARDExtHandler)) {
		card->result = CARD_RESULT_NOCARD;
		OSRestoreInterrupts(enabled);
		return CARD_RESULT_NOCARD;
	}

	card->mountStep = 0;
	card->attached  = TRUE;
	EXISetExiCallback(channel, nullptr);
	OSCancelAlarm(&card->alarm);

	card->currentDir = nullptr;
	card->currentFat = nullptr;

	OSRestoreInterrupts(enabled);

	card->unlockCallback = __CARDMountCallback;
	if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
		return CARD_RESULT_READY;
	}
	card->unlockCallback = nullptr;

	return DoMount(channel);
}

/**
 * @note Address: 0x800D8C9C
 * @note Size: 0x48
 */
s32 CARDMount(s32 channel, CARDMemoryCard* workArea, CARDCallback detachCallback)
{
	s32 result = CARDMountAsync(channel, workArea, detachCallback, __CARDSyncCallback);
	if (result < 0) {
		return result;
	}

	return __CARDSync(channel);
}

/**
 * @note Address: 0x800D8CE4
 * @note Size: 0x9C
 */
static void DoUnmount(s32 channel, s32 result)
{
	CARDControl* card;
	BOOL enabled;

	card    = &__CARDBlock[channel];
	enabled = OSDisableInterrupts();
	if (card->attached) {
		EXISetExiCallback(channel, 0);
		EXIDetach(channel);
		OSCancelAlarm(&card->alarm);
		card->attached  = FALSE;
		card->result    = result;
		card->mountStep = 0;
	}
	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800D8D80
 * @note Size: 0xAC
 */
s32 CARDUnmount(s32 channel)
{
	CARDControl* card;
	s32 result;

	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}
	DoUnmount(channel, CARD_RESULT_NOCARD);
	return CARD_RESULT_READY;
}
