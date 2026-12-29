#include "types.h"
#include "Navi/JSystem/JFWDisplay.h"
#include "Navi/JSystem/JUTException.h" // NaviGXRenderModeObj
#include "Navi/JSystem/jut_proc_bar.h"
#include "Navi/JSystem/JUTConsole.h"
#include "Navi/JSystem/JUTFont.h"

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80116a14-0x801182c8 (18 functions). split_file divides it into the game's real files.

extern NaviProcBar* lbl_802FF348;
extern u8* lbl_802FF340;
extern u32 lbl_802FF27C;
extern s8 lbl_802FF280;
extern "C" void fn_80117FEC(void);
extern "C" void fn_801DAFF4(void);
extern "C" u32 fn_801CC930(void);
extern "C" void JFWDisplay_waitBlanking(u8* param_1, s32 param_2);
extern "C" void fn_80118104(void);
extern "C" void fn_801DB1BC(void);
extern "C" void fn_801DB3E0(void);
extern "C" void fn_80117BE0(void* param_1, s32 param_2, s32 param_3, u16 param_4, u16 param_5, u32* param_6);
extern "C" void fn_80120C98(void);
extern "C" void fn_80120704(void);
extern "C" void fn_8015AB1C(void* param_1);
extern void* JUTVideo_sManager;
extern s32 lbl_802FF330;
extern u8 JFWDisplay_vtable[];
extern u8 lbl_802C5F84[];
extern u8 lbl_802C5F90[];
extern u8 lbl_8028FF00[];
extern f32 lbl_803014B0;
extern "C" void fn_80166FC4(void* a, void* b);
extern "C" void fn_801C0EEC(u32 a);
extern "C" void fn_80166B58(void* a, void* b);
extern "C" void OSCreateAlarm(void* alarm);
extern "C" u32 fn_801C027C(void);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void JSUPtrList_append(void* a, void* b);
extern "C" void OSSetAlarm(void* alarm, u64 tick, void (*handler)(void*, void*));
extern "C" void fn_801C1174(u32 a);
extern "C" void OSRestoreInterrupts(u32 level);
extern "C" void fn_80166B70(void* a, u32 b);
extern "C" void fn_801DCFB8(void* a, void* b, int c, int d, int e, int f, int g, int h);
extern "C" void fn_801DD24C(void* a, int b, int c, int d, int e, int f, f32 g, f32 h, f32 i);
extern "C" void JFWDisplay_waitForTick(void* a, u16 b);
extern "C" void fn_80116A14(u16* param_1, u32 param_2)
{
    u32 n = param_2 >> 1;
    u16 zero = 0;
    if (n <= 0) {
        return;
    }
    u32 blocks = n >> 3;
    if (blocks != 0) {
        do {
            param_1[0] = zero;
            param_1[1] = zero;
            param_1[2] = zero;
            param_1[3] = zero;
            param_1[4] = zero;
            param_1[5] = zero;
            param_1[6] = zero;
            param_1[7] = zero;
            param_1 += 8;
        } while (--blocks != 0);
    }
    n &= 7;
    if (n == 0) {
        return;
    }
    do {
        *param_1++ = zero;
    } while (--n != 0);
}

