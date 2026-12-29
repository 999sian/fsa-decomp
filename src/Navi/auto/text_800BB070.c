#include "types.h"

struct NaviColor {
    u8 r, g, b, a;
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
// .text 0x800bb070-0x800be068 (37 functions). split_file divides it into the game's real files.

extern void* lbl_80287BCC[];
extern "C" void fn_801130CC(void*);
extern "C" void fn_801133F8(void*);
struct NaviSelectAction {
    s32 thisDelta;
    s32 vtableOffset;
    void (*method)(void*);
};
static NaviSelectAction lbl_80287958[] = {
    {0, -1, fn_801130CC},
    {0, -1, fn_801133F8},
};
extern char lbl_802FD338[4];
extern char lbl_802FD33C[4];
extern void* g_naviSelectArchive;
extern "C" s8 mDoHIO_createChild(void*, const char*, void*);
extern "C" void* __nw__FUl(unsigned long);
extern "C" void* J2DScreen_ctor(void*);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" bool J2DScreen_setPriority(void*, const char*, u32, void*);
extern "C" void fn_8000829C(int, int);
extern "C" void NaviSelectScreen_initPanes(u8*);

#include "Navi/d_naviSelect.h"
#include "Navi/d_particle.h"
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300CE8;
extern f32 lbl_80300D04;
extern u8 lbl_802BB0FC[];
extern u8 lbl_802FD350[4];
extern f64 lbl_80300CE0;
extern u8 g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void*, s8);

extern u8 g_naviSelectHIO[];
extern "C" void fn_8002F9B4();
extern "C" void fn_8002FA24(s32 a);
extern "C" f32 fn_800BDD94(void*, u8, s32);
extern "C" void fn_80060794(void* a, void* b, void* c, void* d);
struct VObj_800BD938 {
    virtual void d0();
    virtual void d1();
    virtual void v4(f32, f32);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(s32);
};
struct Unk800BB070 {
    u8 pad_00[0x90];
    VObj_800BD938* objs[2];
    u8 vals[2];
    u8 pad_9a[0xa];
    VObj_800BD938* objs2[2];
    u8 vals2[2];
    u8 pad_ae[0xa];
    u8 sel;
    u8 pad_b9;
    u8 count;
};
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void NaviSelectScreen_resetSlide(u8* p);
extern "C" int fn_800BD710(void* param_1, s16 param_2, f32 param_3, f32 param_4, u8 param_5, u32 unused, s32 param_7);

struct FadeParam {
    f32 unk0;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    f32 unk14;
    u8 unk18;
    u8 unk19;
};
extern "C" int fn_800BD938(void* param_1, s16 param_2, f32 param_3, f32 param_4, u8 param_5, u32 unused, s32 param_7);
extern "C" void NaviSelectScreen_resetChoice(u8* p);
// Creates the navigator select screen: registers its tuning values with the HIO debug tool if they aren't yet, loads
// "navi_select.blo" from the archive, looks up its panes and puts everything in its starting state.
extern "C" void NaviSelectScreen_create(u8* self) {
    static char name[] = "\x83\x69\x83\x72\x83\x51\x81\x5b\x83\x5e\x81\x5b\x91\x49\x91\xf0"; // "Navigator select" in Japanese (Shift JIS)
    static char file[] = "d_naviSelect.cpp";
    static char check[] = "nsel.screen != 0";
    static char layout[] = "navi_select.blo";
    NaviSelectScreen* select = (NaviSelectScreen*)self;
    NaviSelectHIO* hio = (NaviSelectHIO*)g_naviSelectHIO;
    if (hio->childNo < 0) {
        hio->childNo = mDoHIO_createChild(g_mDoHIO_root + 4, name, hio);
    }
    ((NaviSelectHIO*)g_naviSelectHIO)->useCount++;
    select->archive = g_naviSelectArchive;
    void* screen = __nw__FUl(NAVI_SELECT_J2D_SCREEN_SIZE);
    if (screen) screen = J2DScreen_ctor(screen);
    select->screen = screen;
    if (!select->screen) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), file, 146, lbl_802FD338, check); // "%s"
        OSPanic(file, 146, lbl_802FD33C);
    }
    J2DScreen_setPriority(select->screen, layout, NAVI_SELECT_SCREEN_FLAGS, select->archive);
    fn_8000829C(20, 10); // stores two settings for each of the four controllers, probably the button repeat's timing
    NaviSelectScreen_initPanes(self);
    NaviSelectScreen_resetSlide(self);
    NaviSelectScreen_resetChoice(self);
    if ((u8)lbl_802B7CA0[0x141a] != 0) { // flag in the game info, set by text_800CBB28.c
        select->state = NAVI_SELECT_STATE_WAIT_PLAYERS;
    } else {
        select->state = NAVI_SELECT_STATE_SELECT;
    }
}

