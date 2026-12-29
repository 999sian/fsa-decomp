#include "types.h"
extern u16 lbl_801FA05C[];
struct AnmDataPool {
    u8 pad[0x534];
    u16 ids[16];
    u8 entries[16][12];
};
extern u8 lbl_802821A8[];
extern u8 lbl_802B7CA0[];
extern u8 lbl_802FCBA4[4];
extern u8 lbl_802FCBA8[4];
extern "C" void* fn_800638A4(void*, int, void*, int);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, void*, int, void*, ...);
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" int fn_8000DABC(void*, void*, void*, int, u16, f32, s16, s16);
extern u8 lbl_802FCBA0[4];
extern "C" int fn_80020EA4(void* p, int x);
extern "C" void* fn_8007BF68(u8* p);
extern "C" int fn_800183AC(void* p, void* f, s32 a);
extern "C" void* fn_800175B8(void* p);
extern "C" void fn_8003C2A4(void* p);
extern void* lbl_8027F6DC[];
extern void* lbl_8027FB48[];
extern void* lbl_8027FB70[];
extern void* lbl_8027FCA8[];
extern void* lbl_8027FCD0[];
extern void* lbl_8027FDCC[];
extern "C" int fn_8007CEDC(u8* p);
extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern u8 g_j3dSys[];
extern u8 lbl_802FCBA0[];
extern u8 lbl_803007FC[8];
extern void* g_dPa_control;
extern void* lbl_802FDC98;
extern u8 lbl_802EE58C[];
extern "C" void fn_801C5D74(void* a, void* b);
extern "C" void fn_8000CB28(void* a, s16 b);
extern "C" void fn_8000CA54(void* a, s16 b);
extern "C" void fn_8000CBFC(void* a, s16 b);
extern "C" int fn_801E2F8C(int x);
extern f64 lbl_80300810;
extern f32 lbl_8030081C;
extern f32 lbl_80300818;
extern f32 lbl_803007D4;
extern f32 lbl_80300820;
extern f32 lbl_803007C8;
extern f64 lbl_80300828;
extern f64 lbl_80300830;
extern f64 lbl_80300838;
extern f32 lbl_802FEAB0;
extern u8 lbl_802BB0FC[];
extern u8 lbl_802C5024[];
extern u8 g_mDoHIO_root[];
extern u8 lbl_802FCBE0[4];
extern "C" int mDoHIO_createChild(u8* a, u8* b, u8* c);
extern "C" void fn_8007D940(u8* p);
extern "C" void fn_8007E888(u8* p, void* a);

struct StateObj_8007D6CC;
typedef BOOL (StateObj_8007D6CC::*StateFunc_8007D6CC)(void*);
struct StateObj_8007D6CC {
    u8 pad_0[0x2f6];
    s8 m_2f6;
    u8 pad_2f7[9];
    s16 m_300[4];
    f32 m_308[2];
    u8 pad_310[0xc8];
    s32 m_3d8;
    u8 pad_3dc[0x78];
    StateFunc_8007D6CC m_func;
};
extern StateFunc_8007D6CC lbl_802823BC;

static inline f32 navi_sqrtf(f32 x)
{
    if (x > lbl_803007C8) {
        f64 guess = __frsqrte((f64)x);
        guess = lbl_80300828 * guess * (lbl_80300830 - guess * guess * x);
        guess = lbl_80300828 * guess * (lbl_80300830 - guess * guess * x);
        guess = lbl_80300828 * guess * (lbl_80300830 - guess * guess * x);
        return (f32)(x * guess);
    } else if (x < lbl_80300838) {
        return lbl_802FEAB0;
    } else {
        int t;
        u32 bits = *(u32*)&x;
        switch (bits & 0x7f800000) {
        case 0x7f800000:
            t = (bits & 0x007fffff) ? 1 : 2;
            break;
        case 0:
            t = (bits & 0x007fffff) ? 5 : 3;
            break;
        default:
            t = 4;
            break;
        }
        if (t == 1) {
            return lbl_802FEAB0;
        }
        return x;
    }
}

static inline f32 navi_angle(s32 d)
{
    f32 f;
    if (fn_801E2F8C(d) > 0x7fff) {
        if (d < 0) {
            d += 0x10000;
        } else {
            d -= 0x10000;
        }
    }
    if (fn_801E2F8C(d) < 0x2000) {
        f = lbl_80300818 * ((f32)d / lbl_8030081C);
    } else if (d < 0) {
        f = lbl_803007D4;
    } else {
        f = lbl_80300818;
    }
    return lbl_80300820 * f;
}

struct NaviVec {
    f32 x, y, z;
    NaviVec(f32 px, f32 py, f32 pz) {
        x = px;
        y = py;
        z = pz;
    }
};

static inline s32 navi_setEmitter(u16 id, void* pos, void* angle, void* scale) {
    return g_dPa_control != nullptr
               ? dPa_control_set(g_dPa_control, 1, id, pos, angle, scale, 0xff, 0, 0, 0, 0)
               : 0;
}

