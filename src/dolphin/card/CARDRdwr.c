#include "Dolphin/card.h"

/**
 * Called when a segment of a block read has arrived: starts reading the next one, until card->repeat segments
 * are done. At the end, or after an error, passes the result to card->xferCallback; if there's no API callback,
 * the card's control block is released with that result first.
 */
static void BlockReadCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto finished;
	}

	card->xferred += CARD_SEG_SIZE;

	card->addr += CARD_SEG_SIZE;
	(u8*)card->buffer += CARD_SEG_SIZE;
	if (--card->repeat <= 0) {
		goto finished;
	}

	result = __CARDReadSegment(channel, BlockReadCallback);
	if (result < 0) {
		goto finished;
	}
	return;

finished:
	if (card->apiCallback == nullptr) {
		__CARDPutControlBlock(card, result);
	}
	callback = card->xferCallback;
	if (callback) {
		card->xferCallback = nullptr;
		callback(channel, result);
	}
}

/**
 * @note Address: 0x800D6C5C
 * @note Size: 0x64
 */
int __CARDRead(s32 channel, u32 addr, s32 length, void* dst, CARDCallback callback)
{
	CARDControl* card;
	card = &__CARDBlock[channel];
	if (!card->attached) {
		return CARD_RESULT_NOCARD;
	}

	card->xferCallback = callback;
	card->repeat       = (int)(length / CARD_SEG_SIZE);
	card->addr         = addr;
	card->buffer       = dst;

	return __CARDReadSegment(channel, BlockReadCallback);
}

/**
 * Called when a page of a block write has been written: starts writing the next one, until card->repeat pages
 * are done. At the end, or after an error, passes the result to card->xferCallback; if there's no API callback,
 * the card's control block is released with that result first.
 */
static void BlockWriteCallback(s32 channel, s32 result)
{
	CARDControl* card;
	CARDCallback callback;

	card = &__CARDBlock[channel];
	if (result < 0) {
		goto finished;
	}

	card->xferred += CARD_PAGE_SIZE;

	card->addr += CARD_PAGE_SIZE;
	(u8*)card->buffer += CARD_PAGE_SIZE;
	if (--card->repeat <= 0) {
		goto finished;
	}

	result = __CARDWritePage(channel, BlockWriteCallback);
	if (result < 0) {
		goto finished;
	}
	return;

finished:
	if (card->apiCallback == nullptr) {
		__CARDPutControlBlock(card, result);
	}
	callback = card->xferCallback;
	if (callback) {
		card->xferCallback = nullptr;
		callback(channel, result);
	}
}

/**
 * @note Address: 0x800D6D9C
 * @note Size: 0x64
 */
s32 __CARDWrite(s32 channel, u32 addr, s32 length, void* dst, CARDCallback callback)
{
	CARDControl* card;
	card = &__CARDBlock[channel];
	if (!card->attached) {
		return CARD_RESULT_NOCARD;
	}

	card->xferCallback = callback;
	card->repeat       = (int)(length / CARD_PAGE_SIZE);
	card->addr         = addr;
	card->buffer       = dst;

	return __CARDWritePage(channel, BlockWriteCallback);
}
