#include "types.h"
#include "Navi/d_menuStart.h"
#include "Navi/d_pad.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800f2cd4-0x800f4a54 (24 functions). split_file divides it into the game's real files.

extern void* lbl_8028C5D0[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80301198;
extern f32 lbl_8030119C;
extern u8 g_naviMenuStartHIO[];

struct VObj_800F4328 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32 x, f32 y);
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7(u8 mode);
};
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" int dNavi_getPlayingVoice(void);
extern "C" void fn_8002F9B4(void);
extern "C" int J2DTextBox_getStringPtr(void* self);
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern "C" s32 NaviMenuStart_slideWindow(u8* p, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 NaviMenuStart_moveAnswerPane(u8* p, s32 i, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern u8 g_naviMenuStartHIO[];
struct NaviState_800F3D84;
typedef void (NaviState_800F3D84::*NaviStateFn_800F3D84)();
extern NaviStateFn_800F3D84 lbl_8028C538[];
extern char lbl_802FDB08[4], lbl_802FDB0C[4];
extern void* g_naviMenuStartArchive;
extern u8 g_mDoHIO_root[];
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* fn_8015A90C(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void NaviMenuStart_initPanes(u8*);
extern "C" void NaviMenuStart_resetSlide(u8*);
extern "C" void NaviMenuStart_resetQuestion(u8*);
extern "C" void* __nw__FUl(u32);
extern "C" void OSPanic(const char*, int, const char*, ...);
// Sets up the start screen: registers its tuning values with the HIO debug tool, creates the layout from start.blo,
// looks up its panes, puts them where they slide in from and writes the question.
extern "C" void NaviMenuStart_create(u8* self) {
    static char name[] = "\x83\x58\x83\x5e\x81\x5b\x83\x67\x89\xe6\x96\xca"; // "Start screen" in Japanese (Shift JIS)
    static char file[] = "d_menuStart.cpp";
    static char check[] = "mStart.screen != 0";
    static char layout[] = "start.blo";
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    NaviMenuStartHIO* hio = (NaviMenuStartHIO*)g_naviMenuStartHIO;
    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, name, hio);
    }
    ((NaviMenuStartHIO*)g_naviMenuStartHIO)->useCount++;
    menuStart->archive = g_naviMenuStartArchive;
    void* screen = __nw__FUl(NAVI_MENU_START_J2D_SCREEN_SIZE);
    if (screen) screen = J2DScreen_ctor(screen);
    menuStart->screen = screen;
    if (!menuStart->screen) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 145, lbl_802FDB08, check);
        OSPanic(file, 145, lbl_802FDB0C);
    }
    J2DScreen_setPriority(menuStart->screen, layout, NAVI_MENU_START_SCREEN_FLAGS, menuStart->archive);
    NaviMenuStart_initPanes(self);
    NaviMenuStart_resetSlide(self);
    NaviMenuStart_resetQuestion(self);
    menuStart->state = NAVI_MENU_START_STATE_SELECT;
    menuStart->buttonIconState = 0;
}

extern "C" void NaviMenuStart_resetSlide(u8* p) {
    s32 i;
    f32 c = lbl_80301198;
    *(s16*)(p + 0x5c) = 0;
    *(u8*)(*(u8**)(p + 0x4c) + 0xb0) = 0;
    NaviMenuStart_slideWindow(p, *(s16*)(p + 0x5c), g_naviMenuStartHIO[0x14], 0, 0, *(f32*)(g_naviMenuStartHIO + 0x10), c);
    for (i = 0; i < 2; i++) {
        NaviMenuStart_moveAnswerPane(p, i, *(s16*)(p + 0x5c), g_naviMenuStartHIO[0x1c], 0, 0, *(f32*)(g_naviMenuStartHIO + 0x18), lbl_80301198);
    }
}

extern "C" void NaviMenuStart_moveCursor(u8* p);

