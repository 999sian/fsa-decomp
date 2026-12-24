#include "Dolphin/card.h"
#include "Dolphin/dsp.h"

static void InitCallback(void* task);
static void DoneCallback(void* task);

static u8 CardData[] ATTRIBUTE_ALIGN(32) = {
#include "CARDUnlock/CardData.inc"
};

static u32 next = 1;

// bit manip macros for use in ReadArrayUnlock
#define SEC_AD1(x) ((u8)(((x) >> 29) & 0x03))
#define SEC_AD2(x) ((u8)(((x) >> 21) & 0xff))
#define SEC_AD3(x) ((u8)(((x) >> 19) & 0x03))
#define SEC_BA(x)  ((u8)(((x) >> 12) & 0x7f))

/**
 * @note Address: N/A
 * @note Size: 0x24
 */
int CARDRand()
{
	next = next * 1103515245 + 12345;
	return (int)((u32)(next / 65536) % 32768);
}

/**
 * @note Address: N/A
 * @note Size: 0x8
 * Fun fact: making the argument of this a u32 instead of uint
 * makes the inlined versions of this not match (:
 * LOVE this compiler.
 */
void CARDSrand(uint seed)
{
	next = seed;
}

/**
 * @note Address: N/A
 * @note Size: 0x174
 */
u32 exnor_1st(u32 data, u32 rshift)
{
	u32 wk;
	u32 w;
	u32 i;

	w = data;
	for (i = 0; i < rshift; i++) {
		wk = ~(w ^ (w >> 7) ^ (w >> 15) ^ (w >> 23));
		w  = (w >> 1) | ((wk << 30) & 0x40000000);
	}
	return w;
}

/**
 * @note Address: N/A
 * @note Size: 0x174
 */
u32 exnor(u32 data, u32 lshift)
{
	u32 wk;
	u32 w;
	u32 i;

	w = data;
	for (i = 0; i < lshift; i++) {
		// 1bit Left Shift
		wk = ~(w ^ (w << 7) ^ (w << 15) ^ (w << 23));
		w  = (w << 1) | ((wk >> 30) & 0x00000002);
	}
	return w;
}

/**
 * @note Address: 0x800D5920
 * @note Size: 0x16C
 */
u32 bitrev(u32 data)
{
	u32 wk;
	u32 i;
	u32 k = 0;
	u32 j = 1;

	wk = 0;
	for (i = 0; i < 32; i++) {
		if (i > 15) {
			if (i == 31) {
				wk |= (((data & (0x01 << 31)) >> 31) & 0x01);
			} else {
				wk |= ((data & (0x01 << i)) >> j);
				j += 2;
			}
		} else {
			wk |= ((data & (0x01 << i)) << (31 - i - k));
			k++;
		}
	}
	return wk;
}

/**
 * @note Address: 0x800D5A8C
 * @note Size: 0x144
 */