// World matrix of one joint of the actor's model.
static inline f32 (*navi_getAnmMtx(u8* p, s32 joint))[4] {
    u8* model = *(u8**)(*(u8**)(p + 0x358) + 4);
    return (f32(*)[4])(*(u8**)(*(u8**)(model + 0x84) + 0xc) + joint * 0x30);
}

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8007bcd0-0x80080620 (44 functions). split_file divides it into the game's real files.

extern void* lbl_80283014[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_8007BF20(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80283014;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_8007BF68(u8* p) {
    u8* q = p;
    fn_800175B8(p);
    *(void**)(q + 0x250) = lbl_8027F6DC;
    *(u32*)(q + 0x254) = 0;
    *(void**)(q + 0x250) = lbl_8027FCD0;
    *(u32*)(q + 0x258) = 0;
    *(void**)(q + 0x25c) = lbl_8027F6DC;
    *(u32*)(q + 0x260) = 0;
    *(void**)(q + 0x25c) = lbl_8027FCA8;
    *(u32*)(q + 0x264) = 0;
    *(void**)(q + 0x26c) = lbl_8027F6DC;
    *(u32*)(q + 0x270) = 0;
    *(void**)(q + 0x26c) = lbl_8027FB70;
    *(u32*)(q + 0x274) = 0;
    *(void**)(q + 0x278) = lbl_8027F6DC;
    *(u32*)(q + 0x27c) = 0;
    *(void**)(q + 0x278) = lbl_8027FCD0;
    *(u32*)(q + 0x280) = 0;
    *(void**)(q + 0x284) = lbl_8027F6DC;
    *(u32*)(q + 0x288) = 0;
    *(void**)(q + 0x284) = lbl_8027FCA8;
    *(u32*)(q + 0x28c) = 0;
    *(void**)(q + 0x294) = lbl_8027F6DC;
    *(u32*)(q + 0x298) = 0;
    *(void**)(q + 0x294) = lbl_8027FCD0;
    *(u32*)(q + 0x29c) = 0;
    fn_8003C2A4(p + 0x310);
    *(void**)(p + 0x360) = lbl_8027F6DC;
    *(u32*)(p + 0x364) = 0;
    *(void**)(p + 0x360) = lbl_8027FB48;
    *(u32*)(p + 0x368) = 0;
    *(void**)(p + 0x36c) = lbl_8027F6DC;
    *(u32*)(p + 0x370) = 0;
    *(void**)(p + 0x36c) = lbl_8027FCD0;
    *(u32*)(p + 0x374) = 0;
    *(void**)(p + 0x380) = lbl_8027F6DC;
    *(u32*)(p + 0x384) = 0;
    *(void**)(p + 0x380) = lbl_8027FB48;
    *(u32*)(p + 0x388) = 0;
    *(void**)(p + 0x38c) = lbl_8027F6DC;
    *(u32*)(p + 0x390) = 0;
    *(void**)(p + 0x38c) = lbl_8027FB70;
    *(u32*)(p + 0x394) = 0;
    *(void**)(p + 0x3a0) = lbl_8027F6DC;
    *(u32*)(p + 0x3a4) = 0;
    *(void**)(p + 0x3a0) = lbl_8027FB48;
    *(u32*)(p + 0x3a8) = 0;
    *(void**)(p + 0x3b0) = lbl_8027F6DC;
    *(u32*)(p + 0x3b4) = 0;
    *(void**)(p + 0x3b0) = lbl_8027FDCC;
    *(u32*)(p + 0x3bc) = 0;
    return p;
}
#pragma pop

extern "C" void fn_8007C0C0(u8* p) {
    if (*(u32*)(p + 0x3c4) == 0) {
        f32(*m)[4] = navi_getAnmMtx(p, *(s8*)(p + 0x441));
        NaviVec pos(m[0][3], m[1][3], m[2][3]);
        *(u32*)(p + 0x3c4) = navi_setEmitter(((u16*)lbl_803007FC)[0], &pos, p + 0x13c, p + 0x144);
    }
    if (*(u32*)(p + 0x3c8) == 0) {
        f32(*m)[4] = navi_getAnmMtx(p, *(s8*)(p + 0x441));
        NaviVec pos(m[0][3], m[1][3], m[2][3]);
        *(u32*)(p + 0x3c8) = navi_setEmitter(((u16*)lbl_803007FC)[1], &pos, p + 0x13c, p + 0x144);
    }
}

extern "C" void fn_8007C204(u8* p) {
    if (*(u32*)(p + 0x3cc) == 0) {
        f32(*m)[4] = navi_getAnmMtx(p, *(s8*)(p + 0x441));
        NaviVec pos(m[0][3], m[1][3], m[2][3]);
        *(u32*)(p + 0x3cc) = navi_setEmitter(((u16*)lbl_803007FC)[2], &pos, p + 0x13c, p + 0x144);
    }
}

extern u8 lbl_803007FC[8];
extern "C" void fn_8007C2BC(u8* p) {
    if (*(u32*)(p + 0x3d0) == 0) {
        f32(*m)[4] = navi_getAnmMtx(p, *(s8*)(p + 0x451));
        NaviVec pos(m[0][3], m[1][3], m[2][3]);
        *(u32*)(p + 0x3d0) = navi_setEmitter(((u16*)lbl_803007FC)[3], &pos, p + 0x13c, p + 0x144);
    }
}

extern "C" BOOL fn_8007C374(u8* p, s32 mode)
{
    if (mode == 0) {
        s32 idx = *(u16*)(p + 0x14);
        u8* w;
        u8* obj = *(u8**)(g_j3dSys + 0x38);
        u32 off;
        w = *(u8**)(obj + 0x14);
        off = idx * 0x30;
        fn_801C5D74(*(u8**)(*(u8**)(obj + 0x84) + 0xc) + off, lbl_802FDC98);
        if (idx == (s8)w[0x310]) {
            fn_8000CB28(lbl_802FDC98, -*(s16*)(w + 0x33a));
            fn_8000CA54(lbl_802FDC98, -*(s16*)(w + 0x33c));
            fn_8000CBFC(lbl_802FDC98, -*(s16*)(w + 0x33e));
        }
        if (idx == (s8)w[0x311]) {
            fn_8000CA54(lbl_802FDC98, -*(s16*)(w + 0x342));
            fn_8000CB28(lbl_802FDC98, (s16)*(s16*)(w + 0x340));
            fn_8000CBFC(lbl_802FDC98, (s16)*(s16*)(w + 0x344));
        }
        fn_801C5D74(lbl_802FDC98, *(u8**)(*(u8**)(obj + 0x84) + 0xc) + off);
        fn_801C5D74(lbl_802FDC98, lbl_802EE58C);
    }
    return TRUE;
}

extern "C" BOOL fn_8007C494(void);
extern "C" BOOL fn_8007C494(void)
{
    return TRUE;
}

extern "C" void fn_8007C49C(u8* p, u8* q) {
    s32 off = 0;
    u32 i = 0;
    u8* tbl = g_j3dSys;
    do {
        if (*(u16*)(p + off + 0x16)) {
            u8* r28 = *(u8**)(*(u8**)(tbl + 0x38) + 0x14);
            u8* obj0 = *(u8**)(q + 0x28);
            u8* obj = ((u8* (*)(u8*, s32))*(void**)(*(u8**)obj0 + 0x50))(obj0, i);
            *(f32*)(obj + 0x1c) = *(f32*)(obj + 0x1c) - *(f32*)(r28 + 0x414);
            *(f32*)(obj + 0x20) = *(f32*)(obj + 0x20) + *(f32*)(r28 + 0x418);
        }
        i++;
        off += 8;
    } while (i < 8);
}

extern "C" int fn_80020EA4(void* p, int x);
extern "C" int fn_800183AC(void* p, void* f, s32 a);
extern "C" int fn_8007CEDC(u8* p);
extern "C" void fn_8007C5E4(void);
extern u8 lbl_802FCBA0[];
extern u8 g_j3dSys[];
extern u8 lbl_803007FC[];
extern void* g_dPa_control;
extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern "C" void fn_8007C540(u8* p, u8* q) {
    s32 off = 0;
    u8* tbl = g_j3dSys;
    u32 i = 0;
    do {
        if (*(u16*)(p + off + 0x16)) {
            u8* r28 = *(u8**)(*(u8**)(tbl + 0x38) + 0x14);
            u8* obj0 = *(u8**)(q + 0x28);
            u8* obj = ((u8* (*)(u8*, s32))*(void**)(*(u8**)obj0 + 0x50))(obj0, i);
            *(f32*)(obj + 0x1c) = *(f32*)(obj + 0x1c) + *(f32*)(r28 + 0x414);
            *(f32*)(obj + 0x20) = *(f32*)(obj + 0x20) + *(f32*)(r28 + 0x418);
        }
        i++;
        off += 8;
    } while (i < 8);
}
extern "C" void fn_8007C698(void);
extern "C" void fn_8007C5E4(void) {
    fn_8007C698();
}

#pragma dont_inline on
extern "C" int fn_8007C604(u8* p) {
    register s32 iVar1 = fn_80020EA4(p + 0x244, (int)lbl_802FCBA0);
    if (iVar1 == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_8007BF68(p);
            }
            *(u32*)(p + (u32)0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_8007C5E4, 0x91d0)) {
            iVar1 = fn_8007CEDC(p);
        } else {
            iVar1 = 5;
        }
    }
    return iVar1;
}

