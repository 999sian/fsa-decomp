#include "types.h"
#include "Navi/d_connect.h"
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
// .text 0x800a2f34-0x800a4f9c (25 functions). split_file divides it into the game's real files.

extern void* lbl_80286DC8[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300B80;
extern "C" f32 NaviConnectScreen_calcRate(void*, s32, s32, s32);
extern f32 lbl_80300B90;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void fn_80060794(void*, void*, void*, void*);
extern "C" void mDoHIO_deleteChild(void*);
extern "C" s32 fn_80020384(void*, s32);
extern char lbl_802C54FC[];
extern char lbl_802BB0FC[];
extern char lbl_80231850[];
extern u32 lbl_802FEDDC;
extern "C" void fn_80017FCC(void*);
extern "C" s32 fn_80029794(void*, void*, s32);
extern "C" s32 NaviConnectScreen_slidePaper(void*, s16, u8, s32, s32, f32, f32);
extern "C" s32 NaviConnectScreen_slideScroll(void*, s16, u8, s32, s32, f32, f32);
extern char g_mDoHIO_root[];
extern void* JFWDisplay_sManager;
extern "C" void dNavi_startSe(s32, s32);
extern "C" void dNavi_startStreamVoice(s32);
extern "C" void fn_800C5510(void*);
extern "C" void fn_800C552C(void*);
struct Pane_800A4A90 {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(u8);
};

struct VObj_800A468C {
    virtual void v0();
    virtual void v1();
    virtual void v2(u8);
};

extern "C" s32 fn_800A2F34(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x244) = ((u32*)(lbl_80231850 + *(u32*)(p + 0xb0) * 0x10))[*(u32*)(lbl_802BB0FC + 0x420)];
    return 4;
}

extern "C" BOOL fn_800A2F68(void)
{
    return TRUE;
}

extern "C" s32 fn_800A2F70(void* param_1) {
    if (*(void**)(lbl_802BB0FC + 0xf0) != nullptr && !(lbl_802FEDDC & 0x20000000)) {
        s32* piVar1 = *(s32**)((u8*)param_1 + 0x244);
        if (piVar1 != nullptr) {
            if (piVar1[1] == 3) {
                fn_80017FCC(param_1);
            } else {
                s32 iVar2 = piVar1[0];
                if (piVar1[3] < 0) {
                    iVar2 += piVar1[3];
                }
                if (iVar2 <= *(s32*)(lbl_802BB0FC + 0x60) && fn_80029794(*(void**)(lbl_802BB0FC + 0xf0), piVar1, 0) != 0) {
                    *(u32*)((u8*)param_1 + 0x244) += 0x1c;
                }
            }
        }
    } else {
        fn_80017FCC(param_1);
    }
    return 1;
}

extern "C" BOOL fn_800A3030(void);
extern "C" BOOL fn_800A3030(void)
{
    return TRUE;
}

extern "C" BOOL fn_800A3038(void);
extern "C" BOOL fn_800A3038(void)
{
    return TRUE;
}

extern char lbl_80286C08[];
extern char lbl_802FD270[4];
extern char lbl_802FD274[4];
extern void* lbl_802FEC80;
extern "C" s8 mDoHIO_createChild(void*, char*, void*);
extern "C" void* fn_8015A90C(u32);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, char*, int, char*, ...);
extern "C" void fn_80007AB8(char*, int, char*, ...);
extern "C" void J2DScreen_setPriority(void*, char*, u32, void*);
extern "C" void fn_800A315C(void*);
extern "C" void fn_800A4140(void*);
extern "C" void fn_800A3040(u8* p) {
    char* strings = lbl_80286C08;
    char* hio = lbl_802C54FC;
    if (hio[4] < 0) {
        hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, strings, hio);
    }
    ++*(s32*)(lbl_802C54FC + 8);
    *(void**)(p + 4) = lbl_802FEC80;
    void* screen = fn_8015A90C(0x118);
    if (screen) {
        screen = J2DScreen_ctor(screen);
    }
    *(void**)(p + 0xc) = screen;
    if (!*(void**)(p + 0xc)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strings + 0x10, 0x73, lbl_802FD270, strings + 0x20);
        fn_80007AB8(strings + 0x10, 0x73, lbl_802FD274);
    }
    J2DScreen_setPriority(*(void**)(p + 0xc), strings + 0x34, 0x100000, *(void**)(p + 4));
    fn_800A315C(p);
    fn_800A4140(p);
    p[0x198] = 0;
    p[0x19a] = 0;
    p[0x199] = 0;
    p[0x19b] = 0;
}

