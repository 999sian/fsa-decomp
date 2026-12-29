#include "types.h"
#include "Navi/d_backMode.h"
#include "Navi/d_backMode.h"
#include "Navi/d_pad.h"
struct VObj_800C8D90 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8);
};

struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8010abb0-0x8010cb9c (30 functions). split_file divides it into the game's real files.

extern void* lbl_8028EAF8[];
extern u8 g_naviBackModeHIO[];
extern u8 g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void*, s8 = 0);
struct VObj_800EF6D0A {
 virtual void v0(s32 x);
};

struct VObj_800EF6D0B {
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
};

extern "C" s32 NaviBackMode_crossFadeMessage(void* p, s16 a, u8 b, s32 c);
extern "C" void fn_8010C1F0(u8* p);
extern "C" void fn_8010C18C(u8* param_1);
extern "C" s32 fn_80020384(void* p, s32 a);
extern "C" void dNavi_startStreamVoice(s32 a);
struct VObj_8010C1F0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8);
};
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_8030127C;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
struct NaviState_8010ABB0;
typedef void (NaviState_8010ABB0::*NaviStateFn_8010ABB0)();
extern NaviStateFn_8010ABB0 lbl_8028EA24[];
extern "C" s32 dNavi_getPlayingVoice(void* p);
extern void* JFWDisplay_sManager;
extern f32 lbl_80301280;
extern f32 lbl_80301284;
extern "C" void fn_801E10DC(void);
struct VObj_8010BD04 {
    virtual void v0();
    virtual void v1();
    virtual void v2(u8);
};
struct VObj_8010B5B4 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32, f32);
    virtual void v3();
    virtual void v4(f32, f32);
};
extern "C" s32 NaviBackMode_slideTextWindow(u8* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 start, f32 end);
extern "C" s32 NaviBackMode_fadeMask(u8* self, s16 frame, u8 duration, s32 curve, s32 fade);
extern "C" s32 fn_8010C488(u8* p, s32 i, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern char lbl_8028E970[];
extern char lbl_802FDBA8[4], lbl_802FDBAC[4];
extern void* g_naviBackModeArchive;
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* __nw__FUl(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void NaviBackMode_initPanes(u8*);
extern "C" void NaviBackMode_resetSlide(u8*);
extern "C" void NaviBackMode_resetResult(u8*);
// Sets up the screen that asks whether to return to the mode select: registers its tuning values with the HIO debug
// tool, creates the layout from mode.blo, looks up its panes and puts them where they slide in from. The screen then
// idles until its owner opens it.
extern "C" void NaviBackMode_create(u8* self) {
    static char name[] = "\x83\x82\x81\x5b\x83\x68\x91\x49\x91\xf0\x82\xd6\x96\xdf\x82\xe9\x89\xe6\x96\xca"; // "Return to mode select screen" in Japanese (Shift JIS)
    static char file[] = "d_backMode.cpp";
    static char check[] = "mBmode.screen != 0";
    static char layout[] = "mode.blo";
    NaviBackMode* backMode = (NaviBackMode*)self;
    NaviBackModeHIO* hio = (NaviBackModeHIO*)g_naviBackModeHIO;
    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, name, hio);
    }
    ((NaviBackModeHIO*)g_naviBackModeHIO)->useCount++;
    backMode->archive = g_naviBackModeArchive;
    void* screen = __nw__FUl(NAVI_BACK_MODE_J2D_SCREEN_SIZE);
    if (screen) screen = J2DScreen_ctor(screen);
    backMode->screen = screen;
    if (!backMode->screen) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 144, lbl_802FDBA8, check);
        OSPanic(file, 144, lbl_802FDBAC);
    }
    J2DScreen_setPriority(backMode->screen, layout, NAVI_BACK_MODE_SCREEN_FLAGS, backMode->archive);
    NaviBackMode_initPanes(self);
    NaviBackMode_resetSlide(self);
    NaviBackMode_resetResult(self);
    backMode->state = NAVI_BACK_MODE_STATE_IDLE;
}

