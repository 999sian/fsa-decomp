#include "Dolphin/card.h"

/**
 * Computes the two checksums that protect a memory card block: the 16-bit sum of its halfwords, and the
 * sum of their complements. length is in bytes. A sum of 0xffff is stored as 0.
 */
void __CARDCheckSum(void* ptr, int length, u16* checksum, u16* checksumInv)
{
	u16* data;
	int i;

	length /= sizeof(u16);
	*checksum = *checksumInv = 0;
	for (i = 0, data = ptr; i < length; i++, data++) {
		*checksum += *data;
		*checksumInv += ~*data;
	}
	if (*checksum == 0xffff) {
		*checksum = 0;
	}
	if (*checksumInv == 0xffff) {
		*checksumInv = 0;
	}
}

/**
 * Checks the memory card's ID block: its size and checksums, that it was formatted as this very card (the serial
 * holds the card's flash ID, scrambled with the time of the format), and that its font encoding is the console's.
 */
static s32 VerifyID(CARDControl* card)
{
	CARDID* id;
	u16 checkSum;
	u16 checkSumInv;
	OSSramEx* sramEx;
	OSTime rand;
	int i;

	id = &card->workArea->header.id;

	if (id->deviceID != 0 || id->size != card->size) {
		return CARD_RESULT_BROKEN;
	}

	__CARDCheckSum(id, sizeof(CARDID) - sizeof(u32), &checkSum, &checkSumInv);
	if (id->checkSum != checkSum || id->checkSumInv != checkSumInv) {
		return CARD_RESULT_BROKEN;
	}

	rand   = *(OSTime*)&id->serial[CARD_SERIAL_TIME];
	sramEx = __OSLockSramEx();

	for (i = 0; i < CARD_SERIAL_FLASH_ID_SIZE; i++) {
		rand = CARD_SERIAL_RAND(rand);
		if (id->serial[i] != (u8)(sramEx->flashID[card - __CARDBlock][i] + rand)) {
			__OSUnlockSramEx(FALSE);
			return CARD_RESULT_BROKEN;
		}
		rand = CARD_SERIAL_RAND(rand) & 0x7FFF;
	}

	__OSUnlockSramEx(FALSE);
	if (id->encode != __CARDGetFontEncode()) {
		return CARD_RESULT_ENCODING;
	}

	return CARD_RESULT_READY;
}

/**
 * Checks the checksums of both copies of the card's directory and returns how many are damaged.
 * When both are good and none is in use yet, the older copy is overwritten with the newer and becomes the
 * current one. `outCurrent` (may be NULL) receives the index of the current copy, or of the damaged one
 * (card->currentDir is then NULL).
 */
