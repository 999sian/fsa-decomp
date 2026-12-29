#include "Dolphin/card.h"

/**
 * Moves an open file to a byte offset, ready to read or write length bytes there.
 * A file's blocks are a linked list in the FAT, so seeking follows the chain from the current block,
 * or from the file's first block when going backwards. On success, the card's control block is left
 * claimed and stored in outCard; on failure it's released.
 */
s32 __CARDSeek(CARDFileInfo* fileInfo, s32 length, s32 offset, CARDControl** outCard)
{
	CARDControl* card;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	s32 result;
	CARDFatBlock* fat;

	result = __CARDGetControlBlock(fileInfo->chan, &card);
	if (result < 0) {
		return result;
	}

	if (!CARDIsValidBlockNo(card, fileInfo->iBlock) || card->cBlock * card->sectorSize <= fileInfo->offset) {
		return __CARDPutControlBlock(card, CARD_RESULT_FATAL_ERROR);
	}

	// The whole range has to be inside the file
	dir   = __CARDGetDirBlock(card);
	entry = &dir->entries[fileInfo->fileNo];
	if (entry->length * card->sectorSize <= offset || entry->length * card->sectorSize < offset + length) {
		return __CARDPutControlBlock(card, CARD_RESULT_LIMIT);
	}

	card->fileInfo   = fileInfo;
	fileInfo->length = length;
	if (offset < fileInfo->offset) {
		fileInfo->offset = 0;
		fileInfo->iBlock = entry->startBlock;
		if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
			return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
		}
	}

	// Each FAT entry holds the number of the file's next block
	fat = __CARDGetFatBlock(card);
	while (fileInfo->offset < TRUNC(offset, card->sectorSize)) {
		fileInfo->offset += card->sectorSize;
		fileInfo->iBlock = ((u16*)fat)[fileInfo->iBlock];
		if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
			return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
		}
	}

	fileInfo->offset = offset;

	*outCard = card;
	return CARD_RESULT_READY;
}

/**
 * Called each time CARDReadAsync has read a sector (or part of one): moves on to the file's next block and
 * reads it, calling itself again. When the whole length is read, or on an error or a cancel (which makes the
 * file's length negative), the card is released and the user's callback gets the result.
 */
static void ReadCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;
	CARDFatBlock* fat;
	CARDFileInfo* fileInfo;
	s32 bytesRead;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto finish;
	}

	fileInfo = card->fileInfo;
	if (fileInfo->length < 0) {
		result = CARD_RESULT_CANCELED;
		goto finish;
	}

	// The last read went up to the end of its sector
	bytesRead = (s32)TRUNC(fileInfo->offset + card->sectorSize, card->sectorSize) - fileInfo->offset;
	fileInfo->length -= bytesRead;
	if (fileInfo->length <= 0) {
		goto finish;
	}

	// The FAT holds the number of the block that follows each block
	fat = __CARDGetFatBlock(card);
	fileInfo->offset += bytesRead;
	fileInfo->iBlock = ((u16*)fat)[fileInfo->iBlock];
	if (!CARDIsValidBlockNo(card, fileInfo->iBlock)) {
		result = CARD_RESULT_BROKEN;
		goto finish;
	}

	result = __CARDRead(channel, card->sectorSize * (u32)fileInfo->iBlock,
	                    (fileInfo->length < card->sectorSize) ? fileInfo->length : card->sectorSize, card->buffer, ReadCallback);
	if (result < 0) {
		goto finish;
	}

	return;

finish:
	callback          = card->apiCallback;
	card->apiCallback = nullptr;
	__CARDPutControlBlock(card, result);
	callback(channel, result);
}

/**
 * Starts reading length bytes of an open file into buffer, from a byte offset in the file. Both have to be multiples
 * of CARD_SEG_SIZE. Only the part inside the first block is requested here; ReadCallback reads the blocks after it,
 * then calls callback (if given) with the result. Returns a negative CARD_RESULT_* if the read couldn't start.
 */
s32 CARDReadAsync(CARDFileInfo* fileInfo, void* buffer, s32 length, s32 offset, CARDCallback callback)
{
	CARDControl* card;
	s32 result;
	CARDDirectoryBlock* dir;
	CARDDir* entry;

	if (OFFSET(offset, CARD_SEG_SIZE) != 0 || OFFSET(length, CARD_SEG_SIZE) != 0) {
		return CARD_RESULT_FATAL_ERROR;
	}
	result = __CARDSeek(fileInfo, length, offset, &card);
	if (result < 0) {
		return result;
	}

	dir    = __CARDGetDirBlock(card);
	entry  = &dir->entries[fileInfo->fileNo];
	result = __CARDIsReadable(card, entry);

	if (result < 0) {
		return __CARDPutControlBlock(card, result);
	}

	DCInvalidateRange(buffer, (u32)length);
	card->apiCallback = callback ? callback : __CARDDefaultApiCallback;

	// From here on, offset is inside the block and length stops at the block's end
	offset = (s32)OFFSET(fileInfo->offset, card->sectorSize);
	length = (length < card->sectorSize - offset) ? length : card->sectorSize - offset;
	result = __CARDRead(fileInfo->chan, card->sectorSize * (u32)fileInfo->iBlock + offset, length, buffer, ReadCallback);
	if (result < 0) {
		__CARDPutControlBlock(card, result);
	}
	return result;
}

/**
 * @note Address: 0x800DA274
 * @note Size: 0x48
 */
s32 CARDRead(CARDFileInfo* fileInfo, void* buffer, s32 length, s32 offset)
{
	s32 result = CARDReadAsync(fileInfo, buffer, length, offset, __CARDSyncCallback);

	if (result < 0) {
		return result;
	}

	return __CARDSync(fileInfo->chan);
}
