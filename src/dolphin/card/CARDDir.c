#include "Dolphin/card.h"

/**
 * @note Address: 0x800D7168
 * @note Size: 0x8
 */
CARDDirectoryBlock* __CARDGetDirBlock(CARDControl* card)
{
	return card->currentDir;
}

/**
 * Runs when the directory has been written to the card. If the write worked, switches to the other of the two
 * directory copies in the work area and brings it up to date, so the next update leaves the one just written alone.
 * Then passes the result on to the callback given to __CARDUpdateDir.
 */
static void WriteCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;

	card = &__CARDBlock[channel];
	if (0 <= result) {
		CARDDirectoryBlock* dir       = &card->workArea->dirBlock;
		CARDDirectoryBlock* dirBackup = &card->workArea->dirBlockBackup;

		if (card->currentDir == dir) {
			card->currentDir = dirBackup;
			memcpy(dirBackup, dir, CARD_SYSTEM_BLOCK_SIZE);
		} else {
			card->currentDir = dir;
			memcpy(dir, dirBackup, CARD_SYSTEM_BLOCK_SIZE);
		}
	}

	// No API call is waiting for the result: the card is free again
	if (card->apiCallback == nullptr) {
		__CARDPutControlBlock(card, result);
	}
	callback = card->eraseCallback;
	if (callback) {
		card->eraseCallback = nullptr;
		callback(channel, result);
	}
}

/**
 * Runs when the sector of the older directory copy has been erased: writes the updated directory
 * block into it, and WriteCallback finishes the update. On failure, releases the card (unless an
 * API callback will do so) and reports the error to the caller's erase callback.
 */
static void EraseCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	CARDDirectoryBlock* dir;
	u32 unused[2]; // only here to match the original's stack frame
	u32 addr;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto error;
	}

	// The work area mirrors the card's system blocks, so the block's index there is its sector on the card
	dir    = __CARDGetDirBlock(card);
	addr   = ((u32)dir - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
	result = __CARDWrite(channel, addr, CARD_SYSTEM_BLOCK_SIZE, dir, WriteCallback);
	if (result < 0) {
		goto error;
	}

	return;

error:
	if (card->apiCallback == nullptr) {
		__CARDPutControlBlock(card, result);
	}
	callback = card->eraseCallback;
	if (callback) {
		card->eraseCallback = nullptr;
		callback(channel, result);
	}
}

/**
 * @note Address: 0x800D7308
 * @note Size: 0xC4
 */
s32 __CARDUpdateDir(s32 channel, CARDCallback callback)
{
	CARDControl* card;
	CARDDirCheck* check;
	u32 tmp[2];
	u32 addr;
	CARDDirectoryBlock* dir;

	card = &__CARDBlock[channel];
	if (!card->attached) {
		return CARD_RESULT_NOCARD;
	}

	dir   = __CARDGetDirBlock(card);
	check = &dir->check;
	++check->checkCode;
	__CARDCheckSum(dir, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &check->checkSum, &check->checkSumInv);
	DCStoreRange(dir, CARD_SYSTEM_BLOCK_SIZE);

	card->eraseCallback = callback;
	addr                = ((u32)dir - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
	return __CARDEraseSector(channel, addr, EraseCallback);
}