extern "C" void NaviBackMode_resetSlide(u8* p) {
    f32 zero = lbl_8030127C;
    *(s16*)(p + 0x98) = 0;
    NaviBackMode_slideTextWindow(p, *(s16*)(p + 0x98), g_naviBackModeHIO[0xd], 0, 0, *(f32*)(g_naviBackModeHIO + 0x10), zero);
    NaviBackMode_fadeMask(p, *(s16*)(p + 0x98), g_naviBackModeHIO[0xc], 0, 0);
    for (s32 i = 0; i < 2; i++) {
        fn_8010C488(p, i, *(s16*)(p + 0x98), g_naviBackModeHIO[0x1c], 0, 0, *(f32*)(g_naviBackModeHIO + 0x18), lbl_8030127C);
    }
    *(f32*)(p + 0x90) = lbl_8030127C;
    *(f32*)(p + 0x94) = lbl_8030127C;
}

extern "C" void fn_8010B5B4(u8* param_1) {
    f32 a = lbl_80301280;
    *(f32*)(param_1 + 0x90) = a;
    f32 b = lbl_80301284;
    *(f32*)(param_1 + 0x94) = b;
    (*(VObj_8010B5B4**)(param_1 + 0x14))->v2(*(f32*)(param_1 + 0x18) + *(f32*)(param_1 + 0x90), *(f32*)(param_1 + 0x1c));
    (*(VObj_8010B5B4**)(param_1 + 0x20))->v2(*(f32*)(param_1 + 0x24), *(f32*)(param_1 + 0x28) + *(f32*)(param_1 + 0x94));
}

extern "C" void NaviBackMode_resetResult(u8* p) {
    *(u8*)(*(u8**)(p + 0x70) + 0xb0) = 0;
    p[0x9d] = 0;
    p[0x9c] = 0;
}

extern "C" void fn_8010B64C(u8* p) {
    f32 zero = lbl_8030127C;
    *(s16*)(p + 0x98) = 0;
    NaviBackMode_slideTextWindow(p, *(s16*)(p + 0x98), g_naviBackModeHIO[0xd], 0, 0, *(f32*)(g_naviBackModeHIO + 0x10), zero);
    NaviBackMode_fadeMask(p, *(s16*)(p + 0x98), g_naviBackModeHIO[0xc], 0, 0);
    for (s32 i = 0; i < 2; i++) {
        fn_8010C488(p, i, *(s16*)(p + 0x98), g_naviBackModeHIO[0x1c], 0, 0, *(f32*)(g_naviBackModeHIO + 0x18), lbl_8030127C);
    }
    zero = lbl_8030127C;
    *(f32*)(p + 0x90) = zero;
    *(f32*)(p + 0x94) = zero;
    *(u8*)(*(u8**)(p + 0x70) + 0xb0) = 0;
    *(u8*)(p + 0x9d) = 0;
    *(u8*)(p + 0x9c) = 0;
    *(u8*)(p + 0x9a) = 8;
}

