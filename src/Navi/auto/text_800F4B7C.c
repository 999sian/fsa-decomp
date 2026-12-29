#include "types.h"

struct NaviAnmFrame {
    u8 pad[6];
    s16 frameMax;
    f32 frame;
    s16 getFrameMax() const { return frameMax; }
};
extern char lbl_802C5A84[];
extern "C" s32 fn_801086F8(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern char g_mDoHIO_root[];
extern char lbl_8028D72C[];
extern "C" void mDoHIO_deleteChild(void* p);
extern "C" u8 fn_801081D0(char*);
extern "C" void fn_800F4D3C(void*);
extern "C" void fn_800FE858(char*);
extern "C" void fn_801080E8(void*);
extern "C" void fn_8002F7C0(void*, s32);
extern "C" void fn_801071C4(void* self);
extern f64 lbl_80301210;
extern "C" void fn_8017A4F8(void* p);
extern "C" s32 fn_80108B20(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 fn_80108C38(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 fn_80108D50(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern f32 lbl_80301204;
extern "C" s32 fn_80108928(void* self, s16 a, u8 b, f32 c, s32 d, s32 e, f32 f, f32 g, f32 h);
extern "C" void fn_80106CBC(void* self);
extern "C" s32 fn_801095A4(void* self, s16 a, u8 b, f32 c, f32 d, s32 e, s32 f);
extern "C" s32 fn_801096BC(void* self, s16 a, u8 b, void* c, s32 d);
extern "C" s32 fn_8002F87C(void);
extern "C" void dNavi_startSe(void* p, s32 off);
extern "C" void fn_8002F7C0(void* p, s32 b);
extern "C" s32 fn_80108810(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);

struct VObj_800A1A64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800f4b7c-0x80109cbc (185 functions). split_file divides it into the game's real files.

struct VObj_800F4B7CListener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(f32 a, f32 b);
};

struct VObj_80103560 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8 a);
};

struct Unk80104320 {
    u8 pad[0x238];
    VObj_80103560* objs[2];
    u8 pad2[8];
    u8 vals[2];
    u8 pad3[2];
    VObj_80103560* objs2[2];
    u8 vals2[2];
    u8 sel;
    u8 pad4[3];
    u8 flag;
};

struct Unk80103560 {
    u8 pad[0x498];
    VObj_80103560* objs[2];
    u8 vals[2];
    u8 pad2[0x524 - 0x4a2];
    u8 sel;
    u8 pad3;
    u8 count;
};

struct VObj_80103664 {
    virtual void v0();
    virtual void v1();
    virtual void v2(f32 a, f32 b);
};

struct Unk80103664 {
    u8 pad[0x46c];
    VObj_80103664* obj;
    u8 pad2[0x4cc - 0x470];
    s8 i2;
    s8 i1;
    u8 pad3[2];
    f32 a[3][6];
    f32 b[3];
};

extern "C" s32 fn_801092B8(void* self, s16 a, u8 b, s32 c);
extern "C" void fn_8017A4F8(void* p);
extern char lbl_802C5A84[];

extern void* lbl_8028E960[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" s32 dNavi_getPlayingVoice(void* p);
extern "C" s32 fn_80108030(void* p);
extern "C" void fn_8002F358(s32 a, s32 b);
extern "C" void fn_8002F198(void);
extern "C" void fn_80030418(s32 a, s32 b);
extern "C" f32 fn_801099E8(void* self, s32 duration, s32 frame, s32 curve);
struct Pane_800F4B7C {
    virtual void v0();
    virtual void v1();
    virtual void move(f32 x, f32 y);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void setAlpha(u8 alpha);
};
extern f32 lbl_80301208;
struct VObj_80108104 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
};
struct VObj_801096BC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(s32 a);
};
extern char lbl_802B7CA0[];
extern char lbl_802BB0FC[];
extern f32 lbl_80301204;
extern "C" void fn_80179CB4(void*, void*, f32, f32);
extern "C" void* fn_8015FDA8(void*, void*);
extern u8 lbl_8028D80C[];
extern u32 lbl_802FECA4;
extern "C" u8 mDoHIO_createChild(void* a, void* b, void* c);
extern "C" void fn_800F4D38(void* p);
extern "C" void fn_800FFB98(void* p);
extern "C" void fn_800FFBA4(void* p);
extern f32 lbl_803011E0;
extern f32 lbl_803011E4;
extern f32 lbl_803011E8;
extern f32 lbl_803011EC;
extern f32 lbl_803011F0;
extern f32 lbl_803011F4;
extern f32 lbl_803011F8;
extern f32 lbl_803011FC;
extern f32 lbl_80301200;
extern "C" void fn_800F4B7C(u8* p) {
    f32 f0 = lbl_80301200;
    f32 f1 = lbl_803011FC;
    f32 f2 = lbl_803011F8;
    f32 f3 = lbl_803011F4;
    f32 f4 = lbl_803011F0;
    f32 f5 = lbl_803011EC;
    f32 f6 = lbl_803011E8;
    f32 f7 = lbl_803011E4;
    f32 f8 = lbl_803011E0;

    *(void**)(p + 0x0) = lbl_8028E960;
    *(s8*)(p + 0x4) = -1;
    *(u32*)(p + 0x8) = 0;
    *(f32*)(p + 0xc) = f8;
    *(u8*)(p + 0x10) = 10;
    *(f32*)(p + 0x14) = f7;
    *(u8*)(p + 0x18) = 10;
    *(f32*)(p + 0x1c) = f8;
    *(u8*)(p + 0x20) = 10;
    *(u8*)(p + 0x21) = 4;
    *(u8*)(p + 0x22) = 30;
    *(u8*)(p + 0x23) = 200;
    *(u8*)(p + 0x24) = 0;
    *(u8*)(p + 0x25) = 15;
    *(u8*)(p + 0x26) = 15;
    *(f32*)(p + 0x28) = f6;
    *(f32*)(p + 0x2c) = f5;
    *(u8*)(p + 0x3d) = 5;
    *(f32*)(p + 0x44) = f7;
    *(f32*)(p + 0x40) = f4;
    *(u8*)(p + 0x48) = 30;
    *(u8*)(p + 0x49) = 30;
    *(u8*)(p + 0x30) = 15;
    *(f32*)(p + 0x34) = f3;
    *(f32*)(p + 0x38) = f2;
    *(u8*)(p + 0x3c) = 10;
    *(f32*)(p + 0x4c) = f8;
    *(u8*)(p + 0x50) = 10;
    *(f32*)(p + 0x54) = f1;
    *(u8*)(p + 0x58) = 10;
    *(u8*)(p + 0x59) = 5;
    *(u8*)(p + 0x5a) = 15;
    *(f32*)(p + 0x5c) = f8;
    *(u8*)(p + 0x60) = 10;
    *(u8*)(p + 0x61) = 10;
    *(u8*)(p + 0x62) = 30;
    *(u8*)(p + 0x63) = 180;
    *(u8*)(p + 0x64) = 90;
    *(f32*)(p + 0x68) = f0;
}

extern "C" void fn_800F4C70(u8* p) {
    if ((s8)lbl_802C5A84[4] < 0) {
        lbl_802C5A84[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_8028D80C, lbl_802C5A84);
    }
    *(s32*)(lbl_802C5A84 + 8) += 1;
    *(u32*)(p + 4) = lbl_802FECA4;
    fn_800F4D38(p);
    fn_800FFB98(p);
    fn_800FFBA4(p);
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x44) = 0;
    p[0x1e0] = 0;
    p[0x1e1] = 0;
    p[0x256] = 0;
    *(u32*)(p + 0x238) = 0;
    *(u32*)(p + 0x23c) = 0;
    p[0xf2] = 0;
    p[0x194] = 0;
    p[0xee] = 0;
}

extern "C" void fn_800F4D38(void* p) {}

extern "C" void fn_800F7DAC(void) {}

extern char lbl_802995B0[];
extern char lbl_80286A4C[];
extern char lbl_80286A30[];
extern "C" void* fn_800F7E40(void* param_1, s16 param_2);
extern "C" void fn_801E0CC4(void*, void*);
extern "C" void* fn_800F7DB0(void** p, s16 param_2) {
    if (p != 0) {
        p[0] = lbl_802995B0;
        fn_801E0CC4(p[0xc], (void*)fn_800F7E40);
        if (&p[8] != 0) {
            p[8] = lbl_80286A4C;
        }
        if (p != 0) {
            p[0] = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_8015AB1C(void*);
extern "C" void* fn_800F7E40(void* param_1, s16 param_2) {
    if (param_1) {
        fn_8015AB1C(*(void**)((u8*)param_1 + 4));
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800FFB98(void* p) { *(s16*)((u8*)p + 0xec) = 0; }

extern "C" void fn_800FFBA4(void* p) {
    *(unsigned char*)((char*)p + 0x4cc) = 0;
    *(unsigned char*)((char*)p + 0x4cd) = 0;
    *(unsigned char*)((char*)p + 0x193) = 0;
    *(unsigned char*)((char*)p + 0xf1) = 0;
}

extern "C" BOOL fn_800FFBBC(void)
{
    return TRUE;
}

extern "C" BOOL fn_800FFBC4(void);
extern "C" BOOL fn_800FFBC4(void)
{
    return TRUE;
}

struct NaviState_800FFBCC;
typedef void (NaviState_800FFBCC::*NaviStateFn_800FFBCC)();
extern NaviStateFn_800FFBCC lbl_8028DD1C[];
extern "C" void fn_800FFBCC(NaviState_800FFBCC* p) {
    ((u8*)p)[0xf2] = 0;
    (p->*lbl_8028DD1C[((u8*)p)[0xee]])();
}

extern "C" void fn_800FFC0C(u8* p) {
    switch (p[0x52a]) {
    case 0:
        p[0x193] = 0;
        p[0x188] = 1;
        p[0xee] = 1;
        fn_800F4D3C(p);
        fn_801080E8(p);
        p[0x193] = 1;
        ((u8*)*(void**)(p + 0xd4))[0xb0] = 1;
        fn_8002F7C0((void*)6, 0);
        *(s16*)(p + 0x528) = 0x10e;
        p[0xf2] = 2;
        p[0x188] = 0;
        p[0x194] = 1;
        p[0x189] = 1;
        break;
    case 1:
        fn_800FE858((char*)p);
        ((u8*)*(void**)(p + 0x45c))[0xb0] = 1;
        ((u8*)*(void**)(p + 0x488))[0xb0] = 1;
        p[0x194] = 2;
        p[0xee] = 3;
        break;
    case 2:
        p[0x45b] = 0;
        p[0x45a] = 0;
        *(s8*)(p + 0x459) = -1;
        p[0x280] = (*(u32*)(lbl_802B7CA0 + 0x3f4) >> 11) & 1;
        fn_80106CBC(p);
        {
            s32 fn_80108928(void*, s16, u8, s32, s32, f32, f32, f32, f32);
            fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0, 0, *(f32*)(lbl_802C5A84 + 0x34), 0.0f, 0.0f, 0.0f);
        }
        p[0x194] = 3;
        p[0xee] = 7;
        break;
    }
}

extern "C" void fn_80108104(char*);
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_800FFD58(NaviState_800FFBCC* self) {
    extern NaviStateFn_800FFBCC lbl_8028E250[];
    extern u8 g_naviPads[];
    u8* p = (u8*)self;
    *(u16*)(p + 0x18c) = 0;
    *(u16*)(p + 0x18e) = 0;
    u8* pad = g_naviPads;
    int bit = 1;
    int index0 = 0;
    if ((bit << index0) & (u8)lbl_802BB0FC[0xec]) {
        *(u16*)(p + 0x18c) |= pad[0x32] & 1;
        *(u16*)(p + 0x18e) |= (pad[0x33] >> 7) & 1;
    }
    pad += 0x50;
    int index1 = 1;
    if ((bit << index1) & (u8)lbl_802BB0FC[0xec]) {
        *(u16*)(p + 0x18c) |= pad[0x32] & 1;
        *(u16*)(p + 0x18e) |= (pad[0x33] >> 7) & 1;
    }
    pad += 0x50;
    int index2 = 2;
    if ((bit << index2) & (u8)lbl_802BB0FC[0xec]) {
        *(u16*)(p + 0x18c) |= pad[0x32] & 1;
        *(u16*)(p + 0x18e) |= (pad[0x33] >> 7) & 1;
    }
    pad += 0x50;
    int index3 = 3;
    if ((bit << index3) & (u8)lbl_802BB0FC[0xec]) {
        *(u16*)(p + 0x18c) |= pad[0x32] & 1;
        *(u16*)(p + 0x18e) |= (pad[0x33] >> 7) & 1;
    }
    if (*(u16*)(p + 0x18e) && !p[0x188]) {
        p[0x188] = 1;
        p[0x18a] = p[0x189];
        p[0x189] = 0x4a;
    }
    (self->*lbl_8028E250[p[0x189]])();
    fn_80108104((char*)p);
}
#pragma pop
extern u8 lbl_802FF189;
extern "C" void fn_800FFEF0(void* param_1) {
    dNavi_startSe((void*)0xab, 0);
    fn_8002F7C0((void*)0x33, 0);
    *(u8*)((u8*)param_1 + 0xf2) = 9;
    if (*(u8*)((u8*)param_1 + 0x190) != 0) {
        lbl_802FF189 = 1;
        *(u8*)((u8*)param_1 + 0x190) = 0;
    }
    u8 bVar1 = *(u8*)((u8*)param_1 + 0x18a);
    if (bVar1 < 0xd) {
        if (bVar1 == 1) {
            *(s16*)((u8*)param_1 + 0xec) = *(u8*)(lbl_802C5A84 + 0x10);
        } else {
            *(s16*)((u8*)param_1 + 0xec) = 0;
        }
        *(u8*)((u8*)param_1 + 0x189) = 0xc;
    } else {
        if (bVar1 >= 0x43) {
            *(s16*)((u8*)param_1 + 0xec) = *(u8*)(lbl_802C5A84 + 0x10);
        } else {
            *(s16*)((u8*)param_1 + 0xec) = 0;
        }
        *(u8*)((u8*)param_1 + 0x189) = 0x44;
    }
}

extern "C" void fn_800FFFBC(u8* p) {
    if (fn_8002F87C() == 0 && fn_801081D0((char*)p) == 1) {
        fn_800F4D3C(p);
        fn_801080E8(p);
        p[0x193] = 1;
        ((u8*)(*(void**)(p + 0xd4)))[0xb0] = 1;
        fn_8002F7C0((void*)6, 0);
        *(s16*)(p + 0x528) = 0x10e;
        p[0xf2] = 2;
        p[0x188] = 0;
        p[0x194] = 1;
        p[0x189] = 1;
    }
}

extern "C" void fn_80100054(void* param_1) {
    u16 t = *(u16*)((u8*)param_1 + 0x528);
    *(u16*)((u8*)param_1 + 0x528) = t - 1;
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        *(u8*)((u8*)param_1 + 0xf2) = 1;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        dNavi_startSe((void*)0xad, 0);
        *(u16*)((u8*)param_1 + 0xec) = (u8)lbl_802C5A84[0x10];
        *(u8*)((u8*)param_1 + 0x189) = 6;
    }
    if (*(u16*)((u8*)param_1 + 0x528) == 0) {
        *(u8*)((u8*)param_1 + 0x189) = 2;
    }
}

extern "C" void fn_801000D8(void* param_1) {
    if (*(s16*)((u8*)param_1 + 0xec) == 0) {
        dNavi_startSe((void*)0x9a, 0);
    }
    s32 iVar1 = fn_801086F8(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 0, *(f32*)(lbl_802C5A84 + 0xc), lbl_80301204);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)((u8*)param_1 + 0x189) = 3;
    }
}

extern "C" void fn_80100164(void* param_1) {
    if (fn_8002F87C() != 0) {
        if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
            *(u8*)((u8*)param_1 + 0xf2) = 1;
            *(u8*)((u8*)param_1 + 0x188) = 1;
            dNavi_startSe((void*)0xad, 0);
            *(u8*)((u8*)param_1 + 0x189) = 6;
        }
    } else {
        *(u8*)((u8*)param_1 + 0xf2) = 0xb;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0xef) = 8;
        *(u8*)((u8*)param_1 + 0x189) = 4;
    }
}