extern "C" void fn_800BB1B4(u8* param_1) {
    NaviSelectScreen_resetSlide(param_1);
    NaviSelectScreen_resetChoice(param_1);
    if (*(u8*)(lbl_802B7CA0 + 0x141a) != 0) {
        param_1[0xd4] = 0;
    } else {
        param_1[0xd4] = 1;
    }
}

extern "C" int fn_800BB6C0(u8* p, u8* q) {
    u8 r = q[0];
    u8 g = q[1];
    p[0x13c] = r;
    u8 b = q[2];
    p[0x13d] = g;
    u8 a = q[3];
    p[0x13e] = b;
    p[0x13f] = a;
    return 1;
}

extern "C" int fn_800BB6E8(u8* p, u8* q) {
    u8 r = q[0];
    u8 g = q[1];
    p[0x138] = r;
    u8 b = q[2];
    p[0x139] = g;
    u8 a = q[3];
    p[0x13a] = b;
    p[0x13b] = a;
    return 1;
}

extern "C" void NaviSelectScreen_resetSlide(u8* p) {
    *(s16*)(p + 0xe2) = 0;
    fn_800BD710(p, *(s16*)(p + 0xe2), g_naviSelectHIO[0x10], lbl_80300CE8, 0, 0, 0);
    fn_800BD938(p, *(s16*)(p + 0xe2), *(f32*)(g_naviSelectHIO + 0x14), lbl_80300CE8, g_naviSelectHIO[0x18], 0, 0);
}

extern "C" void dNavi_startSe(s32 id, s32 arg);
extern "C" void dNavi_startStreamVoice(s32);
extern "C" void fn_800BD00C(u8* self);
extern "C" BOOL fn_800BC784(u8* p) {
    BOOL done = FALSE;
    int a, b;
    if (*(s16*)(p + 0xe2) == 0) {
        dNavi_startSe(0xa4, 0);
    }
    FadeParam* d = (FadeParam*)g_naviSelectHIO;
    u8 n = d->unk10;
    a = fn_800BD710(p, *(s16*)(p + 0xe2), d->unkC, lbl_80300CE8, n, 0, 0);
    d = (FadeParam*)g_naviSelectHIO;
    n = d->unk18;
    b = fn_800BD938(p, *(s16*)(p + 0xe2) - d->unk11, d->unk14, lbl_80300CE8, n, 0, 0);
    ++*(s16*)(p + 0xe2);
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xe2) = 0;
        p[0xe6] = 0;
        fn_800BD00C(p);
        dNavi_startStreamVoice(0x2a);
        if (*(u8*)(lbl_802B7CA0 + 0x141a) == 0) {
            p[0xe4] = 2;
        } else {
            (*(u8**)(p + 0x34))[0xb0] = 0;
        }
        done = TRUE;
    }
    return done;
}

extern "C" void dNavi_startSe(s32, s32);
extern "C" BOOL fn_800BC8A4(u8* p) {
    BOOL ret = FALSE;
    int a;
    int b;
    if (*(s16*)(p + 0xe2) == 0) {
        dNavi_startSe(0xa6, 0);
    }
    FadeParam* d = (FadeParam*)g_naviSelectHIO;
    u8 n = d->unk10;
    a = fn_800BD710(p, *(s16*)(p + 0xe2) - d->unk11, lbl_80300CE8, d->unkC, n, 0, 1);
    d = (FadeParam*)g_naviSelectHIO;
    n = d->unk18;
    b = fn_800BD938(p, *(s16*)(p + 0xe2), lbl_80300CE8, d->unk14, n, 0, 1);
    (*(s16*)(p + 0xe2))++;
    if (a == 1 && b == 1) {
        ret = TRUE;
        *(s16*)(p + 0xe2) = 0;
    }
    return ret;
}