extern "C" int fn_8007CEDC(u8* p)
{
    *(u8**)(lbl_802BB0FC + 0x34) = p;
    *(s32*)(p + 0x15c) = *(s32*)(*(u8**)(p + 0x358) + 4) + 0x24;
    fn_8007D940(p);
    p[0x2f5] = 0;
    p[0x44c] = 0;
    f32 f0 = lbl_803007D4;
    p[0x448] = 4;
    f32 f1 = lbl_803007C8;
    *(s16*)(p + 0x432) = 10;
    p[0x44a] = 0;
    p[0x44b] = 0;
    *(s16*)(p + 0x434) = 0;
    *(s16*)(p + 0x436) = 0;
    p[0x44d] = 1;
    *(f32*)(p + 0x410) = f1;
    p[0x2fc] = 0;
    p[0x452] = 0;
    *(f32*)(p + 0x2e4) = f1;
    *(f32*)(p + 0x2e8) = f0;
    if (*(s8*)(lbl_802C5024 + 4) < 0) {
        lbl_802C5024[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_802FCBE0, lbl_802C5024);
    }
    *(s32*)(lbl_802C5024 + 8) += 1;
    return 4;
}

extern "C" BOOL fn_8007D6CC(StateObj_8007D6CC*);
extern "C" void fn_8007E758(u8*, s32);
extern "C" BOOL fn_8007E7CC(u8*);
extern "C" s16 fn_80015CA4(s16*);
extern "C" s16 fn_80064C40(s16, s16);
extern "C" s32 fn_80069CF4(s32, s32);
extern void* lbl_801F9FEC[];
extern "C" BOOL fn_8007D52C(StateObj_8007D6CC* self) {
    u8* p = (u8*)self;
    s32 id = *(s32*)(p + 0x2d8);
    if (self->m_2f6 == 0) {
        *(u32*)(lbl_802BB0FC + 0x450) |= 1;
        self->m_2f6++;
        fn_8007E758(p, id);
        self->m_300[0] = fn_80064C40(*(s16*)(lbl_802C5024 + 0xe0), *(s16*)(lbl_802C5024 + 0xe2));
        self->m_300[1] = self->m_300[0];
        self->m_300[2] = 4;
    } else if (self->m_2f6 == -1) {
        *(u32*)(lbl_802BB0FC + 0x450) &= ~1;
    } else if (!fn_8007D6CC(self)) {
        if ((*(u32*)(lbl_802BB0FC + 0x450) & 0x100) || *(s32*)(p + 0x3dc) != id) {
            fn_8007E758(p, id);
            *(u32*)(lbl_802BB0FC + 0x450) &= ~0x100;
            self->m_300[1] = fn_80064C40(*(s16*)(lbl_802C5024 + 0xe0), *(s16*)(lbl_802C5024 + 0xe2));
            self->m_300[2] = 4;
        } else {
            fn_8007E7CC(p);
            if (!*(s32*)(p + 0x3dc) && (*(u32*)(lbl_802BB0FC + 0x450) & 8) &&
                !fn_80015CA4(&self->m_300[1]) && ((s8*)self)[0x445] != 0) {
                fn_8007E888(p, lbl_801F9FEC[fn_80069CF4(0, 8)]);
                self->m_300[1] = fn_80064C40(*(s16*)(lbl_802C5024 + 0xe0), *(s16*)(lbl_802C5024 + 0xe2));
            }
        }
    }
    return TRUE;
}