extern "C" void dNavi_startSe(s32, s32);
#pragma use_lmw_stmw off
extern "C" s32 fn_8010B734(u8* self) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    s32 finished = 0;
    s32 answersDone[NAVI_BACK_MODE_ANSWER_NUM];
    if (backMode->frame == 0) {
        backMode->unk_0x20->visible = TRUE;
        backMode->textWindowPane->visible = TRUE;
        backMode->answerPanes[0]->visible = TRUE;
        backMode->answerPanes[1]->visible = TRUE;
        backMode->wipePane->visible = TRUE;
        backMode->maskPane->visible = TRUE;
        dNavi_startSe(0x9a, 0);
    }
    s32 windowDone = NaviBackMode_slideTextWindow(self, backMode->frame, ((NaviBackModeHIO*)g_naviBackModeHIO)->textWindowSlideFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN,
                                                  ((NaviBackModeHIO*)g_naviBackModeHIO)->textWindowOffsetX, 0.0f);
    s32 maskDone = NaviBackMode_fadeMask(self, backMode->frame, ((NaviBackModeHIO*)g_naviBackModeHIO)->maskFadeFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN);
    for (s32 i = 0; i < NAVI_BACK_MODE_ANSWER_NUM; i++) {
        answersDone[i] = fn_8010C488(self, i, backMode->frame - ((NaviBackModeHIO*)g_naviBackModeHIO)->unk_0x1D * i, ((NaviBackModeHIO*)g_naviBackModeHIO)->answerSlideFrames,
                                     NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, ((NaviBackModeHIO*)g_naviBackModeHIO)->answerOffsetY, 0.0f);
    }
    backMode->frame++;
    if (windowDone == 1 && answersDone[0] == 1 && answersDone[1] == 1 && maskDone == 1) {
        backMode->frame = 0;
        backMode->answer = NAVI_BACK_MODE_ANSWER_NO;
        fn_8010C1F0(self);
        fn_8010C18C(self);
        backMode->cursorPane->visible = TRUE;
        backMode->buttonIconState = 2;
        backMode->state = NAVI_BACK_MODE_STATE_SELECT;
        finished = 1;
    }
    return finished;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_8010B8D4(u8* self) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    s32 finished = 0;
    s32 answersDone[NAVI_BACK_MODE_ANSWER_NUM];
    if (backMode->frame == 0) {
        dNavi_startSe(0x9c, 0);
    }
    s32 windowDone = NaviBackMode_slideTextWindow(self, backMode->frame, ((NaviBackModeHIO*)g_naviBackModeHIO)->textWindowSlideFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT,
                                                  0.0f, ((NaviBackModeHIO*)g_naviBackModeHIO)->textWindowOffsetX);
    s32 maskDone = NaviBackMode_fadeMask(self, backMode->frame, ((NaviBackModeHIO*)g_naviBackModeHIO)->maskFadeFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT);
    for (s32 i = 0; i < NAVI_BACK_MODE_ANSWER_NUM; i++) {
        answersDone[i] = fn_8010C488(self, i, backMode->frame - ((NaviBackModeHIO*)g_naviBackModeHIO)->unk_0x1D * i, ((NaviBackModeHIO*)g_naviBackModeHIO)->answerSlideFrames,
                                     NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT, 0.0f, ((NaviBackModeHIO*)g_naviBackModeHIO)->answerOffsetY);
    }
    backMode->frame++;
    if (windowDone == 1 && answersDone[0] == 1 && answersDone[1] == 1 && maskDone == 1) {
        backMode->frame = 0;
        backMode->unk_0x90 = 0.0f;
        backMode->unk_0x94 = 0.0f;
        backMode->unk_0x14->move(backMode->unk_0x18 + backMode->unk_0x90, backMode->unk_0x1C);
        backMode->unk_0x20->move(backMode->unk_0x24, backMode->unk_0x28 + backMode->unk_0x94);
        backMode->unk_0x20->visible = FALSE;
        backMode->textWindowPane->visible = FALSE;
        backMode->answerPanes[0]->visible = FALSE;
        backMode->answerPanes[1]->visible = FALSE;
        backMode->wipePane->visible = FALSE;
        backMode->maskPane->visible = FALSE;
        backMode->result = NAVI_BACK_MODE_RESULT_NONE;
        backMode->state = NAVI_BACK_MODE_STATE_IDLE;
        finished = 1;
    }
    return finished;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

extern "C" void fn_8010BAA0(NaviState_8010ABB0* p) {
    ((u8*)p)[0x9d] = 0;
    (p->*lbl_8028EA24[((u8*)p)[0x9a]])();
}

extern u8 g_naviPads[];
extern u8 lbl_802BB0FC[];
extern "C" s32 fn_80025DE4(void);
extern "C" void fn_8010C23C(u8* p);
#pragma use_lmw_stmw off
extern "C" void fn_8010BAE0(u8* self) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    int i;
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xEC]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
        if (*(s32*)(lbl_802BB0FC + 0x44) == 1 && ((1 << i) & fn_80025DE4())) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        backMode->cursorPane->visible = FALSE;
        if (backMode->answer == NAVI_BACK_MODE_ANSWER_YES) {
            backMode->buttonIconState = 1;
            dNavi_startSe(0xaa, 0);
            if ((u8)lbl_802B7CA0[0x141a] != 0 && (u8)lbl_802B7CA0[0x141c] == 0) {
                backMode->state = NAVI_BACK_MODE_STATE_CONFIRM_OPEN;
            } else {
                dNavi_startStreamVoice(6);
                *(u32*)(lbl_802BB0FC + 0xf8) |= 0x20000000;
                backMode->result = NAVI_BACK_MODE_RESULT_YES;
                backMode->state = NAVI_BACK_MODE_STATE_YES;
            }
        } else {
            backMode->buttonIconState = 3;
            dNavi_startStreamVoice(7);
            dNavi_startSe(0xa8, 0);
            backMode->state = NAVI_BACK_MODE_STATE_NO;
        }
    } else if (left) {
        if (backMode->answer != 0) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(3);
            backMode->answer--;
            fn_8010C18C(self);
            fn_8010C1F0(self);
        }
    } else if (right) {
        if (backMode->answer != 1) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(4);
            backMode->answer++;
            fn_8010C18C(self);
            fn_8010C1F0(self);
        }
    }
    fn_8010C23C(self);
}
#pragma use_lmw_stmw reset

