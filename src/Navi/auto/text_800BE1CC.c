#include "types.h"
#include "Navi/d_anm_player.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/JKernel/JKRArchive.h"
struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800be1cc-0x800c43d8 (61 functions). split_file divides it into the game's real files.

extern void* lbl_80288148[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_802B7CA0[];
extern f32 lbl_80300D34;
extern void* g_dPa_control;
extern "C" void* dPa_control_set(void*, int, u16, void*, void*, void*, int, int, int, int, int);
extern f32 lbl_80300D50;
struct VObj_800C36D8 {
    virtual void v0();
    virtual void v1();
    virtual void move(f32, f32);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int);
};
extern "C" f32 fn_800C4104(void* p, u8 b, s16 idx);
extern "C" int fn_800C36D8(char* p, short idx, u8 n, int a, int b);
extern "C" void fn_800C157C(char* p);
extern "C" s32 fn_800C3798(void* p, s16 idx, u8 b, f32 f, f32 g, s32 c, s32 d);
extern "C" void fn_800C1D1C(u8* p);
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void* fn_8015FDA8(void*, void*);
extern "C" void* fn_800C40D8(void* p, void* q);
extern "C" void fn_8017A4F8(void* p);
extern u8 lbl_802BB0FC[];
extern u8 lbl_802C562C[];
extern "C" s32 fn_800C3494(void* p = 0);
extern "C" s32 fn_800C3900(void* p, s16 idx, u8 b, s32 c);
extern "C" s32 fn_800C3A1C(void* p, s16 idx, u8 b, s32 c, s32 d);
extern "C" s32 fn_800C3B30(void* p, s16 idx, u8 b, f32 f, f32 g, s32 c, s32 d);
extern "C" void dNavi_startSe(s32 a, s32 b);
extern "C" s32 fn_800C3570(void* p, s16 idx, u8 b, f32 f, f32 g, s32 c, s32 d);
extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void NaviMessage_setPicturePanes(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void NaviMessage_writeText(void* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" s32 fn_8002F168(void* p);
extern u8 lbl_80287F74[];
extern u8 lbl_802313EC[];
extern "C" u8 fn_800F0E14(void* p, u8 b);
extern u8 g_mDoHIO_root[];
extern u8 lbl_80287BD8[];
extern u32 lbl_802FEC90;
extern "C" u8 mDoHIO_createChild(void* a, void* b, void* c);
extern "C" void fn_800BE284(u8* p);
extern "C" void fn_800BE2E0(u8* p);
extern "C" void fn_800BF404(u8* p);
extern "C" void fn_800BFCD8(u8* p);
extern "C" void fn_800C07D0(u8* p);
extern "C" void fn_800C1108(u8* p);
extern "C" void fn_800BE1CC(u8* p) {
    if ((s8)lbl_802C562C[4] < 0) {
        lbl_802C562C[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_80287BD8, lbl_802C562C);
    }
    *(s32*)(lbl_802C562C + 8) += 1;
    *(u32*)(p + 4) = lbl_802FEC90;
    fn_800BE2E0(p);
    fn_800BF404(p);
    fn_800BFCD8(p);
    fn_800C07D0(p);
    fn_800C1108(p);
    fn_800BE284(p);
    p[0x212] = 0x17;
}

extern "C" void fn_800BE284(u8* p) {
    *(u32*)(p + 0x254) = 0;
    *(u32*)(p + 0x25c) = 0;
    *(u32*)(p + 0x258) = 0;
    *(u32*)(p + 0x260) = 0;
    *(u32*)(p + 0x224) = 0;
    *(u32*)(p + 0x228) = 0;
    *(u32*)(p + 0x22c) = 0;
    *(u32*)(p + 0x230) = 0;
    *(u32*)(p + 0x234) = 0;
    *(u32*)(p + 0x238) = 0;
    *(u32*)(p + 0x23c) = 0;
    *(u32*)(p + 0x240) = 0;
    *(u32*)(p + 0x244) = 0;
    *(u32*)(p + 0x248) = 0;
    *(u32*)(p + 0x24c) = 0;
    *(u32*)(p + 0x250) = 0;
    p[0x21d] = 0;
    p[0x222] = 0;
    p[0x213] = 0;
    p[0x21c] = 0;
    *(u16*)(p + 0x214) = 0;
}

extern "C" void fn_800C11D4(u8* p);
extern "C" void fn_800C1108(u8* p) {
    *(s16*)(p + 0x21e) = 0;
    fn_800C3570(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0xc), lbl_80300D34, 0, 0);
    fn_800C36D8((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 0);
    fn_800C3798(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0x10), lbl_80300D34, 0, 0);
    fn_800C3A1C(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 0);
    fn_800C11D4(p);
    *(u16*)(p + 0x220) = lbl_802C562C[0x18];
}

#pragma use_lmw_stmw off
extern "C" void fn_800C11D4(u8* p) {
    for (s32 i = 0; i < 12; i++) {
        s32 v;
        s32 c = fn_800F0E14(lbl_802B7CA0, lbl_802313EC[i]);
        if (lbl_802313EC[i] == ((u8*)lbl_802B7CA0)[0x1419]) {
            v = p[0x223];
            p[0x210] = c - v;
        } else {
            v = c;
        }
        if (v != 0) {
            *(*(u8**)(p + i * 4 + 0x68) + 0xb0) = 1;
        }
    }
}

extern "C" void fn_800C2780(u8* p);
extern "C" void fn_800C2AFC(u8* p);
extern "C" void fn_800C3064(u8* self);
extern "C" void fn_800C2A7C(u8* p);
extern "C" void fn_800C1278(u8* p) {
    struct State {};
    typedef void (State::*Action)();
    extern Action lbl_80287DAC[];
    p[0x222] = 0;
    switch (*(s32*)(lbl_802BB0FC + 0xf4)) {
    case 159:
        if (!(*(u16*)(p + 0x214) & 1)) {
            *(u16*)(p + 0x214) |= 1;
            p[0x213] = 1;
            p[0x212] = 0;
        }
        break;
    case 161:
        if (!(*(u16*)(p + 0x214) & 2)) {
            *(u16*)(p + 0x214) |= 2;
            p[0x21c] = 1;
            p[0x213] = 2;
            p[0x212] = 6;
        }
        break;
    case 163:
        if (!(*(u16*)(p + 0x214) & 4)) {
            *(u16*)(p + 0x214) |= 4;
            *(u32*)(lbl_802BB0FC + 0x108) |= 0x2000;
            p[0x212] = 23;
        }
        break;
    case 175:
        if (!(*(u16*)(p + 0x214) & 8)) {
            *(u16*)(p + 0x214) |= 8;
            (*(u8**)(p + 0x1ac))[0xb0] = 1;
            fn_800C2780(p);
            p[0x213] = 3;
            p[0x212] = 11;
        }
        break;
    case 176:
        if (!(*(u16*)(p + 0x214) & 16)) {
            *(u16*)(p + 0x214) |= 16;
            (*(u8**)(p + 0x1e4))[0xb0] = 1;
            (*(u8**)(p + 0x1ec))[0xb0] = 1;
            fn_800C2AFC(p);
            p[0x213] = 4;
            p[0x212] = 16;
        }
        break;
    case 177:
        if (!(*(u16*)(p + 0x214) & 32)) {
            *(u16*)(p + 0x214) |= 32;
            fn_800C3064(p);
            *(s16*)(p + 0x220) = 29;
            p[0x212] = 17;
        }
        break;
    case 178:
        if (!(*(u16*)(p + 0x214) & 64)) {
            *(u16*)(p + 0x214) |= 64;
            p[0x21d] = 1;
        }
        break;
    }
    (((State*)p)->*lbl_80287DAC[p[0x212]])();
    fn_800C2A7C(p);
}

#pragma use_lmw_stmw reset
extern "C" void fn_800C1440(u8* p) {
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 r = fn_800C3570(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0xc), lbl_80300D34, 0, 0);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (r == 1) {
        *(s16*)(p + 0x21e) = 0;
        *(u16*)(p + 0x220) = lbl_802C562C[0x19];
        p[0x212] = 1;
    }
}

