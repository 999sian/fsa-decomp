#include "Dolphin/card.h"

/**
 * Second half of CARDCreateAsync, called once the file's blocks are allocated: fills in the rest of the
 * reserved directory entry (owner, first block, no banner, icon or comment yet) and writes the directory to
 * the card. On an error the card is released and the user's callback gets the result.
 */
static void CreateCallbackFat(s32 channel, s32 result)
{
	CARDControl* card;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	CARDCallback callback;

	card              = &__CARDBlock[channel];
	callback          = card->apiCallback;
	card->apiCallback = nullptr;
	if (result < 0) {
		goto error;
	}

	dir   = __CARDGetDirBlock(card);
	entry = &dir->entries[card->freeNo];
	memcpy(entry->gameName, card->diskID->gameName, sizeof(entry->gameName));
	memcpy(entry->company, card->diskID->company, sizeof(entry->company));
	entry->permission = CARD_ATTR_PUBLIC;
	entry->copyTimes  = 0;
	entry->startBlock = card->startBlock;

	entry->bannerFormat = CARD_STAT_BANNER_NONE;
	entry->iconAddr     = 0xFFFFFFFF; // none
	entry->iconFormat   = CARD_STAT_ICON_NONE;
	entry->iconSpeed    = CARD_STAT_SPEED_END;
	entry->commentAddr  = 0xFFFFFFFF; // none

	CARDSetIconSpeed(entry, 0, CARD_STAT_SPEED_FAST);

	card->fileInfo->offset = 0;
	card->fileInfo->iBlock = entry->startBlock;

	entry->time = (u32)OSTicksToSeconds(OSGetTime());
	result      = __CARDUpdateDir(channel, callback);
	if (result < 0) {
		goto error;
	}
	return;

error:
	__CARDPutControlBlock(card, result);
	if (callback) {
		callback(channel, result);
	}
}

/**
 * Creates a file of `size` bytes (a multiple of the card's sector size) for this game on a memory card.
 * Reserves a directory entry and allocates the blocks; CreateCallbackFat then fills in and writes the entry, and
 * `callback` gets the result. Fails if the game already has a file of that name, or if entries or blocks run out.
 * NB: the bad size case returns without __CARDPutControlBlock, which leaves the card busy.
 */
s32 CARDCreateAsync(s32 channel, char* fileName, u32 size, CARDFileInfo* fileInfo, CARDCallback callback)
{
	CARDControl* card;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	s32 result;
	u16 fileNo;
	u16 freeNo; // first unused directory entry, -1 if there's none
	CARDFatBlock* fat;

	if (strlen(fileName) > (u32)CARD_FILENAME_MAX) {
		return CARD_RESULT_NAMETOOLONG;
	}

	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}

	if (size <= 0 || (size % card->sectorSize) != 0) {
		return CARD_RESULT_FATAL_ERROR;
	}

	freeNo = (u16)-1;
	dir    = __CARDGetDirBlock(card);
	for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
		entry = &dir->entries[fileNo];
		if (entry->gameName[0] == 0xff) { // unused entry
			if (freeNo == (u16)-1) {
				freeNo = fileNo;
			}
		} else if (memcmp(entry->gameName, card->diskID->gameName, sizeof(entry->gameName)) == 0
		           && memcmp(entry->company, card->diskID->company, sizeof(entry->company)) == 0
		           && __CARDCompareFileName(entry, fileName)) {
			return __CARDPutControlBlock(card, CARD_RESULT_EXIST);
		}
	}
	if (freeNo == (u16)-1) {
		return __CARDPutControlBlock(card, CARD_RESULT_NOENT);
	}

	fat = __CARDGetFatBlock(card);
	if (card->sectorSize * fat->freeBlocks < size) {
		return __CARDPutControlBlock(card, CARD_RESULT_INSSPACE);
	}

	card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
	card->freeNo      = freeNo;
	entry             = &dir->entries[freeNo];
	entry->length     = (u16)(size / card->sectorSize);
	strncpy(entry->fileName, fileName, CARD_FILENAME_MAX);

	card->fileInfo   = fileInfo;
	fileInfo->chan   = channel;
	fileInfo->fileNo = freeNo;

	result = __CARDAllocBlock(channel, size / card->sectorSize, CreateCallbackFat);
	if (result < 0) {
		return __CARDPutControlBlock(card, result);
	}
	return result;
}

/**
 * @note Address: 0x800D9E00
 * @note Size: 0x48
 */
s32 CARDCreate(s32 channel, char* fileName, u32 size, CARDFileInfo* fileInfo)
{
	s32 result = CARDCreateAsync(channel, fileName, size, fileInfo, __CARDSyncCallback);
	if (result < 0) {
		return result;
	}
	return __CARDSync(channel);
}