extern "C" void fn_8010BD04(u8* param_1) {
    if (dNavi_getPlayingVoice(param_1) == 0) {
        param_1[0x9b] = 0x3c;
        u8 v = param_1[0x9b];
        VObj_8010BD04* obj = *(VObj_8010BD04**)((u8*)JFWDisplay_sManager + 4);
        if (obj != nullptr) {
            obj->v2(v);
        }
        param_1[0x9a] = 2;
    }
}

extern "C" void fn_8010BD6C(u8* param_1) {
    if (param_1[0x9b] != 0) {
        param_1[0x9b]--;
        return;
    }
    param_1[0x9a] = 3;
}

extern "C" void fn_8010BD90(u8* param_1) {
    s32 r = fn_80020384((char*)lbl_802B7CA0 + 0x1388, 0);
    if (r == 1) {
        param_1[0x9a] = 8;
    }
}

extern "C" void fn_8010BDDC(u8* param_1) {
    if (dNavi_getPlayingVoice(param_1) == 0) {
        param_1[0x9c] = 1;
        param_1[0x9a] = 8;
    }
}

extern "C" void fn_8010BE20(u8* param_1) {
    s32 iVar1 = NaviBackMode_crossFadeMessage(param_1, *(s16*)(param_1 + 0x98), g_naviBackModeHIO[0x14], 0);
    (*(s16*)(param_1 + 0x98))++;
    if (iVar1 == 1) {
        *(s16*)(param_1 + 0x98) = 0;
        param_1[0x50] ^= 1;
        param_1[0x7c] = 1;
        fn_8010C1F0(param_1);
        fn_8010C18C(param_1);
        dNavi_startStreamVoice(0x5c);
        (*(u8**)(param_1 + 0x70))[0xb0] = 1;
        param_1[0x9d] = 2;
        param_1[0x9a] = 6;
    }
}

extern "C" void fn_8010C23C(u8*);
extern "C" void fn_8010BEC4(NaviBackMode* mode) {
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xEC]) { // NaviPlayInfo::connectedPlayerMask
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
        }
    }

    if (decide) {
        mode->cursorPane->visible = FALSE;
        mode->buttonIconState = 1;
        if (mode->answer == NAVI_BACK_MODE_ANSWER_YES) {
            dNavi_startSe(0xaa, 0);
            dNavi_startStreamVoice(6);
            *(u32*)(lbl_802BB0FC + 0xf8) |= 0x20000000;
            mode->result = NAVI_BACK_MODE_RESULT_YES;
            mode->state = NAVI_BACK_MODE_STATE_YES;
        } else {
            dNavi_startSe(0xa8, 0);
            mode->state = NAVI_BACK_MODE_STATE_CONFIRM_CLOSE;
        }
    } else if (left) {
        if (mode->answer != 0) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(3);
            --mode->answer;
            fn_8010C18C((u8*)mode);
            fn_8010C1F0((u8*)mode);
        }
    } else if (right) {
        if (mode->answer != 1) {
            dNavi_startSe(0xae, 0);
            dNavi_startStreamVoice(4);
            ++mode->answer;
            fn_8010C18C((u8*)mode);
            fn_8010C1F0((u8*)mode);
        }
    }
    fn_8010C23C((u8*)mode);
}

extern "C" void fn_8010C0EC(u8* param_1) {
    s32 iVar1 = NaviBackMode_crossFadeMessage(param_1, *(s16*)(param_1 + 0x98), g_naviBackModeHIO[0x14], 0);
    (*(s16*)(param_1 + 0x98))++;
    if (iVar1 == 1) {
        *(s16*)(param_1 + 0x98) = 0;
        param_1[0x50] ^= 1;
        param_1[0x7c] = 1;
        fn_8010C1F0(param_1);
        fn_8010C18C(param_1);
        (*(u8**)(param_1 + 0x70))[0xb0] = 1;
        param_1[0x9d] = 2;
        param_1[0x9a] = 0;
    }
}

extern "C" void fn_8010C188(void) {}

extern "C" void fn_8010C18C(u8* param_1) {
    f32 off = 0.5f * param_1[0x7c];
    (*(VObj_800C8D90**)(param_1 + 0x70))->v2(*(f32*)(param_1 + 0x74) + off, *(f32*)(param_1 + 0x78));
}