extern "C" void fn_801001E8(u8* p) {
    if (p[0xef] != 0) {
        p[0xef]--;
    } else {
        p[0xf2] = 2;
        p[0xef] = 8;
        p[0x189] = 5;
    }
}

extern "C" void fn_8010021C(u8* p) {
    if (p[0xef] != 0) {
        p[0xef]--;
    } else {
        p[0x188] = 0;
        if (*(u16*)(p + 0x18c) != 0) {
            p[0xf2] = 0xe;
            p[0x188] = 1;
            dNavi_startSe((void*)0xad, 0);
            p[0x189] = 6;
        }
    }
}

extern "C" void fn_80100294(void* param_1) {
    if (*(s16*)((u8*)param_1 + 0xec) == 0) {
        dNavi_startSe((void*)0x9c, 0);
    }
    s32 iVar1 = fn_801086F8(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)(*(u32*)((u8*)param_1 + 0xe4) + 0xb0) = 0;
        *(u8*)(*(u32*)((u8*)param_1 + 0xe8) + 0xb0) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 7;
    }
}

extern "C" void fn_80100334(void* param_1) {
    if (*(s16*)((u8*)param_1 + 0xec) == 0) {
        dNavi_startSe((void*)0x9a, 0);
    }
    s32 iVar1 = fn_801086F8(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 0, *(f32*)(lbl_802C5A84 + 0xc), lbl_80301204);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)((u8*)param_1 + 0x188) = 0;
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        fn_8002F7C0((void*)0x35, 0);
        *(u8*)((u8*)param_1 + 0x189) = 8;
    }
}

extern "C" void fn_8010046C(void* param_1) {
    u8* p = (u8*)param_1;
    if (p[0xef] != 0) {
        p[0xef]--;
    } else {
        p[0xf2] = 2;
        p[0xef] = 8;
        p[0x189] = 10;
    }
}

extern "C" void fn_80100524(void* param_1) {
    if (fn_8002F87C() == 0) {
        if (*(s16*)((u8*)param_1 + 0xec) == 0) {
            dNavi_startSe((void*)0x9c, 0);
        }
        s32 iVar1 = fn_801086F8(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
        *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
        if (iVar1 == 1) {
            *(s16*)((u8*)param_1 + 0xec) = 0;
            *(u8*)(*(u32*)((u8*)param_1 + 0xd4) + 0xb0) = 0;
            *(u8*)(*(u32*)((u8*)param_1 + 0x128) + 0xb0) = 0;
            *(u8*)(*(u32*)((u8*)param_1 + 0xf4) + 0xb0) = 1;
            *(u8*)(*(u32*)((u8*)param_1 + 0x114) + 0xb0) = 1;
            *(u8*)(*(u32*)((u8*)param_1 + 0x11c) + 0xb0) = 0;
            *(u8*)((u8*)param_1 + 0x189) = 0xd;
        }
    }
}

extern "C" void fn_801005E8(u8* p) {
    extern void* lbl_802FECA8;
    struct Resource {
        virtual ~Resource();
    };
    struct Archive {
        virtual void v08();
        virtual void v0C();
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1C();
        virtual void v20();
        virtual void v24();
    };
    if (fn_8002F87C() == 0) {
        s16& frame = *(s16*)(p + 0xec);
        if (!frame) dNavi_startSe((void*)0x9c, 0);
        s32 result = fn_801086F8(p, frame, lbl_802C5A84[0x10], 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
        frame++;
        if (result != 1) return;
        frame = 0;
        delete *(Resource**)(p + 0x14);
        delete *(Resource**)(p + 0x1c);
        delete *(Resource**)(p + 0x120);
        delete *(Resource**)(p + 0x138);
        delete *(Resource**)(p + 0x130);
        delete *(Resource**)(p + 0x140);
        delete *(Resource**)(p + 0x144);
        delete *(Resource**)(p + 0x148);
        delete *(Resource**)(p + 0x154);
        delete *(Resource**)(p + 0x158);
        delete *(Resource**)(p + 0x15c);
        delete *(Resource**)(p + 0x168);
        delete *(Resource**)(p + 0x178);
        delete *(Resource**)(p + 0x180);
        delete *(Resource**)(p + 0x17c);
        *(Resource**)(p + 0x120) = 0;
        *(Resource**)(p + 0x138) = 0;
        *(Resource**)(p + 0x130) = 0;
        *(Resource**)(p + 0x140) = 0;
        *(Resource**)(p + 0x144) = 0;
        *(Resource**)(p + 0x148) = 0;
        *(Resource**)(p + 0x154) = 0;
        *(Resource**)(p + 0x158) = 0;
        *(Resource**)(p + 0x15c) = 0;
        *(Resource**)(p + 0x168) = 0;
        *(Resource**)(p + 0x178) = 0;
        *(Resource**)(p + 0x180) = 0;
        *(Resource**)(p + 0x17c) = 0;
        ((Archive*)lbl_802FECA8)->v24();
        p[0x194] = 0;
        p[0xee] = 0x21;
    }
}

extern "C" void fn_8010095C(void* param_1) {
    if (fn_8002F87C() != 0) {
        if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
            dNavi_startSe((void*)0xad, 0);
            fn_8002F7C0((void*)0x8, 0);
            *(u32*)((u8*)param_1 + 0x124) = 0;
            *(u8*)((u8*)*(void**)((u8*)param_1 + 0x110) + 0xb0) = 1;
            *(u16*)((u8*)param_1 + 0x528) = 8;
            *(u8*)((u8*)param_1 + 0xf2) = 0xe;
            *(u8*)((u8*)param_1 + 0x188) = 1;
            *(u8*)((u8*)param_1 + 0x189) = 0x11;
        }
    } else {
        *(u8*)((u8*)param_1 + 0xf2) = 0xb;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0x189) = 0xf;
    }
}

extern "C" void fn_80100A08(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x10;
}

extern "C" void fn_80100A3C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        fn_8002F7C0((void*)0x8, 0);
        *(u32*)((u8*)param_1 + 0x124) = 0;
        *(u8*)((u8*)*(void**)((u8*)param_1 + 0x110) + 0xb0) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 0x11;
    }
}

extern "C" void fn_80100AD8(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x12;
}

extern "C" void fn_80100B0C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x13;
}

extern "C" void fn_80100B38(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        (*(u8**)(p + 0x110))[0xb0] = 0;
        (*(u8**)(p + 0x114))[0xb0] = 0;
        (*(u8**)(p + 0x11c))[0xb0] = 1;
        (*(u8**)(p + 0x128))[0xb0] = 0;
        (*(u8**)(p + 0x13c))[0xb0] = 0;
        (*(u8**)(p + 0x104))[0xb0] = 1;
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        *(s32*)(p + 0x124) = 0;
        fn_8002F7C0((void*)9, 0);
        p[0x189] = 0x19;
    } else {
        *(s32*)(p + 0x124) += 1;
        if (*(s32*)(p + 0x124) >= (*(Anm**)(p + 0x120))->getFrameMax()) {
            *(s32*)(p + 0x124) = (*(Anm**)(p + 0x120))->getFrameMax();
            VObj_80108104* obj = *(VObj_80108104**)(p + 0x114);
            *(f32*)((char*)obj + 0xcc) = 1.0f;
            *(f32*)((char*)obj + 0xd0) = 1.0f;
            obj->v9();
            (*(u8**)(p + 0x104))[0xb0] = 0;
            (*(u8**)(p + 0x114))[0xb0] = 0;
            p[0x193] = 0;
            (*(u8**)(p + 0x128))[0xb0] = 1;
            (*(u8**)(p + 0x13c))[0xb0] = 1;
            *(s32*)(p + 0x14c) = 0;
            p[0x189] = 0x14;
        }
        (*(Anm**)(p + 0x120))->frame = *(s32*)(p + 0x124);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" f32* fn_80177B10(void*);
extern "C" void fn_8006ED94(int,int,int,int,int,int,int,int);
extern f32 lbl_80301218;
extern f32 lbl_8030121C;
extern const s32 lbl_80301220[2];
#pragma fp_contract off
extern "C" void fn_80100C8C(u8* p) {
    if (*(u16*)(p + 0x18c)) {
        dNavi_startSe((void*)0xad, 0);
        (*(u8**)(p + 0x110))[0xb0] = 0;
        (*(u8**)(p + 0x114))[0xb0] = 0;
        (*(u8**)(p + 0x11c))[0xb0] = 1;
        (*(u8**)(p + 0x128))[0xb0] = 0;
        (*(u8**)(p + 0x13c))[0xb0] = 0;
        (*(u8**)(p + 0x104))[0xb0] = 1;
        *(s16*)(p + 0x528) = 8;
        p[0xf2] = 14;
        p[0x188] = 1;
        *(int*)(p + 0x124) = 0;
        fn_8002F7C0((void*)9, 0);
        if (p[0x190]) {
            lbl_802FF189 = 1;
            p[0x190] = 0;
        }
        p[0x189] = 25;
        return;
    }
    ++*(int*)(p + 0x14c);
    if (*(int*)(p + 0x14c) >= *(s16*)(*(u8**)(p + 0x144) + 6)) {
        (*(u8**)(p + 0x128))[0xb0] = 0;
        (*(u8**)(p + 0x13c))[0xb0] = 0;
        (*(u8**)(p + 0x104))[0xb0] = 1;
        f32* pane = *(f32**)(p + 0x114);
        f32 xPos = fn_80177B10(pane)[0];
        f32 x = (xPos + (pane[10] - pane[8]) / 2.0f) / lbl_8030121C;
        pane = *(f32**)(p + 0x114);
        f32 yPos = fn_80177B10(pane)[1];
        f32 y = (yPos + (pane[11] - pane[9]) / 2.0f) / lbl_8030121C;
        *(s16*)(lbl_802BB0FC + 0x2d4) = x;
        *(s16*)(lbl_802BB0FC + 0x2d6) = y;
        fn_8006ED94(0, 1, 1, 0, 1, 0, 0, 0);
        p[0x190] = 1;
        p[0xef] = lbl_802C5A84[0x63];
        p[0x189] = 21;
    }
    if (*(int*)(p + 0x14c) == 90) {
        dNavi_startSe((void*)0x34, 0);
    }
    (*(f32**)(p + 0x140))[2] = *(int*)(p + 0x14c);
    (*(f32**)(p + 0x144))[2] = *(int*)(p + 0x14c);
    (*(f32**)(p + 0x148))[2] = *(int*)(p + 0x14c);
    fn_8017A4F8(*(void**)(p + 0x1c));
}
#pragma fp_contract reset
extern "C" void fn_80100EFC(void* self) {
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)(*(u8**)(p + 0x110) + 0xb0) = 0;
        *(u8*)(*(u8**)(p + 0x114) + 0xb0) = 0;
        *(u8*)(*(u8**)(p + 0x11c) + 0xb0) = 1;
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        *(s32*)(p + 0x124) = 0;
        fn_8002F7C0((void*)9, 0);
        if (p[0x190] != 0) {
            lbl_802FF189 = 1;
            p[0x190] = 0;
        }
        p[0x189] = 0x19;
    } else {
        if (p[0xef] != 0) {
            p[0xef]--;
            if (p[0xef] == 0x78) {
                fn_8002F358(0x115, 0);
            }
        } else if (fn_8002F87C() == 0) {
            p[0xf2] = 0xb;
            p[0x188] = 1;
            *(u16*)(p + 0x528) = 8;
            p[0x189] = 0x16;
        }
    }
}

extern "C" void fn_80101004(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x17;
}