s32 ReadArrayUnlock(s32 channel, u32 data, void* buffer, s32 rlen, s32 mode)
{
	CARDControl* card;
	BOOL err;
	u8 cmd[5];

	card = &__CARDBlock[channel];
	if (!EXISelect(channel, 0, 4)) {
		return CARD_RESULT_NOCARD;
	}

	data &= 0xfffff000;
	memset(cmd, 0, 5);
	cmd[0] = 0x52;
	if (mode == 0) {
		cmd[1] = SEC_AD1(data);
		cmd[2] = SEC_AD2(data);
		cmd[3] = SEC_AD3(data);
		cmd[4] = SEC_BA(data);
	} else {
		cmd[1] = (u8)((data & 0xff000000) >> 24);
		cmd[2] = (u8)((data & 0x00ff0000) >> 16);
	}

	err = FALSE;
	err |= !EXIImmEx(channel, cmd, 5, 1);
	err |= !EXIImmEx(channel, card->workArea->header.buffer, card->latency, 1);
	err |= !EXIImmEx(channel, buffer, rlen, 0);
	err |= !EXIDeselect(channel);

	return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * @note Address: N/A
 * @note Size: 0x54
 */
u32 GetInitVal()
{
	u32 tmp;
	u32 tick;

	tick = OSGetTick();
	CARDSrand(tick);
	tmp = 0x7FEC8000;
	tmp |= CARDRand();
	tmp &= 0xFFFFF000;
	return tmp;
}

/**
 * @note Address: 0x800D5BD0
 * @note Size: 0xC4
 */
s32 DummyLen()
{
	u32 tick;
	u32 wk;
	s32 tmp;
	u32 max;

	wk   = 1;
	max  = 0;
	tick = OSGetTick();
	CARDSrand(tick);

	tmp = CARDRand();
	tmp &= 0x0000001f;
	tmp += 1;
	while ((tmp < 4) && (max < 10)) {
		tick = OSGetTick();
		tmp  = (s32)(tick << wk);
		wk++;
		if (wk > 16) {
			wk = 1;
		}
		CARDSrand((u32)tmp);
		tmp = CARDRand();
		tmp &= 0x0000001f;
		tmp += 1;
		max++;
	}
	if (tmp < 4) {
		tmp = 4;
	}

	return tmp;
}

/**
 * @note Address: 0x800D5C94
 * @note Size: 0xB58
 */
s32 __CARDUnlock(s32 channel, u8 flashID[12])
{
	u32 init_val;
	u32 data;

	s32 dummy;
	s32 rlen;
	u32 rshift;

	u8 fsts;
	u32 wk, wk1;
	u32 Ans1 = 0;
	u32 Ans2 = 0;
	u32* dp;
	u8 rbuf[64];
	u32 para1A = 0;
	u32 para1B = 0;
	u32 para2A = 0;
	u32 para2B = 0;

	CARDControl* card;
	DSPTaskInfo* task;
	CARDDecodeParameters* param;
	u8* input;
	u8* output;

	card   = &__CARDBlock[channel];
	task   = &card->task;
	param  = (CARDDecodeParameters*)card->workArea;
	input  = (u8*)((u8*)param + sizeof(CARDDecodeParameters));
	input  = (u8*)OSRoundUp32B(input);
	output = input + 32;

	fsts     = 0;
	init_val = GetInitVal();

	dummy = DummyLen();
	rlen  = dummy;
	if (ReadArrayUnlock(channel, init_val, rbuf, rlen, 0) < 0) {
		return CARD_RESULT_NOCARD;
	}

	rshift         = (u32)(dummy * 8 + 1);
	wk             = exnor_1st(init_val, rshift);
	wk1            = ~(wk ^ (wk >> 7) ^ (wk >> 15) ^ (wk >> 23));
	card->scramble = (wk | ((wk1 << 31) & 0x80000000));
	card->scramble = bitrev(card->scramble);
	dummy          = DummyLen();
	rlen           = 20 + dummy;
	data           = 0;
	if (ReadArrayUnlock(channel, data, rbuf, rlen, 1) < 0) {
		return CARD_RESULT_NOCARD;
	}
	dp             = (u32*)rbuf;
	para1A         = *dp++;
	para1B         = *dp++;
	Ans1           = *dp++;
	para2A         = *dp++;
	para2B         = *dp++;
	para1A         = (para1A ^ card->scramble);
	rshift         = 32;
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
	para1B         = (para1B ^ card->scramble);
	rshift         = 32;
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
	Ans1 ^= card->scramble;
	rshift         = 32;
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
	para2A         = (para2A ^ card->scramble);
	rshift         = 32;
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
	para2B         = (para2B ^ card->scramble);
	rshift         = (u32)(dummy * 8);
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
	rshift         = 32 + 1;
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

	*(u32*)&input[0] = para2A;
	*(u32*)&input[4] = para2B;

	param->inputAddr   = input;
	param->inputLength = 8;
	param->outputAddr  = output;
	param->aramAddr    = 0;

	DCFlushRange(input, 8);
	DCInvalidateRange(output, 4);
	DCFlushRange(param, sizeof(CARDDecodeParameters));

	task->priority        = 255;
	task->iram_mmem_addr  = (u16*)OSPhysicalToCached(CardData);
	task->iram_length     = 0x160;
	task->iram_addr       = 0;
	task->dsp_init_vector = 0x10;
	task->init_cb         = InitCallback;
	task->res_cb          = nullptr;
	task->done_cb         = DoneCallback;
	task->req_cb          = nullptr;
	DSPAddTask(task);

	dp    = (u32*)flashID;
	*dp++ = para1A;
	*dp++ = para1B;
	*dp   = Ans1;

	return CARD_RESULT_READY;
}

/**
 * @note Address: 0x800D67EC
 * @note Size: 0x70
 */
void InitCallback(void* dspTask)
{
	s32 chan;
	CARDControl* card;
	DSPTaskInfo* task;
	CARDDecodeParameters* param;

	task = dspTask;
	for (chan = 0; chan < 2; ++chan) {
		card = &__CARDBlock[chan];
		if ((DSPTaskInfo*)&card->task == task) {
			break;
		}
	}
	param = (CARDDecodeParameters*)card->workArea;

	DSPSendMailToDSP(0xff000000);
	while (DSPCheckMailToDSP()) { }

	DSPSendMailToDSP((u32)param);
	while (DSPCheckMailToDSP()) { }
}

/**
 * DSP task callback that finishes the memory card unlock handshake: finds the
 * channel that owns the task, sends the two scrambled DSP answers back to the
 * card, checks the card's unlock status bit and reports the mount result.
 */
void DoneCallback(void* dspTask)
{
	u8 rbuf[64];
	u32 data;
	s32 dummy;
	s32 rlen;
	u32 rshift;

	u8 status;
	u32 wk, wk1;
	u32 answer;

	s32 chan;
	CARDControl* card;
	s32 result;
	DSPTaskInfo* task;
	CARDDecodeParameters* param;

	u8* input;
	u8* output;
	task = dspTask;
	for (chan = 0; chan < 2; ++chan) {
		card = &__CARDBlock[chan];
		if ((DSPTaskInfo*)&card->task == task) {
			break;
		}
	}

	param  = (CARDDecodeParameters*)card->workArea;
	input  = (u8*)((u8*)param + sizeof(CARDDecodeParameters));
	input  = (u8*)OSRoundUp32B(input);
	output = input + 32;

	answer = *(u32*)output;
	dummy  = DummyLen();
	rlen   = dummy;
	data   = ((answer ^ card->scramble) & 0xffff0000);
	if (ReadArrayUnlock(chan, data, rbuf, rlen, 1) < 0) {
		EXIUnlock(chan);
		__CARDMountCallback(chan, CARD_RESULT_NOCARD);
		return;
	}

	/* advance the scramble LFSR past the bits just sent */
	rshift         = (u32)((dummy + 4 + card->latency) * 8 + 1);
	wk             = exnor(card->scramble, rshift);
	wk1            = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
	card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

	dummy = DummyLen();
	rlen  = dummy;
	data  = (((answer << 16) ^ card->scramble) & 0xffff0000);
	if (ReadArrayUnlock(chan, data, rbuf, rlen, 1) < 0) {
		EXIUnlock(chan);
		__CARDMountCallback(chan, CARD_RESULT_NOCARD);
		return;
	}
	result = __CARDReadStatus(chan, &status);
	if (!EXIProbe(chan)) {
		EXIUnlock(chan);
		__CARDMountCallback(chan, CARD_RESULT_NOCARD);
		return;
	}
	/* status bit 0x40: card unlocked */
	if (result == CARD_RESULT_READY && !(status & 0x40)) {
		EXIUnlock(chan);
		result = CARD_RESULT_IOERROR;
	}
	__CARDMountCallback(chan, result);
}