extern "C" void fn_801E10DC(void* p, void* q);
extern "C" void fn_800BD3BC(void* p);
extern "C" void fn_8017A4F8(void* p);
struct NaviState_800BC984;
typedef void (NaviState_800BC984::*NaviStateFn_800BC984)();
extern NaviStateFn_800BC984 lbl_80287A60[];
extern "C" void fn_800BC984(NaviState_800BC984* p) {
    ((u8*)p)[0xe4] = 0;
    (p->*lbl_80287A60[((u8*)p)[0xd4]])();
    fn_800BD3BC(p);
    fn_8017A4F8(*(void**)((u8*)p + 8));
}

extern "C" void fn_800BC9E0(u8* p) {
    if (*(u32*)(lbl_802B7CA0 + 0x3440) == 0) {
        return;
    }
    *(u8*)(*(u8**)(p + 0x34) + 0xb0) = 1;
    p[0xe4] = 2;
    p[0xd4] = 1;
}

extern "C" void fn_800BCDD4(u8* p) {
    s32 v;
    fn_8002F9B4();
    *(u8*)(*(u8**)(p + 0x34) + 0xb0) = 0;
    fn_8002FA24(*(s32*)(lbl_802BB0FC + 0x420));
    v = lbl_802FD350[p[0x40]];
    *(s32*)(lbl_802BB0FC + 0x420) = v;
    *(s32*)(lbl_802BB0FC + 0x424) = v;
    p[0xe5] = g_naviSelectHIO[0x1b];
    p[0xd4] = 3;
}

extern "C" void fn_800BD00C(u8* p);
extern "C" void fn_800BCE58(u8* p) {
    if (p[0xe5] != 0) {
        p[0xe5]--;
    } else {
        p[0xe6] = 1;
        fn_800BD00C(p);
        p[0xd4] = 1;
    }
}

extern "C" s32 dNavi_getPlayingVoice(void* p);
extern "C" void fn_8002F9B4(void);
extern u8 lbl_802BB0FC[];
extern u8 g_naviSelectHIO[];
extern "C" s32 fn_800BDA50(u8* p, s16 frame, u8 frameNum, s32 curve);
extern "C" void fn_800BCEAC(u8* p) {
    if (dNavi_getPlayingVoice(p) == 0) {
        if (p[0xe0] == 3) {
            fn_8002F9B4();
        }
        p[0xe1] = p[0xe0];
        p[0xd4] = 2;
    }
}

extern "C" void fn_800BCF00(u8* p) {
    if (dNavi_getPlayingVoice(p) == 0) {
        fn_8002F9B4();
        *(s32*)(lbl_802BB0FC + 0x420) = 0;
        *(s32*)(lbl_802BB0FC + 0x424) = 0;
        p[0xe5] = 0x1e;
        p[0xd4] = 6;
    }
}

extern "C" void fn_800BCF5C(u8* p) {
    if (p[0xe5] != 0) {
        p[0xe5]--;
    } else {
        p[0xe1] = 3;
        p[0xd4] = 2;
    }
}

extern "C" void fn_800BCF88(void) {}

extern "C" void fn_800BCF8C(u8* p) {
    *(u8*)(*(u8**)(p + 0x34) + 0xb0) = 1;
    p[0xe4] = 2;
    p[0xd4] = 1;
}

extern "C" void fn_800BD00C(u8* p) {
    *(s32*)(p + 0x48) = 0;
    *(*(u8**)(p + 0x34) + 0xb0) = 1;
}

extern "C" void fn_800BD024(u8* p) {
    if (*(*(u8**)(p + 0x34) + 0xb0) != 0) {
        s32 n;
        u8* q;
        *(s32*)(p + 0x48) = *(s32*)(p + 0x48) + 1;
        q = *(u8**)(p + 0x44);
        n = *(s32*)(p + 0x48);
        if (n >= *(s16*)(q + 6)) {
            *(s32*)(p + 0x48) = n - *(s16*)(q + 6);
        }
        *(f32*)(*(u8**)(p + 0x44) + 8) = (f32)*(s32*)(p + 0x48);
    }
}

extern u8 lbl_802FD350[];
extern "C" void fn_8002FA24(s32 a);
extern "C" void fn_800BD090(u8* p) {
    s32 i;
    u8* q = p;
    for (i = 0; i < 3; i++) {
        if (p[i + 0x88] != 0) {
            if (p[i + 0x88] == 1) {
                *(s32*)(q + 0x7c) = *(s32*)(q + 0x7c) + 1;
                if (*(s32*)(q + 0x7c) >= *(s16*)(*(u8**)(q + 0x70) + 6)) {
                    p[i + 0x88] = 0;
                }
            } else {
                *(s32*)(q + 0x7c) = *(s32*)(q + 0x7c) - 1;
                if (*(s32*)(q + 0x7c) == 0) {
                    p[i + 0x88] = 0;
                }
            }
            *(f32*)(*(u8**)(q + 0x70) + 8) = (f32)*(s32*)(q + 0x7c);
        }
        q += 4;
    }
}

