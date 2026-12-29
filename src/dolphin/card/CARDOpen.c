#include "Dolphin/card.h"

/**
 * @note Address: 0x800D961C
 * @note Size: 0x68
 */
BOOL __CARDCompareFileName(CARDDir* entry, const char* fileName)
{
	char* entName;
	char c1;
	char c2;
	int n;

	entName = (char*)entry->fileName;
	n       = CARD_FILENAME_MAX;
	while (0 <= --n) {
		if ((c1 = *entName++) != (c2 = *fileName++)) {
			return FALSE;
		} else if (c2 == '\0') {
			return TRUE;
		}
	}

	if (*fileName == '\0') {
		return TRUE;
	}

	return FALSE;
}

/**
 * @note Address: 0x800D9684
 * @note Size: 0x94
 */
s32 __CARDAccess(CARDControl* card, CARDDir* entry)
{
	const DVDDiskID* diskID = card->diskID;
	if (entry->gameName[0] == 0xFF) {
		return CARD_RESULT_NOFILE;
	}

	if (diskID == &__CARDDiskNone
	    || (memcmp(entry->gameName, diskID->gameName, 4) == 0 && memcmp(entry->company, diskID->company, 2) == 0)) {
		return CARD_RESULT_READY;
	}

	return CARD_RESULT_NOPERM;
}

/**
 * Checks whether the running game may write to a file. The file's owner always may; otherwise the
 * file must be marked global (no game or company code) or company-wide (no game code, same company).
 * Returns CARD_RESULT_READY, or the error from __CARDAccess.
 */
s32 __CARDIsWritable(CARDControl* card, CARDDir* entry)
{
	const DVDDiskID* diskID = card->diskID;
	s32 result;
	u8 permission;

	result = __CARDAccess(card, entry);
	if (result == CARD_RESULT_NOPERM) {
		permission = (u8)(entry->permission & __CARDPermMask);

		if ((permission & CARD_ATTR_GLOBAL)
		    && (memcmp(entry->gameName, __CARDDiskNone.gameName, sizeof(entry->gameName)) == 0
		        && memcmp(entry->company, __CARDDiskNone.company, sizeof(entry->company)) == 0)) {
			return CARD_RESULT_READY;
		}

		if ((permission & CARD_ATTR_COMPANY)
		    && (memcmp(entry->gameName, __CARDDiskNone.gameName, sizeof(entry->gameName)) == 0
		        && memcmp(entry->company, diskID->company, sizeof(entry->company)) == 0)) {
			return CARD_RESULT_READY;
		}
	}
	return result;
}

/**
 * Checks whether the running game may read a memory card file: any file it may write, and any other
 * game's file that is marked public. Returns CARD_RESULT_READY if it may.
 *
 * @note Address: 0x800D984C
 * @note Size: 0xF4
 */
s32 __CARDIsReadable(CARDControl* card, CARDDir* entry)
{
	s32 result = __CARDIsWritable(card, entry);

	if (result == CARD_RESULT_NOPERM && (entry->permission & CARD_ATTR_PUBLIC)) {
		return CARD_RESULT_READY;
	}

	return result;
}

/**
 * @note Address: N/A
 * @note Size: 0x150
 */
static s32 __CARDGetFileNo(CARDControl* card, char* fileName, s32* outFileNo)
{
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	s32 fileNo;
	s32 result;

	if (!card->attached) {
		return CARD_RESULT_NOCARD;
	}

	dir = __CARDGetDirBlock(card);
	for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
		entry  = &dir->entries[fileNo];
		result = __CARDAccess(card, entry);
		if (result < 0) {
			continue;
		}
		if (__CARDCompareFileName(entry, fileName)) {
			*outFileNo = fileNo;
			return CARD_RESULT_READY;
		}
	}

	return CARD_RESULT_NOFILE;
}

/**
 * Opens the current game's file called fileName on the memory card in slot chan, and fills in fileInfo for the calls
 * that read, write or close it. Returns a CARD_RESULT code; on failure fileInfo->chan is left at -1.
 */
s32 CARDOpen(s32 chan, char* fileName, CARDFileInfo* fileInfo)
{
	CARDControl* card;
	CARDDirectoryBlock* dirBlock;
	CARDDir* entry;
	s32 result;
	s32 fileNo;

	fileInfo->chan = -1;
	result         = __CARDGetControlBlock(chan, &card);
	if (result < 0) {
		return result;
	}
	result = __CARDGetFileNo(card, fileName, &fileNo);
	if (0 <= result) {
		dirBlock = __CARDGetDirBlock(card);
		entry    = &dirBlock->entries[fileNo];
		if (!CARDIsValidBlockNo(card, entry->startBlock)) {
			result = CARD_RESULT_BROKEN;
		} else {
			fileInfo->chan   = chan;
			fileInfo->fileNo = fileNo;
			fileInfo->offset = 0;
			fileInfo->iBlock = entry->startBlock;
		}
	}
	return __CARDPutControlBlock(card, result);
}

/**
 * @note Address: 0x800D9A5C
 * @note Size: 0x54
 */
s32 CARDClose(CARDFileInfo* fileInfo)
{
	CARDControl* card;
	s32 result;

	result = __CARDGetControlBlock(fileInfo->chan, &card);
	if (result < 0) {
		return result;
	}

	fileInfo->chan = -1;
	return __CARDPutControlBlock(card, CARD_RESULT_READY);
}