extern void *lbl_802FF258, *lbl_802FF25C, *lbl_802FF260, *lbl_802FF264, *lbl_802FF26C;
extern NaviJUTFont* lbl_802FF268;
extern NaviJUTConsole* lbl_802FF270;
extern u8 lbl_802FF274;
extern u32 lbl_802FDCA0, lbl_802FDCA4, lbl_802FDCA8, lbl_802FDCAC;
extern u32 lbl_802FDCB0, lbl_802FDCB4, lbl_802FDCB8, lbl_802FDCBC, lbl_802FDCC8;
extern void* lbl_802FDCC0;
extern u16* lbl_802FDCC4;
extern f32 lbl_803014A0, lbl_803014A4;
extern "C" void OSInit();
extern "C" void DVDInit();
extern "C" void* OSGetCurrentThread();
extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_8015AC00(u32, int);
extern "C" void* fn_8015AC80(u32, void*, int);
extern "C" void fn_8015DC9C(u32,u32,u32,u32,u32);
extern "C" void* fn_8015D1F4(void*, void*, int);
extern "C" void fn_80120098(void*);
extern "C" void fn_80119514(void*, u32);
extern "C" void fn_8011B1C0();
extern "C" void* fn_8011F290();
extern "C" void fn_8011FA0C();
extern "C" u8* JUTException_create(void*);
extern "C" NaviJUTFont* fn_80119904(void*, void*, void*);
extern "C" void* fn_8011AB78(void*, void*);
extern "C" void fn_8011AC24(void*, NaviJUTFont*);
extern "C" void* fn_80123A94(void*);
extern "C" NaviJUTConsole* fn_80122D18(u32,u32,void*);
extern "C" void fn_80123EA0(NaviJUTConsole*);
extern "C" void fn_80123EB0(NaviJUTConsole*);
extern "C" void* JKRHeap_alloc(void*,u32,int);
extern "C" void fn_8011F094(void*,u32);
extern "C" void fn_80116A74(void) {
    if (!lbl_802FF258) {
        OSInit();
        DVDInit();
        lbl_802FF258 = fn_8015AC00(lbl_802FDCA0, 0);
        lbl_802FF25C = fn_8015AC80(lbl_802FDCA4, lbl_802FF258, 0);
    }
    lbl_802FF274 = 1;
    fn_8015DC9C(lbl_802FDCAC, lbl_802FDCB0, lbl_802FDCB4, lbl_802FDCB8, lbl_802FDCBC);
    void* thread = __nw__FUl(0x7c);
    if (thread) thread = fn_8015D1F4(thread, OSGetCurrentThread(), 4);
    lbl_802FF260 = thread;
    fn_80120098(lbl_802FDCC4);
    const u32 size = lbl_802FDCA8;
    void* obj = __nw__FUl(0x1c);
    if (obj) fn_80119514(obj, size);
    fn_8011B1C0();
    void* print = fn_8011F290();
    fn_8011FA0C();
    JUTException_create(print);
    NaviJUTFont* font = (NaviJUTFont*)__nw__FUl(0x70);
    if (font) font = fn_80119904(font, lbl_802FDCC0, 0);
    lbl_802FF268 = font;
    lbl_802FF264 = fn_8011AB78(0, 0);
    fn_8011AC24(lbl_802FF264, lbl_802FF268);
    lbl_802FF26C = fn_80123A94(0);
    NaviJUTConsole* console = fn_80122D18(60, 200, 0);
    lbl_802FF270 = console;
    font = lbl_802FF268;
    console->font = font;
    f32 height = (s32)font->getHeight();
    console->fontSizeX = (s32)font->getWidth();
    console->fontSizeY = height;
    if (lbl_802FDCC4[3] < 300) {
        height = lbl_803014A0 * (s32)lbl_802FF268->getHeight();
        f32 width = lbl_803014A4 * (s32)lbl_802FF268->getWidth();
        console = lbl_802FF270;
        console->fontSizeX = width;
        console->fontSizeY = height;
        console = lbl_802FF270;
        console->positionX = 20;
        console->positionY = 25;
    } else {
        height = (s32)lbl_802FF268->getHeight();
        f32 width = (s32)lbl_802FF268->getWidth();
        console = lbl_802FF270;
        console->fontSizeX = width;
        console->fontSizeY = height;
        console = lbl_802FF270;
        console->positionX = 20;
        console->positionY = 50;
    }
    console = lbl_802FF270;
    console->height = 25;
    if (console->height > console->maxLines)
        console->height = console->maxLines;
    lbl_802FF270->isVisible = 0;
    lbl_802FF270->output = NAVI_JUTCONSOLE_OUTPUT_ALL;
    fn_80123EA0(lbl_802FF270);
    fn_80123EB0(lbl_802FF270);
    void* buffer = JKRHeap_alloc(lbl_802FF25C, lbl_802FDCC8, 4);
    fn_8011F094(buffer, lbl_802FDCC8);
}