extern "C" void fn_8010C1F0(u8* p) {
    p[0x7d] = 0;
    p[0x7e] = 1;
    (*(VObj_8010C1F0**)(p + 0x70))->v7(g_naviBackModeHIO[0x1f]);
}

extern f32 lbl_80301298;
extern "C" f32 NaviBackMode_calcRate(u8* self, s32 duration, s32 frame, s32 curve);
extern f64 lbl_803012A0;
extern "C" void fn_8010C23C(u8* p) {
    f32 f = lbl_80301298 - NaviBackMode_calcRate(p, g_naviBackModeHIO[0x1e], p[0x7d], 0);
    if (p[0x7e] != 0) {
        s32 d = g_naviBackModeHIO[0x1f] - g_naviBackModeHIO[0x20];
        u8 v = (u8)(g_naviBackModeHIO[0x20] + (u32)(f * (f32)d));
        (*(VObj_8010C1F0**)(p + 0x70))->v7(v);
    }
    if (p[0x7d] == 0) {
        p[0x7d] = g_naviBackModeHIO[0x1e];
        p[0x7e] ^= 1;
    } else {
        p[0x7d]--;
    }
}

// Puts the text window where it is at the given frame of a horizontal slide between two offsets from its place in the
// layout, and fades it and the shown message in or out (NaviPonFade) at the same rate. curve is a NaviPonCurve.
// Returns 1 once the slide is over, 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviBackMode_slideTextWindow(u8* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetX, f32 endOffsetX) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = NaviBackMode_calcRate(self, duration, frame, curve);
    f32 moved = rate * (endOffsetX - startOffsetX);
    f32 offsetX = startOffsetX + moved;
    backMode->textWindowPane->move(backMode->textWindowX + offsetX, backMode->textWindowY);
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80301298 - rate; // 1.0f - rate
        }
        backMode->textWindowPane->setAlpha((s32)(backMode->textWindowAlpha * rate));
        backMode->messagePanes[backMode->messageSide]->setAlpha((s32)(backMode->messageAlphas[backMode->messageSide] * rate));
    }
    return 0;
}

// Fades the mask and wipe panes in or out (NaviPonFade) to the given frame of a fade that lasts frameNum frames.
// curve is a NaviPonCurve. Returns 1 once the fade is over, 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviBackMode_fadeMask(u8* self, s16 frame, u8 frameNum, s32 curve, s32 fade) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviBackMode_calcRate(self, frameNum, frame, curve);
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) {
            rate = lbl_80301298 - rate; // 1.0f - rate
        }
        backMode->maskPane->setAlpha((s32)(backMode->maskAlpha * rate));
        backMode->wipePane->setAlpha((s32)(backMode->wipeAlpha * rate));
    }
    return 0;
}

// Fades the message pane that is shown out and the other one in, to the given frame of a cross-fade that lasts
// frameNum frames. curve is a NaviPonCurve. Returns 1 once the cross-fade is over, when the caller switches
// messageSide, and 0 while it runs or before it starts (frame < 0).
extern "C" s32 NaviBackMode_crossFadeMessage(void* self, s16 frame, u8 frameNum, s32 curve) {
    NaviBackMode* backMode = (NaviBackMode*)self;
    if (frame < 0) {
        return 0;
    }
    if (frame > frameNum) {
        return 1;
    }
    f32 rate = NaviBackMode_calcRate((u8*)backMode, frameNum, frame, curve);
    s32 nextSide = backMode->messageSide ^ 1;
    f32 nextAlpha = backMode->messageAlphas[nextSide];
    backMode->messagePanes[nextSide]->setAlpha((s32)(nextAlpha * rate));
    s32 shownSide = backMode->messageSide;
    backMode->messagePanes[shownSide]->setAlpha((s32)(backMode->messageAlphas[shownSide] * (lbl_80301298 - rate))); // 1.0f - rate
    return 0;
}

extern "C" void fn_8010C7F4(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_8010C830(u8* p) {
    VObj_800EF6D0A* a = *(VObj_800EF6D0A**)(p + 0xc);
    if (a != nullptr) {
        a->v0(1);
    }
    (*(VObj_800EF6D0B**)(p + 4))->v7();
    s8 idx = *(s8*)(g_naviBackModeHIO + 4);
    if (idx >= 0) {
        if (--*(s32*)(g_naviBackModeHIO + 8) == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, idx);
            *(s8*)(g_naviBackModeHIO + 4) = -1;
        }
    }
}

extern "C" void fn_8010CAF0(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_8030127C;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_8010CB54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028EAF8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