extern "C" void fn_800C14DC(char* p) {
    if (*(u16*)(p + 0x220) != 0) {
        (*(u16*)(p + 0x220))--;
    } else {
        s32 r = fn_800C36D8(p, *(s16*)(p + 0x21e), lbl_802C562C[0x15], 0, 0);
        (*(s16*)(p + 0x21e))++;
        if (r == 1) {
            *(s16*)(p + 0x21e) = 0;
            *(u16*)(p + 0x220) = lbl_802C562C[0x1a];
            p[0x211] = 0;
            p[0x264] = 0;
            fn_800C157C(p);
            p[0x212] = 2;
        }
    }
}

extern "C" f32* fn_80177B10(void*);
extern f32 lbl_80300D38;
extern f32 lbl_80300D3C;
extern "C" void fn_800C157C(char* p) {
    char* q = p;
    for (int i = 0; i < 12; i++, q += 4) {
        if ((*(u8**)(q + 0x68))[0xb0]) {
            f32 pos[3];
            pos[0] = *(f32*)(p + 0x30) + fn_80177B10(*(void**)(p + 0x60))[0] + fn_80177B10(*(void**)(q + 0x68))[0] - lbl_80300D38;
            pos[1] = *(f32*)(p + 0x34) + fn_80177B10(*(void**)(p + 0x60))[1] + fn_80177B10(*(void**)(q + 0x68))[1] - lbl_80300D3C;
            pos[2] = lbl_80300D34;
            *(void**)(q + 0x224) = g_dPa_control ? dPa_control_set(g_dPa_control, 8, 0x6f, pos, 0, 0, 0xff, 0, 0, 0, 0) : 0;
        }
    }
}

