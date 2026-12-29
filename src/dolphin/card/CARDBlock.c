#include "Dolphin/card.h"

void WriteCallback(s32 channel, s32 result);
void EraseCallback(s32 channel, s32 result);
s32 __CARDUpdateFatBlock(s32 channel, CARDFatBlock* fat, CARDCallback callback);

/**
 * @note Address: 0x800D6E00
 * @note Size: 0x8
 */
CARDFatBlock* __CARDGetFatBlock(CARDControl* card)
{
	return card->currentFat;
}

/**
 * Runs when the FAT has been written to the card. If the write worked, switches to the other of the two FAT copies
 * in the work area and brings it up to date, so the next update leaves the one just written alone.
 * Then passes the result on to the callback given to __CARDUpdateFatBlock.
 */
void WriteCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	CARDFatBlock* fat;
	CARDFatBlock* fatBackup;

	card = &__CARDBlock[channel];

	if (result >= 0) {
		fat       = &card->workArea->blockAllocMap;
		fatBackup = &card->workArea->blockAllocMapBackup;

		if (card->currentFat == fat) {
			card->currentFat = fatBackup;
			memcpy(fatBackup, fat, CARD_SYSTEM_BLOCK_SIZE);
		} else {
			card->currentFat = fat;
			memcpy(fat, fatBackup, CARD_SYSTEM_BLOCK_SIZE);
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
 * Runs when the card sector that holds the current FAT copy has been erased, and starts writing the FAT there;
 * WriteCallback takes over from then on. If the erase failed or the write can't start, passes the error on to the
 * callback given to __CARDUpdateFatBlock.
 */
void EraseCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	u32 unused[2]; // only here to make the stack frame the original's size
	CARDFatBlock* fat;
	u32 addr;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto error;
	}

	// The work area mirrors the card's system blocks, one per sector
	fat    = __CARDGetFatBlock(card);
	addr   = ((u32)fat - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE * card->sectorSize;
	result = __CARDWrite(channel, addr, CARD_SYSTEM_BLOCK_SIZE, fat, WriteCallback);
	if (result < 0) {
		goto error;
	}

	return;

error:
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
 * Allocates cBlock free blocks for a file: links them into a chain in the FAT, searching from the last block allocated
 * and wrapping around at the end of the card, and leaves the chain's first block in card->startBlock. Then starts
 * writing the FAT to the card; callback gets that write's result.
 */
s32 __CARDAllocBlock(s32 chan, u32 cBlock, CARDCallback callback)
{
	CARDControl* card;
	CARDFatBlock* fat;
	u16 iBlock;
	u16 startBlock;
	u16 prevBlock;
	u16 count; // blocks looked at

	card = &__CARDBlock[chan];
	if (!card->attached) {
		return CARD_RESULT_NOCARD;
	}

	fat = __CARDGetFatBlock(card);
	if (fat->freeBlocks < cBlock) {
		return CARD_RESULT_INSSPACE;
	}

	fat->freeBlocks -= cBlock;
	startBlock = CARD_FAT_CHAIN_END;
	iBlock     = fat->lastAllocBlock;
	count      = 0;
	while (0 < cBlock) {
		// Every block was looked at: freeBlocks was wrong
		if (card->cBlock - CARD_NUM_SYSTEM_BLOCK < ++count) {
			return CARD_RESULT_BROKEN;
		}

		iBlock++;
		if (!CARDIsValidBlockNo(card, iBlock)) {
			iBlock = CARD_NUM_SYSTEM_BLOCK;
		}

		// The FAT, seen as an array of u16, has each block's next block at the block's own number
		if (((u16*)fat)[iBlock] == CARD_FAT_AVAIL) {
			if (startBlock == CARD_FAT_CHAIN_END) {
				startBlock = iBlock;
			} else {
				((u16*)fat)[prevBlock] = iBlock;
			}
			prevBlock           = iBlock;
			((u16*)fat)[iBlock] = CARD_FAT_CHAIN_END;
			--cBlock;
		}
	}
	fat->lastAllocBlock = iBlock;
	card->startBlock    = startBlock;

	return __CARDUpdateFatBlock(chan, fat, callback);
}

/**
 * @note Address: 0x800D70BC
 * @note Size: 0xAC
 */
s32 __CARDUpdateFatBlock(s32 channel, CARDFatBlock* fat, CARDCallback callback)
{
	CARDControl* card;

	card = &__CARDBlock[channel];
	++fat->checkCode;
	__CARDCheckSum(&fat->checkCode, 0x1FFC, &fat->checkSum, &fat->checkSumInv);
	DCStoreRange(fat, 0x2000);
	card->eraseCallback = callback;

	return __CARDEraseSector(channel, (((u32)fat - (u32)card->workArea) / CARD_SYSTEM_BLOCK_SIZE) * card->sectorSize, EraseCallback);
}