static s32 VerifyDir(CARDControl* card, int* outCurrent)
{
	CARDDirectoryBlock* dir[2];
	CARDDirCheck* check[2];
	u16 checkSum;
	u16 checkSumInv;
	int i;
	int errors;
	int current;

	current = errors = 0;
	for (i = 0; i < 2; i++) {
		dir[i]   = CARDGetDirectoryBlock(card, i);
		check[i] = &dir[i]->check;
		__CARDCheckSum(dir[i], CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &checkSum, &checkSumInv);
		if (check[i]->checkSum != checkSum || check[i]->checkSumInv != checkSumInv) {
			++errors;
			current          = i;
			card->currentDir = nullptr;
		}
	}

	if (errors == 0) {
		if (card->currentDir == 0) {
			// checkCode goes up with every update: the lower one is the older copy.
			if ((check[0]->checkCode - check[1]->checkCode) < 0) {
				current = 0;
			} else {
				current = 1;
			}
			card->currentDir = dir[current];
			memcpy(dir[current], dir[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
		} else {
			current = (card->currentDir == dir[0]) ? 0 : 1;
		}
	}

	if (outCurrent) {
		*outCurrent = current;
	}
	return errors;
}

/**
 * Checks both copies of the card's FAT (checksum and free block count) and returns how many are damaged.
 * When both are good and none is in use yet, the older copy is overwritten with the newer and becomes the
 * current one. `outCurrent` (may be NULL) receives the index of the current copy, or of the damaged one
 * (card->currentFat is then NULL).
 */
static s32 VerifyFAT(CARDControl* card, int* outCurrent)
{
	CARDFatBlock* fat[2];
	CARDFatBlock* fatCopy;
	u16 block;
	u16 freeBlocks;
	int i;
	u16 checkSum;
	u16 checkSumInv;
	int errors;
	int current;

	current = errors = 0;
	for (i = 0; i < 2; i++) {
		fatCopy = fat[i] = CARDGetFatBlock(card, i);

		__CARDCheckSum(&fatCopy->checkCode, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &checkSum, &checkSumInv);
		if (fatCopy->checkSum != checkSum || fatCopy->checkSumInv != checkSumInv) {
			++errors;
			current          = i;
			card->currentFat = nullptr;
			continue;
		}

		freeBlocks = 0;
		for (block = CARD_NUM_SYSTEM_BLOCK; block < card->cBlock; block++) {
			if (((u16*)fatCopy)[block] == CARD_FAT_AVAIL) {
				freeBlocks++;
			}
		}
		if (freeBlocks != fatCopy->freeBlocks) {
			++errors;
			current          = i;
			card->currentFat = nullptr;
			continue;
		}
	}

	if (0 == errors) {
		if (card->currentFat == 0) {
			// checkCode goes up with every update: the lower one is the older copy.
			if (((s16)fat[0]->checkCode - (s16)fat[1]->checkCode) < 0) {
				current = 0;
			} else {
				current = 1;
			}
			card->currentFat = fat[current];
			memcpy(fat[current], fat[current ^ 1], CARD_SYSTEM_BLOCK_SIZE);
		} else {
			current = (card->currentFat == fat[0]) ? 0 : 1;
		}
	}
	if (outCurrent) {
		*outCurrent = current;
	}
	return errors;
}

/**
 * @note Address: 0x800D7CC4
 * @note Size: 0x8C
 */
s32 __CARDVerify(CARDControl* card)
{
	s32 result;
	int errors;

	result = VerifyID(card);
	if (result < 0) {
		return result;
	}

	errors = VerifyDir(card, NULL);
	errors += VerifyFAT(card, NULL);
	switch (errors) {
	case 0:
		return CARD_RESULT_READY;
	case 1:
		return CARD_RESULT_BROKEN;
	default:
		return CARD_RESULT_BROKEN;
	}
}

/**
 * Checks the memory card's file system and repairs what it can.
 * A damaged directory or FAT is restored from its backup copy; blocks marked as used that belong to no file
 * are freed. Returns CARD_RESULT_BROKEN when both copies are bad or a file's block chain is inconsistent.
 * `xferBytes` (may be NULL) receives how many bytes the repair will write, 0 if nothing needed fixing.
 */
s32 CARDCheckExAsync(s32 channel, s32* xferBytes, CARDCallback callback)
{
	CARDControl* card;
	CARDDirectoryBlock* dir[2];
	CARDFatBlock* fat[2];
	u16* useCounts; // how many files use each block
	s32 result;
	int errors;
	int currentFat; // which of the two copies is in use
	int currentDir;
	s32 fileNo;
	u16 block;
	u16 fileBlocks;
	u16 freeBlocks;
	BOOL updateFat    = FALSE;
	BOOL updateDir    = FALSE;
	BOOL updateOrphan = FALSE;

	if (xferBytes) {
		*xferBytes = 0;
	}

	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}

	result = VerifyID(card);
	if (result < 0) {
		return __CARDPutControlBlock(card, result);
	}

	errors = VerifyDir(card, &currentDir);
	errors += VerifyFAT(card, &currentFat);
	if (1 < errors) {
		return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
	}

	dir[0] = &card->workArea->dirBlock;
	dir[1] = &card->workArea->dirBlockBackup;
	fat[0] = &card->workArea->blockAllocMap;
	fat[1] = &card->workArea->blockAllocMapBackup;

	// One bad copy: overwrite it with the good one.
	switch (errors) {
	case 0:
		break;
	case 1:
		if (!card->currentDir) {
			card->currentDir = dir[currentDir];
			memcpy(dir[currentDir], dir[currentDir ^ 1], CARD_SYSTEM_BLOCK_SIZE);
			updateDir = TRUE;
		} else {
			card->currentFat = fat[currentFat];
			memcpy(fat[currentFat], fat[currentFat ^ 1], CARD_SYSTEM_BLOCK_SIZE);
			updateFat = TRUE;
		}
		break;
	}

	// The backup FAT's memory holds the use counts for now; it's copied back from the current FAT below.
	useCounts = (u16*)fat[currentFat ^ 1];
	memset(useCounts, 0, CARD_SYSTEM_BLOCK_SIZE);

	// Follow every file's block chain: it must have the file's length and share no block.
	for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
		CARDDir* entry;

		entry = &card->currentDir->entries[fileNo];
		if (entry->gameName[0] == 0xff) { // unused entry
			continue;
		}

		for (block = entry->startBlock, fileBlocks = 0; block != CARD_FAT_CHAIN_END && fileBlocks < entry->length;
		     block = ((u16*)card->currentFat)[block], ++fileBlocks) {
			if (!CARDIsValidBlockNo(card, block) || 1 < ++useCounts[block]) {
				return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
			}
		}
		if (fileBlocks != entry->length || block != CARD_FAT_CHAIN_END) {
			return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
		}
	}

	// Free the blocks no file uses, and correct the free block count.
	freeBlocks = 0;
	for (block = CARD_NUM_SYSTEM_BLOCK; block < card->cBlock; block++) {
		u16 nextBlock;

		nextBlock = ((u16*)card->currentFat)[block];
		if (useCounts[block] == 0) {
			if (nextBlock != CARD_FAT_AVAIL) {
				((u16*)card->currentFat)[block] = CARD_FAT_AVAIL;
				updateOrphan                    = TRUE;
			}
			freeBlocks++;
		} else if (!CARDIsValidBlockNo(card, nextBlock) && nextBlock != CARD_FAT_CHAIN_END) {
			return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
		}
	}
	if (freeBlocks != card->currentFat->freeBlocks) {
		card->currentFat->freeBlocks = freeBlocks;
		updateOrphan                 = TRUE;
	}
	if (updateOrphan) {
		__CARDCheckSum(&card->currentFat->checkCode, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &card->currentFat->checkSum,
		               &card->currentFat->checkSumInv);
	}

	memcpy(fat[currentFat ^ 1], fat[currentFat], CARD_SYSTEM_BLOCK_SIZE);

	if (updateDir) {
		if (xferBytes) {
			*xferBytes = CARD_SYSTEM_BLOCK_SIZE;
		}
		return __CARDUpdateDir(channel, callback);
	}

	if (updateFat | updateOrphan) {
		if (xferBytes) {
			*xferBytes = CARD_SYSTEM_BLOCK_SIZE;
		}
		return __CARDUpdateFatBlock(channel, card->currentFat, callback);
	}

	__CARDPutControlBlock(card, CARD_RESULT_READY);
	if (callback) {
		BOOL enabled = OSDisableInterrupts();
		callback(channel, CARD_RESULT_READY);
		OSRestoreInterrupts(enabled);
	}
	return CARD_RESULT_READY;
}

/**
 * @note Address: 0x800D82E0
 * @note Size: 0x54
 */
s32 CARDCheck(s32 channel)
{
	s32 result;
	s32 xferBytes;

	result = CARDCheckExAsync(channel, &xferBytes, __CARDSyncCallback);

	if (result < 0 || &xferBytes == nullptr) {
		return result;
	}

	return __CARDSync(channel);
}