extern "C" void fn_800A4140(void* param_1) {
    u8* p = (u8*)param_1;
    f32 c = lbl_80300B80;
    *(s16*)(p + 0x196) = 0;
    NaviConnectScreen_slidePaper(p, (s16)*(u16*)(p + 0x196), *(u8*)(lbl_802C54FC + 0x15), 0, 0, *(f32*)(lbl_802C54FC + 0x18), c);
    NaviConnectScreen_slideScroll(p, (s16)*(u16*)(p + 0x196), *(u8*)(lbl_802C54FC + 0xc), 0, 0, *(f32*)(lbl_802C54FC + 0x10), lbl_80300B80);
}

extern "C" void fn_800A4204(u8* param_1) {
    s32 iVar1;
    s32 iVar2;
    if (*(u8*)(param_1 + 0x198) != 0) {
        *(u8*)(param_1 + 0x198) -= 1;
        return;
    }
    if (*(u16*)(param_1 + 0x196) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    iVar1 = NaviConnectScreen_slidePaper(param_1, *(u16*)(param_1 + 0x196), *((u8*)lbl_802C54FC + 0x15), 0, 0, *(f32*)((u8*)lbl_802C54FC + 0x18), lbl_80300B80);
    iVar2 = NaviConnectScreen_slideScroll(param_1, (s16)(*(u16*)(param_1 + 0x196) - *((u8*)lbl_802C54FC + 0x14)), *((u8*)lbl_802C54FC + 0xc), 0, 0, *(f32*)((u8*)lbl_802C54FC + 0x10), lbl_80300B80);
    *(u16*)(param_1 + 0x196) += 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(u16*)(param_1 + 0x196) = 0;
        dNavi_startStreamVoice(0);
        *(u8*)(param_1 + 0x19c) = 2;
        *(u8*)(param_1 + 0x19a) = 1;
    }
}

extern u8 g_naviPads[];
extern u8 g_mDoCPd_cpadInfo[];
extern "C" s32 fn_80025DE4(void);
extern "C" void fn_800A4490(u8*);
#pragma use_lmw_stmw off
extern "C" void fn_800A4304(u8* self) {
    int i;
    u16 decide = 0;
    u16 cancel = 0;
    u16 gcCancel = 0;
    for (i = 0; i < NAVI_PAD_NUM; ++i) {
        u8 player = i;
        if ((1 << player) & *(u8*)(lbl_802BB0FC + 0xec)) { // NaviPlayInfo::connectedPlayerMask
            NaviPad* pad = &((NaviPad*)g_naviPads)[i];
            decide |= pad->trig.a | pad->trig.start;
            cancel |= pad->trig.b;
        }
        if ((1 << i) & fn_80025DE4()) {
            gcCancel |= ((NaviPad*)g_mDoCPd_cpadInfo)[i].trig.b;
        }
    }

    if (self[0x199]) {
        fn_800C552C(*(void**)(self + 0x14));
    } else {
        fn_800C5510(*(void**)(self + 0x14));
    }

    if (decide) {
        dNavi_startStreamVoice(1);
        dNavi_startSe(0x9b, 0);
        self[0x19c] = 1;
        self[0x19a] = 2;
    } else if (cancel) {
        dNavi_startStreamVoice(2);
        dNavi_startSe(0xa8, 0);
        self[0x19c] = 5;
        self[0x19b] = 2;
    } else if (gcCancel) {
        dNavi_startStreamVoice(5);
        dNavi_startSe(0xa8, 0);
        *(u32*)(lbl_802BB0FC + 0xf8) |= 0x20000000;
        self[0x19a] = 4;
    }
    fn_800A4490(self);
}
#pragma use_lmw_stmw reset
extern "C" void fn_80178998(void*);
extern "C" void fn_800A4490(u8* p) {
    s32& frame = *(s32*)(p + 0x15c);
    u8** panes = (u8**)(p + 0xe8);
    frame++;
    if (frame == 20) panes[15][0xb0] = 1;
    if (frame == 40) panes[10][0xb0] = 1;
    if (frame == 60) panes[5][0xb0] = 1;
    if (frame == 80) panes[0][0xb0] = 1;
    if (frame == 120) {
        for (int i = 0; i < 4; i++) panes[i * 5][0xb0] = 0;
    }
    u8*& anim = *(u8**)(p + 0x158);
    s16& length = *(s16*)(anim + 6);
    s32 current = frame;
    if (current >= length) frame = current - length;
    f32 time = frame;
    *(f32*)(anim + 8) = time;
    fn_80178998(*(void**)(p + 0x160));
}