extern "C" s32 fn_80030390(u8 a);
extern "C" void fn_800C17CC(u8* p, s32 idx);
extern "C" void fn_800C1698(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        (*(u16*)(p + 0x220))--;
        return;
    }
    s32 idx = fn_80030390(((u8*)lbl_802B7CA0)[0x1419]);
    if (p[0x210] == 1 && ((u8**)(p + 0x68))[idx][0xb0] != 0) {
        p[0x211]++;
    }
    ((u8**)(p + 0x68))[idx][0xb0] = 1;
    fn_800C17CC(p, idx);
    fn_8002F358(0x105, 0);
    p[0x211]++;
    if (p[0x210] > p[0x211]) {
        *(u16*)(p + 0x220) = lbl_802C562C[0x1a];
        p[0x212] = 2;
    } else {
        NaviMessage_setPicturePanes(*(void**)(p + 0x28), 0, 0, 0, 0);
        u8* q = p + p[0x56] * 4;
        NaviMessage_writeText(*(void**)(p + 0x28), *(u32*)(q + 0x58), 0, *(u32*)(q + 0x4c), 0, 0x284, 0, 0);
        p[0x212] = 3;
    }
}

extern "C" void fn_800C17CC(u8* p, s32 idx) {
    f32 pos[3];
    pos[2] = lbl_80300D34;
    u8* q;
    void* pane = (*(J2DPane**)(p + 0xc))->search(0x705f6361726477ULL);
    q = p + idx * 4;
    pos[0] = *(f32*)(p + 0x30) + fn_80177B10(pane)[0] + fn_80177B10(*(void**)(q + 0x68))[0] - lbl_80300D38;
    pos[1] = *(f32*)(p + 0x34) + fn_80177B10(pane)[1] + fn_80177B10(*(void**)(q + 0x68))[1] - lbl_80300D3C;
    void* effect = g_dPa_control ? dPa_control_set(g_dPa_control, 8, 0x28, pos, 0, 0, 0xff, 0, 0, 0, 0) : 0;
    ((void**)(p + 0x254))[p[0x264]] = effect;
    effect = g_dPa_control ? dPa_control_set(g_dPa_control, 8, 0x29, pos, 0, 0, 0xff, 0, 0, 0, 0) : 0;
    ((void**)(p + 0x25c))[p[0x264]] = effect;
    p[0x264]++;
}

extern "C" void fn_800C1968(u8* p) {
    if (fn_8002F168(p) != 1) {
        p[0x222] = 2;
        *(u16*)(p + 0x220) = 0xe;
        p[0x212] = 4;
    }
}

extern "C" void fn_800C1ABC(u8* p);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800C19B4(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        (*(u16*)(p + 0x220))--;
        return;
    }
    s32 r = fn_800C3494(p);
    if (lbl_802C562C[0x16] != 0) {
        fn_800C11D4(p);
        fn_800C1ABC(p);
        p[0x212] = 0;
    } else if (r == 1) {
        p[0x222] = 1;
        fn_800C1ABC(p);
        p[0x212] = 5;
    }
}
#pragma pop