extern "C" void fn_80101038(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x18;
}

extern "C" void fn_80101064(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)(*(u8**)((u8*)param_1 + 0x110) + 0xb0) = 0;
        *(u8*)(*(u8**)((u8*)param_1 + 0x114) + 0xb0) = 0;
        *(u8*)(*(u8**)((u8*)param_1 + 0x11c) + 0xb0) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u32*)((u8*)param_1 + 0x124) = 0;
        fn_8002F7C0((void*)9, 0);
        *(u8*)((u8*)param_1 + 0x189) = 0x19;
    }
}

extern "C" void fn_801010F0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x1a;
}

extern "C" void fn_80101124(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x1b;
}

extern "C" void fn_80101150(void* self) {
    u8* p = (u8*)self;
    if (fn_8002F87C() != 0) {
        if (*(u16*)(p + 0x18c) != 0) {
            dNavi_startSe((void*)0xad, 0);
            fn_8002F7C0((void*)0xa, 0);
            *(u8*)(*(u8**)(p + 0x110) + 0xb0) = 1;
            *(s32*)(p + 0x124) = 0;
            *(f32*)(*(u8**)(p + 0x120) + 8) = (f32)*(s32*)(p + 0x124);
            fn_8017A4F8(*(void**)(p + 0x1c));
            *(u16*)(p + 0x528) = 8;
            *(u8*)(p + 0xf2) = 0xe;
            *(u8*)(p + 0x188) = 1;
            *(u8*)(p + 0x189) = 0x1f;
        }
    } else {
        *(u16*)(p + 0x528) = 8;
        *(u8*)(p + 0xf2) = 0xb;
        *(u8*)(p + 0x188) = 1;
        *(u8*)(p + 0x189) = 0x1c;
    }
}

extern "C" void fn_80101230(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x1d;
}

extern "C" void fn_80101264(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x1e;
}

extern "C" void fn_80101290(u8* p) {
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        fn_8002F7C0((void*)0xa, 0);
        *(u8*)(*(u8**)(p + 0x110) + 0xb0) = 1;
        *(s32*)(p + 0x124) = 0;
        *(f32*)(*(u8**)(p + 0x120) + 8) = (f32)((f64)*(s32*)(p + 0x124) - lbl_80301210);
        fn_8017A4F8(*(void**)(p + 0x1c));
        *(u16*)(p + 0x528) = 8;
        *(u8*)(p + 0xf2) = 0xe;
        *(u8*)(p + 0x188) = 1;
        *(u8*)(p + 0x189) = 0x1f;
    }
}

extern "C" void fn_80101340(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x20;
}

extern "C" void fn_80101374(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x21;
}

extern "C" void fn_801013A0(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        (*(u8**)(p + 0x104))[0xb0] = 0;
        (*(u8**)(p + 0x128))[0xb0] = 1;
        (*(u8**)(p + 0x12c))[0xb0] = 1;
        *(s32*)(p + 0x134) = 0xb3;
        (*(Anm**)(p + 0x130))->frame = (f32)*(s32*)(p + 0x134);
        (*(Anm**)(p + 0x138))->frame = (f32)*(s32*)(p + 0x134);
        fn_8017A4F8(*(void**)(p + 0x1c));
        p[0x189] = 0x26;
    } else {
        *(s32*)(p + 0x124) += 1;
        if (*(s32*)(p + 0x124) >= (*(Anm**)(p + 0x120))->getFrameMax()) {
            *(s32*)(p + 0x124) = (*(Anm**)(p + 0x120))->getFrameMax();
            (*(u8**)(p + 0x104))[0xb0] = 0;
            *(s32*)(p + 0x134) = 0;
            (*(u8**)(p + 0x128))[0xb0] = 1;
            (*(u8**)(p + 0x12c))[0xb0] = 1;
            p[0xef] = lbl_802C5A84[0x62];
            p[0x189] = 0x22;
        }
        (*(Anm**)(p + 0x120))->frame = (f32)*(s32*)(p + 0x124);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_80101508(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        (*(u8**)(p + 0x104))[0xb0] = 0;
        (*(u8**)(p + 0x128))[0xb0] = 1;
        (*(u8**)(p + 0x12c))[0xb0] = 1;
        *(s32*)(p + 0x134) = 0xb3;
        (*(Anm**)(p + 0x130))->frame = (f32)*(s32*)(p + 0x134);
        (*(Anm**)(p + 0x138))->frame = (f32)*(s32*)(p + 0x134);
        fn_8017A4F8(*(void**)(p + 0x1c));
        p[0x189] = 0x26;
    } else {
        *(s32*)(p + 0x134) += 1;
        if (*(s32*)(p + 0x134) == 0x52)
            dNavi_startSe((void*)0x31, 0);
        if (*(s32*)(p + 0x134) >= 0xb3) {
            *(s32*)(p + 0x134) = 0xb3;
            if (!fn_8002F87C()) {
                *(u16*)(p + 0x528) = 8;
                p[0xf2] = 0xb;
                p[0x188] = 1;
                p[0x189] = 0x23;
            }
        }
        (*(Anm**)(p + 0x130))->frame = (f32)*(s32*)(p + 0x134);
        (*(Anm**)(p + 0x138))->frame = (f32)*(s32*)(p + 0x134);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_80101694(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x24;
}

extern "C" void fn_801016C8(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x25;
}

extern "C" void fn_801016F4(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 0x26;
    }
}

extern "C" void fn_80101754(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x27;
}

extern "C" void fn_80101788(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x28;
}

extern "C" void fn_801017B4(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        p[0xf2] = 0xe;
        p[0x188] = 1;
        *(u16*)(p + 0x528) = 8;
        p[0x189] = 0x2c;
    } else {
        *(s32*)(p + 0x134) += 1;
        if (*(s32*)(p + 0x134) == 0xdc) {
            dNavi_startSe((void*)0x38, 0);
        }
        if (*(s32*)(p + 0x134) == 0x17f) {
            dNavi_startSe((void*)0x30, 0);
        }
        if (*(s32*)(p + 0x134) == 0x173) {
            fn_8002F7C0((void*)0xb, 0);
        }
        if (*(s32*)(p + 0x134) >= (*(Anm**)(p + 0x130))->getFrameMax()) {
            *(s32*)(p + 0x134) = (*(Anm**)(p + 0x130))->getFrameMax();
            if (fn_8002F87C() == 0) {
                *(u16*)(p + 0x528) = 8;
                p[0xf2] = 0xb;
                p[0x188] = 1;
                p[0x189] = 0x29;
            }
        }
        (*(Anm**)(p + 0x130))->frame = *(s32*)(p + 0x134);
        (*(Anm**)(p + 0x138))->frame = *(s32*)(p + 0x134);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_80101900(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x2a;
}

extern "C" void fn_80101934(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x2b;
}

extern "C" void fn_80101960(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0x189) = 0x2c;
    }
}

extern "C" void fn_801019C0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
    } else {
        if (*(s16*)((u8*)param_1 + 0xec) == 0) {
            dNavi_startSe((void*)0x9c, 0);
        }
        s32 iVar1 = fn_80108810(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
        *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
        if (iVar1 == 1) {
            *(s16*)((u8*)param_1 + 0xec) = 0;
            *(u8*)(*(u32*)((u8*)param_1 + 0x12c) + 0xb0) = 0;
            *(u8*)(*(u32*)((u8*)param_1 + 0x150) + 0xb0) = 1;
            *(u32*)(lbl_802BB0FC + 0xf8) |= 0x20000000;
            fn_8002F7C0((void*)0x36, 0);
            *(u8*)((u8*)param_1 + 0x189) = 0x2d;
        }
    }
}

extern "C" void fn_80101A98(void* param_1) {
    s32 iVar1 = fn_8002F87C();
    if (iVar1 == 0) {
        if (*(s16*)((u8*)param_1 + 0xec) == 0) {
            dNavi_startSe((void*)0x9c, 0);
        }
        iVar1 = fn_80108810(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 0, *(f32*)(lbl_802C5A84 + 0xc), lbl_80301204);
        *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
        if (iVar1 == 1) {
            *(s16*)((u8*)param_1 + 0xec) = 0;
            *(u16*)((u8*)param_1 + 0x528) = 0x1e;
            *(u8*)((u8*)param_1 + 0x189) = 0x2e;
        }
    }
}

extern "C" void fn_80101B38(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x2f;
}

extern "C" void fn_80101BE0(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        (*(u8**)(p + 0x104))[0xb0] = 0;
        (*(u8**)(p + 0x128))[0xb0] = 1;
        (*(u8**)(p + 0x164))[0xb0] = 1;
        (*(u8**)(p + 0x150))[0xb0] = 0;
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        p[0x189] = 0x36;
    } else {
        if (*(s32*)(p + 0x160) == 0xc0) {
            dNavi_startSe((void*)0x35, 0);
        }
        if (*(s32*)(p + 0x160) == 0xef) {
            dNavi_startSe((void*)0x34, 0);
        }
        (*(s32*)(p + 0x160))++;
        if (*(s32*)(p + 0x160) >= (*(Anm**)(p + 0x158))->getFrameMax()) {
            *(s32*)(p + 0x160) = (*(Anm**)(p + 0x158))->getFrameMax();
            if (fn_8002F87C() == 0) {
                fn_8002F7C0((void*)0x38, 0);
                p[0x189] = 0x31;
            }
        }
        (*(Anm**)(p + 0x158))->frame = *(s32*)(p + 0x160);
        (*(Anm**)(p + 0x154))->frame = *(s32*)(p + 0x160);
        (*(Anm**)(p + 0x15c))->frame = *(s32*)(p + 0x160);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

#pragma push
#pragma fp_contract off
#pragma use_lmw_stmw off
extern "C" void fn_80101D4C(u8* p) {
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        (*(u8**)(p + 0x104))[0xb0] = 0;
        (*(u8**)(p + 0x128))[0xb0] = 1;
        (*(u8**)(p + 0x150))[0xb0] = 0;
        (*(u8**)(p + 0x164))[0xb0] = 1;
        *(s16*)(p + 0x528) = 8;
        p[0xf2] = 14;
        p[0x188] = 1;
        if (p[0x190] != 0) {
            lbl_802FF189 = 1;
            p[0x190] = 0;
        }
        p[0x189] = 0x36;
        return;
    }
    if (fn_8002F87C() == 0) {
        (*(u8**)(p + 0x128))[0xb0] = 0;
        (*(u8**)(p + 0x150))[0xb0] = 0;
        (*(u8**)(p + 0x104))[0xb0] = 1;
        (*(u8**)(p + 0x11c))[0xb0] = 0;
        fn_8002F358(0x68, 0);
        f32* pane = *(f32**)(p + 0x114);
        f32 xPos = fn_80177B10(pane)[0];
        f32 x1 = (xPos + (pane[10] - pane[8]) / 2.0f) / lbl_8030121C;
        pane = *(f32**)(p + 0x114);
        f32 yPos = fn_80177B10(pane)[1];
        f32 y1 = (yPos + (pane[11] - pane[9]) / 2.0f) / lbl_8030121C;
        pane = *(f32**)(p + 0x118);
        f32 xPos2 = fn_80177B10(pane)[0];
        f32 x2 = (xPos2 + (pane[10] - pane[8]) / 2.0f) / lbl_8030121C;
        pane = *(f32**)(p + 0x118);
        f32 yPos2 = fn_80177B10(pane)[1];
        f32 y2 = (yPos2 + (pane[11] - pane[9]) / 2.0f) / lbl_8030121C;
        *(s16*)(lbl_802BB0FC + 0x2d4) = x1;
        *(s16*)(lbl_802BB0FC + 0x2d6) = y1;
        *(s16*)(lbl_802BB0FC + 0x2e0) = x2;
        *(s16*)(lbl_802BB0FC + 0x2e2) = y2;
        s32 count = 2;
        for (s32 i = 0; i < 2; i++) {
            fn_8006ED94(0, i + 1, count, lbl_80301220[i], 1, 0, 0, 0);
            count = 0;
        }
        p[0x190] = 1;
        p[0xef] = lbl_802C5A84[0x63];
        p[0x189] = 0x32;
    }
}
#pragma pop

extern "C" void fn_80101FD0(void* self) {
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)(*(u8**)(p + 0x104) + 0xb0) = 0;
        *(u8*)(*(u8**)(p + 0x128) + 0xb0) = 1;
        *(u8*)(*(u8**)(p + 0x164) + 0xb0) = 1;
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        if (p[0x190] != 0) {
            lbl_802FF189 = 1;
            p[0x190] = 0;
        }
        p[0x189] = 0x36;
    } else {
        if (p[0xef] != 0) {
            p[0xef]--;
            if (p[0xef] == 0x78) {
                fn_8002F358(0x115, 0);
            }
        } else if (fn_8002F87C() == 0) {
            p[0xf2] = 0xb;
            p[0x188] = 1;
            *(u16*)(p + 0x528) = 8;
            p[0x189] = 0x33;
        }
    }
}

extern "C" void fn_801020C0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x34;
}

extern "C" void fn_801020F4(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x35;
}

extern "C" void fn_80102120(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)(*(u8**)((u8*)param_1 + 0x104) + 0xb0) = 0;
        *(u8*)(*(u8**)((u8*)param_1 + 0x128) + 0xb0) = 1;
        *(u8*)(*(u8**)((u8*)param_1 + 0x164) + 0xb0) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 0x36;
    }
}

extern "C" void fn_8010219C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x37;
}

extern "C" void fn_801021D0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
    } else {
        fn_8002F7C0((void*)0x39, 0);
        *(u32*)((u8*)param_1 + 0x16c) = 0;
        *(u8*)((u8*)param_1 + 0x188) = 0;
        *(u8*)((u8*)param_1 + 0x189) = 0x38;
    }
}