extern "C" void dNavi_startSe(s32, s32);
extern "C" void fn_800C5510(void*);
extern "C" void fn_800A4594(u8* param_1) {
    if (*(u16*)(param_1 + 0x196) == ((u8*)lbl_802C54FC)[0x14]) {
        dNavi_startSe(0x9c, 0);
    }
    s32 r = NaviConnectScreen_slidePaper(param_1, *(u16*)(param_1 + 0x196) - ((u8*)lbl_802C54FC)[0x14], ((u8*)lbl_802C54FC)[0x15], 0, 1, lbl_80300B80, *(f32*)((u8*)lbl_802C54FC + 0x18));
    s32 r2 = NaviConnectScreen_slideScroll(param_1, *(u16*)(param_1 + 0x196), ((u8*)lbl_802C54FC)[0xc], 0, 1, lbl_80300B80, *(f32*)((u8*)lbl_802C54FC + 0x10));
    (*(u16*)(param_1 + 0x196))++;
    if (r == 1 && r2 == 1) {
        fn_800C5510(*(void**)(param_1 + 0x14));
        param_1[0x19b] = 1;
    }
}

extern "C" s32 fn_8002F168(void* p);
extern "C" void fn_800A4678(void* param_1) {
    *(u8*)((u8*)param_1 + 0x19c) = 2;
    *(u8*)((u8*)param_1 + 0x19a) = 1;
}

extern "C" void fn_800A468C(void* param_1) {
    if (fn_8002F168(param_1) != 1) {
        *(u8*)((u8*)param_1 + 0x198) = 0x3c;
        u8 v = *(u8*)((u8*)param_1 + 0x198);
        VObj_800A468C* obj = *(VObj_800A468C**)((u8*)JFWDisplay_sManager + 4);
        if (obj != nullptr) {
            obj->v2(v);
        }
        *(u8*)((u8*)param_1 + 0x19a) = 5;
    }
}

extern "C" void fn_800A46F4(void* param_1) {
    if (*(u8*)((u8*)param_1 + 0x198) != 0) {
        *(u8*)((u8*)param_1 + 0x198) = *(u8*)((u8*)param_1 + 0x198) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x19a) = 6;
}

extern "C" void fn_800A4718(u8* param_1) {
    s32 r = fn_80020384((char*)lbl_802B7CA0 + 0x1388, 0);
    if (r == 1) {
        *(u8*)(param_1 + 0x19a) = 7;
    }
}

extern "C" void fn_800A4764(void) {
}