extern "C" void fn_80130974(u8* obj);
extern "C" void fn_800C1ABC(u8* p) {
    s32 i;
    u8* q = p;
    for (i = 0; i < 2; i++, q += 4) {
        if (*(u8**)(q + 0x254) != NULL) {
            fn_80130974(*(u8**)(q + 0x254));
            u8* o = *(u8**)(q + 0x254);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(q + 0x254) = NULL;
        }
        if (*(u8**)(q + 0x25c) != NULL) {
            fn_80130974(*(u8**)(q + 0x25c));
            u8* o = *(u8**)(q + 0x25c);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(q + 0x25c) = NULL;
        }
    }
    for (i = 0; i < 12; i++, p += 4) {
        if (*(u8**)(p + 0x224) != NULL) {
            fn_80130974(*(u8**)(p + 0x224));
            u8* o = *(u8**)(p + 0x224);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(p + 0x224) = NULL;
        }
    }
}

extern "C" void fn_800C1BB8(u8* p) {
    s32 iVar1;
    s32 iVar2;
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9c, 0);
    }
    iVar1 = fn_800C3570(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], lbl_80300D34, *(f32*)(lbl_802C562C + 0xc), 0, 1);
    iVar2 = fn_800C36D8((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 1);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(s16*)(p + 0x21e) = 0;
        p[0x213] = 0;
        *(u32*)(lbl_802BB0FC + 0x108) |= 0x1000;
        p[0x212] = 0x17;
    }
}

extern "C" void fn_800C1C90(u8* p) {
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 r = fn_800C3798(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0x10), lbl_80300D34, 0, 0);
    (*(s16*)(p + 0x21e))++;
    if (r == 1) {
        fn_800C1D1C(p);
        *(s16*)(p + 0x21e) = 0;
    }
}

extern "C" void fn_800C2364(u8* p) {
    fn_8002F358(0x8e, 0);
    *(*(u8**)(p + 0x194) + 0xb0) = 1;
    NaviMessage_setPicturePanes(*(void**)(p + 0x28), 0, 0, 0, 0);
    u8* q = p + ((p[0x182] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0x28), *(u32*)(q + 0x184), 0, *(u32*)(q + 0x178), 0, 0x285, 1, 0);
    p[0x212] = 7;
}

extern "C" void fn_800C23F8(u8* p) {
    *(*(u8**)(p + 0x19c) + 0xb0) = 1;
    *(*(u8**)(p + 0x1a0) + 0xb0) = 1;
    p[0x212] = 7;
}

extern "C" void fn_800C2418(u8* p) {
    *(*(u8**)(p + 0x190) + 0xb0) = 0;
    *(*(u8**)(p + 0x1a4) + 0xb0) = 1;
    NaviMessage_setPicturePanes(*(void**)(p + 0x28), 0, 0, 0, 0);
    u8* q = p + ((p[0x182] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0x28), *(u32*)(q + 0x184), 0, *(u32*)(q + 0x178), 0, 0x296, 1, 0);
    p[0x212] = 7;
}

extern "C" void fn_800C24AC(u8* p) {
    fn_8002F358(0x8e, 0);
    *(*(u8**)(p + 0x194) + 0xb0) = 1;
    void* r = fn_800C40D8(p, lbl_80287F74);
    ((void (*)(void*, void*, s32))(*(u32*)(**(u32**)(p + 0x194) + 0x110)))(*(void**)(p + 0x194), r, 0);
    NaviMessage_setPicturePanes(*(void**)(p + 0x28), 0, 0, 0, 0);
    u8* q = p + ((p[0x182] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0x28), *(u32*)(q + 0x184), 0, *(u32*)(q + 0x178), 0, 0x286, 1, 0);
    p[0x212] = 7;
}

extern "C" void fn_800C256C(u8* p) {
    s32 a = fn_800C3900(p, *(s16*)(p + 0x21e), lbl_802C562C[0x15], 0);
    s32 b = fn_800C3A1C(p, *(s16*)(p + 0x21e), lbl_802C562C[0x15], 0, 0);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0x21e) = 0;
        p[0x182] = p[0x182] ^ 1;
        p[0x212] = 8;
    }
}