extern "C" void fn_800BD268(u8* p);
extern "C" void fn_800BD190(u8* p);
extern "C" void fn_800BD144(u8* p) {
    if (p[0xb9] == 1) {
        fn_800BD268(p);
    } else {
        p[0xb9] = 1;
    }
    fn_800BD190(p);
}

extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, u32, u32);
extern "C" void NaviMessage_writeText(void*, u32, u32, u32, u32, u16, u32, u32);
extern "C" u16 lbl_802FD328[4];
extern "C" u16 lbl_802FD330[4];
extern "C" void fn_800BD190(u8* p) {
    u8* q;
    NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
    q = p + ((p[0xb8] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0x9c), 0, *(u32*)(q + 0x90), 0, lbl_802FD328[p[0x40]], 0, 0);
    NaviMessage_setPicturePanes(*(void**)(p + 0xc), 0, 0, 0, 0);
    q = p + ((p[0xb8] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0xc), *(u32*)(q + 0xb0), 0, *(u32*)(q + 0xa4), 0, lbl_802FD330[p[0x40]], 0, 0);
}

extern "C" void fn_800BD268(u8* param_1) {
    Unk800BB070* p = (Unk800BB070*)param_1;
    p->count = 0;
    p->objs[p->sel]->v9(0);
    p->objs[p->sel ^ 1]->v9(p->vals[p->sel ^ 1]);
    p->objs2[p->sel]->v9(0);
    p->objs2[p->sel ^ 1]->v9(p->vals2[p->sel ^ 1]);
    p->sel ^= 1;
}

extern "C" void fn_800BD344(u8* p) {
    if (p[0xb9] != 0) {
        s32 r = fn_800BDA50(p, p[0xba], g_naviSelectHIO[0x19], 0);
        p[0xba]++;
        if (r == 1) {
            p[0xba] = 0;
            p[0xb9] = 0;
            p[0xb8] ^= 1;
        }
    }
}

extern "C" void fn_800BD3BC(void* param_1) {
    u8* p = (u8*)param_1;
    if (*(u8*)(*(u8**)(p + 0xcc) + 0xb0) != 0 || *(u8*)(*(u8**)(p + 0xd0) + 0xb0) != 0) {
        *(s32*)(p + 0xdc) = *(s32*)(p + 0xdc) + 1;
        s16 s = *(s16*)(*(u8**)(p + 0xd8) + 6);
        if (*(s32*)(p + 0xdc) >= s) {
            *(s32*)(p + 0xdc) = *(s32*)(p + 0xdc) - s;
        }
        *(f32*)(*(u8**)(p + 0xd8) + 8) = (f32)*(s32*)(p + 0xdc);
    }
}