extern "C" void fn_80102230(void* self) {
    struct Anm {
        u8 pad[6];
        s16 frameMax;
        f32 frame;
        s16 getFrameMax() const { return frameMax; }
    };
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u16*)(p + 0x528) = 8;
        p[0xf2] = 0xe;
        p[0x188] = 1;
        p[0x189] = 0x3c;
    } else {
        if (*(s32*)(p + 0x16c) == 0x15d) {
            dNavi_startSe((void*)0x98, 0);
        }
        if (*(s32*)(p + 0x16c) == 0x1f3) {
            dNavi_startSe((void*)0, 0);
        }
        *(s32*)(p + 0x16c) += 1;
        if (*(s32*)(p + 0x16c) >= (*(Anm**)(p + 0x168))->getFrameMax()) {
            *(s32*)(p + 0x16c) = (*(Anm**)(p + 0x168))->getFrameMax();
            if (fn_8002F87C() == 0) {
                *(u16*)(p + 0x528) = 8;
                p[0xf2] = 0xb;
                p[0x188] = 1;
                p[0x189] = 0x39;
            }
        }
        *(f32*)(*(u8**)(p + 0x168) + 8) = (f32)*(s32*)(p + 0x16c);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_80102344(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x3a;
}

extern "C" void fn_80102378(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x3b;
}

extern "C" void fn_801023A4(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 0x3c;
    }
}

extern "C" void fn_80102404(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)*(void**)((u8*)param_1 + 0x164) + 0xb0) = 0;
    *(u8*)((u8*)*(void**)((u8*)param_1 + 0x170) + 0xb0) = 1;
    *(u8*)((u8*)*(void**)((u8*)param_1 + 0x174) + 0xb0) = 1;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x3d;
}

extern "C" void fn_80102458(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
    } else {
        fn_8002F7C0((void*)0x3a, 0);
        *(u32*)((u8*)param_1 + 0x184) = 0;
        *(u8*)((u8*)param_1 + 0x188) = 0;
        *(u8*)((u8*)param_1 + 0x189) = 0x3e;
    }
}

extern "C" void fn_801024B8(void* self) {
    u8* p = (u8*)self;
    if (*(u16*)(p + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        fn_8002F7C0((void*)0xc, 0);
        p[0xf2] = 0xe;
        p[0x188] = 1;
        *(u16*)(p + 0x528) = 8;
        p[0x189] = 0x42;
    } else {
        if (*(s32*)(p + 0x184) == 0xae) {
            dNavi_startSe((void*)0x97, 0);
        }
        if (*(s32*)(p + 0x184) == 0x18f) {
            dNavi_startSe((void*)0x2f, 0);
        }
        if (*(s32*)(p + 0x184) == 0x1f3) {
            dNavi_startSe((void*)0x6d, 0);
        }
        if (*(s32*)(p + 0x184) == 0x224) {
            dNavi_startSe((void*)0x33, 0);
        }
        (*(s32*)(p + 0x184))++;
        if (*(s32*)(p + 0x184) >= (*(NaviAnmFrame**)(p + 0x180))->getFrameMax()) {
            *(s32*)(p + 0x184) = (*(NaviAnmFrame**)(p + 0x180))->getFrameMax();
            if (fn_8002F87C() == 0) {
                *(u16*)(p + 0x528) = 8;
                p[0xf2] = 0xb;
                p[0x188] = 1;
                p[0x189] = 0x3f;
            }
        }
        (*(NaviAnmFrame**)(p + 0x180))->frame = *(s32*)(p + 0x184);
        (*(NaviAnmFrame**)(p + 0x178))->frame = *(s32*)(p + 0x184);
        (*(NaviAnmFrame**)(p + 0x17c))->frame = *(s32*)(p + 0x184);
        fn_8017A4F8(*(void**)(p + 0x1c));
    }
}

extern "C" void fn_80102648(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x189) = 0x40;
}

extern "C" void fn_8010267C(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x41;
}

extern "C" void fn_801026A8(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        fn_8002F7C0((void*)0xc, 0);
        *(u8*)((u8*)param_1 + 0xf2) = 0xe;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0x189) = 0x42;
    }
}

extern "C" void fn_80102714(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x43;
}

extern "C" void fn_80102748(void* param_1) {
    if (*(s16*)((u8*)param_1 + 0xec) == 0) {
        dNavi_startSe((void*)0x9c, 0);
    }
    s32 iVar1 = fn_80108810(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x10), 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)((u8*)param_1 + 0x189) = 0x45;
        *(u8*)(*(u32*)((u8*)param_1 + 0xf4) + 0xb0) = 0;
    }
}

extern "C" void fn_801027DC(void* param_1) {
    if (fn_8002F87C() != 0) {
        if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
            dNavi_startSe((void*)0xad, 0);
            *(u8*)((u8*)param_1 + 0xf2) = 9;
            *(u8*)((u8*)param_1 + 0x188) = 1;
            fn_8002F7C0((void*)0xd, 0);
            *(u8*)((u8*)param_1 + 0x189) = 0x49;
        }
    } else {
        *(u16*)((u8*)param_1 + 0x528) = 8;
        *(u8*)((u8*)param_1 + 0xf2) = 0xb;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        *(u8*)((u8*)param_1 + 0x189) = 0x46;
    }
}

extern "C" void fn_80102870(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0xf2) = 2;
    *(u16*)((u8*)param_1 + 0x528) = 8;
    *(u8*)((u8*)param_1 + 0x189) = 0x47;
}

extern "C" void fn_801028A4(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x528) != 0) {
        *(u16*)((u8*)param_1 + 0x528) = *(u16*)((u8*)param_1 + 0x528) - 1;
        return;
    }
    *(u8*)((u8*)param_1 + 0x188) = 0;
    *(u8*)((u8*)param_1 + 0x189) = 0x48;
}

extern "C" void fn_801028D0(void* param_1) {
    if (*(u16*)((u8*)param_1 + 0x18c) != 0) {
        dNavi_startSe((void*)0xad, 0);
        *(u8*)((u8*)param_1 + 0xf2) = 9;
        *(u8*)((u8*)param_1 + 0x188) = 1;
        fn_8002F7C0((void*)0xd, 0);
        *(u8*)((u8*)param_1 + 0x189) = 0x49;
    }
}

extern void* lbl_802FECA8;
extern "C" void fn_80102934(u8* p) {
    struct Resource {
        virtual ~Resource();
    };
    struct Archive {
        virtual void v08();
        virtual void v0C();
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1C();
        virtual void v20();
        virtual void v24();
    };
    if (fn_8002F87C() == 0) {
        delete *(Resource**)(p + 0x14);
        delete *(Resource**)(p + 0x1c);
        delete *(Resource**)(p + 0x120);
        delete *(Resource**)(p + 0x138);
        delete *(Resource**)(p + 0x130);
        delete *(Resource**)(p + 0x140);
        delete *(Resource**)(p + 0x144);
        delete *(Resource**)(p + 0x148);
        delete *(Resource**)(p + 0x154);
        delete *(Resource**)(p + 0x158);
        delete *(Resource**)(p + 0x15c);
        delete *(Resource**)(p + 0x168);
        delete *(Resource**)(p + 0x178);
        delete *(Resource**)(p + 0x180);
        delete *(Resource**)(p + 0x17c);
        *(Resource**)(p + 0x120) = 0;
        *(Resource**)(p + 0x138) = 0;
        *(Resource**)(p + 0x130) = 0;
        *(Resource**)(p + 0x140) = 0;
        *(Resource**)(p + 0x144) = 0;
        *(Resource**)(p + 0x148) = 0;
        *(Resource**)(p + 0x154) = 0;
        *(Resource**)(p + 0x158) = 0;
        *(Resource**)(p + 0x15c) = 0;
        *(Resource**)(p + 0x168) = 0;
        *(Resource**)(p + 0x178) = 0;
        *(Resource**)(p + 0x180) = 0;
        *(Resource**)(p + 0x17c) = 0;
        ((Archive*)lbl_802FECA8)->v24();
        p[0x194] = 0;
        p[0xee] = 0x21;
    }
}

extern "C" void fn_80102BA4(u8* p) {
    p[0xf0] = 1;
    p[0xee] = 0x22;
}

extern "C" void fn_80102BB8(u8* p) {
    extern void* lbl_802FECA8;
    struct Resource {
        virtual ~Resource();
    };
    struct Archive {
        virtual void v08();
        virtual void v0C();
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1C();
        virtual void v20();
        virtual void v24();
    };
    if (fn_8002F87C() == 0) {
        s16& frame = *(s16*)(p + 0xec);
        if (!frame) dNavi_startSe((void*)0x9c, 0);
        s32 result = fn_80108810(p, frame, lbl_802C5A84[0x10], 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0xc));
        frame++;
        if (result != 1) return;
        frame = 0;
        delete *(Resource**)(p + 0x14);
        delete *(Resource**)(p + 0x1c);
        delete *(Resource**)(p + 0x120);
        delete *(Resource**)(p + 0x138);
        delete *(Resource**)(p + 0x130);
        delete *(Resource**)(p + 0x140);
        delete *(Resource**)(p + 0x144);
        delete *(Resource**)(p + 0x148);
        delete *(Resource**)(p + 0x154);
        delete *(Resource**)(p + 0x158);
        delete *(Resource**)(p + 0x15c);
        delete *(Resource**)(p + 0x168);
        delete *(Resource**)(p + 0x178);
        delete *(Resource**)(p + 0x180);
        delete *(Resource**)(p + 0x17c);
        *(Resource**)(p + 0x120) = 0;
        *(Resource**)(p + 0x138) = 0;
        *(Resource**)(p + 0x130) = 0;
        *(Resource**)(p + 0x140) = 0;
        *(Resource**)(p + 0x144) = 0;
        *(Resource**)(p + 0x148) = 0;
        *(Resource**)(p + 0x154) = 0;
        *(Resource**)(p + 0x158) = 0;
        *(Resource**)(p + 0x15c) = 0;
        *(Resource**)(p + 0x168) = 0;
        *(Resource**)(p + 0x178) = 0;
        *(Resource**)(p + 0x180) = 0;
        *(Resource**)(p + 0x17c) = 0;
        ((Archive*)lbl_802FECA8)->v24();
        p[0x193] = 0;
        p[0x194] = 0;
        p[0xee] = 0x21;
    }
}

extern "C" s32 fn_8002F87C(void);
extern "C" u8 fn_801081D0(char*);
extern "C" void fn_800FE858(char*);
extern "C" void fn_80102E88(char* param_1) {
    if (fn_8002F87C() == 0 && fn_801081D0(param_1) == 1) {
        fn_800FE858(param_1);
        (*(char**)(param_1 + 0x45c))[0xb0] = 1;
        (*(char**)(param_1 + 0x488))[0xb0] = 1;
        param_1[0x194] = 2;
        param_1[0xee] = 3;
    }
}

extern "C" s32 fn_80109038(void* p, s16 frame, u8 count, s32 curve, s32 mode, f32 from, f32 to);
extern "C" s32 fn_80109150(void* p, s16 frame, u8 count, s32 curve, s32 mode, f32 from, f32 to);
extern "C" void fn_8010348C(u8* p);
extern "C" void fn_80103440(u8* p);
extern "C" void fn_80103560(Unk80103560* p);
extern "C" void fn_801035EC(Unk80103560* p);
extern "C" void fn_801036C8(u8* p);
extern u8 lbl_802FDB30[4];
extern u8 g_naviPads[];
extern "C" void fn_80103664(Unk80103664* p);
extern "C" void fn_80102EFC(u8* p) {
    s32 r1 = fn_80109038(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x50), 0, 0, *(f32*)(lbl_802C5A84 + 0x4c), 0.0f);
    s32 r2 = fn_80109150(p, *(s16*)(p + 0xec) - *(u8*)(lbl_802C5A84 + 0x59), *(u8*)(lbl_802C5A84 + 0x58), 0, 0,
                         *(f32*)(lbl_802C5A84 + 0x54), 0.0f);
    *(s16*)(p + 0xec) += 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0xec) = 0;
        (*(u8**)(p + 0x46c))[0xb0] = 1;
        *(s32*)(p + 0x47c) = 0;
        *(s32*)(p + 0x484) = 0;
        p[0x525] = 0;
        p[0x526] = 0;
        p[0x524] ^= 1;
        fn_8010348C(p);
        p[0x524] ^= 1;
        fn_80103664((Unk80103664*)p);
        p[0xf2] = 2;
        p[0xee] = 4;
    }
}

#pragma push
#pragma use_lmw_stmw off
#pragma opt_common_subs off
extern "C" void fn_80103000(u8* p) {
    struct Pad {
        u8 pad[0x33];
        u8 b : 1;
        u8 unk33 : 7;
        u8 left : 1;
        u8 right : 1;
        u8 down : 1;
        u8 up : 1;
        u8 unk34 : 4;
        u8 pad2[0x1b];
    };
    int i;
    u16 up = 0;
    u16 down = 0;
    u16 left = 0;
    u16 right = 0;
    u16 b = 0;
    for (i = 0; i < 4; i++) {
        u8 player = i;
        if ((1 << player) & (u8)lbl_802BB0FC[0xec]) {
            Pad* pad = &((Pad*)g_naviPads)[i];
            up |= pad->up;
            down |= pad->down;
            left |= pad->left;
            right |= pad->right;
            b |= pad->b;
        }
    }
    if (up) {
        dNavi_startSe((void*)0x32, 0);
        p[0x4cd]--;
        if ((s8)p[0x4cd] < 0) {
            p[0x4cd] = 2;
        }
        p[0x4cc] = 0;
        fn_80103664((Unk80103664*)p);
        fn_80103440(p);
    } else if (down) {
        dNavi_startSe((void*)0x32, 0);
        p[0x4cd]++;
        if ((s8)p[0x4cd] > 2) {
            p[0x4cd] = 0;
        }
        p[0x4cc] = 0;
        fn_80103664((Unk80103664*)p);
        fn_80103440(p);
    } else if (left) {
        dNavi_startSe((void*)0x32, 0);
        p[0x4cc]--;
        if ((s8)p[0x4cc] < 0) {
            p[0x4cc] = lbl_802FDB30[(s8)p[0x4cd]];
        }
        fn_80103664((Unk80103664*)p);
        fn_80103440(p);
    } else if (right) {
        dNavi_startSe((void*)0x32, 0);
        p[0x4cc]++;
        if ((s8)p[0x4cc] > lbl_802FDB30[(s8)p[0x4cd]]) {
            p[0x4cc] = 0;
        }
        fn_80103664((Unk80103664*)p);
        fn_80103440(p);
    } else if (b) {
        if (p[0x525] == 1) {
            fn_80103560((Unk80103560*)p);
        }
        dNavi_startSe((void*)0xab, 0);
        fn_8002F7C0((void*)0xf, 0);
        (*(u8**)(p + 0x46c))[0xb0] = 0;
        p[0xf2] = 9;
        p[0xee] = 5;
    }
    fn_801035EC((Unk80103560*)p);
    fn_801036C8(p);
}
#pragma pop