extern "C" void fn_800C2610(u8* p) {
    if ((*(u32*)(lbl_802BB0FC + 0x108) & 0x4000) == 0) {
        return;
    }
    p[0x222] = 2;
    *(u16*)(p + 0x220) = 0xe;
    p[0x212] = 9;
}

extern "C" void fn_800C2640(u8* p) {
    u16 n;
    p[0x220] = p[0x220];
    n = *(u16*)(p + 0x220);
    if (n != 0) {
        *(u16*)(p + 0x220) = n - 1;
    } else {
        if (fn_800C3494() == 1) {
            p[0x222] = 1;
            p[0x212] = 10;
        }
    }
}

extern "C" void fn_800C269C(u8* p) {
    s32 iVar1;
    s32 iVar2;
    u32 v;
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9c, 0);
    }
    iVar1 = fn_800C3798(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], lbl_80300D34, *(f32*)(lbl_802C562C + 0x10), 0, 1);
    iVar2 = fn_800C3A1C((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 1);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (iVar1 == 1 && iVar2 == 1) {
        *(s16*)(p + 0x21e) = 0;
        v = *(u32*)(lbl_802BB0FC + 0x108) & ~0x4000;
        *(u32*)(lbl_802BB0FC + 0x108) = v;
        *(u32*)(lbl_802BB0FC + 0x108) = v | *(u32*)(p + 0x218);
        p[0x213] = 0;
        p[0x212] = 0x17;
    }
}

extern u8 lbl_80287F88[];
extern "C" s32 fn_8002192C(void);
extern "C" void fn_800C2780(u8* p) {
    s32 r30 = (*(u32*)(lbl_802BB0FC + 0x40) >> 1) & 1;
    s32 v = fn_8002192C();
    s32 r29 = lbl_802B7CA0[r30 + (((1 - v) == 0) << 1) + 0x3ec] * 4;
    *(u8*)(*(u8**)(p + r29 + 0x1c0) + 0xb0) = 1;
    NaviMessage_setPicturePanes(*(void**)(p + 0x28), 0, 0, 0, 0);
    NaviMessage_writeText(*(void**)(p + 0x28), *(s32*)(p + 0x1c0), 0, *(s32*)(p + 0x1bc), 0, *(u16*)(lbl_80287F88 + r29 + r30 * 2 - 4), 0, 0);
}

extern "C" void fn_800C2850(u8* p) {
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 r = fn_800C3B30(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0x10), lbl_80300D34, 0, 0);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (r == 1) {
        *(s16*)(p + 0x21e) = 0;
        p[0x1d8] = 1;
        dNavi_startSe(0x96, 0);
        p[0x212] = 0xc;
    }
}

extern "C" void fn_800C28F0(u8* p) {
    if (fn_8002F168(p) != 1) {
        *(u16*)(p + 0x220) = lbl_802C562C[0x1e];
        p[0x212] = 0xd;
    }
}

extern "C" void fn_800C293C(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        *(u16*)(p + 0x220) = *(u16*)(p + 0x220) - 1;
        return;
    }
    p[0x222] = 2;
    *(u16*)(p + 0x220) = 10;
    p[0x212] = 0xe;
}

extern "C" void fn_800C2970(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        *(u16*)(p + 0x220) -= 1;
    } else if (fn_800C3494() == 1) {
        p[0x222] = 1;
        p[0x212] = 0xf;
    }
}

extern "C" void fn_800C29CC(u8* p) {
    s32 iVar1;
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9c, 0);
    }
    iVar1 = fn_800C3B30(p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], lbl_80300D34, *(f32*)(lbl_802C562C + 0x10), 0, 1);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (iVar1 == 1) {
        *(s16*)(p + 0x21e) = 0;
        *(u8*)(*(u32*)(p + 0x1ac) + 0xb0) = 0;
        p[0x1d8] = 0;
        p[0x213] = 0;
        *(u32*)(lbl_802BB0FC + 0x10c) |= 1;
        p[0x212] = 0x17;
    }
}