extern "C" void NaviMenuStart_resetQuestion(u8* p) {
    p[0x58] = 0;
    NaviMenuStart_moveCursor(p);
    u32 v;
    s32 id = J2DTextBox_getStringPtr(*(void**)(p + 0x24));
    v = 0x3cd;
    if (p[0x63] != 0) {
        v = 0x289;
    }
    NaviMessage_setPicturePanes(*(void**)(p + 0xc), *(u32*)(p + 0x28), *(u32*)(p + 0x2c), 0, 0);
    NaviMessage_writeText(*(void**)(p + 0xc), id, 0, *(u32*)(p + 0x24), 0, v, 1, 1);
    p[0x61] = 0;
    p[0x5f] = 8;
}

// Prepares an existing start screen to be shown again: puts the window and the answers where they slide in from, hides
// the cursor and puts it on "yes", and writes the question of the current mode.
extern "C" void NaviMenuStart_reset(u8* self) {
    s32 i;
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    menuStart->frame = 0;
    menuStart->cursorPane->visible = 0;
    NaviMenuStart_slideWindow(self, menuStart->frame, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->windowSlideFrames,
        NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->windowStartOffsetY, 0.0f);
    for (i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
        NaviMenuStart_moveAnswerPane(self, i, menuStart->frame, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->answerSlideFrames,
            NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->answerStartOffset, 0.0f);
    }
    menuStart->answer = 0;
    NaviMenuStart_moveCursor(self);
    s32 text = J2DTextBox_getStringPtr(menuStart->textPane);
    u32 messageNo = NAVI_MENU_START_MESSAGE_INFORM;
    if (menuStart->mode) messageNo = NAVI_MENU_START_MESSAGE_PLAY;
    NaviMessage_setPicturePanes(menuStart->message, (u32)menuStart->textPicturePanes[0], (u32)menuStart->textPicturePanes[1], 0, 0);
    NaviMessage_writeText(menuStart->message, text, 0, (u32)menuStart->textPane, 0, messageNo, 1, 1);
    menuStart->result = NAVI_MENU_START_RESULT_NONE;
    menuStart->waitTimer = NAVI_MENU_START_WAIT_FRAMES;
    menuStart->state = NAVI_MENU_START_STATE_SELECT;
}

extern "C" void fn_801E10DC(void*);
extern "C" void fn_8002F358(u32, int);
extern "C" void NaviMenuStart_resetCursorBlink(u8* p);
extern "C" void dNavi_startStreamVoice(u32);
extern "C" s32 NaviMenuStart_slideInPlay(u8*);
extern "C" s32 NaviMenuStart_slideInInform(u8*);
extern "C" void fn_800F39B4(u8* p) {
    if (p[0x63] == 1) {
        NaviMenuStart_slideInPlay(p);
    } else {
        NaviMenuStart_slideInInform(p);
    }
}

#pragma use_lmw_stmw off
// Runs one frame of the opening animation in NAVI_MENU_START_MODE_PLAY: the window slides in, then the answers do, one
// after the other. Once all are in place it shows the cursor, starts the voice and returns 1.
extern "C" s32 NaviMenuStart_slideInPlay(u8* self) {
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    s32 finished = 0;
    s32 answersDone[NAVI_MENU_START_ANSWER_NUM];
    if (menuStart->frame == 0) fn_8002F358(NAVI_MENU_START_SE_SLIDE_IN, 0);
    NaviMenuStartHIO* windowHIO = (NaviMenuStartHIO*)g_naviMenuStartHIO;
    s32 windowDone = NaviMenuStart_slideWindow(self, menuStart->frame, windowHIO->windowSlideFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN,
                                               windowHIO->windowStartOffsetY, 0.0f);
    for (s32 i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
        NaviMenuStartHIO* answerHIO = (NaviMenuStartHIO*)g_naviMenuStartHIO;
        answersDone[i] = NaviMenuStart_moveAnswerPane(self, i, menuStart->frame - windowHIO->windowSlideFrames - answerHIO->answerDelay * i, answerHIO->answerSlideFrames,
                                                      NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, answerHIO->answerStartOffset, 0.0f);
    }
    menuStart->frame++;
    if (windowDone == 1 && answersDone[0] == 1 && answersDone[1] == 1) {
        menuStart->frame = 0;
        menuStart->cursorPane->visible = TRUE;
        NaviMenuStart_resetCursorBlink(self);
        dNavi_startStreamVoice(NAVI_MENU_START_VOICE_PLAY);
        menuStart->buttonIconState = 2;
        finished = 1;
    }
    return finished;
}

