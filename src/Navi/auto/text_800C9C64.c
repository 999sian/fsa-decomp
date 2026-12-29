#include "types.h"
#include "Navi/d_fileError.h"
#include "Navi/d_naviMap.h"
#include "Navi/d_pad.h"
#include "Navi/d_pon.h" // J2DPane, NaviPonFade, NaviPonCurve
#include "Navi/d_sound.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct VObj_800CB688A {
    virtual void v0(s32);
    virtual void v1(s32);
};
struct VObj_800CB688B {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800c9c64-0x800cb9f4 (21 functions). split_file divides it into the game's real files.

extern NaviMessageWindowHIO g_messageWindowHIO;
extern "C" s32 dFileError_moveWindow(NaviMessageWindow*, s16, u8, s32, s32, f32, f32);
extern f32 lbl_80300E40;
struct NaviState_800CAB58 {
    void f();
};
typedef void (NaviState_800CAB58::*NaviStateFunc_800CAB58)();
extern NaviStateFunc_800CAB58 lbl_802887D8[];

extern void* lbl_802888AC[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300E30;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern f32 lbl_80300E40;
extern "C" u8 fn_8017FCEC(void* self);
extern "C" s32 fn_8017FC54(void* self);
extern "C" void fn_80180144(void* self, f32* p);
extern char lbl_802FD400[4], lbl_802FD404[4];
extern void* g_messageWindowArchive;
extern u8 g_mDoHIO_root[ ];
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* fn_8015A90C(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void dFileError_initPanes(u8*);
extern "C" void dFileError_initPosition(u8*);
/**
 * Creates the message window's screen: registers its tuning values with the HIO debug tool, lays the screen out
 * from error.blo, looks up its panes and puts the window where it slides in from, idle.
 */
extern "C" void dFileError_createScreen(u8* self) {
    static char name[] = "\x83\x47\x83\x89\x81\x5b\x89\xe6\x96\xca"; // Shift-JIS "error screen"
    static char file[] = "d_fileError.cpp";
    static char check[] = "mErr.screen != 0";
    static char layout[] = "error.blo";
    NaviMessageWindow* window = (NaviMessageWindow*)self;
    NaviMessageWindowHIO* hio = &g_messageWindowHIO;

    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, name, hio);
    }
    g_messageWindowHIO.useCount++;

    window->archive = g_messageWindowArchive;
    void* screen = fn_8015A90C(NAVI_MESSAGE_WINDOW_SCREEN_SIZE); // operator new
    if (screen) screen = J2DScreen_ctor(screen);
    window->screen = screen;
    if (!window->screen) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 131, lbl_802FD400, check);
        fn_80007AB8(file, 131, lbl_802FD404); // OSPanic
    }
    J2DScreen_setPriority(window->screen, layout, NAVI_MESSAGE_WINDOW_SCREEN_FLAGS, window->archive);

    dFileError_initPanes(self);
    dFileError_initPosition(self);
    window->autoClose = FALSE;
    window->autoCloseTimer = g_messageWindowHIO.autoCloseFrames;
    window->state = 0;
    window->proc = NAVI_MESSAGE_WINDOW_PROC_IDLE;
}

extern "C" void fn_800CA30C(void* param_1, void* self, f32 a, f32 b, f32 c, f32 d) {
    f32 buf[8];
    if (fn_8017FC54(self) & 2) {
        f32 t = a;
        a = c;
        c = t;
    }
    if (fn_8017FC54(self) & 1) {
        f32 t = b;
        b = d;
        d = t;
    }
    if (fn_8017FCEC(self) == 0) {
        buf[0] = a;
        buf[1] = b;
        buf[2] = c;
        buf[3] = b;
        buf[4] = a;
        buf[5] = d;
        buf[6] = c;
        buf[7] = d;
    } else {
        buf[0] = a;
        buf[1] = d;
        buf[2] = a;
        buf[3] = b;
        buf[4] = c;
        buf[5] = d;
        buf[6] = c;
        buf[7] = b;
    }
    fn_80180144(self, buf);
}

extern "C" void dFileError_initPosition(u8* p) {
    *(s16*)(p + 0x15a) = 0;
    dFileError_moveWindow((NaviMessageWindow*)p, *(s16*)(p + 0x15a), g_messageWindowHIO.slideFrames, 0, 0, g_messageWindowHIO.offsetY, 40.0f);
}

extern "C" void fn_800CA7C4(u8* p) {
    p[0x160] = 2;
}

extern "C" void fn_800CAB58(NaviState_800CAB58* p) {
    (p->*lbl_802887D8[((u8*)p)[0x160]])();
}

extern "C" void fn_800CAB90(void) {}