extern "C" void fn_800C2A7C(u8* p) {
    if (p[0x1d8] != 0) {
        ((NaviAnmPlayer*)(p + 0x1d0))->play();
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" s32 fn_800C301C(u8* p, u8* a, u8* b) {
    p[0x12c] = a[0];
    p[0x12d] = a[1];
    p[0x12e] = a[2];
    p[0x12f] = a[3];
    p[0x128] = b[0];
    p[0x129] = b[1];
    p[0x12a] = b[2];
    p[0x12b] = b[3];
    return 1;
}

extern void* g_dPa_control;
extern u8 lbl_8028809C[];
extern "C" void* dPa_control_set(void*, int, u16, void*, void*, void*, int, int, int, int, int);
extern "C" void fn_800C3064(u8* self) {
    struct Save { u8 pad[0x3ec]; u8 rank[4]; };
    s32 mode = (*(u32*)(lbl_802BB0FC + 0x40) >> 1) & 1;
    s32 idx = mode + (fn_8002192C() == 1 ? 1 : 0) * 2;
    Save& s = *(Save*)lbl_802B7CA0;
    u8 rank = s.rank[idx];
    f32 pos[3];
    pos[0] = -304.0f;
    pos[1] = -224.0f;
    pos[2] = 0.0f;
    fn_8002F358(0x76, 0);
    struct T { u16 v[3][2]; };
    T& t = *(T*)lbl_8028809C;
    u16 id = t.v[rank - 1][mode];
    if (g_dPa_control != nullptr) {
        dPa_control_set(g_dPa_control, 9, id, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
    if (g_dPa_control != nullptr) {
        dPa_control_set(g_dPa_control, 9, 0x85, pos, 0, 0, 0xff, 0, 0, 0, 0);
    }
}

extern "C" int fn_800C3D60(char* p, short idx, u8 n, int, int b);
extern "C" int fn_800C3C48(char* p, short idx, u8 n, f32 a, f32 b, int c, int d);
extern "C" void fn_800C3178(u8* p) {
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 a = fn_800C3D60((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 0);
    s32 b = fn_800C3C48((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], *(f32*)(lbl_802C562C + 0xc), lbl_80300D34, 0, 0);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0x21e) = 0;
        p[0x212] = 0x17;
    }
}

extern "C" void fn_800C3240(u8* p) {
    u16 n = *(u16*)(p + 0x220);
    if (n != 0) {
        *(u16*)(p + 0x220) = n - 1;
        return;
    }
    *(u8*)(*(u32*)(p + 0x1fc) + 0xb0) = 1;
    p[0x212] = 0x12;
}

extern "C" void fn_800C3270(u8* p) {
    if (fn_8002F168(p) != 1) {
        *(u16*)(p + 0x220) = 0x46;
        p[0x212] = 0x13;
    }
}

extern "C" void fn_800C32B4(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        *(u16*)(p + 0x220) = *(u16*)(p + 0x220) - 1;
    } else {
        if (fn_8002F168(p) != 1) {
            *(u16*)(p + 0x220) = lbl_802C562C[0x1f];
            p[0x212] = 0x14;
        }
    }
}

extern "C" void fn_800C3318(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        *(u16*)(p + 0x220) = *(u16*)(p + 0x220) - 1;
        return;
    }
    p[0x222] = 2;
    *(u16*)(p + 0x220) = 10;
    p[0x212] = 0x15;
}

extern "C" void fn_800C334C(u8* p) {
    if (*(u16*)(p + 0x220) != 0) {
        *(u16*)(p + 0x220) = *(u16*)(p + 0x220) - 1;
    } else {
        if (fn_800C3494() == 1) {
            p[0x222] = 1;
            p[0x212] = 0x16;
        }
    }
}

extern "C" void fn_800C33A8(u8* p) {
    if (*(s16*)(p + 0x21e) == 0) {
        dNavi_startSe(0x9a, 0);
    }
    s32 a = fn_800C3D60((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], 0, 1);
    s32 b = fn_800C3C48((char*)p, *(s16*)(p + 0x21e), lbl_802C562C[0x14], lbl_80300D34, *(f32*)(lbl_802C562C + 0xc), 0, 1);
    *(s16*)(p + 0x21e) = *(s16*)(p + 0x21e) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0x21e) = 0;
        (*(u8**)(p + 0x1ac))[0xb0] = 0;
        p[0x213] = 0;
        *(u32*)((u8*)lbl_802BB0FC + 0x10c) |= 2;
        p[0x212] = 0x17;
    }
}