// Runs one frame of the opening animation in NAVI_MENU_START_MODE_INFORM: the same as NaviMenuStart_slideInPlay, with
// another voice.
extern "C" s32 NaviMenuStart_slideInInform(u8* self) {
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    s32 finished = 0;
    s32 answersDone[NAVI_MENU_START_ANSWER_NUM];
    if (menuStart->frame == 0) fn_8002F358(NAVI_MENU_START_SE_SLIDE_IN, 0);
    NaviMenuStartHIO* windowHIO = (NaviMenuStartHIO*)g_naviMenuStartHIO;
    s32 windowDone = NaviMenuStart_slideWindow(self, menuStart->frame, windowHIO->windowSlideFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN,
                                               windowHIO->windowStartOffsetY, 0.0f);
    for (s32 i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
        NaviMenuStartHIO* answerHIO = (NaviMenuStartHIO*)g_naviMenuStartHIO;
        answersDone[i] = NaviMenuStart_moveAnswerPane(self, i, menuStart->frame - windowHIO->windowSlideFrames - answerHIO->answerDelay * i, answerHIO->answerSlideFrames,
                                                      NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, answerHIO->answerStartOffset, 0.0f);
    }
    menuStart->frame++;
    if (windowDone == 1 && answersDone[0] == 1 && answersDone[1] == 1) {
        menuStart->frame = 0;
        menuStart->cursorPane->visible = TRUE;
        NaviMenuStart_resetCursorBlink(self);
        dNavi_startStreamVoice(NAVI_MENU_START_VOICE_INFORM);
        menuStart->buttonIconState = 2;
        finished = 1;
    }
    return finished;
}

#pragma use_lmw_stmw reset
extern "C" void fn_8002F358(u32, int);
#pragma push
#pragma use_lmw_stmw off
// Runs one frame of the closing animation: the answers slide out one after the other, then the window does.
// Returns 1 once all of them are gone.
extern "C" s32 NaviMenuStart_slideOut(u8* self) {
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    NaviMenuStartHIO* hio = (NaviMenuStartHIO*)g_naviMenuStartHIO;
    s32 finished = 0;
    s32 answersDone[NAVI_MENU_START_ANSWER_NUM];
    if (menuStart->frame == hio->answerDelay * 3) {
        fn_8002F358(NAVI_MENU_START_SE_SLIDE_OUT, 0);
    }
    s32 windowDone = NaviMenuStart_slideWindow(self, menuStart->frame - hio->answerDelay * 3, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->windowSlideFrames,
                                               NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT, 0.0f, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->windowStartOffsetY);
    for (s32 i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
        answersDone[i] = NaviMenuStart_moveAnswerPane(self, i, menuStart->frame - hio->answerDelay * i, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->answerSlideFrames,
                                                      NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_OUT, 0.0f, ((NaviMenuStartHIO*)g_naviMenuStartHIO)->answerStartOffset);
    }
    menuStart->frame++;
    if (windowDone == 1 && answersDone[0] == 1 && answersDone[1] == 1) {
        finished = 1;
        menuStart->frame = 0;
    }
    return finished;
}
#pragma pop
extern "C" void fn_800F3D84(NaviState_800F3D84* p) {
    ((u8*)p)[0x62] = 0;
    (p->*lbl_8028C538[((u8*)p)[0x5e]])();
}