extern "C" BOOL fn_8007D6CC(StateObj_8007D6CC* self) {
    if (*(u32*)(lbl_802BB0FC + 0x450) & 0x400) {
        s32 x = self->m_3d8;
        if (x == 6 || x == 0x18 || x == 0x1f || x == 0x1c || (u32)(x - 8) <= 2 || x == 0x1a) {
            StateFunc_8007D6CC f = lbl_802823BC;
            if (self->m_func != f) {
                if (self->m_func) {
                    self->m_2f6 = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = f;
                self->m_2f6 = 0;
                self->m_300[0] = 0;
                self->m_300[1] = 0;
                self->m_300[2] = 0;
                self->m_300[3] = 0;
                self->m_308[0] = 0.0f;
                self->m_308[1] = 0.0f;
                (self->*self->m_func)(0);
            }
            return TRUE;
        }
        *(u32*)(lbl_802BB0FC + 0x450) &= ~0x400;
    }
    return FALSE;
}

extern StateFunc_8007D6CC lbl_802823C8;
extern "C" BOOL fn_8007D804(StateObj_8007D6CC* self) {
    if (self->m_2f6 == 0) {
        self->m_2f6++;
    } else if (self->m_2f6 == -1) {
        *(u32*)(lbl_802BB0FC + 0x450) &= ~0x400;
    } else if (*((s8*)self + 0x445) != 0) {
        if (self->m_3d8 == 7) {
            StateFunc_8007D6CC f = lbl_802823C8;
            if (self->m_func != f) {
                if (self->m_func) {
                    self->m_2f6 = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = f;
                self->m_2f6 = 0;
                self->m_300[0] = 0;
                self->m_300[1] = 0;
                self->m_300[2] = 0;
                self->m_300[3] = 0;
                self->m_308[0] = 0.0f;
                self->m_308[1] = 0.0f;
                (self->*self->m_func)(0);
            }
        } else {
            fn_8007E888((u8*)self, (void*)7);
        }
    }
    return TRUE;
}

#pragma dont_inline reset

extern u8 g_mDoMtx_stack_now[];
extern u8 lbl_802FCBA0[];
extern u8 g_j3dSys[];
extern u8 lbl_803007FC[];
extern void* g_dPa_control;
extern "C" int fn_80020EA4(void* p, int x);
extern "C" int fn_800183AC(void* p, void* f, s32 a);
extern "C" int fn_8007CEDC(u8* p);
extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern u8 lbl_802FCBA0[];
extern u8 g_j3dSys[];
extern u8 lbl_803007FC[];
extern void* g_dPa_control;
extern "C" int fn_80020EA4(void* p, int x);
extern "C" int fn_800183AC(void* p, void* f, s32 a);
extern "C" int fn_8007CEDC(u8* p);
extern "C" int dPa_control_set(void* a, s32 b, s32 c, void* d, void* e, void* f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern s32 lbl_802821C0[];
extern "C" void fn_801C61AC(void* p, f32 x, f32 y, f32 z);
extern "C" void fn_8000C8A4(void* m, s32 a, s32 b, s32 c);
extern "C" void fn_801C5D74(void* p, void* q);
extern "C" void fn_8007E888(u8* p, void* a);
extern "C" void fn_8007D940(u8* p)
{
	u8* q = *(u8**)(*(u8**)(p + 0x358) + 4);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x144);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
	fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
	fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
	fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x358) + 4) + 0x24);
}