extern VObj_80108104* lbl_802FECAC;
extern "C" void fn_801032C0(u8* p) {
    struct Resource {
        virtual ~Resource();
    };
    if (fn_8002F87C() == 0) {
        s32 r1 = fn_80109038(p, *(s16*)(p + 0xec) - *(u8*)(lbl_802C5A84 + 0x59), *(u8*)(lbl_802C5A84 + 0x50), 0, 1,
                             lbl_80301204, *(f32*)(lbl_802C5A84 + 0x4c));
        s32 r2 = fn_80109150(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x58), 0, 1,
                             lbl_80301204, *(f32*)(lbl_802C5A84 + 0x54));
        *(s16*)(p + 0xec) += 1;
        if (r1 == 1 && r2 == 1) {
            *(s16*)(p + 0xec) = 0;
            (*(u8**)(p + 0x45c))[0xb0] = 0;
            (*(u8**)(p + 0x488))[0xb0] = 0;
            delete *(Resource**)(p + 0x54);
            delete *(Resource**)(p + 0x5c);
            delete *(Resource**)(p + 0x478);
            delete *(Resource**)(p + 0x480);
            *(Resource**)(p + 0x478) = 0;
            *(Resource**)(p + 0x480) = 0;
            lbl_802FECAC->v7();
            p[0x194] = 0;
            p[0xee] = 0x21;
        }
    }
}

extern "C" void fn_8010348C(u8*);
extern "C" void fn_80103560(Unk80103560* p);
extern "C" void fn_80103440(u8* p) {
    if (p[0x525] == 1) {
        fn_80103560((Unk80103560*)p);
    } else {
        p[0x525] = 1;
    }
    fn_8010348C(p);
}

extern "C" void fn_80103560(Unk80103560* p) {
    p->count = 0;
    p->objs[p->sel]->v7(0);
    u32 i = p->sel ^ 1;
    p->objs[i]->v7(p->vals[i]);
    p->sel ^= 1;
}

extern "C" void fn_801035EC(Unk80103560* p) {
    if (p->pad3 != 0) {
        s32 r = fn_801092B8(p, p->count, ((u8*)lbl_802C5A84)[0x5a], 0);
        p->count++;
        if (r == 1) {
            p->count = 0;
            p->pad3 = 0;
            p->sel ^= 1;
        }
    }
}

extern "C" void fn_80103664(Unk80103664* p) {
    p->obj->v2(p->a[p->i1][p->i2], p->b[p->i1]);
}

extern f64 lbl_80301210;
extern "C" void fn_8017A4F8(void* p);
extern "C" void fn_801036C8(u8* p) {
    *(s32*)(p + 0x47c) += 1;
    if (*(s32*)(p + 0x47c) >= *(s16*)(*(u8**)(p + 0x478) + 6)) {
        *(s32*)(p + 0x47c) -= *(s16*)(*(u8**)(p + 0x478) + 6);
    }
    *(s32*)(p + 0x484) += 1;
    if (*(s32*)(p + 0x484) >= *(s16*)(*(u8**)(p + 0x480) + 6)) {
        *(s32*)(p + 0x484) -= *(s16*)(*(u8**)(p + 0x480) + 6);
    }
    *(f32*)(*(u8**)(p + 0x478) + 8) = *(s32*)(p + 0x47c);
    *(f32*)(*(u8**)(p + 0x480) + 8) = *(s32*)(p + 0x484);
    fn_8017A4F8(*(void**)(p + 0x54));
}

extern char lbl_802C5A84[];
extern char lbl_8028D704[];
extern "C" s32 fn_80108928(void* self, s16 a, u8 b, f32 c, s32 d, s32 e, f32 f, f32 g, f32 h);
extern "C" void fn_8002F7C0(void* p, s32 b);
extern "C" void fn_80107F20(void* self);
extern "C" void NaviMessage_setPicturePanes(void*, u32, u32, s32, s32);
extern "C" void NaviMessage_writeText(void*, u32, s32, u32, s32, s32, s32, s32);
extern "C" void fn_80104320(void* self);
extern "C" void fn_8010428C(void* self);
extern "C" s32 fn_801093D4(void* self, s16 a, u8 b, s32 c);
extern u16 lbl_8028D6E4[];
extern f32 lbl_80301228;
extern f32 lbl_8030122C;
extern f32 lbl_80301238;
extern "C" void dNavi_startSe(void* p, s32 off);
extern "C" s32 fn_80108810(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern "C" void fn_80103814(void* param_1) {
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), *(f32*)(lbl_802C5A84 + 0x34), 0, 0, 0.0f, 0.0f, 0.0f);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_8002F7C0(*(void**)(lbl_8028D704 + *(s8*)((u8*)param_1 + 0x45a) * 8 + *(u8*)((u8*)param_1 + 0x45b) * 4), 0);
        fn_80107F20(param_1);
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        *(u8*)((u8*)param_1 + 0xee) = 8;
    }
}

extern "C" s32 fn_800F0D64(void*);
extern "C" void fn_80104198(char* p) {
    if (p[0x45a] == 4) {
        if (fn_800F0D64(lbl_802B7CA0) < 2) {
            p[0xf2] = 8;
        } else {
            p[0xf2] = 9;
        }
    } else if (p[0x45a] >= 0 && p[0x45a] <= 1) {
        p[0xf2] = 8;
    } else if (p[0x45a] >= 2 && p[0x45a] <= 3) {
        p[0xf2] = 9;
    } else {
        p[0xf2] = 8;
    }
}

extern "C" void fn_80104240(u8* p) {
    if (p[0x259] == 1) {
        fn_80104320(p);
    } else {
        p[0x259] = 1;
    }
    fn_8010428C(p);
}

extern "C" void fn_8010428C(void* self) {
    u8* p = (u8*)self;
    u8* q = p + ((p[0x256] ^ 1) * 4);
    NaviMessage_setPicturePanes(*(void**)(p + 0x60), *(u32*)(q + 0x24c), 0, 0, 0);
    q = p + ((p[0x256] ^ 1) * 4);
    NaviMessage_writeText(*(void**)(p + 0x60), *(u32*)(q + 0x240), 0, *(u32*)(q + 0x238), 0, lbl_8028D6E4[p[0x257]], 1, 1);
}

extern "C" void fn_80104320(void* self) {
    Unk80104320* p = (Unk80104320*)self;
    p->flag = 0;
    p->objs[p->sel]->v7(0);
    p->objs[p->sel ^ 1]->v7(p->vals[p->sel ^ 1]);
    p->objs2[p->sel]->v7(0);
    p->objs2[p->sel ^ 1]->v7(p->vals2[p->sel ^ 1]);
    p->sel ^= 1;
}

extern "C" void fn_801043FC(u8* p) {
    if (*(u32*)(p + 0x238) != 0) {
        if (*(u32*)(p + 0x23c) != 0) {
            goto body;
        }
        return;
    }
    return;
body:
    if ((s8)p[0x45a] == 4 && p[0x259] != 0) {
        s32 r = fn_801093D4(p, p[0x25a], ((u8*)lbl_802C5A84)[0x61], 0);
        p[0x25a]++;
        if (r == 1) {
            p[0x25a] = 0;
            p[0x259] = 0;
            p[0x256] ^= 1;
        }
    }
}

extern f32 lbl_80301228;
extern f32 lbl_8030122C;
extern f32 lbl_80301238;
extern "C" void fn_8010449C(u8* param_1) {
    struct VObj_800F4B7CSlot2 {
        virtual void v0();
        virtual void v1();
        virtual void v2(f32 a, f32 b);
    };
    f32 x = lbl_80301228 * (f32)param_1[0x1e0];
    f32 y = lbl_8030122C * (f32)param_1[0x1e1];
    ((VObj_800F4B7CSlot2*)*(void**)(param_1 + 0x1d4))->v2(*(f32*)(param_1 + 0x1d8) + x, *(f32*)(param_1 + 0x1dc) + y);
}

extern "C" void fn_80104520(u8* param_1) {
    f32 x = lbl_80301238 * (f32)param_1[0x1c8];
    VObj_800F4B7CListener* obj = (VObj_800F4B7CListener*)*(void**)(param_1 + 0x1bc);
    ((void (*)(void*, f32, f32))(*(void***)obj)[4])(obj, *(f32*)(param_1 + 0x1c0) + x, *(f32*)(param_1 + 0x1c4));
}

extern "C" void fn_80104584(void* param_1) {
    u8* base = (u8*)lbl_802C5A84;
    s32 iVar1;
    {
        f32 f = lbl_80301204;
        iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), base[0x3c], f, 0, 1, *(f32*)(base + 0x34), f, f);
    }
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_80106CBC(param_1);
        {
            f32 f = lbl_80301204;
            fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), base[0x3c], -*(f32*)(base + 0x34), 0, 0, f, f, f);
        }
        *(u8*)((u8*)param_1 + 0xee) = 10;
    }
}

extern "C" void fn_80104638(void* param_1) {
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), -*(f32*)(lbl_802C5A84 + 0x34), 0, 0, lbl_80301204, lbl_80301204, lbl_80301204);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_8002F7C0(*(void**)(lbl_8028D704 + *(s8*)((u8*)param_1 + 0x45a) * 8 + *(u8*)((u8*)param_1 + 0x45b) * 4), 0);
        fn_80107F20(param_1);
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        *(u8*)((u8*)param_1 + 0xee) = 8;
    }
}

extern "C" void fn_801046F0(void* param_1) {
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), lbl_80301204, 0, 1, -*(f32*)(lbl_802C5A84 + 0x34), lbl_80301204, lbl_80301204);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_80106CBC(param_1);
        fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), *(f32*)(lbl_802C5A84 + 0x34), 0, 0, lbl_80301204, lbl_80301204, lbl_80301204);
        *(u8*)((u8*)param_1 + 0xee) = 0xc;
    }
}

extern "C" void fn_801047A4(void* param_1) {
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), *(f32*)(lbl_802C5A84 + 0x34), 0, 0, 0.0f, 0.0f, 0.0f);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_8002F7C0(*(void**)(lbl_8028D704 + *(s8*)((u8*)param_1 + 0x45a) * 8 + *(u8*)((u8*)param_1 + 0x45b) * 4), 0);
        fn_80107F20(param_1);
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        *(u8*)((u8*)param_1 + 0xee) = 8;
    }
}

extern "C" void fn_80104858(void* param_1) {
    u8* base = (u8*)lbl_802C5A84;
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), base[0x3c], lbl_80301204, 0, 1, lbl_80301204, lbl_80301204, *(f32*)(base + 0x38));
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)((u8*)param_1 + 0x45b) ^= 1;
        fn_80106CBC(param_1);
        fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), base[0x3c], lbl_80301204, 0, 0, lbl_80301204, *(f32*)(base + 0x38), lbl_80301204);
        *(u8*)((u8*)param_1 + 0xee) = 14;
    }
}

extern "C" void fn_80104914(void* param_1) {
    s32 iVar1 = fn_80108928(param_1, *(s16*)((u8*)param_1 + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), lbl_80301204, 0, 0, lbl_80301204, *(f32*)(lbl_802C5A84 + 0x38), lbl_80301204);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        fn_8002F7C0(*(void**)(lbl_8028D704 + *(s8*)((u8*)param_1 + 0x45a) * 8 + *(u8*)((u8*)param_1 + 0x45b) * 4), 0);
        fn_80107F20(param_1);
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        *(u8*)((u8*)param_1 + 0xee) = 8;
    }
}

extern "C" s32 fn_80107EB0(u8* p);
extern "C" u8 fn_801049C8(u8* p) {
    s32 i = fn_80107EB0(p);
    return ((u8*)lbl_802B7CA0 + i)[0x3ec];
}

extern "C" void fn_801049F8(u8* p);
extern "C" void fn_80104FB8(u8* p) {
    s32 r = fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0.0f, 0, 1, 0.0f, 0.0f, *(f32*)(lbl_802C5A84 + 0x38));
    (*(s16*)(p + 0xec))++;
    if (r == 1) {
        *(s16*)(p + 0xec) = 0;
        fn_801049F8(p);
        (*(u8**)(p + 0x284))[0xb0] = 1;
        (*(u8**)(p + 0x28c))[0xb0] = 1;
        p[0x40f] = 1;
        p[0xee] = 0x10;
    }
}

extern "C" void fn_80105050(u8* p) {
    s32 a = fn_801095A4(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), *(f32*)(lbl_802C5A84 + 0x38), lbl_80301204, 0, 0);
    s32 b = fn_801096BC(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0, 0);
    *(s16*)(p + 0xec) = *(s16*)(p + 0xec) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xec) = 0;
        p[0xf2] = 2;
        p[0xee] = 0x11;
    }
}

extern "C" void fn_801050FC(u8* p) {
    if (fn_80108030(p) != 0) {
        fn_8002F358(0xab, 0);
        p[0xf2] = 9;
        p[0xee] = 0x12;
    }
}