extern "C" void fn_800C3490(void) {
}

extern "C" s32 fn_800C3570(void* self, s16 idx, u8 n, f32 x, f32 y, s32 curve, s32 fade) {
    u8* p = (u8*)self;
    if (idx < 0) {
        return 0;
    }
    int frame = idx;
    int count = n;
    if (frame > count) {
        return 1;
    }
    f32 rate = fn_800C4104(p, count, frame);
    f32 offset = rate * (y - x);
    (*(VObj_800C36D8**)(p + 0x2c))->move(*(f32*)(p + 0x30), *(f32*)(p + 0x34) + (x + offset));
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300D50 - rate;
        }
        (*(VObj_800C36D8**)(p + 0x2c))->v7((int)(p[0x38] * rate));
        int index = p[0x56];
        f32 alpha = p[index + 0x54];
        ((VObj_800C36D8**)(p + 0x4c))[index]->v7((int)(alpha * rate));
    }
    return 0;
}

extern "C" int fn_800C36D8(char* p, short idx, u8 n, int a, int b) {
    float f;
    if (idx < 0) {
        return 0;
    }
    if (idx > n) {
        return 1;
    }
    f = fn_800C4104(p, n, idx);
    if (b != 2) {
        if (b == 1) {
            f = lbl_80300D50 - f;
        }
        (*(VObj_800C36D8**)(p + 0x60))->v7((int)((float)*(u8*)(p + 0x64) * f));
    }
    return 0;
}

extern "C" s32 fn_800C3798(void* obj, s16 idx, u8 n, f32 x, f32 y, s32 curve, s32 fade) {
    u8* p = (u8*)obj;
    if (idx < 0) return 0;
    int frame = idx, count = n;
    if (frame > count) return 1;
    f32 rate = fn_800C4104(p, count, frame);
    f32 offset = rate * (y - x);
    (*(VObj_800C36D8**)(p + 0x158))->move(*(f32*)(p + 0x15c) + (x + offset), *(f32*)(p + 0x160));
    if (fade != 2) {
        if (fade == 1) rate = 1.0f - rate;
        (*(VObj_800C36D8**)(p + 0x158))->v7(p[0x164] * rate);
        int side = p[0x182];
        f32 alpha = p[0x180 + side];
        ((VObj_800C36D8**)(p + 0x178))[side]->v7(alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_800C3900(void* obj, s16 frame, u8 frameNum, s32 curve) {
    if (frame < 0) {
        return 0;
    }
    u8* p = (u8*)obj;
    int t = frame, n = frameNum;
    if (t > n) {
        return 1;
    }
    f32 rate = fn_800C4104(p, n, t);
    s32 nextSide = p[0x182] ^ 1;
    f32 nextAlpha = p[0x180 + nextSide];
    ((VObj_800C36D8**)(p + 0x178))[nextSide]->v7((s32)(nextAlpha * rate));
    s32 shownSide = p[0x182];
    ((VObj_800C36D8**)(p + 0x178))[shownSide]->v7((s32)(p[0x180 + shownSide] * (lbl_80300D50 - rate)));
    return 0;
}

extern "C" s32 fn_800C3A1C(void* self, s16 idx, u8 n, s32 curve, s32 fade) {
    u8* p = (u8*)self;
    if (idx < 0) {
        return 0;
    }
    int frame = idx;
    int count = n;
    if (frame > count) {
        return 1;
    }
    f32 rate = fn_800C4104(p, count, frame);
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300D50 - rate;
        }
        (*(VObj_800C36D8**)(p + 0x190))->v7((int)(p[0x198] * rate));
        (*(VObj_800C36D8**)(p + 0x1a4))->v7((int)(p[0x1a8] * rate));
    }
    return 0;
}

extern "C" s32 fn_800C3B30(void* self, s16 idx, u8 n, f32 x, f32 y, s32 curve, s32 fade) {
    u8* p = (u8*)self;
    if (idx < 0) {
        return 0;
    }
    int frame = idx;
    int count = n;
    if (frame > count) {
        return 1;
    }
    f32 rate = fn_800C4104(p, count, frame);
    f32 offset = rate * (y - x);
    (*(VObj_800C36D8**)(p + 0x1ac))->move(*(f32*)(p + 0x1b0) + (x + offset), *(f32*)(p + 0x1b4));
    if (fade != 2) {
        if (fade == 1) {
            rate = lbl_80300D50 - rate;
        }
        (*(VObj_800C36D8**)(p + 0x1ac))->v7((int)(p[0x1b8] * rate));
    }
    return 0;
}

extern "C" int fn_800C3C48(char* p, s16 t, u8 a, f32 x, f32 y, int b, int c) {
    if (t < 0) return 0;
    int frame = t;
    int count = a;
    if (frame > count) return 1;
    f32 rate = fn_800C4104(p, count, frame);
    f32 offset = rate * (y - x);
    VObj_800C36D8* pane = *(VObj_800C36D8**)(p + 0x1ec);
    pane->move(*(f32*)(p + 0x1f4), *(f32*)(p + 0x1f8) + (x + offset));
    if (c != 2) {
        if (c == 1) rate = 1.0f - rate;
        (*(VObj_800C36D8**)(p + 0x1ec))->v7((u8)p[0x1f0] * rate);
    }
    return 0;
}

extern "C" int fn_800C3D60(char* p, short idx, u8 n, int, int b) {
    float f;
    if (idx < 0) {
        return 0;
    }
    if (idx > n) {
        return 1;
    }
    f = fn_800C4104(p, n, idx);
    if (b != 2) {
        if (b == 1) {
            f = lbl_80300D50 - f;
        }
        (*(VObj_800C36D8**)(p + 0x1e4))->v7((int)((float)*(u8*)(p + 0x1e8) * f));
    }
    return 0;
}

extern "C" BOOL fn_80060794(void* a, void* b, void* c, void* d);
extern "C" void fn_800C3E20(u8* p) {
    char* a;
    switch (p[0x213]) {
    case 0:
        break;
    case 1:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0xfc, a + 0x100, p + 0x8);
        break;
    case 2:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0xfc, a + 0x100, p + 0x10);
        break;
    case 3:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0xfc, a + 0x100, p + 0x18);
        break;
    case 4:
        a = lbl_802B7CA0 + 0x1424;
        fn_80060794(a, a + 0x204, a + 0x208, p + 0x20);
        break;
    }
}

