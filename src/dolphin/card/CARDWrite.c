#include "Dolphin/card.h"

static void EraseCallback(s32 chan, s32 result);

/**
 * @brief Runs after each sector of a CARDWriteAsync has been programmed.
 *
 * While data remains, follows the FAT chain to the file's next block and erases it (EraseCallback then
 * writes it). After the last sector, stamps the directory entry with the current time and writes the
 * directory back. On an error or a cancelled write, releases the card and reports to the user's callback.
 */
static void WriteCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	CARDFatBlock* fat;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	CARDFileInfo* fileInfo;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto error;
	}

	// CARDCancel makes the remaining length negative.
	fileInfo = card->fileInfo;
	if (fileInfo->length < 0) {
		result = CARD_RESULT_CANCELED;
		goto error;
	}

	fileInfo->length -= card->sectorSize;
	if (fileInfo->length <= 0) {
		dir               = __CARDGetDirBlock(card);
		entry             = &dir->entries[fileInfo->fileNo];
		entry->time       = (u32)OSTicksToSeconds(OSGetTime());
		callback          = card->apiCallback;
		card->apiCallback = nullptr;
		result            = __CARDUpdateDir(channel, callback);

	} else {
		// Each FAT entry holds the number of the block that follows it in the file.
		fat = __CARDGetFatBlock(card);
		fileInfo->offset += card->sectorSize;
		fileInfo->iBlock = ((u16*)fat)[fileInfo->iBlock];
		if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
			result = CARD_RESULT_BROKEN;
			goto error;
		}
		result = __CARDEraseSector(channel, card->sectorSize * (u32)fileInfo->iBlock, EraseCallback);
	}

	if (result < 0) {
		goto error;
	}
	return;

error:
	callback          = card->apiCallback;
	card->apiCallback = nullptr;
	__CARDPutControlBlock(card, result);
	callback(channel, result);
}

/**
 * @note Address: 0x800DA42C
 * @note Size: 0xB0
 */
static void EraseCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	CARDFileInfo* fileInfo;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto error;
	}

	fileInfo = card->fileInfo;
	result   = __CARDWrite(channel, card->sectorSize * (u32)fileInfo->iBlock, card->sectorSize, card->buffer, WriteCallback);
	if (result < 0) {
		goto error;
	}
	return;

error:
	callback          = card->apiCallback;
	card->apiCallback = nullptr;
	__CARDPutControlBlock(card, result);
	callback(channel, result);
}

/**
 * @brief Starts writing `length` bytes from `buffer` to an open file, `offset` bytes from its start.
 *
 * Both `length` and `offset` must be multiples of the card's sector size. Only erases the first sector here;
 * EraseCallback and WriteCallback then take turns, sector by sector, until everything is written. `callback`
 * (may be null) gets the final result, but only if this function succeeds.
 *
 * @return a CARD_RESULT_* code, negative if the write couldn't be started.
 */
s32 CARDWriteAsync(CARDFileInfo* fileInfo, void* buffer, s32 length, s32 offset, CARDCallback callback)
{
	CARDControl* card;
	s32 result;
	CARDDirectoryBlock* dir;
	CARDDir* entry;

	// Finds the block at the offset and takes hold of the card.
	result = __CARDSeek(fileInfo, length, offset, &card);
	if (result < 0) {
		return result;
	}

	if (OFFSET(offset, card->sectorSize) != 0 || OFFSET(length, card->sectorSize) != 0) {
		return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
	}

	dir    = __CARDGetDirBlock(card);
	entry  = &dir->entries[fileInfo->fileNo];
	result = __CARDIsWritable(card, entry);
	if (result < 0) {
		return __CARDPutControlBlock(card, result);
	}

	// The card is written by DMA, which reads main memory and not the cache.
	DCStoreRange(buffer, (u32)length);
	card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
	card->buffer      = buffer;
	result            = __CARDEraseSector(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock, EraseCallback);
	if (result < 0) {
		__CARDPutControlBlock(card, result);
	}
	return result;
}

/**
 * @note Address: 0x800DA5F0
 * @note Size: 0x48
 */
s32 CARDWrite(CARDFileInfo* fileInfo, void* buffer, s32 length, s32 offset)
{
	s32 result = CARDWriteAsync(fileInfo, buffer, length, offset, __CARDSyncCallback);
	if (result < 0) {
		return result;
	}

	return __CARDSync(fileInfo->chan);
}