extern "C" void NaviMenuStart_resetCursorBlink(u8* p);
// State NAVI_MENU_START_STATE_SLIDE_IN: waits for the voice to finish, then slides the answers in one after the other.
// Once both are in place it shows the cursor and lets the player choose.
extern "C" void NaviMenuStart_stateSlideIn(u8* self) {
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    if (dNavi_getPlayingVoice() == 0) {
        NaviMenuStartHIO* hio = (NaviMenuStartHIO*)g_naviMenuStartHIO;
        s32 answersDone[NAVI_MENU_START_ANSWER_NUM];
        for (s32 i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
            answersDone[i] = NaviMenuStart_moveAnswerPane(self, i, menuStart->frame - hio->windowSlideFrames - hio->answerDelay * i, hio->answerSlideFrames,
                                                          NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN, hio->answerStartOffset, 0.0f);
        }
        menuStart->frame++;
        if (answersDone[0] == 1 && answersDone[1] == 1) {
            menuStart->frame = 0;
            menuStart->cursorPane->visible = TRUE;
            NaviMenuStart_resetCursorBlink(self);
            menuStart->buttonIconState = 2;
            menuStart->waitTimer = NAVI_MENU_START_WAIT_FRAMES;
            menuStart->state = NAVI_MENU_START_STATE_SELECT;
        }
    }
}

extern u8 g_naviPads[];
extern u8 lbl_802BB0FC[];
extern "C" void fn_80030664();
extern "C" void dNavi_startSe(u32, int);
extern "C" void fn_800F4374(u8*);
extern "C" void fn_800F3EC8(u8* p) {
    if (p[0x5f]) {
        --p[0x5f];
        return;
    }
    u16 left = 0;
    u16 right = 0;
    u16 decide = 0;
    u16 cancel = 0;
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xec]) {
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            left |= pad->repeat.left;
            right |= pad->repeat.right;
            decide |= pad->trig.a;
            cancel |= pad->trig.b;
        }
    }

    if (decide) {
        (*(u8**)(p + 0x4c))[0xb0] = 0;
        if (!p[0x58]) {
            dNavi_startSe(0xad, 0);
            if (p[0x63] == 1) {
                p[0x62] = 1;
                dNavi_startStreamVoice(0x43);
                fn_80030664();
                lbl_802B7CA0[0x3f8] |= 1 << *(u32*)(lbl_802BB0FC + 0x420);
                *(u16*)(lbl_802B7CA0 + 8) |= 1 << (u8)lbl_802B7CA0[0x1419];
            } else {
                p[0x62] = 14;
                dNavi_startStreamVoice(15);
            }
            p[0x60] = 1;
        } else {
            p[0x62] = 1;
            dNavi_startSe(0xab, 0);
            if (p[0x63] == 1) {
                dNavi_startStreamVoice(0x44);
                p[0x60] = 2;
            } else {
                dNavi_startStreamVoice(0x5c);
                p[0x60] = 1;
            }
        }
        p[0x5f] = 14;
        p[0x5e] = 2;
    } else if (cancel) {
        dNavi_startSe(0xab, 0);
        if (p[0x63] == 1)
            dNavi_startStreamVoice(0x5e);
        else
            dNavi_startStreamVoice(0x31);
        (*(u8**)(p + 0x4c))[0xb0] = 0;
        p[0x62] = 1;
        p[0x60] = 2;
        p[0x5e] = 2;
    } else if (left) {
        if (p[0x58] != 0) {
            dNavi_startSe(0xae, 0);
            if (p[0x63] == 1)
                dNavi_startStreamVoice(73);
            else
                dNavi_startStreamVoice(71);
            p[0x58]--;
            NaviMenuStart_moveCursor(p);
            NaviMenuStart_resetCursorBlink(p);
        }
    } else if (right) {
        if (p[0x58] != 1) {
            dNavi_startSe(0xae, 0);
            if (p[0x63] == 1)
                dNavi_startStreamVoice(74);
            else
                dNavi_startStreamVoice(72);
            p[0x58]++;
            NaviMenuStart_moveCursor(p);
            NaviMenuStart_resetCursorBlink(p);
        }
    }
    fn_800F4374(p);
}