extern "C" void dNavi_startStreamVoice(s32);
// NAVI_MESSAGE_WINDOW_PROC_OPEN: slides the window in while it fades in, 40 units past its place in the layout, then
// back to it. Once it is there, starts the message's voice line and goes on to what the message waits for: an answer,
// a button, or nothing if it is closed from outside.
extern "C" void dFileError_openWindow(u8* self) {
    NaviMessageWindow* window = (NaviMessageWindow*)self;
    s32 settled;
    s32 slidIn = dFileError_moveWindow(window, window->frame, g_messageWindowHIO.slideFrames, NAVI_PON_CURVE_SQUARE, NAVI_PON_FADE_IN,
                                       g_messageWindowHIO.offsetY, 40.0f);
    if (slidIn == TRUE) {
        // from 40.0f to 0.0f
        settled = dFileError_moveWindow((NaviMessageWindow*)self, window->frame - g_messageWindowHIO.slideFrames, g_messageWindowHIO.slideFrames,
                                        NAVI_PON_CURVE_4, NAVI_PON_FADE_NONE, lbl_80300E40, lbl_80300E30);
    }
    window->frame++;
    if (slidIn == TRUE && settled == TRUE) {
        window->frame = 0;
        if (window->noInput) {
            window->proc = NAVI_MESSAGE_WINDOW_PROC_IDLE;
        } else if (window->hasChoice) {
            window->cursorPane->visible = TRUE;
            window->proc = NAVI_MESSAGE_WINDOW_PROC_CHOICE;
        } else {
            window->proc = NAVI_MESSAGE_WINDOW_PROC_INPUT_WAIT;
        }
        if (window->voice != -1) {
            dNavi_startStreamVoice(window->voice);
        }
    }
}

extern "C" void mDoHIO_deleteChild(void*, s8 = 0);
extern "C" void fn_8002F198(void);
extern "C" void fn_800CACA4(u8* p) {
    s32 r = dFileError_moveWindow((NaviMessageWindow*)p, *(s16*)(p + 0x15a), g_messageWindowHIO.slideFrames, 4, 1, 0.0f, -g_messageWindowHIO.offsetY);
    (*(s16*)(p + 0x15a))++;
    if (r == 1) {
        *(s16*)(p + 0x15a) = 0;
        if (*(s32*)(p + 0x164) != -1) {
            fn_8002F198();
        }
        p[0x15f] = 0;
        p[0x15e] = g_messageWindowHIO.autoCloseFrames;
        p[0x159] = 2;
        p[0x160] = 0;
    }
}

extern u8 lbl_802BB0FC[];
extern u8 g_naviPads[];
extern "C" void dNavi_startSe(int, int);
// The message window's state while a message is up: closes it when a connected player presses A, B
// or START, or when the time is up for a message that closes by itself.
extern "C" void dFileError_inputWait(NaviMessageWindow* window) {
    u16 pressed = 0;
    if (window->autoClose && window->autoCloseTimer) {
        --window->autoCloseTimer;
    }
    for (int i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & lbl_802BB0FC[0xEC]) { // NaviPlayInfo::connectedPlayerMask
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            pressed |= pad->trig.start | (pad->trig.a | pad->trig.b);
        }
    }

    if (pressed || !window->autoCloseTimer) {
        dNavi_startSe(NAVI_SE_GUIDE_NEXT, 0);
        window->proc = NAVI_MESSAGE_WINDOW_PROC_CLOSE;
    }
}

extern "C" void fn_800CB05C(NaviMessageWindow* window);
extern "C" void fn_800CB1F0(NaviMessageWindow* window);
extern "C" void fn_800CAEA8(NaviMessageWindow* window) {
    u16 decide = 0;
    u16 left = 0;
    u16 right = 0;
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
        window->cursorPane->visible = FALSE;
        if (window->choice == 0) {
            dNavi_startSe(NAVI_SE_GUIDE_NEXT, 0);
        } else {
            dNavi_startSe(NAVI_SE_GUIDE_SKIP, 0);
        }
        window->proc = NAVI_MESSAGE_WINDOW_PROC_CLOSE;
    } else if (left) {
        dNavi_startSe(0xAE, 0);
        window->choice = 0;
        fn_800CB05C(window);
    } else if (right) {
        dNavi_startSe(0xAE, 0);
        window->choice = 1;
        fn_800CB05C(window);
    }
    fn_800CB1F0(window);
}

extern "C" NaviBox* fn_80177B10(J2DPane*);
extern "C" void fn_80177BF0(J2DPane*, f32, f32, char, f32);
extern "C" void fn_800CB05C(NaviMessageWindow* window)
{
    NaviMessageWindowHIO* hio = &g_messageWindowHIO;
    window->unk_0x154[3] = hio->unk_0x11[0];
    window->unk_0x154[1] = 0;
    window->unk_0x154[2] = hio->unk_0x11[3];
    window->unk_0x154[0] = 0;
    window->cursorParts[0]->setAlpha(hio->unk_0x11[2]);
    window->cursorParts[1]->setAlpha(hio->unk_0x11[2]);
    for (int i = 0; i < 2; ++i) {
        J2DPane* part = window->cursorParts[i];
        part->resize(((f32*)&g_messageWindowHIO)[7 + window->choice], part->bounds.bottom - part->bounds.top);
    }
    f32 y = fn_80177B10(window->cursorPane)->top;
    window->cursorPane->move(window->choiceX[window->choice], y);
    {
        J2DPane* part = window->cursorParts[0];
        fn_80177BF0(part, (part->bounds.right - part->bounds.left) / 2.0f,
                    (part->bounds.bottom - part->bounds.top) / 2.0f, 'z',
                    window->unk_0x144[0] - ((f32*)&g_messageWindowHIO)[6]);
    }
    {
        J2DPane* part = window->cursorParts[1];
        fn_80177BF0(part, (part->bounds.right - part->bounds.left) / 2.0f,
                    (part->bounds.bottom - part->bounds.top) / 2.0f, 'z',
                    window->unk_0x144[1] + ((f32*)&g_messageWindowHIO)[6]);
    }
}