extern "C" void mDoHIO_deleteChild(void*, s8);
extern "C" void fn_800C3EE8(u8* p) {
    delete *(J2DPane**)(p + 0xc);
    delete *(J2DPane**)(p + 0x14);
    delete *(J2DPane**)(p + 0x1c);
    delete *(J2DPane**)(p + 0x24);
    delete *(J2DPane**)(p + 0x1d0);
    (*(JKRArchive**)(p + 4))->removeResourceAll();
    s32 i;
    u8* q;
    for (i = 0, q = p; i < 2; i++, q += 4) {
        if (*(u8**)(q + 0x254) != NULL) {
            fn_80130974(*(u8**)(q + 0x254));
            u8* o = *(u8**)(q + 0x254);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(q + 0x254) = NULL;
        }
        if (*(u8**)(q + 0x25c) != NULL) {
            fn_80130974(*(u8**)(q + 0x25c));
            u8* o = *(u8**)(q + 0x25c);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(q + 0x25c) = NULL;
        }
    }
    u8* r;
    for (i = 0, r = p; i < 12; i++, r += 4) {
        if (*(u8**)(r + 0x224) != NULL) {
            fn_80130974(*(u8**)(r + 0x224));
            u8* o = *(u8**)(r + 0x224);
            *(u32*)(o + 0xf4) |= 1;
            *(s32*)(o + 0x24) = 1;
            *(u8**)(r + 0x224) = NULL;
        }
    }
    s8 child = lbl_802C562C[4];
    if (child >= 0 && --*(s32*)(lbl_802C562C + 8) == 0) {
        mDoHIO_deleteChild(g_mDoHIO_root + 4, child);
        *(s8*)(lbl_802C562C + 4) = -1;
    }
}

extern "C" void* fn_800C40D8(void* param_1, void* param_2) {
    return fn_8015FDA8(param_2, *(void**)((u8*)param_1 + 4));
}

extern "C" void fn_800C432C(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80300D34;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_800C4390(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80288148;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