extern "C" void* fn_80116DC4(void* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(u8**)param_1 = JFWDisplay_vtable;
        if (JUTVideo_sManager != 0) {
            JFWDisplay_waitBlanking((u8*)param_1, 2);
        }
        fn_80120C98();
        fn_80120704();
        *(s32*)((u8*)param_1 + 0x10) = 0;
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern NaviJFWDisplay* JFWDisplay_sManager;
extern "C" void JUTVideo_setRenderMode(void* video, NaviGXRenderModeObj* renderMode);
extern "C" void* JUTXfb_createManager(void* heap, s32 bufferNum);
extern "C" void JFWDisplay_clearEfb_init(u8*);
extern "C" void JUTProcBar_create(void);
extern "C" void JUTProcBar_clear(void);
extern "C" u32 OSGetTick(void);
extern "C" void* __nw__FUl(u32);
// JFWDisplay::createManager: sets the render mode, if one is given, and creates the display manager if there is
// none yet, along with the progress bars and the external framebuffers (bufferNum of them, allocated from heap).
extern "C" NaviJFWDisplay* JFWDisplay_createManager(NaviGXRenderModeObj* renderMode, void* heap, s32 bufferNum, u8 enableAlpha)
{
    if (renderMode) {
        JUTVideo_setRenderMode(JUTVideo_sManager, renderMode);
    }
    if (!JFWDisplay_sManager) {
        NaviJFWDisplay* display = (NaviJFWDisplay*)__nw__FUl(sizeof(NaviJFWDisplay));
        if (display) {
            display->vtable = JFWDisplay_vtable;
            *(s32*)display->clearColor = -1; // TColor's constructor: opaque white
            display->enableAlpha = enableAlpha;
            display->clamp = NAVI_GX_CLAMP_TOP | NAVI_GX_CLAMP_BOTTOM;
            display->clearColor[0] = 0; // transparent black
            display->clearColor[1] = 0;
            display->clearColor[2] = 0;
            display->clearColor[3] = 0;
            display->zClear = NAVI_GX_MAX_Z24;
            display->gamma = NAVI_GX_GM_1_0;
            display->fader = nullptr;
            display->frameRate = 1;
            display->tickRate = 0;
            display->combinationRatio = 0.0f;
            display->unk_0x30 = 0;
            display->unk_0x2C = OSGetTick();
            display->unk_0x34 = 0;
            display->unk_0x38 = 0;
            display->unk_0x3A = 0;
            display->drawDoneMethod = 0;
            JFWDisplay_clearEfb_init((u8*)display);
            JUTProcBar_create();
            JUTProcBar_clear();
            display->xfb = JUTXfb_createManager(heap, bufferNum);
        }
        JFWDisplay_sManager = display;
    }
    return JFWDisplay_sManager;
}

extern "C" void GXCopyDisp(s32, int);
extern "C" s32 GXGetNumXfbLines(u16, f32);
extern "C" f32 GXGetYScaleFactor(u16, u16);
extern "C" void GXSetAlphaUpdate(int);
extern "C" void GXSetCopyClamp(u16);
extern "C" void GXSetCopyClear(s32 *, s32);
extern "C" void GXSetCopyFilter(u8, void *, int, void *);
extern "C" void GXSetDicoloropyDst(u16, s32);
extern "C" void GXSetDicoloropyGamma(u16);
extern "C" void GXSetDicoloropySrc(int, int, u16, u16);
extern "C" void GXSetDicoloropyYScale(f32);
extern "C" void GXSetZMode(int, int, int);
extern "C" void fn_80117F60(u8*);
extern "C" void fn_80117FEC();
extern "C" void fn_8011AC3C(s32);
extern "C" void fn_8011FAFC();
extern "C" void fn_8012092C(void*);
extern "C" void fn_80120DA8(void *);
extern "C" void fn_80123C34(u32);
extern "C" void fn_80168E64(void*, u16, void *, f32, f32, f32, f32, f32, f32);
extern "C" void fn_80168F48(void*);
extern "C" void fn_801CC710();
extern "C" void fn_801DAFF4();
extern "C" void fn_801DB4F8();
extern u8 lbl_80298520[];
extern u8 lbl_80298574[];
extern s32 lbl_802FF2B0;
extern u32 lbl_802FF360;
extern f32 lbl_803014B4;
extern f32 lbl_803014B8;
#pragma opt_common_subs off
#pragma use_lmw_stmw off
extern "C" void fn_801173DC(NaviJFWDisplay* self) {
    void* context[0x36];
    s32 color;
    s32 color3;
    f32 scale;
    f32 scale_2;
    s16 index;
    s32 bufferCount;
    s32 lines;
    s32 lines_2;
    s32 buffer;
    u16 width;
    u16 height3;
    u16 height;
    u16 width3;
    u16 fbWidth;
    u8 *xfb;
    u8 *mode;
    u8 *mode3;
    u8 *filterMode;
    u8 *filterMode_2;
    u8 *renderMode;

    renderMode = *(u8**)((u8*)JUTVideo_sManager + 4);
    fbWidth = *(u16*)(renderMode + 0x4);
    fn_80168E64(context, fbWidth, renderMode, lbl_803014B0, lbl_803014B0, (f32) fbWidth, (f32) *(u16*)(renderMode + 0x6), lbl_803014B4, lbl_803014B8);
    if ((u32) self->fader != 0U) {
        fn_80168F48(context);
        fn_8012092C(self->fader);
    }
    fn_80168F48(context);
    fn_8011AC3C(lbl_802FF2B0);
    if ((u32) lbl_802FF360 != 0U) {
        fn_80168F48(context);
        fn_80123C34(lbl_802FF360);
    }
    fn_80168F48(context);
    fn_80120DA8(lbl_802FF348);
    if (((s32) self->drawDoneMethod != 0) || ((s32) *(s32*)(lbl_802FF340 + 0x10) == 1)) {
        fn_8011FAFC();
    }
    fn_801DAFF4();
    xfb = lbl_802FF340;
    context[0] = lbl_80298574;
    context[0] = lbl_80298520;
    bufferCount = *(s32*)(xfb + 0x10);
    switch (bufferCount) {
    case 2:
        break;
    case 1:
        if ((s16) *(s16*)(xfb + 0x14) >= 0) {
            mode = *(u8**)((u8*)JUTVideo_sManager + 4);
            height = *(u16*)(mode + 0x6);
            width = *(u16*)(mode + 0x4);
            scale = GXGetYScaleFactor(height, *(u16*)(mode + 0x8));
            lines = GXGetNumXfbLines(height, scale);
            color = *(s32*)self->clearColor;
            GXSetCopyClear(&color, self->zClear);
            GXSetDicoloropySrc(0, 0, width, height);
            GXSetDicoloropyDst(width, lines);
            GXSetDicoloropyYScale(scale);
            fn_801CC710();
            filterMode = *(u8**)((u8*)JUTVideo_sManager + 4);
            GXSetCopyFilter(*(u8*)(filterMode + 0x19), filterMode + 0x1A, 1, filterMode + 0x32);
            GXSetCopyClamp(self->clamp);
            GXSetDicoloropyGamma(self->gamma);
            GXSetZMode(1, 3, 1);
            if ((u8) self->enableAlpha != 0) {
                GXSetAlphaUpdate(1);
            }
            fn_80117FEC();
            fn_801DAFF4();
            *(s16*)(xfb + 0x16) = (s16) *(s16*)(xfb + 0x14);
        }
        break;
    case 3:
        if ((s16) *(s16*)(xfb + 0x14) >= 0) {
            mode3 = *(u8**)((u8*)JUTVideo_sManager + 4);
            height3 = *(u16*)(mode3 + 0x6);
            width3 = *(u16*)(mode3 + 0x4);
            scale_2 = GXGetYScaleFactor(height3, *(u16*)(mode3 + 0x8));
            lines_2 = GXGetNumXfbLines(height3, scale_2);
            color3 = *(s32*)self->clearColor;
            GXSetCopyClear(&color3, self->zClear);
            GXSetDicoloropySrc(0, 0, width3, height3);
            GXSetDicoloropyDst(width3, lines_2);
            GXSetDicoloropyYScale(scale_2);
            fn_801CC710();
            filterMode_2 = *(u8**)((u8*)JUTVideo_sManager + 4);
            GXSetCopyFilter(*(u8*)(filterMode_2 + 0x19), filterMode_2 + 0x1A, 1, filterMode_2 + 0x32);
            GXSetCopyClamp(self->clamp);
            GXSetDicoloropyGamma(self->gamma);
            GXSetZMode(1, 3, 1);
            if ((u8) self->enableAlpha != 0) {
                GXSetAlphaUpdate(1);
            }
            index = *(s16*)(xfb + 0x14);
            if (index >= 0) {
                buffer = *(s32*)(xfb + (index * 4));
            } else {
                buffer = 0;
            }
            GXCopyDisp(buffer, 1);
            fn_801DB4F8();
        }
        break;
    }
    lbl_802FF348->mCpu.start(255, 129, 30);
    fn_80117F60((u8*)self);
}
#pragma use_lmw_stmw reset
#pragma opt_common_subs reset
extern "C" void fn_80117724(NaviJFWDisplay* self) {
    lbl_802FF348->mCpu.end();
    lbl_802FF348->mGpWait.start(255, 129, 30);
    switch (*(s32*)(lbl_802FF340 + 0x10)) {
    case 1:
        break;
    case 2:
        fn_80117FEC();
        fn_801DAFF4();
        break;
    case 3:
        fn_80117FEC();
        fn_801DAFF4();
        break;
    default:
        break;
    }
    lbl_802FF348->mGpWait.end();
    lbl_802FF348->mGp.end();

    if (!lbl_802FF280) {
        lbl_802FF27C = fn_801CC930();
        lbl_802FF280 = 1;
    }
    u32 retrace_cnt = fn_801CC930();
    lbl_802FF348->mCostFrame = retrace_cnt - lbl_802FF27C;
    lbl_802FF27C = retrace_cnt;
}

extern "C" void JFWDisplay_waitBlanking(u8* param_1, s32 param_2)
{
    while (param_2-- > 0) {
        JFWDisplay_waitForTick(*(void**)(param_1 + 0x20), *(u16*)(param_1 + 0x1c));
    }
}

extern "C" void JFWDisplay_threadSleep(void*, u64);
extern "C" s64 OSGetTime(void);
extern "C" u32 fn_801CC930(void);
extern "C" int fn_801BDEE4(void*, u32*, int);
extern s64 JFWDisplay_nextTick;
extern s8 JFWDisplay_nextTickInit;
extern u32 JFWDisplay_nextCount;
extern s8 JFWDisplay_nextCountInit;
// Waits until the next frame is due: `tickRate` OS ticks after the previous one or, when it is 0,
// `frameRate` retraces after it (at least one).
extern "C" void JFWDisplay_waitForTick(void* tickRate, u16 frameRate)
{
    if (tickRate) {
        if (!JFWDisplay_nextTickInit) {
            JFWDisplay_nextTick = OSGetTime();
            JFWDisplay_nextTickInit = 1;
        }
        s64 now = OSGetTime();
        while (now < JFWDisplay_nextTick) {
            JFWDisplay_threadSleep(JFWDisplay_sManager, JFWDisplay_nextTick - now);
            now = OSGetTime();
        }
        JFWDisplay_nextTick = now + (u32)tickRate;
    } else {
        if (!JFWDisplay_nextCountInit) {
            JFWDisplay_nextCount = fn_801CC930();
            JFWDisplay_nextCountInit = 1;
        }
        u32 interval = 1;
        if (frameRate) interval = frameRate;
        u32 retraceCount;
        do {
            if (!fn_801BDEE4(((NaviJUTVideo*)JUTVideo_sManager)->messageQueue, &retraceCount, NAVI_OS_MESSAGE_BLOCK)) {
                retraceCount = 0;
            }
        } while ((s32)(retraceCount - JFWDisplay_nextCount) < 0);
        JFWDisplay_nextCount = retraceCount + interval;
    }
}

extern "C" void fn_80117A2C(u8* param_1)
{
    fn_80166FC4(lbl_802C5F84, param_1 + 0x2c);
    fn_801C0EEC(*(u32*)(param_1 + 0x28));
}

extern "C" void fn_80117A2C(u8* param_1);
extern "C" void JFWDisplay_threadSleep(void* param_1, u64 param_3)
{
    u8 alarm[44];
    u8 buf[44];
    u8* ptr;
    u32 local_30;
    u32 level;

    fn_80166B58(buf, alarm);
    OSCreateAlarm(alarm);
    local_30 = fn_801C027C();
    level = OSDisableInterrupts();
    JSUPtrList_append(lbl_802C5F84, buf);
    OSSetAlarm(alarm, param_3, (void (*)(void*, void*))fn_80117A2C);
    fn_801C1174(local_30);
    OSRestoreInterrupts(level);
    ptr = buf;
    if (ptr != 0) {
        fn_80166B70(ptr, 0);
    }
}

extern "C" void JFWDisplay_clearEfb_init(u8* self)
{
    fn_801DCFB8(lbl_802C5F90, lbl_8028FF00, 4, 4, 0x16, 1, 1, 0);
    fn_801DD24C(lbl_802C5F90, 0, 0, 0, 0, 0, lbl_803014B0, lbl_803014B0, lbl_803014B0);
}

extern "C" void fn_80117BE0(void* param_1, s32 param_2, s32 param_3, u16 param_4, u16 param_5, u32* param_6);
extern "C" void fn_80120C98(void);
extern "C" void fn_80120704(void);
extern "C" void fn_8015AB1C(void* param_1);
extern void* JUTVideo_sManager;
extern s32 lbl_802FF330;
extern u8 JFWDisplay_vtable[];
extern "C" void JFWDisplay_waitBlanking(u8* param_1, s32 param_2);
extern "C" void fn_80117B9C(void* param_1, u32* param_2)
{
    s32 local[1];
    local[0] = *param_2;
    u8* p = *(u8**)((u8*)JUTVideo_sManager + 4);
    fn_80117BE0(param_1, 0, 0, *(u16*)(p + 4), *(u16*)(p + 6), (u32*)local);
}

#pragma use_lmw_stmw off
extern "C" void GXBegin(int, int, int);
extern "C" void GXClearVtxDesc();
extern "C" void GXLoadPosMtxImm(void*, int);
extern "C" void GXLoadTexObj(void*, int);
extern "C" void GXSetAlphaCompare(int, int, int, int, int);
extern "C" void GXSetBlendMode(int, int, int, int);
extern "C" void GXSetChanCtrl(int, int, int, int, int, int, int);
extern "C" void GXSetCullMode(int);
extern "C" void GXSetCurrentMtx(int);
extern "C" void GXSetDstAlpha(int, int);
extern "C" void GXSetNumChans(int);
extern "C" void GXSetNumTevStages(int);
extern "C" void GXSetNumTexGens(int);
extern "C" void GXSetScissor(int, int, u16, u16);
extern "C" void GXSetTevAlphaIn(int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void GXSetTevColor(int, u32 *);
extern "C" void GXSetTevColorIn(int, int, int, int, int);
extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevOrder(int, int, int, int);
extern "C" void GXSetTexCoordGen2(int, int, int, int, int, int);
extern "C" void GXSetViewport(f32, f32, f32, f32, f32, f32);
extern "C" void GXSetZCompLoc(int);
extern "C" void GXSetZTexture(int, int, int);
extern "C" void fn_801C6830(void*, f32, f32, f32, f32, f32, f32);
extern "C" void fn_801D9F18(int, int);
extern "C" void fn_801DA39C(int, int, int, int, int);
extern "C" void fn_801DF12C(void*, int);
extern "C" void fn_80117BE0(void* display, s32 x, s32 y, u16 width, u16 height, u32* color) {
    extern char lbl_8028FEC0[];
    f32 projection[4][4];
    u32 clearColor;
    s16 right;
    s16 bottom;
    u16 fbWidth;
    u16 efbHeight;
    u8 *mode;

    mode = *(u8**)((u8*)JUTVideo_sManager + 4);
    fbWidth = *(u16*)(mode + 4);
    efbHeight = *(u16*)(mode + 6);
    fn_801C6830(projection, lbl_803014B0, (f32) efbHeight, lbl_803014B0, (f32) fbWidth, lbl_803014B0, lbl_803014B8);
    fn_801DF12C(projection, 1);
    GXSetViewport(lbl_803014B0, lbl_803014B0, (f32) fbWidth, (f32) efbHeight, lbl_803014B0, lbl_803014B8);
    GXSetScissor(0, 0, fbWidth, efbHeight);
    GXLoadPosMtxImm(&lbl_8028FEC0, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    fn_801D9F18(0xD, 1);
    fn_801DA39C(0, 9, 0, 2, 0);
    fn_801DA39C(0, 0xD, 1, 0, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXLoadTexObj(&lbl_802C5F90, 0);
    GXSetNumTevStages(1);
    clearColor = *color;
    GXSetTevColor(1, &clearColor);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 2);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 1);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetZTexture(2, 0x16, 0);
    GXSetZCompLoc(0);
    GXSetBlendMode(0, 0, 0, 5);
    if ((u8) ((NaviJFWDisplay*)display)->enableAlpha != 0) {
        GXSetAlphaUpdate(1);
        GXSetDstAlpha(1, 0);
    }
    GXSetZMode(1, 7, 1);
    GXSetCullMode(2);
    GXBegin(0x80, 0, 4);
    *(volatile s16*)0xCC008000 = x;
    right = x + width;
    bottom = y + height;
    *(volatile s16*)0xCC008000 = y;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile s16*)0xCC008000 = right;
    *(volatile s16*)0xCC008000 = y;
    *(volatile u8*)0xCC008000 = 1;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile s16*)0xCC008000 = right;
    *(volatile s16*)0xCC008000 = bottom;
    *(volatile u8*)0xCC008000 = 1;
    *(volatile u8*)0xCC008000 = 1;
    *(volatile s16*)0xCC008000 = x;
    *(volatile s16*)0xCC008000 = bottom;
    *(volatile u8*)0xCC008000 = 0;
    *(volatile u8*)0xCC008000 = 1;
    GXSetZTexture(0, 0x16, 0);
    GXSetZCompLoc(1);
    if ((u8) ((NaviJFWDisplay*)display)->enableAlpha != 0) {
        GXSetDstAlpha(0, 0);
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_80117F60(u8* param_1)
{
    s32 step = lbl_802FF330;
    s32 pos = step;
    u32 period = *(u32*)(param_1 + 0x30);
    s32 lim = period * 2;
    while (pos < lim) {
        pos += step;
    }
    s32 x = (pos - lim) - *(s32*)(param_1 + 0x34);
    if (x < 0) {
        x += step;
    }
    *(f32*)(param_1 + 0x28) = (f32)(f64)x / (f32)(f64)period;
    if (*(f32*)(param_1 + 0x28) > 1.0f) {
        *(f32*)(param_1 + 0x28) = 1.0f;
    }
}

extern "C" void fn_801180DC(void);
extern "C" void fn_801DB478(void);
extern "C" void fn_801BB7E0(void* a);
extern "C" u64 fn_801E17C8(f64 x);
extern f64 lbl_803014C0;
extern f64 lbl_803014D0;
extern "C" void fn_80117FEC(void) {
    u8 alarm[44];
    u8 buf[20];
    u8* obj = buf;
    u32 level;
    fn_80166B58(obj, alarm);
    level = OSDisableInterrupts();
    OSCreateAlarm(alarm);
    JSUPtrList_append(lbl_802C5F84, obj);
    OSRestoreInterrupts(level);
    f64 t = (f64)(*(u32*)0x800000F8 >> 2) - lbl_803014C0;
    OSSetAlarm(alarm, fn_801E17C8(lbl_803014D0 * t), (void (*)(void*, void*))fn_801180DC);
    fn_801DB478();
    level = OSDisableInterrupts();
    fn_801BB7E0(alarm);
    fn_80166FC4(lbl_802C5F84, obj);
    OSRestoreInterrupts(level);
    if (obj != nullptr) {
        fn_80166B70(obj, 0);
    }
}

extern "C" void fn_801180DC(void)
{
    fn_80118104();
    fn_801DB1BC();
    fn_801DB3E0();
}

extern "C" void GXReadXfRasMetric(u32*, u32*, u32*, u32*);
extern "C" void fn_801D9BF8(u8*, u8*, u8*, u8*, u8*);
extern "C" void OSReport(const char*, ...);
extern char lbl_8028FEC0[];
#pragma use_lmw_stmw off
extern "C" void fn_80118104(void) {
    u32 base = (u32)lbl_8028FEC0;
    u32 xfTop0, xfBot0, suRdy0, r0Rdy0;
    u32 xfTop1, xfBot1, suRdy1, r0Rdy1;
    u32 xfTopD, xfBotD, suRdyD, r0RdyD;
    u8 readIdle, cmdIdle, junk;

    GXReadXfRasMetric(&xfBot0, &xfTop0, &r0Rdy0, &suRdy0);
    GXReadXfRasMetric(&xfBot1, &xfTop1, &r0Rdy1, &suRdy1);

    xfTopD = (xfTop1 - xfTop0) == 0;
    xfBotD = (xfBot1 - xfBot0) == 0;
    suRdyD = (suRdy1 - suRdy0) > 0;
    r0RdyD = (r0Rdy1 - r0Rdy0) > 0;

    fn_801D9BF8(&junk, &junk, &readIdle, &cmdIdle, &junk);
    OSReport((const char*)(base + 0x80), readIdle, cmdIdle, xfTopD, xfBotD, suRdyD, r0RdyD);

    if (!xfBotD && suRdyD)
        OSReport((const char*)(base + 0x9c));
    else if (!xfTopD && xfBotD && suRdyD)
        OSReport((const char*)(base + 0xbc));
    else if (!cmdIdle && xfTopD && xfBotD && suRdyD)
        OSReport((const char*)(base + 0xe4));
    else if (readIdle && cmdIdle && xfTopD && xfBotD && suRdyD && r0RdyD)
        OSReport((const char*)(base + 0x10c));
    else
        OSReport((const char*)(base + 0x13c));
}
#pragma use_lmw_stmw reset