extern "C" void fn_800F4248(u8* p) {
    if (p[0x5f] != 0) {
        p[0x5f]--;
    } else {
        if (dNavi_getPlayingVoice() == 0) {
            if (p[0x63] == 0 && p[0x60] == 2) {
                fn_8002F9B4();
            }
            p[0x61] = p[0x60];
            p[0x5e] = 3;
        }
    }
}

extern "C" void fn_800F42C0(void) {}

extern "C" void NaviMenuStart_moveCursor(u8* p) {
    f32 base = *(f32*)(p + 0x50);
    u8 n = p[0x58];
    f32 y = *(f32*)(p + 0x54);
    f32 off = lbl_8030119C * (f32)n;
    (*(VObj_800F4328**)(p + 0x4c))->v2(base + off, y);
}

extern "C" void NaviMenuStart_resetCursorBlink(u8* p) {
    p[0x59] = 0;
    p[0x5a] = 1;
    (*(VObj_800F4328**)(p + 0x4c))->v7(g_naviMenuStartHIO[0x1f]);
}

extern "C" f32 NaviMenuStart_calcRate(u8* p, s32 duration, s32 frame, s32 curve);
extern "C" void fn_800F4374(u8* p) {
    f32 t = NaviMenuStart_calcRate(p, g_naviMenuStartHIO[0x1e], p[0x59], 0);
    if (p[0x5a] != 0) {
        f32 f = (f32)(g_naviMenuStartHIO[0x1f] - g_naviMenuStartHIO[0x20]) * (1.0f - t);
        (*(VObj_800F4328**)(p + 0x4c))->v7(g_naviMenuStartHIO[0x20] + (u32)f);
    }
    if (p[0x59] == 0) {
        p[0x59] = g_naviMenuStartHIO[0x1e];
        p[0x5a] ^= 1;
    } else {
        p[0x59]--;
    }
}

// Slides the window from startOffsetY to endOffsetY (relative to its place in the layout) and fades it with the
// movement (NaviPonCurve, NaviPonFade). Returns 1 once the frame is past the last one, otherwise 0.
extern "C" s32 NaviMenuStart_slideWindow(u8* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = NaviMenuStart_calcRate(self, duration, frame, curve);
    f32 offsetY = rate * (endOffsetY - startOffsetY);
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    J2DPane* pane = menuStart->windowPane;
    pane->move(menuStart->windowX, menuStart->windowY + (startOffsetY + offsetY));
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) rate = 1.0f - rate;
        menuStart->windowPane->setAlpha(menuStart->windowAlpha * rate);
    }
    return 0;
}

#pragma use_lmw_stmw off
// Slides an answer from startOffsetY to endOffsetY (relative to its place in the layout) and fades it with the
// movement (NaviPonCurve, NaviPonFade). Returns 1 once the frame is past the last one, otherwise 0.
extern "C" s32 NaviMenuStart_moveAnswerPane(u8* self, s32 answer, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    NaviMenuStart* menuStart = (NaviMenuStart*)self;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = NaviMenuStart_calcRate(self, duration, frame, curve);
    f32 offsetY = rate * (endOffsetY - startOffsetY);
    menuStart->answerPanes[answer]->move(menuStart->answerX[answer], menuStart->answerY[answer] + (startOffsetY + offsetY));
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) rate = 1.0f - rate;
        // The original sets the same answer's alpha each time: i isn't used.
        for (s32 i = 0; i < NAVI_MENU_START_ANSWER_NUM; i++) {
            menuStart->answerPanes[answer]->setAlpha(menuStart->answerAlphas[answer] * rate);
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset
extern "C" void fn_800F46AC(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 4);
}

extern "C" void fn_800F49A8(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80301198;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800F4A0C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028C5D0;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