extern f32 lbl_80300CFC, lbl_80300D00;
#pragma opt_propagation off
extern "C" void fn_800BD438(u8* p) {
    f32 pos[3];
    pos[0] = lbl_80300CFC;
    pos[1] = lbl_80300D00;
    pos[2] = *(f32*)(*(u8**)(lbl_802B7CA0 + 0x13e4) + 0xe0);
    switch (p[0x40]) {
    case 0:
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x4c, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x4d, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        break;
    case 1:
        pos[2] = lbl_80300CE8;
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x48, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x49, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x4a, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x4b, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        break;
    case 2:
        pos[2] = lbl_80300CE8;
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x44, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x45, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x46, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        if (g_dPa_control) {
            dPa_control_set(g_dPa_control, 8, 0x47, pos, 0, 0, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
        }
        break;
    }
}
#pragma opt_propagation reset
extern "C" int fn_800BD710(void* param_1, s16 param_2, f32 param_3, f32 param_4, u8 param_5, u32 unused, s32 param_7) {
    u8* p = (u8*)param_1;
    if (param_2 < 0) {
        return 0;
    }
    s32 idx = param_2;
    s32 max = param_5;
    if (idx > max) {
        return 1;
    }
    f32 rate = fn_800BDD94(param_1, max, idx);
    f32 d = rate * (param_4 - param_3);
    (*(VObj_800BD938**)(p + 0x14))->v4(*(f32*)(p + 0x18) + (param_3 + d), *(f32*)(p + 0x1c));
    (*(VObj_800BD938**)(p + 0xbc))->v4(*(f32*)(p + 0xc0) + (param_3 + d), *(f32*)(p + 0xc4));
    if (param_7 != 2) {
        if (param_7 == 1) {
            rate = lbl_80300D04 - rate;
        }
        (*(VObj_800BD938**)(p + 0x14))->v9((s32)((f32)p[0x20] * rate));
        (*(VObj_800BD938**)(p + 0xbc))->v9((s32)((f32)p[0xc8] * rate));
        s32 side = p[0xb8];
        f32 alpha = p[0x98 + side];
        ((VObj_800BD938**)(p + 0x90))[side]->v9((s32)(alpha * rate));
        side = p[0xb8];
        alpha = p[0xac + side];
        ((VObj_800BD938**)(p + 0xa4))[side]->v9((s32)(alpha * rate));
    }
    return 0;
}

extern "C" int fn_800BD938(void* param_1, s16 param_2, f32 param_3, f32 param_4, u8 param_5, u32 unused, s32 param_7) {
    u8* p = (u8*)param_1;
    if (param_2 < 0) {
        return 0;
    }
    s32 idx = param_2;
    s32 max = param_5;
    if (idx > max) {
        return 1;
    }
    f32 t = fn_800BDD94(param_1, max, idx);
    f32 d = t * (param_4 - param_3);
    (*(VObj_800BD938**)(p + 0x24))->v4(*(f32*)(p + 0x28), *(f32*)(p + 0x2c) + (param_3 + d));
    if (param_7 != 2) {
        if (param_7 == 1) {
            t = lbl_80300D04 - t;
        }
        (*(VObj_800BD938**)(p + 0x24))->v9((s32)((f32)*(u8*)(p + 0x30) * t));
    }
    return 0;
}

extern "C" s32 fn_800BDA50(u8* p, s16 frame, u8 frameNum, s32 curve) {
    if (frame < 0) {
        return 0;
    }
    s32 idx = frame;
    s32 max = frameNum;
    if (idx > max) {
        return 1;
    }
    f32 rate = fn_800BDD94(p, max, idx);
    s32 side = p[0xb8] ^ 1;
    f32 a0 = p[0x98 + side];
    ((VObj_800BD938**)(p + 0x90))[side]->v9((s32)(a0 * rate));
    side = p[0xb8];
    f32 rest = lbl_80300D04 - rate;
    f32 a1 = p[0x98 + side];
    ((VObj_800BD938**)(p + 0x90))[side]->v9((s32)(a1 * rest));
    side = p[0xb8] ^ 1;
    f32 a2 = p[0xac + side];
    ((VObj_800BD938**)(p + 0xa4))[side]->v9((s32)(a2 * rate));
    side = p[0xb8];
    f32 a3 = p[0xac + side];
    ((VObj_800BD938**)(p + 0xa4))[side]->v9((s32)(a3 * rest));
    return 0;
}

extern "C" void fn_800BDC20(u8* p) {
    char* base = lbl_802B7CA0 + 0x1424;
    fn_80060794(base, base + 0xfc, base + 0x100, p + 4);
}

// Deletes the navigator select screen's J2DScreen and animations and frees the archive's resources. The last screen
// alive also takes the tuning values off the HIO debug tool.
extern "C" void NaviSelectScreen_delete(u8* self) {
    NaviSelectScreen* select = (NaviSelectScreen*)self;
    delete (J2DPane*)select->screen;
    delete (NaviSelectAnm*)select->cursorAnm;
    delete (NaviSelectAnm*)select->zoomAnms[0];
    delete (NaviSelectAnm*)select->zoomAnms[1];
    delete (NaviSelectAnm*)select->zoomAnms[2];
    delete (NaviSelectAnm*)select->newAnm;
    ((NaviSelectArchive*)select->archive)->removeResourceAll();

    s8 childNo = ((NaviSelectHIO*)g_naviSelectHIO)->childNo;
    if (childNo >= 0 && --((NaviSelectHIO*)g_naviSelectHIO)->useCount == 0) {
        mDoHIO_deleteChild(g_mDoHIO_root + 4, childNo);
        ((NaviSelectHIO*)g_naviSelectHIO)->childNo = -1;
    }
}

extern "C" void fn_800BDFBC(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300CE8;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800BE020(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80287BCC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