extern "C" s32 NaviConnectScreen_slidePaper(void* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 startX, f32 endX) {
    NaviConnectScreen* screen = (NaviConnectScreen*)self;
    int mode = fade;
    int i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = NaviConnectScreen_calcRate(self, duration, frame, curve);
    f32 offset = rate * (endX - startX);
    offset = startX + offset;
    screen->paperPane->move(screen->paperX + offset, screen->paperY);
    screen->titlePanes[0]->move(screen->titleX + offset, screen->titleY);
    screen->cubePanes[0]->move(screen->cubeX + offset, screen->cubeY);
    screen->cablePanes[0]->move(screen->cableX + offset, screen->cableY);
    screen->connectPanes[0]->move(screen->connectX + offset, screen->connectY);
    if (mode != NAVI_CONNECT_FADE_NONE) {
        if (mode == NAVI_CONNECT_FADE_OUT) rate = lbl_80300B90 - rate;
        screen->paperPane->setAlpha(screen->paperAlpha * rate);
        for (i = 0; i < 5; ++i) {
            J2DPane* pane = screen->cubePanes[i];
            f32 alpha = screen->cubeAlphas[i];
            pane->setAlpha(alpha * rate);
        }
        for (i = 0; i < 30; ++i) {
            J2DPane* pane = *(J2DPane**)((u8*)screen + i * 4 + 0xb8);
            f32 alpha = screen->cableAlphas[i];
            pane->setAlpha(alpha * rate);
        }
        for (i = 0; i < 7; ++i) {
            J2DPane* pane = screen->titlePanes[i];
            f32 alpha = screen->titleAlphas[i];
            pane->setAlpha(alpha * rate);
        }
        for (i = 0; i < 9; ++i) {
            J2DPane* pane = screen->connectPanes[i];
            f32 alpha = screen->connectAlphas[i];
            pane->setAlpha(alpha * rate);
        }
    }
    return 0;
}

// Slides the scroll vertically from startOffsetY to endOffsetY (relative to its resting place) over
// `duration` frames, fading its panes in or out on the way (NaviConnectFade). `curve` is a NaviPonCurve.
// Returns 1 once `frame` is past the end, 0 before that.
extern "C" s32 NaviConnectScreen_slideScroll(void* self, s16 frame, u8 duration, s32 curve, s32 fade, f32 startOffsetY, f32 endOffsetY) {
    int i;
    if (frame < 0) return 0;
    if (frame > duration) return 1;
    f32 rate = NaviConnectScreen_calcRate(self, duration, frame, curve);
    NaviConnectScreen* screen = (NaviConnectScreen*)self;
    f32 offset = rate * (endOffsetY - startOffsetY);
    J2DPane* pane = screen->scrollPanes[0];
    pane->move(screen->scrollX, screen->scrollY + (startOffsetY + offset));
    if (fade != NAVI_CONNECT_FADE_NONE) {
        if (fade == NAVI_CONNECT_FADE_OUT) rate = lbl_80300B90 - rate; // 1.0f - rate
        for (i = 0; i < 11; ++i) {
            pane = screen->scrollPanes[i];
            f32 alpha = screen->scrollAlphas[i];
            pane->setAlpha(alpha * rate);
        }
    }
    return 0;
}

extern "C" void fn_800A4BD4(u8* param_1) {
    char* base = (char*)lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0xfc, base + 0x100, param_1 + 8);
}

extern "C" void fn_800A4C10(u8* param_1) {
    void* p = *(void**)(param_1 + 0xc);
    if (p != nullptr) {
        ((void (*)(void*, s32))((*(void***)p)[2]))(p, 1);
    }
    p = *(void**)(param_1 + 0x158);
    if (p != nullptr) {
        ((void (*)(void*, s32))((*(void***)p)[2]))(p, 1);
    }
    p = *(void**)(param_1 + 4);
    ((void (*)(void*))((*(void***)p)[9]))(p);
    u8* g = (u8*)lbl_802C54FC;
    if (*(s8*)(g + 4) >= 0) {
        s32 n = *(s32*)(g + 8) - 1;
        *(s32*)(g + 8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            *(s8*)(g + 4) = -1;
        }
    }
}

extern "C" void fn_800A4EF0(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300B80;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800A4F54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80286DC8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