extern "C" void fn_8010514C(u8* p) {
    f32 f = lbl_80301204;
    f32 g = *(f32*)(lbl_802C5A84 + 0x38);
    s32 a = fn_801095A4(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), f, g, 0, 1);
    s32 b = fn_801096BC(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0, 1);
    *(s16*)(p + 0xec) = *(s16*)(p + 0xec) + 1;
    if (a == 1 && b == 1) {
        *(s16*)(p + 0xec) = 0;
        *(u8*)(*(u32*)(p + 0x284) + 0xb0) = 0;
        *(u8*)(*(u32*)(p + 0x28c) + 0xb0) = 0;
        p[0x40f] = 0;
        p[0xee] = 0x13;
    }
}

extern "C" void fn_80105204(u8* p) {
    f32 f = lbl_80301204;
    f32 g = *(f32*)(lbl_802C5A84 + 0x38);
    s32 a = fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), f, 0, 0, f, g, f);
    *(s16*)(p + 0xec) = *(s16*)(p + 0xec) + 1;
    if (a == 1) {
        *(s16*)(p + 0xec) = 0;
        *(u8*)(*(u32*)(p + 0x25c) + 0xb0) = 1;
        *(u8*)(*(u32*)(p + 0x268) + 0xb0) = 1;
        *(u8*)(*(u32*)(p + 0x1bc) + 0xb0) = 1;
        p[0xf2] = 2;
        p[0xee] = 8;
    }
}

extern "C" void fn_801054C4(u8* p);
extern "C" void fn_801053E4(u8* self);
extern "C" void fn_801055A8(u8* p, s32 row, s32 idx);
extern "C" void fn_801052A0(u8* p) {
    if (fn_8002F87C() == 0) {
        s32 r = fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0.0f, 0, 1, 0.0f, 0.0f, *(f32*)(lbl_802C5A84 + 0x38));
        *(s16*)(p + 0xec) = *(s16*)(p + 0xec) + 1;
        if (r == 1) {
            s32 i;
            s32 idx;
            *(s16*)(p + 0xec) = 0;
            fn_801054C4(p);
            for (i = 0; i < 8; i++) {
                p[0x411 + i] = i;
                (*(Pane_800F4B7C**)(p + 0x2c4 + i * 4))->setAlpha(p[0x2e4 + i]);
                (*(Pane_800F4B7C**)(p + 0x2c4 + i * 4))->move(*(f32*)(p + 0x2ec + i * 4), *(f32*)(p + 0x30c + i * 4));
                *(f32*)(p + 0x32c + i * 4) = *(f32*)(p + 0x30c + i * 4);
            }
            fn_801053E4(p);
            p[0x410] = 0;
            p[0x40e] = 4;
            idx = p[0x410];
            for (i = 1; i < 7; i++) {
                fn_801055A8(p, i, idx);
                idx++;
            }
            p[0x40f] = 1;
            p[0xee] = 0x15;
        }
    }
}

extern u8 lbl_802313EC[];
extern "C" u32 fn_80107EA0(u8* p);
extern "C" void fn_801053E4(u8* self) {
    u32 r = fn_80107EA0(self);
    u8 k = lbl_802313EC[self[0x1e1] * 2 + self[0x1e0]];
    u16* p;
    int prev;
    int cur;
    int i;
    self[0x419] = 0;
    p = (u16*)((u8*)lbl_802B7CA0 + r * 0xf0 + k * 0x14);
    prev = p[0x20a];
    p++;
    for (i = 1; i < 15; i++) {
        cur = p[0x20a];
        if (cur == prev) {
            self[0x419 + i] = self[0x418 + i];
        } else {
            self[0x419 + i] = i;
            prev = cur;
        }
        p++;
    }
}

extern "C" void* J2DTextBox_getStringPtr(void* p);
extern "C" void fn_801E41AC(void* a, void* b, ...);
extern "C" void fn_801E6768(void* a, void* b);
extern char lbl_8028E5EC[];
extern "C" void fn_801054C4(u8* p) {
    u8* self = p;
    void* b;
    void* a;
    if (self[0x45b] == 0) {
        (*(u8**)(self + 0x3dc))[0xb0] = 0;
    }
    a = ((void* (*)(void*, s32, s32, s32))(*(void***)(*(void**)(self + 0x3c)))[15])(*(void**)(self + 0x3c), 0x72730000, 0x636f, 0x72736531);
    b = ((void* (*)(void*, s32, s32, s32))(*(void***)(*(void**)(self + 0x3c)))[15])(*(void**)(self + 0x3c), 0x72730000, 0x636f, 0x72736532);
    a = J2DTextBox_getStringPtr(a);
    b = J2DTextBox_getStringPtr(b);
    fn_801E41AC(a, lbl_8028E5EC, self[0x1e0] + self[0x1e1] * 2 + 1);
    fn_801E6768(b, a);
}

extern "C" void fn_80106540(char* p);
extern "C" void fn_80105ABC(u8* p) {
    f32 f = lbl_80301204;
    s32 r1 = fn_80108C38(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0, 0, *(f32*)(lbl_802C5A84 + 0x40), f);
    s32 r2 = fn_80108D50(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0, 0, *(f32*)(lbl_802C5A84 + 0x44), lbl_80301204);
    (*(s16*)(p + 0xec))++;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(p + 0xec) = 0;
        p[0x428] = *(u8*)(lbl_802C5A84 + 0x49);
        p[0x429] = 0;
        fn_80106540((char*)p);
        p[0xf2] = 2;
        p[0xee] = 0x16;
    }
}

extern "C" void fn_80106000(u8* p) {
    s32 r1;
    u8* base = (u8*)lbl_802C5A84;
    u8* self = p;
    r1 = fn_80108C38(self, *(s16*)(self + 0xec), base[0x3c], 0, 1, lbl_80301204, *(f32*)(base + 0x40));
    s32 r2 = fn_80108D50(self, *(s16*)(self + 0xec), base[0x3c], 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0x44));
    *(s16*)(self + 0xec) += 1;
    if (r1 == 1 && r2 == 1) {
        *(s16*)(self + 0xec) = 0;
        self[0x40f] = 0;
        self[0xee] = 0x1a;
    }
}

extern "C" void fn_801060B8(u8* p) {
    s32 r = fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0.0f, 0, 0, 0.0f, *(f32*)(lbl_802C5A84 + 0x38), 0.0f);
    (*(s16*)(p + 0xec))++;
    if (r == 1) {
        *(s16*)(p + 0xec) = 0;
        (*(u8**)(p + 0x1d4))[0xb0] = 1;
        (*(u8**)(p + 0x25c))[0xb0] = 1;
        (*(u8**)(p + 0x268))[0xb0] = 1;
        p[0xf2] = 2;
        p[0xee] = 8;
    }
}

extern f32 lbl_80301240;
extern "C" s32 fn_80108EC8(u8*, s32, s16, u8, s32, s32, f32, f32, f32, f32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80106154(u8* p) {
    int i;
    int mask = 0;
    for (i = 0; i < 7; i++) {
        if (fn_80108EC8(p, p[0x411 + i], *(s16*)(p + 0xec), ((u8*)lbl_802C5A84)[0x3d], 2, 2,
                        lbl_80301204, lbl_80301204, lbl_80301204, lbl_80301240) == 1)
            mask |= 1 << i;
    }
    (*(s16*)(p + 0xec))++;
    if (mask == 0x7f) {
        *(s16*)(p + 0xec) = 0;
        for (int i = 0; i < 7; i++)
            ((f32*)(p + 0x32c))[p[0x411 + i]] += 40.0f;
        ((f32*)(p + 0x32c))[p[0x418]] = *(f32*)(p + 0x30c);
        for (int i = 0; i < 8; i++)
            p[0x411 + i] = (p[0x411 + i] - 1) & 7;
        p[0xee] = p[0x42b];
    }
}

extern f32 lbl_80301244;
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80106348(u8* p) {
    int i;
    int mask = 0;
    for (i = 1; i < 8; i++) {
        if (fn_80108EC8(p, p[0x411 + i], *(s16*)(p + 0xec), ((u8*)lbl_802C5A84)[0x3d], 2, 2,
                        lbl_80301204, lbl_80301204, lbl_80301204, lbl_80301244) == 1)
            mask |= 1 << (i - 1);
    }
    (*(s16*)(p + 0xec))++;
    if (mask == 0x7f) {
        *(s16*)(p + 0xec) = 0;
        for (int i = 1; i < 8; i++)
            ((f32*)(p + 0x32c))[p[0x411 + i]] -= 40.0f;
        ((f32*)(p + 0x32c))[p[0x411]] = *(f32*)(p + 0x328);
        for (int i = 0; i < 8; i++)
            p[0x411 + i] = (p[0x411 + i] + 1) & 7;
        p[0xee] = p[0x42b];
    }
}
#pragma pop

#pragma pop
extern "C" void fn_80106540(char* p) {
    *(unsigned char*)(*(char**)(p + 0x3f0) + 0xb0) = 1;
    *(unsigned char*)(p + 0x408) = lbl_802C5A84[0x48];
    *(unsigned char*)(p + 0x409) = 0;
}

extern f32 lbl_802FDB6C[2];
extern f32 lbl_80301248;
extern f32 lbl_8030123C;
extern "C" void fn_80106568(u8* p) {
    if (*(u16*)(p + 0x40a) && !*(u16*)(p + 0x40c)) {
        u8* pane = *(u8**)(p + 0x3f4);
        *(f32*)(pane + 0xc0) = lbl_80301204;
        ((VObj_80108104*)pane)->v9();
        *(f32*)(*(u8**)(p + 0x400) + 8) = lbl_80301204;
        u8* icon = *(u8**)(p + 0x3fc);
        if (icon[0xb0]) icon[0xb0] = 0;
    } else if (!*(u16*)(p + 0x40a) && *(u16*)(p + 0x40c)) {
        u8* pane = *(u8**)(p + 0x3f4);
        *(f32*)(pane + 0xc0) = lbl_80301248;
        ((VObj_80108104*)pane)->v9();
        *(f32*)(*(u8**)(p + 0x400) + 8) = lbl_80301204;
        u8* icon = *(u8**)(p + 0x3f8);
        if (icon[0xb0]) icon[0xb0] = 0;
    } else {
        u8* icon = *(u8**)(p + 0x3fc);
        if (!icon[0xb0]) icon[0xb0] = 1;
        icon = *(u8**)(p + 0x3f8);
        if (!icon[0xb0]) icon[0xb0] = 1;
        if (!p[0x408]) {
            p[0x409] ^= 1;
            u8* pane = *(u8**)(p + 0x3f4);
            *(f32*)(pane + 0xc0) = lbl_802FDB6C[p[0x409]];
            ((VObj_80108104*)pane)->v9();
            if (*(u16*)(p + 0x40a) && *(u16*)(p + 0x40c))
                p[0x408] = ((u8*)lbl_802C5A84)[0x48] / 2;
            else
                p[0x408] = lbl_802C5A84[0x48];
        } else {
            p[0x408]--;
        }
        if (*(u16*)(p + 0x40a) && *(u16*)(p + 0x40c)) {
            *(f32*)(*(u8**)(p + 0x400) + 8) = lbl_8030123C;
        } else {
            (*(s32*)(p + 0x404))++;
            register s32 frame = *(s32*)(p + 0x404);
            s16 length = *(s16*)(*(u8**)(p + 0x400) + 6);
            if (frame >= length)
                *(s32*)(p + 0x404) = frame - length;
            *(f32*)(*(u8**)(p + 0x400) + 8) = *(s32*)(p + 0x404);
        }
    }
    fn_8017A4F8(*(void**)(p + 0x3c));
}

extern "C" void fn_80106780(u8* p) {
    s32 r = fn_80108928(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x3c), 0.0f, 0, 1, 0.0f, 0.0f, *(f32*)(lbl_802C5A84 + 0x38));
    (*(s16*)(p + 0xec))++;
    if (r == 1) {
        *(s16*)(p + 0xec) = 0;
        fn_801071C4(p);
        p[0x458] = 1;
        p[0xee] = 0x1c;
    }
}

extern "C" void fn_80106808(u8* p) {
    s32 r = fn_80108B20(p, *(s16*)(p + 0xec), *(u8*)(lbl_802C5A84 + 0x60), 0, 0, *(f32*)(lbl_802C5A84 + 0x5c), 0.0f);
    (*(s16*)(p + 0xec))++;
    if (r == 1) {
        *(s16*)(p + 0xec) = 0;
        fn_8002F7C0(*(void**)(lbl_8028D72C + p[0x257] * 4), 0);
        p[0xf2] = 2;
        p[0xee] = 0x1d;
    }
}

extern "C" void fn_8010689C(void* p) {
    if (fn_80108030(p) != 0) {
        fn_8002F358(0xab, 0);
        fn_8002F198();
        fn_80030418(-1, *(s32*)(lbl_802BB0FC + 0x420));
        *(u8*)((u8*)p + 0xf2) = 9;
        *(u8*)((u8*)p + 0xee) = 0x1e;
    }
}

extern "C" void fn_80106904(u8* p) {
    s32 r = fn_80108B20(p, *(s16*)(p + 0xec), lbl_802C5A84[0x60], 0, 1, 0.0f, *(f32*)(lbl_802C5A84 + 0x5c));
    (*(s16*)(p + 0xec))++;
    if (r == 1) {
        *(s16*)(p + 0xec) = 0;
        p[0x458] = 0;
        p[0xee] = 0x1f;
    }
}