extern "C" f32 fn_800CB720(void*, s32, s32, s32);
extern "C" u8 lbl_80288760[];
#pragma use_lmw_stmw off
extern "C" void fn_800CB1F0(NaviMessageWindow* w) {
    const u8* base = lbl_80288760;
    if (w->unk_0x154[3] == 0) {
        w->unk_0x154[3] = g_messageWindowHIO.unk_0x11[0];
        f32 y0 = fn_80177B10(w->cursorParts[0])->top;
        w->cursorParts[0]->move(((f32*)(base + 0xb4))[w->unk_0x154[1]], y0);
        f32 y1 = fn_80177B10(w->cursorParts[1])->top;
        w->cursorParts[1]->move(((f32*)(base + 0xcc))[w->unk_0x154[1]], y1);
        fn_80177BF0(w->cursorParts[0], (w->cursorParts[0]->bounds.right - w->cursorParts[0]->bounds.left) / 2.0f,
                    (w->cursorParts[0]->bounds.bottom - w->cursorParts[0]->bounds.top) / 2.0f, 'z',
                    w->unk_0x144[0] - *(f32*)&g_messageWindowHIO.unk_0x11[7] + ((f32*)(base + 0xc0))[w->unk_0x154[1]]);
        fn_80177BF0(w->cursorParts[1], (w->cursorParts[0]->bounds.right - w->cursorParts[0]->bounds.left) / 2.0f,
                    (w->cursorParts[0]->bounds.bottom - w->cursorParts[0]->bounds.top) / 2.0f, 'z',
                    w->unk_0x144[1] + *(f32*)&g_messageWindowHIO.unk_0x11[7] + ((f32*)(base + 0xd8))[w->unk_0x154[1]]);
        if (++w->unk_0x154[1] > 2)
            w->unk_0x154[1] = 0;
    } else {
        --w->unk_0x154[3];
    }
    f32 t = fn_800CB720(w, g_messageWindowHIO.unk_0x11[3], w->unk_0x154[2], 0);
    if (w->unk_0x154[0])
        t = 1.0f - t;
    u32 alpha = (g_messageWindowHIO.unk_0x11[1] - g_messageWindowHIO.unk_0x11[2]) * t;
    w->cursorParts[0]->setAlpha((u8)(g_messageWindowHIO.unk_0x11[2] + alpha));
    w->cursorParts[1]->setAlpha((u8)(g_messageWindowHIO.unk_0x11[2] + alpha));
    if (!w->unk_0x154[2]) {
        w->unk_0x154[2] = g_messageWindowHIO.unk_0x11[3];
        w->unk_0x154[0] ^= 1;
    } else {
        --w->unk_0x154[2];
    }
}
#pragma use_lmw_stmw reset
extern "C" f32 fn_800CB720(void* self, s32 frames, s32 t, s32 curve);
#pragma use_lmw_stmw off
extern "C" s32 dFileError_moveWindow(NaviMessageWindow* window, s16 t, u8 frames, s32 curve, s32 fade, f32 start, f32 end) {
    if (t < 0) return FALSE;
    if (t > frames) return TRUE;
    f32 rate = fn_800CB720(window, frames, t, curve);
    f32 moved = rate * (end - start);
    f32 offset = start + moved;
    window->windowPane->move(window->windowX, window->windowY + offset);
    if (fade != NAVI_PON_FADE_NONE) {
        if (fade == NAVI_PON_FADE_OUT) rate = 1.0f - rate;
        for (int i = 0; i < NAVI_MESSAGE_WINDOW_FRAME_PANES; i++) {
            window->outerFrame.panes[i]->setAlpha(window->outerFrame.alpha[i] * rate);
            window->innerFrame.panes[i]->setAlpha(window->innerFrame.alpha[i] * rate);
        }
        window->textPane->setAlpha(window->textAlpha * rate);
        window->windowPane->setAlpha(window->windowAlpha * rate);
    }
    return FALSE;
}
#pragma use_lmw_stmw reset
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void fn_800CB64C(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0x204, base + 0x208, p + 8);
}

extern "C" void fn_800CB688(u8* p) {
    VObj_800CB688A* a = *(VObj_800CB688A**)(p + 0xc);
    if (a != nullptr) {
        a->v0(1);
    }
    (*(VObj_800CB688B**)(p + 4))->v7();
    s8 idx = g_messageWindowHIO.childNo;
    if (idx >= 0) {
        if (--g_messageWindowHIO.useCount == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4, idx);
            g_messageWindowHIO.childNo = -1;
        }
    }
}

extern "C" void fn_800CB948(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300E30;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800CB9AC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802888AC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