extern u16 lbl_801FA010[];
extern "C" int fn_8007D9D0(u8* p, int index) {
    *(int*)(p + 0x3e8) = index;
    u8* base = lbl_802821A8;
    u8* model;
    u8* entry = base + 0x22c;
    entry += *(int*)(p + 0x3e8) * 12;
    *(u16*)(p + 0x430) = *(u16*)entry;
    model = (*(u8****)(p + 0x358))[1][1];
    *(void**)(p + 0x35c) = fn_800638A4(lbl_802FCBA0, lbl_801FA010[*(u16*)(p + 0x430)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x35c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x64c, lbl_802FCBA4, base + 0x31c);
        OSPanic(base + 0xa0, 0x64c, lbl_802FCBA8);
    }
    if (!fn_8000DABC(p + 0x360, model + 0x58, *(void**)(p + 0x35c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(s16*)(p + 0x41c) = 0;
    *(s16*)(p + 0x41e) = 0;
    return 1;
}

#pragma use_lmw_stmw off
extern "C" int fn_8007DAF0(u8* p, int index) {
    u8* base = lbl_802821A8;
    if (*(int*)(p + 0x3e8) != index) {
        *(int*)(p + 0x3e8) = index;
        u8* entry = base + 0x22c;
        entry += *(int*)(p + 0x3e8) * 12;
        *(u16*)(p + 0x430) = *(u16*)entry;
        u8* model = (*(u8****)(p + 0x358))[1][1];
        *(void**)(p + 0x35c) = fn_800638A4(lbl_802FCBA0, lbl_801FA010[*(u16*)(p + 0x430)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x35c)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x64c, lbl_802FCBA4, base + 0x31c);
            OSPanic(base + 0xa0, 0x64c, lbl_802FCBA8);
        }
        if (!fn_8000DABC(p + 0x360, model + 0x58, *(void**)(p + 0x35c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return 0;
        }
        *(s16*)(p + 0x41c) = 0;
        *(s16*)(p + 0x41e) = 0;
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset

extern u16 lbl_801FA038[];
extern "C" int fn_8007DC24(u8* p, int index) {
    *(int*)(p + 0x3f0) = index;
    u8* base = lbl_802821A8;
    u8* model;
    u8* entry = base + 0x32c;
    entry += *(int*)(p + 0x3f0) * 12;
    *(u16*)(p + 0x42c) = *(u16*)entry;
    model = *(u8**)(*(u8**)(p + 0x378) + 4);
    *(void**)(p + 0x37c) = fn_800638A4(lbl_802FCBA0, lbl_801FA038[*(u16*)(p + 0x42c)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x37c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x6a8, lbl_802FCBA4, base + 0x410);
        OSPanic(base + 0xa0, 0x6a8, lbl_802FCBA8);
    }
    if (!fn_8000DABC(p + 0x380, model + 0x58, *(void**)(p + 0x37c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(f32*)(p + 0x404) = 1.0f;
    p[0x446] = 0;
    *(f32*)(p + 0x400) = *(f32*)(*(u8**)(p + 0x384) + 0x10);
    return 1;
}

#pragma use_lmw_stmw off
extern "C" int fn_8007DD50(u8* p, int index) {
    u8* base = lbl_802821A8;
    if (*(int*)(p + 0x3f0) != index) {
        *(int*)(p + 0x3f0) = index;
        u8* entry = base + 0x32c;
        entry += *(int*)(p + 0x3f0) * 12;
        *(u16*)(p + 0x42c) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x378) + 4);
        *(void**)(p + 0x37c) = fn_800638A4(lbl_802FCBA0, lbl_801FA038[*(u16*)(p + 0x42c)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x37c)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x6a8, lbl_802FCBA4, base + 0x410);
            OSPanic(base + 0xa0, 0x6a8, lbl_802FCBA8);
        }
        if (!fn_8000DABC(p + 0x380, model + 0x58, *(void**)(p + 0x37c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return 0;
        }
        *(f32*)(p + 0x404) = 1.0f;
        p[0x446] = 0;
        *(f32*)(p + 0x400) = *(f32*)(*(u8**)(p + 0x384) + 0x10);
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset

extern "C" int fn_8007DE90(u8* p, int index) {
    *(int*)(p + 0x3f4) = index;
    u8* base = lbl_802821A8;
    u8* model;
    u8* entry = base + 0x424;
    entry += *(int*)(p + 0x3f4) * 12;
    *(u16*)(p + 0x42e) = *(u16*)entry;
    model = *(u8**)(*(u8**)(p + 0x398) + 4);
    *(void**)(p + 0x39c) = fn_800638A4(lbl_802FCBA0, lbl_801FA05C[*(u16*)(p + 0x42e)], lbl_802B7CA0 + 0x2200, 0x40);
    if (!*(void**)(p + 0x39c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x70c, lbl_802FCBA4, base + 0x520);
        OSPanic(base + 0xa0, 0x70c, lbl_802FCBA8);
    }
    if (!fn_8000DABC(p + 0x3a0, model + 0x58, *(void**)(p + 0x39c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
        return 0;
    }
    *(s16*)(p + 0x424) = 0;
    *(s16*)(p + 0x426) = 0;
    return 1;
}

#pragma use_lmw_stmw off
extern "C" int fn_8007DFAC(u8* p, int index) {
    u8* base = lbl_802821A8;
    if (*(int*)(p + 0x3f4) != index) {
        *(int*)(p + 0x3f4) = index;
        u8* entry = base + 0x424;
        entry += *(int*)(p + 0x3f4) * 12;
        *(u16*)(p + 0x42e) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x398) + 4);
        *(void**)(p + 0x39c) = fn_800638A4(lbl_802FCBA0, lbl_801FA05C[*(u16*)(p + 0x42e)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!*(void**)(p + 0x39c)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x70c, lbl_802FCBA4, base + 0x520);
            OSPanic(base + 0xa0, 0x70c, lbl_802FCBA8);
        }
        if (!fn_8000DABC(p + 0x3a0, model + 0x58, *(void**)(p + 0x39c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return 0;
        }
        *(s16*)(p + 0x424) = 0;
        *(s16*)(p + 0x426) = 0;
        return 1;
    }
    return 1;
}
#pragma use_lmw_stmw reset
extern u8 lbl_802821A8[];
extern u8 lbl_802B7CA0[];

extern "C" void* fn_800638A4(void*, int, void*, int);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, void*, int, void*, ...);
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" int fn_8000DE00(void*, void*, void*, int, u16, f32, s16, s16);
extern u8 lbl_802FCBA0[4];
extern u8 lbl_802FCBA4[4];
extern u8 lbl_802FCBA8[4];
#pragma use_lmw_stmw off
extern "C" int fn_8007E0DC(u8* p, s32 index) {
    struct Entry { u16 id; u16 mode; f32 speed; s16 start; s16 end; };
    struct DataPool {
        u8 pad0[0xa0];
        char fileName[0x534 - 0xa0];
        u16 ids[16];
        Entry entries[16];
        char assertMsg[0x40];
    };
    struct Actor {
        u8 pad[0x448];
        int setAnm(s32 index) {
            *(int*)((u8*)this + 0x3ec) = index;
            DataPool* pool = (DataPool*)lbl_802821A8;
            void* res;
            Entry* entry = pool->entries;
            u16* id = pool->ids;
            u8* model;
            entry += *(int*)((u8*)this + 0x3ec);
            *(u16*)((u8*)this + 0x42a) = entry->id;
            model = *(u8**)(*(u8**)((u8*)this + 0x378) + 4);
            id += *(u16*)((u8*)this + 0x42a);
            res = fn_800638A4(lbl_802FCBA0, *id, lbl_802B7CA0 + 0x2200, 0x40);
            if (!res) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x75f, lbl_802FCBA4, pool->assertMsg);
                OSPanic(pool->fileName, 0x75f, lbl_802FCBA8);
            }
            if (!fn_8000DE00((u8*)this + 0x38c, model + 0x58, res, 1, entry->mode, entry->speed, entry->start, entry->end)) {
                return 0;
            }
            *(f32*)((u8*)this + 0x40c) = entry->speed;
            ((u8*)this)[0x447] = 0;
            *(f32*)((u8*)this + 0x408) = *(f32*)(*(u8**)((u8*)this + 0x390) + 0x10);
            return 1;
        }
    };
    return ((Actor*)p)->setAnm(index);
}

#pragma use_lmw_stmw off
extern "C" int fn_8007E1EC(u8* p, s32 index) {
    u8* base = lbl_802821A8;
    if (*(int*)(p + 0x3ec) != index) {
        void* res;
        u16* ids = ((AnmDataPool*)base)->ids;
        *(int*)(p + 0x3ec) = index;
        u8* entry = base + 0x554;
        entry += *(int*)(p + 0x3ec) * 12;
        *(u16*)(p + 0x42a) = *(u16*)entry;
        u8* model = *(u8**)(*(u8**)(p + 0x378) + 4);
        ids += *(u16*)(p + 0x42a);
        res = fn_800638A4(lbl_802FCBA0, *ids, lbl_802B7CA0 + 0x2200, 0x40);
        if (!res) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x75f, lbl_802FCBA4, base + 0x614);
            OSPanic(base + 0xa0, 0x75f, lbl_802FCBA8);
        }
        if (!fn_8000DE00(p + 0x38c, model + 0x58, res, 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return 0;
        }
        *(f32*)(p + 0x40c) = *(f32*)(entry + 4);
        p[0x447] = 0;
        *(f32*)(p + 0x408) = *(f32*)(*(u8**)(p + 0x390) + 0x10);
        return 1;
    }
    return 1;
}

extern "C" int fn_8000D6F4(void*);
#pragma use_lmw_stmw off
extern "C" BOOL fn_8007E558(u8* p) {
    u8* base = lbl_802821A8;
    if (*(s8*)(p + 0x443) == 0) {
        if (*(int*)(p + 0x3ec) != 0) {
            void* res;
            *(int*)(p + 0x3ec) = 0;
            u8* entry = base + 0x554;
            entry += *(int*)(p + 0x3ec) * 12;
            *(u16*)(p + 0x42a) = *(u16*)entry;
            u8* model = *(u8**)(*(u8**)(p + 0x378) + 4);
            u16* ids = ((AnmDataPool*)base)->ids;
            ids += *(u16*)(p + 0x42a);
            res = fn_800638A4(lbl_802FCBA0, *ids, lbl_802B7CA0 + 0x2200, 0x40);
            if (!res) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xa0, 0x75f, lbl_802FCBA4, base + 0x614);
                OSPanic(base + 0xa0, 0x75f, lbl_802FCBA8);
            }
            if (fn_8000DE00(p + 0x38c, model + 0x58, res, 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
                *(f32*)(p + 0x40c) = *(f32*)(entry + 4);
                p[0x447] = 0;
                *(f32*)(p + 0x408) = *(f32*)(*(u8**)(p + 0x390) + 0x10);
            }
        }
        *(s16*)(p + 0x43e) = fn_80064C40(240, 480);
        p[0x443]++;
    } else if (*(s8*)(p + 0x443) != -1) {
        p[0x447] = fn_8000D6F4(p + 0x38c);
        f32* anim = *(f32**)(p + 0x390);
        if (anim[3] < 0.0f) {
            if (*(f32*)(p + 0x408) < anim[4]) p[0x447] = 1;
        } else if (anim[3] > 0.0f && *(f32*)(p + 0x408) > anim[4]) {
            p[0x447] = 1;
        }
        *(f32*)(p + 0x408) = (*(f32**)(p + 0x390))[4];
        if (*(int*)(lbl_802BB0FC + 0x44) == 12 && (*(u32*)(lbl_802BB0FC + 0x450) & 8) &&
            !*(int*)(p + 0x3ec) && !fn_80015CA4((s16*)(p + 0x43e))) {
            *(s16*)(p + 0x43e) = fn_80064C40(240, 480);
        }
    }
    return 1;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
extern "C" void fn_8007E758(u8* p, s32 idx)
{
	s32* table;

	*(s32*)(p + 0x3dc) = idx;
	*(s32*)(p + 0x3e0) = 0;
	table = (s32*)lbl_802821C0[*(s32*)(p + 0x3dc)];
	fn_8007E888(p, (void*)table[*(s32*)(p + 0x3e0) * 2]);
	*(s32*)(p + 0x3e4) = table[*(s32*)(p + 0x3e0) * 2 + 1];
}

extern "C" BOOL fn_8007E7CC(u8* p)
{
	if (*(s8*)(p + 0x445) != 0) {
		s32* table = (s32*)lbl_802821C0[*(s32*)(p + 0x3dc)];
		s32 n = *(s32*)(p + 0x3e4);
		if (n == 0) {
			*(s32*)(p + 0x3e0) += 1;
			fn_8007E888(p, (void*)table[*(s32*)(p + 0x3e0) * 2]);
			*(s32*)(p + 0x3e4) = table[*(s32*)(p + 0x3e0) * 2 + 1];
		} else if (n > 0) {
			*(s32*)(p + 0x3e4) = n - 1;
			fn_8007E888(p, (void*)table[*(s32*)(p + 0x3e0) * 2]);
		} else {
			return 1;
		}
	}
	return 0;
}

extern "C" s16 fn_80116708(s16*, s16, s16, s16, s16);
extern s16 lbl_801F9E68[];
extern "C" void fn_8007F53C(u8* p) {
    if (p[0x44c] == 0) {
        *(s16*)(p + 0x438) = lbl_801F9E68[p[0x448]];
        *(s16*)(p + 0x43a) = *(s16*)(p + 0x438);
        p[0x44c]++;
        p[0x449] = p[0x448];
    } else if (p[0x44c] != -1) {
        if (p[0x449] != p[0x448]) {
            p[0x44c] = 0;
        }
        if (p[0x44c] == 1) {
            s16 rest;
            if (p[0x44b] != 0) {
                rest = fn_80116708((s16*)(p + 0x436), *(s16*)(p + 0x438), *(s16*)(p + 0x432), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x436);
            } else {
                rest = fn_80116708((s16*)(p + 0x434), *(s16*)(p + 0x43a), *(s16*)(p + 0x432), 0x1000, 0x100);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x434);
            }
            if (rest == 0) {
                p[0x44c]++;
            }
        } else if (p[0x44c] == 2) {
            if (p[0x44a] == 0 && p[0x44b] == 0) {
                s16 rest = fn_80116708((s16*)(p + 0x436), *(s16*)(p + 0x438), *(s16*)(p + 0x432), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x436);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x434);
                if (rest == 0) {
                    p[0x44c]++;
                }
            }
        }
        p[0x449] = p[0x448];
        *(f32*)(p + 0x410) = *(s16*)(p + 0x434) / 4096.0f;
    }
}

extern "C" void fn_801158C0(f32* out, void* a, void* b);
extern "C" void fn_80115A74(f32* out, f32* in);
extern "C" s16 fn_80115DF4(f32 a, f32 b);
extern "C" void fn_8007F6CC(u8* self, f32* dir, void* p, f32* outA, f32* outB)
{
    f32 v[3];
    f32 tmp[3];
    f32 n[3];
    s32 d;

    fn_801158C0(tmp, p, self + 0x2a0);
    v[0] = tmp[0];
    v[1] = tmp[1];
    v[2] = tmp[2];
    fn_80115A74(n, v);
    d = fn_80115DF4(dir[0], dir[2]);
    d = fn_80115DF4(v[0], v[2]) - d;
    *outA = navi_angle(d);

    f32 len = navi_sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
    f32 len2 = navi_sqrtf(v[0] * v[0] + v[2] * v[2]);
    d = fn_80115DF4(len, dir[1]);
    d = fn_80115DF4(len2, v[1]) - d;
    *outB = navi_angle(d);
}

extern "C" int fn_8007C604(u8* p);
extern "C" void fn_80080430(u8* p) {
    fn_8007C604(p);
}

extern "C" void fn_800636F4(void*, void*, u32);
extern "C" void mDoHIO_deleteChild(void*, s8);
extern "C" int fn_80080450(u8* p) {
    *(u32*)(lbl_802BB0FC + 0x34) = 0;
    for (int i = 0; i < 16; i += 8) {
        {
            u8* emitter = *(u8**)(p + i + 0x3c4);
            if (emitter) {
                *(u32*)(emitter + 0xf4) |= 1;
                *(u32*)(emitter + 0x24) = 1;
                *(u8**)(p + i + 0x3c4) = 0;
            }
        }
        {
            u8* emitter = *(u8**)(p + i + 0x3c8);
            if (emitter) {
                *(u32*)(emitter + 0xf4) |= 1;
                *(u32*)(emitter + 0x24) = 1;
                *(u8**)(p + i + 0x3c8) = 0;
            }
        }
    }
    fn_800636F4(lbl_802FCBA0, lbl_802B7CA0 + 0x2200, 0x40);
    u8* hio = lbl_802C5024;
    if (*(s8*)(hio + 4) >= 0 && --*(s32*)(hio + 8) == 0) {
        mDoHIO_deleteChild(g_mDoHIO_root + 4, *(s8*)(hio + 4));
        *(s8*)(hio + 4) = -1;
    }
    return 1;
}

extern "C" void fn_8007FD34(void);
extern "C" void fn_80080564(void) {
    fn_8007FD34();
}

extern "C" void fn_8007CFC4(void);
extern "C" void fn_80080584(void) {
    fn_8007CFC4();
}

extern "C" BOOL fn_800805A4(void);
extern "C" BOOL fn_800805A4(void)
{
    return TRUE;
}

extern void* lbl_80282FE8[];
extern void* lbl_80281904[];
extern "C" void* fn_800805AC(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80282FE8;
        if ((s32)param_1 + 0x38 != 0) {
            *(void**)((char*)param_1 + 0x38) = lbl_80283014;
        }
        if ((s32)param_1 + 0xc != 0) {
            *(void**)((char*)param_1 + 0xc) = lbl_80281904;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