extern "C" void fn_80106978(void* param_1) {
    s32 iVar1;
    f32 f = lbl_80301204;
    u8* base = (u8*)lbl_802C5A84;
    s16 a = *(s16*)((u8*)param_1 + 0xec);
    iVar1 = fn_80108928(param_1, a, base[0x3c], f, 0, 0, f, *(f32*)(base + 0x38), f);
    *(s16*)((u8*)param_1 + 0xec) = *(s16*)((u8*)param_1 + 0xec) + 1;
    if (iVar1 == 1) {
        *(s16*)((u8*)param_1 + 0xec) = 0;
        *(u8*)(*(u32*)((u8*)param_1 + 0x25c) + 0xb0) = 1;
        *(u8*)(*(u32*)((u8*)param_1 + 0x268) + 0xb0) = 1;
        *(u8*)((u8*)param_1 + 0xf2) = 2;
        *(u8*)((u8*)param_1 + 0xee) = 8;
    }
}

extern VObj_80108104* lbl_802FECB0;
extern VObj_80108104* lbl_802FECB4;
extern VObj_80108104* lbl_802FEC68;
extern VObj_80108104* lbl_802FEC90;
extern VObj_80108104* lbl_802FECB8;
extern "C" void fn_80106A0C(u8* p) {
    struct Resource { virtual ~Resource(); };
    if (fn_8002F87C()) return;
    u8* base = (u8*)lbl_802C5A84;
    s32 result = fn_80108928(p, *(s16*)(p + 0xec), base[0x3c], 0.0f, 0, 1, *(f32*)(base + 0x34), 0.0f, 0.0f);
    ++*(s16*)(p + 0xec);
    if (result != 1) return;
    *(s16*)(p + 0xec) = 0;
    switch ((s8)p[0x45a]) {
    case 0:
    case 1:
        delete *(Resource**)(p + 0x24);
        delete *(Resource**)(p + 0x278);
        *(void**)(p + 0x24) = 0;
        *(void**)(p + 0x278) = 0;
        lbl_802FECB0->v7();
        break;
    case 2:
    case 3:
        delete *(Resource**)(p + 0x34);
        delete *(Resource**)(p + 0x3c);
        delete *(Resource**)(p + 0x2c);
        delete *(Resource**)(p + 0x278);
        delete *(Resource**)(p + 0x400);
        *(void**)(p + 0x34) = 0;
        *(void**)(p + 0x3c) = 0;
        *(void**)(p + 0x2c) = 0;
        *(void**)(p + 0x278) = 0;
        *(void**)(p + 0x400) = 0;
        lbl_802FECB4->v7();
        lbl_802FEC68->v7();
        lbl_802FEC90->v7();
        break;
    case 4:
        delete *(Resource**)(p + 0x4c);
        delete *(Resource**)(p + 0x44);
        delete *(Resource**)(p + 0x278);
        *(void**)(p + 0x44) = 0;
        *(void**)(p + 0x278) = 0;
        *(void**)(p + 0x238) = 0;
        *(void**)(p + 0x23c) = 0;
        lbl_802FECB8->v7();
        lbl_802FEC90->v7();
        break;
    }
    p[0x194] = 0;
    p[0xee] = 0x21;
}

extern "C" void fn_800F7E94(void*);
extern "C" void fn_800F97E4(void*);
extern "C" void fn_800FCC6C(void*);
extern "C" void fn_801074D8(void*, int);
extern "C" void fn_80107998(void*, int);
extern "C" void fn_80106CBC(void* self) {
    u8* p = (u8*)self;
    struct Resource { virtual ~Resource(); };
    switch ((s8)p[0x459]) {
    case 0:
    case 1:
        delete *(Resource**)(p + 0x24);
        delete *(Resource**)(p + 0x278);
        *(void**)(p + 0x24) = 0;
        *(void**)(p + 0x278) = 0;
        lbl_802FECB0->v7();
        break;
    case 2:
    case 3:
        delete *(Resource**)(p + 0x34);
        delete *(Resource**)(p + 0x3c);
        delete *(Resource**)(p + 0x2c);
        delete *(Resource**)(p + 0x278);
        delete *(Resource**)(p + 0x400);
        *(void**)(p + 0x34) = 0;
        *(void**)(p + 0x3c) = 0;
        *(void**)(p + 0x2c) = 0;
        *(void**)(p + 0x278) = 0;
        *(void**)(p + 0x400) = 0;
        lbl_802FECB4->v7();
        lbl_802FEC68->v7();
        lbl_802FEC90->v7();
        break;
    case 4:
        delete *(Resource**)(p + 0x4c);
        delete *(Resource**)(p + 0x44);
        delete *(Resource**)(p + 0x278);
        *(void**)(p + 0x44) = 0;
        *(void**)(p + 0x278) = 0;
        *(void**)(p + 0x238) = 0;
        *(void**)(p + 0x23c) = 0;
        lbl_802FECB8->v7();
        lbl_802FEC90->v7();
        break;
    }
    switch ((s8)p[0x45a]) {
    case 0:
        fn_800F7E94(p);
        if (!p[0x45b]) fn_801074D8(p, 0);
        else fn_801074D8(p, 2);
        break;
    case 1:
        fn_800F7E94(p);
        if (!p[0x45b]) fn_801074D8(p, 1);
        else fn_801074D8(p, 3);
        break;
    case 2:
        fn_800F97E4(p);
        if (!p[0x45b]) fn_80107998(p, 0);
        else fn_80107998(p, 2);
        break;
    case 3:
        fn_800F97E4(p);
        if (!p[0x45b]) fn_80107998(p, 1);
        else fn_80107998(p, 3);
        break;
    case 4:
        fn_800FCC6C(p);
        break;
    }
}

extern "C" int fn_800F0E14(void*, u8);
extern u8 lbl_8028D6F8[];
extern char lbl_802FDB4C[4];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80107010(u8* p) {
    int i;
    int count = 0;
    for ( i = 0; i < 12; i++) {
        if (fn_800F0E14(lbl_802B7CA0, lbl_802313EC[i]) >= 1) {
            count++;
            (*(u8**)(p + i * 4 + 0x1f0))[0xb0] = 1;
        }
    }
    if (!count) {
        (*(u8**)(p + 0x234))[0xb0] = 0;
        (*(u8**)(p + 0x228))[0xb0] = 0;
        (*(u8**)(p + 0x220))[0xb0] = 0;
        (*(u8**)(p + 0x224))[0xb0] = 0;
        return;
    }
    p[0x257] = 0;
    if (count <= 7) {
        p[0x258] = count;
        if (p[0x258] == 7) p[0x258] = 6;
    } else if (count <= 9) {
        p[0x258] = 7;
    } else if (count <= 11) {
        p[0x258] = 8;
    } else {
        p[0x258] = 9;
    }
    fn_801E41AC(*(void**)(p + 0x22c), lbl_802FDB4C, lbl_8028D6F8[p[0x257]]);
    fn_801E41AC(*(void**)(p + 0x230), lbl_802FDB4C, lbl_8028D6F8[p[0x257]]);
    u8* q = p + p[0x256] * 4;
    NaviMessage_setPicturePanes(*(void**)(p + 0x60), *(u32*)(q + 0x24c), 0, 0, 0);
    q = p + p[0x256] * 4;
    NaviMessage_writeText(*(void**)(p + 0x60), *(u32*)(q + 0x240), 0, *(u32*)(q + 0x238), 0, lbl_8028D6E4[p[0x257]], 1, 1);
}

extern u8 lbl_8028C5E0[];
extern "C" void* fn_801099C0(void*, void*, void*);
#pragma opt_propagation off
extern "C" void fn_801071C4(void* self) {
    u8* p = (u8*)self;
    struct Picture {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual void v28();
        virtual void v29();
        virtual void v30();
        virtual void v31();
        virtual void v32();
        virtual void v33();
        virtual void v34();
        virtual void v35();
        virtual void v36();
        virtual void v37();
        virtual void v38();
        virtual void v39();
        virtual void v40();
        virtual void v41();
        virtual void v42();
        virtual void v43();
        virtual void v44();
        virtual void v45();
        virtual void v46();
        virtual void v47();
        virtual void v48();
        virtual void v49();
        virtual void v50();
        virtual void v51();
        virtual void v52();
        virtual void v53();
        virtual void v54();
        virtual void v55();
        virtual void v56();
        virtual void v57();
        virtual void v58();
        virtual void v59();
        virtual void v60();
        virtual void v61();
        virtual void v62();
        virtual void v63();
        virtual void v64();
        virtual void v65();
        virtual void changeTexture(void*, u8);
    };
    u8* base = lbl_8028C5E0;
    (*(u8**)(p + 0x44c))[0xb0] = 0;
    (*(u8**)(p + 0x450))[0xb0] = 0;
    (*(u8**)(p + 0x454))[0xb0] = 0;
    (*(u8**)(p + 0x444))[0xb0] = 0;
    (*(u8**)(p + 0x448))[0xb0] = 0;
    NaviMessage_setPicturePanes(*(void**)(p + 0x60), 0, 0, 0, 0);
    u16* messages = (u16*)(base + 0x1170);
    NaviMessage_writeText(*(void**)(p + 0x60), *(u32*)(p + 0x440), 0, *(u32*)(p + 0x43c), 0, messages[p[0x257]], 1, 0);
    switch (p[0x257]) {
    case 1:
    case 5:
        (*(u8**)(p + 0x444))[0xb0] = 1;
        (*(u8**)(p + 0x44c))[0xb0] = 1;
        (*(u8**)(p + 0x450))[0xb0] = 1;
        (*(Picture**)(p + 0x44c))->changeTexture(fn_801099C0(p, base + 0x21ec, lbl_802FEC90), 0);
        (*(Picture**)(p + 0x450))->changeTexture(fn_801099C0(p, base + 0x21ec, lbl_802FEC90), 0);
        break;
    case 0:
    case 4:
        (*(u8**)(p + 0x444))[0xb0] = 1;
        (*(u8**)(p + 0x44c))[0xb0] = 1;
        (*(u8**)(p + 0x450))[0xb0] = 1;
        (*(Picture**)(p + 0x44c))->changeTexture(fn_801099C0(p, base + 0x2200, lbl_802FEC90), 0);
        (*(Picture**)(p + 0x450))->changeTexture(fn_801099C0(p, base + 0x2200, lbl_802FEC90), 0);
        break;
    case 2:
        (*(u8**)(p + 0x444))[0xb0] = 1;
        (*(u8**)(p + 0x448))[0xb0] = 1;
        (*(Picture**)(p + 0x448))->changeTexture(fn_801099C0(p, base + 0x2214, lbl_802FEC90), 0);
        break;
    case 3:
    case 7:
        (*(u8**)(p + 0x444))[0xb0] = 1;
        (*(u8**)(p + 0x44c))[0xb0] = 1;
        (*(u8**)(p + 0x450))[0xb0] = 1;
        (*(Picture**)(p + 0x44c))->changeTexture(fn_801099C0(p, base + 0x2228, lbl_802FEC90), 0);
        (*(Picture**)(p + 0x450))->changeTexture(fn_801099C0(p, base + 0x2228, lbl_802FEC90), 0);
        break;
    case 6:
        (*(u8**)(p + 0x444))[0xb0] = 1;
        (*(u8**)(p + 0x448))[0xb0] = 1;
        (*(Picture**)(p + 0x448))->changeTexture(fn_801099C0(p, base + 0x223c, lbl_802FEC90), 0);
        break;
    case 8:
        (*(u8**)(p + 0x454))[0xb0] = 1;
        break;
    }
}
#pragma opt_propagation reset
extern "C" void fn_80107490(void* p) {
    if (dNavi_getPlayingVoice(p) == 0) {
        *(u8*)((u8*)p + 0xf1) = *(u8*)((u8*)p + 0xf0);
        *(u8*)((u8*)p + 0xee) = 0x23;
    }
}

extern "C" void fn_801074D4(void) {}

extern "C" u32 fn_80107EA0(u8* p) {
    return (u32)__cntlzw(p[0x45b]) >> 5;
}

extern "C" s32 fn_80107EB0(u8* p) {
    s8 v = p[0x45a];
    switch (v) {
    case 0:
    case 2:
        if (p[0x45b] == 0) {
            return 0;
        }
        return 2;
    case 1:
    case 3:
        if (p[0x45b] == 0) {
            return 1;
        }
        return 3;
    default:
        return -1;
    }
}

extern "C" void fn_80107F20(void* param_1) {
    *(u8*)(*(u32*)((u8*)param_1 + 0x25c) + 0xb0) = 1;
    *(u8*)(*(u32*)((u8*)param_1 + 0x268) + 0xb0) = 1;
    if (*(s8*)((u8*)param_1 + 0x45a) == 4 && *(u8*)(*(u32*)((u8*)param_1 + 0x228) + 0xb0) != 0) {
        *(u8*)(*(u32*)((u8*)param_1 + 0x220) + 0xb0) = 0;
        if (*(u8*)((u8*)param_1 + 0x258) == 1) {
            *(u8*)(*(u32*)((u8*)param_1 + 0x224) + 0xb0) = 0;
        } else {
            *(u8*)(*(u32*)((u8*)param_1 + 0x224) + 0xb0) = 1;
        }
    }
    *(u32*)((u8*)param_1 + 0x27c) = 0;
}

extern "C" void fn_801080E8(void* p) {
    *(u8*)((u8*)p + 0x191) = ((u8*)lbl_802C5A84)[0x26];
    *(u8*)((u8*)p + 0x192) = 0;
}

extern "C" void fn_80108104(char* param_1) {
    if (*(u8*)(param_1 + 0x193) != 0) {
        f32 t = fn_801099E8(param_1, *(u8*)(lbl_802C5A84 + 0x26), *(u8*)(param_1 + 0x191), 2);
        if (*(u8*)(param_1 + 0x192) == 0) {
            t = lbl_80301208 - t;
        }
        VObj_80108104* obj = *(VObj_80108104**)(param_1 + 0x114);
        f32 a = *(f32*)(lbl_802C5A84 + 0x2c);
        f32 d = *(f32*)(lbl_802C5A84 + 0x28) - a;
        d *= t;
        f32 v = a + d;
        *(f32*)((char*)obj + 0xcc) = v;
        *(f32*)((char*)obj + 0xd0) = v;
        obj->v9();
        if (*(u8*)(param_1 + 0x191) == 0) {
            *(u8*)(param_1 + 0x191) = *(u8*)(lbl_802C5A84 + 0x26);
            *(u8*)(param_1 + 0x192) ^= 1;
        } else {
            *(u8*)(param_1 + 0x191) -= 1;
        }
    }
}

