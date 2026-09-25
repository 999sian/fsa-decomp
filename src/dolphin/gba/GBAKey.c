#include "Dolphin/gba.h"
#include "Dolphin/dsp.h"
#include "string.h"

static u8 ucode[] = {
#include "GBAKey/ucode.inc"
};

static s32 F152(DSPTaskInfo* task) {
    s32 chan;
    GBAControl* gba;

    for (chan = 0; chan < 4; chan++) {
        gba = &__GBA[chan];
        if (&gba->task == task) {
            return chan;
        }
    }

    OSPanic(__FILE__, 169, "GBA - unexpected dsp call");
    return -1;
}

static void F20(void* task) {
    s32 chan;
    GBAControl* gba;

    chan = F152((DSPTaskInfo*)task);
    gba = &__GBA[chan];

    DSPSendMailToDSP(0xabba0000);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)gba->param);
    while (DSPCheckMailToDSP()) {
    }
}

static void F22(void* task) {
    s32 chan;

    chan = F152((DSPTaskInfo*)task);
    __GBAX01(chan, 0);
}

void __GBAX02(s32 chan, u8* readbuf) {
    GBAControl* gba = &__GBA[chan];
    GBABootInfo* bootInfo = &__GBA[chan].bootInfo;
    GBASecParam* param = gba->param;
    DSPTaskInfo* task;

    memcpy(param, readbuf, 4);
    param->paletteColor = bootInfo->paletteColor;
    param->paletteSpeed = bootInfo->paletteSpeed;
    param->length = bootInfo->length;
    param->output = &param->keyA;
    DCInvalidateRange(&param->keyA, 32);
    DCFlushRange(param, 32);

    task = &gba->task;
    task->priority = 255;
    task->iram_mmem_addr = (u16*)OSCachedToPhysical(ucode);
    task->iram_length = sizeof(ucode);
    task->iram_addr = 0;
    task->dsp_init_vector = 0x10;
    task->init_cb = F20;
    task->res_cb = NULL;
    task->done_cb = F22;
    task->req_cb = NULL;
    DSPAddTask(task);
}
