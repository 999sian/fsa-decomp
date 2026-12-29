#include "Dolphin/card.h"

/**
 * Works out where a save file's banner, icons, palettes and data start, from its directory entry.
 * They're stored back to back from entry->iconAddr; anything the file doesn't have gets offset 0xffffffff.
 * C8 images are one byte per pixel with a 256-color palette (one shared by all icons), RGB5A3 ones two bytes.
 */
static void UpdateIconOffsets(CARDDir* entry, CARDStat* state)
{
	u32 offset;
	BOOL hasIconTlut;
	int icon;

	offset = entry->iconAddr;
	if (offset == 0xffffffff) {
		state->bannerFormat = 0;
		state->iconFormat   = 0;
		state->iconSpeed    = 0;
		offset              = 0;
	}

	hasIconTlut = FALSE;
	switch (CARDGetBannerFormat(entry)) {
	case CARD_STAT_BANNER_C8:
		state->offsetBanner = offset;
		offset += CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
		state->offsetBannerTlut = offset;
		offset += 2 * 256;
		break;
	case CARD_STAT_BANNER_RGB5A3:
		state->offsetBanner = offset;
		offset += 2 * CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
		state->offsetBannerTlut = 0xffffffff;
		break;
	default:
		state->offsetBanner     = 0xffffffff;
		state->offsetBannerTlut = 0xffffffff;
		break;
	}
	for (icon = 0; icon < CARD_ICON_MAX; ++icon) {
		switch (CARDGetIconFormat(entry, icon)) {
		case CARD_STAT_ICON_C8:
			state->offsetIcon[icon] = offset;
			offset += CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
			hasIconTlut = TRUE;
			break;
		case CARD_STAT_ICON_RGB5A3:
			state->offsetIcon[icon] = offset;
			offset += 2 * CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
			break;
		default:
			state->offsetIcon[icon] = 0xffffffff;
			break;
		}
	}
	if (hasIconTlut) {
		state->offsetIconTlut = offset;
		offset += 2 * 256;
	} else {
		state->offsetIconTlut = 0xffffffff;
	}
	state->offsetData = offset;
}

/**
 * @brief Fills in `state` with what the card's directory says about file `fileNo`: its game and company codes, name,
 * size in bytes, time of the last change, and where its banner, icons and comment are in the file.
 *
 * @return a CARD_RESULT_* code; `state` is only filled in when it isn't negative.
 */
s32 CARDGetStatus(s32 channel, s32 fileNo, CARDStat* state)
{
	CARDControl* card;
	CARDDirectoryBlock* dir;
	CARDDir* entry;
	s32 result;

	if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
		return CARD_RESULT_FATAL_ERROR;
	}
	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}

	dir    = __CARDGetDirBlock(card);
	entry  = &dir->entries[fileNo];
	result = __CARDIsReadable(card, entry);

	if (result >= 0) {
		memcpy(state->gameName, entry->gameName, sizeof(state->gameName));
		memcpy(state->company, entry->company, sizeof(state->company));
		state->length = (u32)entry->length * card->sectorSize; // the directory counts in blocks
		memcpy(state->fileName, entry->fileName, CARD_FILENAME_MAX);
		state->time = entry->time;

		state->bannerFormat = entry->bannerFormat;
		state->iconAddr     = entry->iconAddr;
		state->iconFormat   = entry->iconFormat;
		state->iconSpeed    = entry->iconSpeed;
		state->commentAddr  = entry->commentAddr;

		UpdateIconOffsets(entry, state);
	}
	return __CARDPutControlBlock(card, result);
}

/**
 * Changes a file's banner, icon and comment settings to those in state, stamps it with the current time and starts
 * writing the directory to the card; callback is called when that's done.
 * The icon data has to start in the file's first CARD_READ_SIZE bytes, and the comment can't cross a block.
 * Also fills in state's icon and banner offsets. Returns a CARD_RESULT_ code, negative if the write wasn't started.
 */
s32 CARDSetStatusAsync(s32 channel, s32 fileNo, CARDStat* state, CARDCallback callback)
{
	CARDControl* card;
	CARDDirectoryBlock* dirBlock;
	CARDDir* entry;
	s32 result;

	if (fileNo < 0 || CARD_MAX_FILE <= fileNo || (state->iconAddr != CARD_OFFSET_NONE && CARD_READ_SIZE <= state->iconAddr)
	    || (state->commentAddr != CARD_OFFSET_NONE
	        && CARD_SYSTEM_BLOCK_SIZE - CARD_COMMENT_SIZE < state->commentAddr % CARD_SYSTEM_BLOCK_SIZE)) {
		return CARD_RESULT_FATAL_ERROR;
	}
	result = __CARDGetControlBlock(channel, &card);
	if (result < 0) {
		return result;
	}

	dirBlock = __CARDGetDirBlock(card);
	entry    = &dirBlock->entries[fileNo];
	result   = __CARDIsWritable(card, entry);
	if (result < 0) {
		return __CARDPutControlBlock(card, result);
	}

	entry->bannerFormat = state->bannerFormat;
	entry->iconAddr     = state->iconAddr;
	entry->iconFormat   = state->iconFormat;
	entry->iconSpeed    = state->iconSpeed;
	entry->commentAddr  = state->commentAddr;
	UpdateIconOffsets(entry, state);

	// A speed of 0 would mean there is no first icon frame.
	if (entry->iconAddr == CARD_OFFSET_NONE) {
		CARDSetIconSpeed(entry, 0, CARD_STAT_SPEED_FAST);
	}

	entry->time = (u32)OSTicksToSeconds(OSGetTime());
	result      = __CARDUpdateDir(channel, callback);
	if (result < 0) {
		__CARDPutControlBlock(card, result);
	}
	return result;
}

/**
 * @note Address: 0x800DAAB8
 * @note Size: 0x48
 */
s32 CARDSetStatus(s32 channel, s32 fileNo, CARDStat* state)
{
	s32 result = CARDSetStatusAsync(channel, fileNo, state, __CARDSyncCallback);
	if (result < 0) {
		return result;
	}

	return __CARDSync(channel);
}