extern "C" s32 fn_8010841C(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 fn_80108584(void* self, s32 idx, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f, f32 g, f32 h);
extern "C" s32 fn_80108304(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f);
#pragma push
#pragma use_lmw_stmw off
extern "C" u8 fn_801081D0(char* p) {
    s32 done[3];
    s32 i;
    s32 fade;
    s32 slide;
    u8 ret = 0;
    u8* tbl = (u8*)lbl_802C5A84;
    slide = fn_8010841C(p, *(s16*)(p + 0xec), tbl[0x10], 0, 1, lbl_80301204, *(f32*)(tbl + 0xc));
    for (i = 0; i < 3; i++) {
        done[i] = fn_80108584(p, i, *(s16*)(p + 0xec) - ((u8*)lbl_802C5A84)[0x21] * i, ((u8*)lbl_802C5A84)[0x20], 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0x1c), lbl_80301204, lbl_80301204);
    }
    fade = fn_80108304(p, *(s16*)(p + 0xec), tbl[0x10], 0, 1, lbl_80301204, *(f32*)(lbl_802C5A84 + 0x14));
    (*(s16*)(p + 0xec))++;
    if (slide == 1 && done[0] == 1 && done[1] == 1 && done[2] == 1 && fade == 1) {
        *(s16*)(p + 0xec) = 0;
        ret = 1;
    }
    return ret;
}
#pragma pop
extern "C" s32 fn_80108304(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x64);
    pane->move(*(f32*)(p + 0x68), *(f32*)(p + 0x6c) + (e + offset));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0x64))->setAlpha(p[0x70] * rate);
    }
    return 0;
}

extern "C" s32 fn_8010841C(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 moved = rate * (f - e);
    f32 offset = e + moved;
    (*(Pane_800F4B7C**)(p + 0x74))->move(*(f32*)(p + 0x78) + offset, *(f32*)(p + 0x7c));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0x74))->setAlpha(p[0x80] * rate);
        ((Pane_800F4B7C**)(p + 0x84))[p[0x98]]->setAlpha((p + 0x8c)[p[0x98]] * rate);
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_80108584(void* self, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startX, f32 endX, f32 startY, f32 endY) {
    struct State {
        u8 pad[0x9c];
        Pane_800F4B7C* panes[3];
        f32 baseX[3];
        f32 baseY[3];
        u8 alphas[3];
    };
    State* s = (State*)self;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_801099E8(self, frameNum, frame, curve);
    f32 movedX = rate * (endX - startX);
    f32 movedY = rate * (endY - startY);
    s->panes[idx]->move(s->baseX[idx] + (startX + movedX), s->baseY[idx] + (startY + movedY));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80301208 - rate;
        // The original sets the same pane's alpha each time: i isn't used.
        for (s32 i = 0; i < 3; i++) {
            s->panes[idx]->setAlpha(s->alphas[idx] * rate);
        }
    }
    return 0;
}
#pragma pop

extern "C" s32 fn_801086F8(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0xd4);
    pane->move(*(f32*)(p + 0xd8) + (e + offset), *(f32*)(p + 0xdc));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0xd4))->setAlpha(p[0xe0] * rate);
    }
    return 0;
}

extern "C" s32 fn_80108810(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0xf4);
    pane->move(*(f32*)(p + 0xf8) + (e + offset), *(f32*)(p + 0xfc));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0xf4))->setAlpha(p[0x100] * rate);
    }
    return 0;
}

extern "C" s32 fn_80108928(void* self, s16 a, u8 b, f32 c, s32 d, s32 e, f32 f, f32 g, f32 h) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, d);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x198);
    f32 x = rate * (f - c);
    f32 y = rate * (h - g);
    pane->move(*(f32*)(p + 0x19c) + (c + x),
               *(f32*)(p + 0x1a0) + (g + y));
    if (e != 2) {
        if (e == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0x198))->setAlpha(p[0x1a4] * rate);
        int side = p[0x256];
        Pane_800F4B7C* text = ((Pane_800F4B7C**)(p + 0x238))[side];
        if (text) {
            f32 alpha = p[0x248 + side];
            text->setAlpha(alpha * rate);
            side = p[0x256];
            alpha = p[0x254 + side];
            ((Pane_800F4B7C**)(p + 0x24c))[side]->setAlpha(alpha * rate);
        }
    }
    return 0;
}

extern "C" s32 fn_80108B20(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x42c);
    pane->move(*(f32*)(p + 0x430) + (e + offset), *(f32*)(p + 0x434));
    if (d != 2) {
        if (d == 1) rate = 1.0f - rate;
        (*(Pane_800F4B7C**)(p + 0x42c))->setAlpha(p[0x438] * rate);
    }
    return 0;
}

extern "C" s32 fn_80108C38(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x2b4);
    pane->move(*(f32*)(p + 0x2bc) + (e + offset), *(f32*)(p + 0x2c0));
    if (d != 2) {
        if (d == 1) rate = 1.0f - rate;
        (*(Pane_800F4B7C**)(p + 0x2b4))->setAlpha(p[0x2b8] * rate);
    }
    return 0;
}

extern "C" s32 fn_80108D50(void* self, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 start, f32 end) {
    struct Entry {
        Pane_800F4B7C* pane;
        u8 alpha;
        f32 baseX;
        f32 baseY;
    };
    struct State {
        u8 pad[0x3cc];
        Entry first;
        Entry second;
    };
    State* s = (State*)self;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_801099E8(self, frameNum, frame, curve);
    f32 moved = rate * (end - start);
    s->first.pane->move(s->first.baseX, s->first.baseY + (start + moved));
    s->second.pane->move(s->second.baseX, s->second.baseY + (start + moved));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80301208 - rate;
        s->first.pane->setAlpha(s->first.alpha * rate);
        s->second.pane->setAlpha(s->second.alpha * rate);
    }
    return 0;
}

extern "C" s32 fn_80108EC8(u8* p, s32 idx, s16 frame, u8 frameNum, s32 curve, s32 fade, f32 startX, f32 endX, f32 startY, f32 endY) {
    struct State {
        u8 pad[0x2c4];
        Pane_800F4B7C* panes[8];
        u8 alphas[8];
        f32 baseX[16];
        f32 baseY[16];
    };
    State* s = (State*)p;
    if (frame < 0) return 0;
    if (frame > frameNum) return 1;
    f32 rate = fn_801099E8(p, frameNum, frame, curve);
    f32 movedX = rate * (endX - startX);
    f32 movedY = rate * (endY - startY);
    s->panes[idx]->move(s->baseX[idx] + (startX + movedX), s->baseY[idx] + (startY + movedY));
    if (fade != 2) {
        if (fade == 1) rate = lbl_80301208 - rate;
        s->panes[idx]->setAlpha(s->alphas[idx] * rate);
    }
    return 0;
}

extern "C" s32 fn_80109038(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x45c);
    pane->move(*(f32*)(p + 0x464) + (e + offset), *(f32*)(p + 0x468));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0x45c))->setAlpha(p[0x460] * rate);
    }
    return 0;
}

extern "C" s32 fn_80109150(void* self, s16 a, u8 b, s32 c, s32 d, f32 e, f32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    f32 offset = rate * (f - e);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x488);
    pane->move(*(f32*)(p + 0x490), *(f32*)(p + 0x494) + (e + offset));
    if (d != 2) {
        if (d == 1) rate = lbl_80301208 - rate;
        (*(Pane_800F4B7C**)(p + 0x488))->setAlpha(p[0x48c] * rate);
        ((Pane_800F4B7C**)(p + 0x498))[p[0x524]]->setAlpha((p + 0x4a0)[p[0x524]] * rate);
    }
    return 0;
}

extern "C" s32 fn_801092B8(void* self, s16 a, u8 b, s32 c) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, c);
    s32 nextSide = p[0x524] ^ 1;
    f32 nextAlpha = p[0x4a0 + nextSide];
    ((Pane_800F4B7C**)(p + 0x498))[nextSide]->setAlpha(nextAlpha * rate);
    s32 shownSide = p[0x524];
    ((Pane_800F4B7C**)(p + 0x498))[shownSide]->setAlpha(p[0x4a0 + shownSide] * (lbl_80301208 - rate));
    return 0;
}

extern "C" s32 fn_801093D4(void* self, s16 frame, u8 frameNum, s32 curve) {
    u8* p = (u8*)self;
    if (frame < 0) {
        return 0;
    }
    s32 idx = frame;
    s32 max = frameNum;
    if (idx > max) {
        return 1;
    }
    f32 rate = fn_801099E8(p, max, idx, curve);
    s32 side = p[0x256] ^ 1;
    f32 a0 = p[0x248 + side];
    ((VObj_801096BC**)(p + 0x238))[side]->v7((s32)(a0 * rate));
    side = p[0x256];
    f32 rest = lbl_80301208 - rate;
    f32 a1 = p[0x248 + side];
    ((VObj_801096BC**)(p + 0x238))[side]->v7((s32)(a1 * rest));
    side = p[0x256] ^ 1;
    f32 a2 = p[0x254 + side];
    ((VObj_801096BC**)(p + 0x24c))[side]->v7((s32)(a2 * rate));
    side = p[0x256];
    f32 a3 = p[0x254 + side];
    ((VObj_801096BC**)(p + 0x24c))[side]->v7((s32)(a3 * rest));
    return 0;
}

extern "C" s32 fn_801095A4(void* self, s16 a, u8 b, f32 c, f32 d, s32 e, s32 f) {
    u8* p = (u8*)self;
    if (a < 0) return 0;
    if (a > b) return 1;
    f32 rate = fn_801099E8(p, b, a, e);
    f32 offset = rate * (d - c);
    Pane_800F4B7C* pane = *(Pane_800F4B7C**)(p + 0x28c);
    pane->move(*(f32*)(p + 0x294), *(f32*)(p + 0x298) + (c + offset));
    if (f != 2) {
        if (f == 1) rate = 1.0f - rate;
        (*(Pane_800F4B7C**)(p + 0x28c))->setAlpha(p[0x290] * rate);
    }
    return 0;
}

extern "C" s32 fn_801096BC(void* self, s16 a, u8 b, void* c, s32 d) {
    f32 f;
    if (a < 0) {
        return 0;
    }
    if (a > b) {
        return 1;
    }
    f = fn_801099E8(self, b, a, (s32)c);
    if (d != 2) {
        if (d == 1) {
            f = lbl_80301208 - f;
        }
        (*(VObj_801096BC**)((u8*)self + 0x284))->v7((s32)((f32)*(u8*)((u8*)self + 0x288) * f));
    }
    return 0;
}

extern "C" void fn_80060794(void*, void*, void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8010977C(u8* p) {
    u8 mode = p[0x194];
    if (!mode) return;
    if (mode == 1) {
        {
            char* base = lbl_802B7CA0 + 0x1424;
            char* end;
            char* start = base + 0xfc;
            end = base + 0x100;
            fn_80060794(base, start, end, p + 0x10);
            fn_80060794(base, start, end, p + 0x18);
        }
    } else if (mode == 2) {
        {
            char* base = lbl_802B7CA0 + 0x1424;
            fn_80060794(base, base + 0xFC, base + 0x100, p + 0x50);
            fn_80060794(base, base + 0x204, base + 0x208, p + 0x58);
        }
    } else if (mode == 3) {
        if ((*(u32*)(p + 0x24) != 0U) && (p[0x2B0] == 0)) {
            {
                char* base = lbl_802B7CA0 + 0x1424;
                fn_80060794(base, base + 0x204, base + 0x208, p + 0x20);
            }
        }
        if (*(u32*)(p + 0x34) != 0U) {
            if (p[0x40F] == 0) {
                {
                    char* base = lbl_802B7CA0 + 0x1424;
                    fn_80060794(base, base + 0x204, base + 0x208, p + 0x30);
                }
            } else if (p[0x1E8] == 0) {
                {
                    char* base = lbl_802B7CA0 + 0x1424;
                    fn_80060794(base, base + 0xFC, base + 0x100, p + 0x38);
                }
            } else {
                {
                    char* base = lbl_802B7CA0 + 0x1424;
                    fn_80060794(base, base + 0x204, base + 0x208, p + 0x28);
                }
            }
        }
        if (*(u32*)(p + 0x44) != 0U) {
            if (p[0x458] == 0) {
                {
                    char* base = lbl_802B7CA0 + 0x1424;
                    fn_80060794(base, base + 0x204, base + 0x208, p + 0x40);
                }
                return;
            }
            {
                char* base = lbl_802B7CA0 + 0x1424;
                fn_80060794(base, base + 0xFC, base + 0x100, p + 0x48);
            }

        }
    }
}
#pragma pop

extern "C" void fn_80109960(void) {
    u8* p = (u8*)lbl_802C5A84;
    s32 flag = (s8)p[0x4];
    if (flag >= 0) {
        s32 n = *(s32*)(p + 0x8) - 1;
        *(s32*)(p + 0x8) = n;
        if (n == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 0x4);
            *(s8*)(p + 0x4) = -1;
        }
    }
}

extern "C" void* fn_801099C0(void* self, void* a, void* b) {
    return fn_8015FDA8(a, b);
}

extern "C" void fn_80109C10(void* param_1) {
    VObj_800A1A64* obj = *(VObj_800A1A64**)(lbl_802B7CA0 + 0x1394);
    obj->v3();
    f32 c = lbl_80301204;
    fn_80179CB4(*(void**)((char*)param_1 + 4), obj, c, c);
}

extern "C" void* fn_80109C74(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028E960;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
