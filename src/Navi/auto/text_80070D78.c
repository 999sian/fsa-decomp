#include "types.h"

#include "Navi/JSystem/J3DModel.h"
#include "dolphin/mtx.h"
extern "C" s32 fn_800737CC(u8* p, s32 mode);
extern "C" s16 fn_80015CA4(u8* p);
extern "C" void fn_80017FCC(u8* p);
extern "C" void fn_801158C0(f32*, void*, void*);
extern "C" s16 fn_80115DF4(f32, f32);
extern "C" s16 fn_80116708(u8*, s32, s16, s16, s16);
extern u8 lbl_802BF814[];
extern u8 lbl_802FCA30;

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80070d78-0x80077d64 (99 functions). split_file divides it into the game's real files.

extern char g_mDoMtx_stack_now[];
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" void fn_8000C8A4(void*, s16, s16, s16);
extern "C" void fn_8000C950(void*, s16, s16, s16);
extern "C" void fn_80115D38(s16*, s16, int, int);
extern "C" void fn_801C5D74(void*, void*);
extern "C" int fn_80020EA4(void* p, int x);
extern "C" int fn_800183AC(void* p, void* f, void* a);
extern "C" int fn_800175B8(void* p);
extern u8 lbl_802FCA18;
extern "C" void fn_800636F4(void*, void*, s32);
extern char lbl_802B7CA0[];
extern u16 lbl_802FED38;
extern NaviJ3DGXColorS10 lbl_802FEF78;
extern NaviJ3DGXColorS10 lbl_802FEF88;
extern NaviJ3DGXColorS10 lbl_802FEF98;
extern u8 lbl_802BF4C4[];
struct SkyTevBlock : NaviJ3DTevBlock {
    virtual void setTevKColor(u32, u8*);
};
struct SkyColorBlock {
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
    virtual void setColorChanNum(u8);
};
struct SkyMaterial {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void change();
    u8 pad[0x20];
    SkyColorBlock* colorBlock;
    void* texGenBlock;
    SkyTevBlock* tevBlock;
};
extern u8 g_j3dSys[];
extern u8 lbl_802FF058;

struct Entry_80281230 { u16 a; u16 b; f32 f0; f32 f1; f32 f2; f32 f3; };
extern Entry_80281230 lbl_80281230[];
extern u16 lbl_802FCAD0[4];
extern u8 lbl_802FCAA8[8];
extern "C" void dNpc_setAnm(void*, void*, s32, s32, f32, f32, f32, f32);
struct StateObj_80072080;
typedef BOOL (StateObj_80072080::*StateFunc_80072080)(int);
struct StateObj_80072080 {
    u8 pad[0x294];
    s8 m_state;
    StateFunc_80072080 m_func;
};
struct StateObj_80073ECC;
typedef BOOL (StateObj_80073ECC::*StateFunc_80073ECC)(int);
struct StateObj_80073ECC {
    u8 pad[0x2e4];
    s8 m_state;
    u8 pad2[0xb];
    StateFunc_80073ECC m_func;
};

struct VObj_800723CC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

struct Entry_80281294 { u16 a; u16 b; f32 f; s16 c; s16 d; };
extern Entry_80281294 lbl_80281294[];
extern u16 lbl_802FCAD8[4];
extern Entry_80281294 lbl_802812AC[];
extern u16 lbl_802FCADC[4];
extern char lbl_802B7CA0[];
extern "C" void* fn_800638A4(void*, int, void*, int);
extern "C" void fn_8000DABC(void*, void*, void*, int, int, s16, s16, f32);
extern void* lbl_80281904[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" bool fn_80070D98(u8* self);
extern "C" void* fn_800639B4(void*, void*, void*, s32);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, s32, void*, void*, ...);
extern "C" void fn_80007AB8(void*, s32, void*, ...);
extern "C" void* fn_80011CF4(void*, u32, u32);
extern char lbl_80280CF8[];
extern u8 lbl_802FCA20;
extern u8 lbl_802FCA24;
extern void* lbl_8027F6DC[];
extern void* lbl_8027FDCC[];
extern "C" void fn_8000EBB8(void*);
extern "C" void fn_80070D78(u8* self) {
    fn_80070D98(self);
}

extern "C" bool fn_80070D98(u8* self) {
    char* str = lbl_80280CF8;
    void* res = fn_800639B4(&lbl_802FCA18, str + 0x18, lbl_802B7CA0 + 0x2200, 0x40);
    if (res == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x24, 0x78, &lbl_802FCA20, str + 0x34);
        fn_80007AB8(str + 0x24, 0x78, &lbl_802FCA24);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0x80000, 0x11020202);
    u8 ret = 0;
    if (res != nullptr && *(void**)(self + 0x24c) != nullptr) {
        ret = 1;
    }
    return ret;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80070E64(u8* self) {
    if ((lbl_802FEF98.r + lbl_802FEF98.g + lbl_802FEF98.b +
         lbl_802FEF78.r + lbl_802FEF78.g + lbl_802FEF78.b +
         lbl_802FEF88.r + lbl_802FEF88.g + lbl_802FEF88.b) == 0) {
        lbl_802FF058 = 1;
    } else {
        lbl_802FF058 = 0;
        u8* data = *(u8**)(*(u8**)(self + 0x24c) + 4);
        u8 color[4];
        SkyMaterial* mat = (*(SkyMaterial***)(data + 0x60))[0];
        mat->colorBlock->setColorChanNum(0);
        mat->change();
        color[0] = lbl_802FEF98.r;
        color[1] = lbl_802FEF98.g;
        color[2] = lbl_802FEF98.b;
        color[3] = 255;
        mat->tevBlock->setTevKColor(0, color);
        SkyMaterial* second = (*(SkyMaterial***)(data + 0x60))[1];
        second->colorBlock->setColorChanNum(0);
        second->change();
        color[0] = lbl_802FEF78.r;
        color[1] = lbl_802FEF78.g;
        color[2] = lbl_802FEF78.b;
        color[3] = 255;
        second->tevBlock->setTevKColor(0, color);
    }
    if (lbl_802FF058) {
        return 1;
    }

    f32 yOffset;
    if (*(u8**)(lbl_802B7CA0 + 0x16c0) != nullptr) {
        yOffset = 0.09f * (*(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x18c) - *(f32*)(lbl_802BF4C4 + 0x94));
    } else {
        yOffset = 0.0f;
    }

    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x17c), *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x18c) - yOffset, *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x19c));

    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x24c) + 0x24);
    *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1424);
    *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1428);

    fn_8000EBB8(*(void**)(self + 0x24c));

    *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1434);
    *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1438);
    return 1;
}
#pragma pop
extern "C" int fn_80070E64(u8*);
extern "C" void fn_800710A4(u8* self) {
    fn_80070E64(self);
}

extern "C" BOOL fn_800710C4(void);
extern "C" BOOL fn_800710C4(void)
{
    return TRUE;
}

extern "C" BOOL fn_800710CC(void);
extern "C" BOOL fn_800710CC(void)
{
    return TRUE;
}

extern "C" int fn_800710D4(void)
{
    fn_800636F4(&lbl_802FCA18, lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern u8 lbl_802FCA18;
extern u16 lbl_802FED38;
extern u8 lbl_802FF058;
extern s32 lbl_802FF190;
extern u32 lbl_802FF194;
extern f32 lbl_8030054C;
extern u8 lbl_802BB0FC[];
extern u8 lbl_802C4E74[];

extern u8 lbl_802EE58C[];
extern void* lbl_802FDC98;
struct Entry_801F9BAC { f32 x; f32 y; f32 z; };
extern Entry_801F9BAC lbl_801F9BAC[];
extern "C" void fn_800636F4(void*, void*, s32);
extern "C" void fn_80058B64(s32);
extern "C" void fn_80017FEC(s32, s32, void*, s32, s32, void*, s32);
extern "C" void fn_8000CB28(void*, s16);
extern "C" void fn_8000CA54(void*, s16);
extern "C" void fn_8000CBFC(void*, s16);
extern "C" void fn_8002F358(s32, s32);
extern "C" s8 fn_8000D6F4(void*);
extern "C" s8 fn_80010C6C(void*, int, int, int);
extern u32 lbl_802FC710;
extern s16 lbl_801F9B60[];
extern "C" void fn_80073AD8(u8*);
extern "C" void fn_800187B0(u8*);
extern "C" void fn_80018804(u8*, s32);
extern "C" void fn_80073F80(u8*, s32);
extern "C" void fn_80073DDC(u8*);
extern "C" BOOL fn_80073720(u8* p);
extern "C" int fn_8007110C(u8* p) {
    int iVar1 = fn_80020EA4(p + 0x244, (int)&lbl_802FCA18);
    if (iVar1 == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_80070D78, (void*)0xc40)) {
            u16 flags = lbl_802FED38;
            lbl_802FF058 = 0;
            lbl_802FED38 = (u16)(flags | 1);
            iVar1 = 4;
        } else {
            iVar1 = 5;
        }
    }
    return iVar1;
}

extern char lbl_80280D90[];
extern u8 lbl_802FCA38;
extern u8 lbl_802FCA3C;
extern "C" int fn_800711CC(u8* self);
extern "C" void fn_800711AC(u8* self) {
    fn_800711CC(self);
}

extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" int fn_800711CC(u8* self) {
    char* str = lbl_80280D90;
    char* resCtrl = lbl_802B7CA0 + 0x2200;
    void* res = fn_800639B4(&lbl_802FCA30, str + 0x18, resCtrl, 0x40);
    if (res == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x2c, 0x7b, &lbl_802FCA38, str + 0x3c);
        OSPanic(str + 0x2c, 0x7b, (const char*)&lbl_802FCA3C);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0x80000, 0x11020202);
    res = fn_800639B4(&lbl_802FCA30, str + 0x4c, resCtrl, 0x40);
    if (res) *(void**)(self + 0x254) = fn_80011CF4(res, 0x80000, 0x11020202);
    res = fn_800639B4(&lbl_802FCA30, str + 0x60, resCtrl, 0x40);
    if (res) *(void**)(self + 0x25c) = fn_80011CF4(res, 0x80000, 0x11020202);
    u8 ret = 0;
    if (*(void**)(self + 0x24c) && *(void**)(self + 0x254) && *(void**)(self + 0x25c)) ret = 1;
    return ret;
}

extern "C" int fn_80071314(u8*);
extern "C" void fn_8000D318(f32, f32, f32);
extern "C" int fn_80071A38(u8* self) {
    fn_80071314(self);
    if ((lbl_802FEF98.r + lbl_802FEF98.g + lbl_802FEF98.b +
         lbl_802FEF78.r + lbl_802FEF78.g + lbl_802FEF78.b +
         lbl_802FEF88.r + lbl_802FEF88.g + lbl_802FEF88.b) == 0) {
        return 1;
    }

    f32 yOffset;
    if (*(u8**)(lbl_802B7CA0 + 0x16c0) != nullptr) {
        yOffset = 0.09f * (*(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x18c) - *(f32*)(lbl_802BF4C4 + 0x94));
    } else {
        yOffset = 0.0f;
    }

    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x17c), *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x18c) - yOffset, *(f32*)(*(u8**)(lbl_802B7CA0 + 0x16c0) + 0x19c));

    *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1424);
    *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1428);

    if (*(u8**)(self + 0x25c) != nullptr) {
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x25c) + 0x24);
        fn_8000EBB8(*(void**)(self + 0x25c));
    }
    if (*(u8**)(self + 0x254) != nullptr) {
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x254) + 0x24);
        fn_8000EBB8(*(void**)(self + 0x254));
    }

    fn_8000D318(0.0f, 100.0f, 0.0f);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(self + 0x24c) + 0x24);
    fn_8000EBB8(*(void**)(self + 0x24c));

    *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1434);
    *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1438);
    return 1;
}

extern "C" BOOL fn_80071BCC(void);
extern "C" BOOL fn_80071BCC(void)
{
    return TRUE;
}

extern "C" BOOL fn_80071BD4(void);
extern "C" BOOL fn_80071BD4(void)
{
    return TRUE;
}

extern "C" int fn_80071BDC(void)
{
    fn_800636F4(&lbl_802FCA30, lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern u8 lbl_802FCA30;
extern "C" int fn_80071C14(u8* p) {
    int iVar1 = fn_80020EA4(p + 0x244, (int)&lbl_802FCA30);
    if (iVar1 == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_800711AC, (void*)0x2190)) {
            iVar1 = 4;
        } else {
            iVar1 = 5;
        }
    }
    return iVar1;
}

extern void* lbl_80247380[];
extern "C" void fn_80071CA0(void* p);
extern "C" void fn_80071CA0(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_80247380;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
}

extern "C" bool fn_80071D8C(u8* self);
extern "C" void fn_80071CD0(u8* self) {
    fn_80071D8C(self);
}

extern "C" int fn_80071EF8(u8* p);
#pragma push
#pragma dont_inline on
extern "C" int fn_80071CF0(u8* p) {
    if ((*(u32*)(p + 0xf8) & 8) == 0) {
        if (p != nullptr) {
            fn_800175B8(p);
            *(void**)(p + 0x250) = lbl_8027F6DC;
            *(u32*)(p + 0x254) = 0;
            *(void**)(p + 0x250) = lbl_8027FDCC;
            *(u32*)(p + 0x25c) = 0;
        }
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_80071CD0, 0)) {
        return fn_80071EF8(p);
    }
    return 5;
}

extern char lbl_80280E50[];
extern u8 lbl_802FCA48;
extern u8 lbl_802FCA50;
extern u8 lbl_802FCA54;
extern u8 lbl_802FCA5C;
extern f32 lbl_80300538;
extern "C" int fn_8000E448(void*, void*, void*, int, int, int, int, int, f32);
extern "C" bool fn_80071D8C(u8* self) {
    char* str = lbl_80280E50;
    char* ctrl = lbl_802B7CA0 + 0x2200;
    void* res = fn_800638A4(&lbl_802FCA48, 0x1e, ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 194, &lbl_802FCA50, str + 0x28);
        OSPanic(str + 0x18, 194, (char*)&lbl_802FCA54);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0, 0x11000222);
    if (!*(void**)(self + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 199, &lbl_802FCA50, str + 0x3c);
        OSPanic(str + 0x18, 199, (char*)&lbl_802FCA54);
    }
    void* anm = fn_800638A4(&lbl_802FCA48, 0x5d, ctrl, 0x40);
    if (!fn_8000E448(self + 0x250, *(void**)(self + 0x24c), anm, 1, 1, 60, -1, 0, lbl_80300538)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 208, &lbl_802FCA50, &lbl_802FCA5C);
        OSPanic(str + 0x18, 208, (char*)&lbl_802FCA54);
    }
    return true;
}

extern char lbl_80203B38[];
extern StateFunc_80072080 lbl_80280E9C;
extern StateFunc_80072080 lbl_80280EA8;
extern "C" BOOL fn_80072080(StateObj_80072080* self, StateFunc_80072080* func, int arg);
extern "C" void fn_80071FE4(u8* p);
extern "C" int fn_80071EF8(u8* p) {
    fn_801C5D74(lbl_80203B38, p + 0x264);
    if (*(u32*)(p + 0xb0) == 1) {
        StateFunc_80072080 f = lbl_80280E9C;
        fn_80072080((StateObj_80072080*)p, &f, 0);
    } else {
        StateFunc_80072080 f = lbl_80280EA8;
        fn_80072080((StateObj_80072080*)p, &f, 0);
    }
    fn_80071FE4(p);
    *(f32*)(lbl_802BF814 + 0xa0) = *(f32*)(p + 0x100);
    *(f32*)(lbl_802BF814 + 0xa4) = *(f32*)(p + 0x104);
    *(f32*)(lbl_802BF814 + 0xa8) = *(f32*)(p + 0x108);
    *(f32*)(lbl_802BF814 + 0xac) = *(f32*)(p + 0x144);
    *(f32*)(lbl_802BF814 + 0xb0) = *(f32*)(p + 0x148);
    *(f32*)(lbl_802BF814 + 0xb4) = *(f32*)(p + 0x14c);
    return 4;
}

#pragma pop

extern "C" void fn_80071FE4(u8* p) {
    u8* q = *(u8**)(p + 0x24c);
    s16 rot[3];
    *(f32*)(q + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_80115D38(rot, *(s16*)(p + 0x13c), 0, 0);
    fn_8000C8A4(g_mDoMtx_stack_now, rot[0], rot[1], rot[2]);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
}

extern "C" BOOL fn_80072080(StateObj_80072080* self, StateFunc_80072080* func, int arg)
{
    if (self->m_func) {
        if (self->m_func) {
            self->m_state = -1;
            (self->*self->m_func)(arg);
        }
        self->m_func = *func;
        self->m_state = 0;
        (self->*self->m_func)(arg);
    }
    return TRUE;
}

extern "C" BOOL fn_80072134(s8* p)
{
    if (p[0x294] == 0) {
        p[0x294]++;
    }
    return TRUE;
}

extern u8 lbl_802F0BC0[];
extern "C" int fn_80072150(u8* p) {
    s8 state = *(s8*)(p + 0x294);
    if (state == 0) {
        *(s8*)(p + 0x294) = state + 1;
        *(s16*)(p + 0x2a4) = 0xb4;
    } else if (state != -1) {
        if (fn_80015CA4(p + 0x2a4) == 0) {
            fn_80017FCC(p);
        } else {
            *(f32*)(p + 0x150) = *(f32*)(p + 0x230) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8));
            *(f32*)(p + 0x158) = *(f32*)(p + 0x230) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8) + 4);
            *(f32*)(p + 0x154) = *(f32*)(p + 0x154) - *(f32*)(p + 0x234);
            *(f32*)(p + 0x270) = *(f32*)(p + 0x270) + *(f32*)(p + 0x150);
            *(f32*)(p + 0x280) = *(f32*)(p + 0x280) + *(f32*)(p + 0x154);
            *(f32*)(p + 0x290) = *(f32*)(p + 0x290) + *(f32*)(p + 0x158);
        }
    }
    return 1;
}

extern "C" int fn_80071CF0(u8* p);
extern "C" void fn_80072240(u8* p) {
    fn_80071CF0(p);
}

extern "C" BOOL fn_80072260(void);
extern "C" BOOL fn_80072260(void)
{
    return TRUE;
}

extern StateFunc_80072080 lbl_80280EB4;
extern "C" BOOL fn_80072268(u8* p)
{
    StateObj_80072080* self = (StateObj_80072080*)p;
    StateFunc_80072080* cur = &self->m_func;
    if (!*cur) {
        StateFunc_80072080 func = lbl_80280EB4;
        if (*cur != func) {
            if (*cur) {
                self->m_state = -1;
                (self->**cur)(0);
            }
            *cur = func;
            self->m_state = 0;
            (self->**cur)(0);
        }
    }
    (self->**cur)(0);
    fn_80071FE4(p);
    return TRUE;
}

extern "C" void fn_80041268(void*, void*, int);
extern "C" void fn_8000E774(void*, void*, int);
extern "C" void fn_801C5D74(void*, void*);
extern "C" void fn_8000EC78(void*);
extern "C" void fn_8000EBB8(void*);
extern "C" BOOL fn_800723CC(u8* p)
{
    fn_80041268(*(void**)(p + 0x24c), p + 0x180, 0);
    fn_8000E774(p + 0x250, *(void**)(p + 0x24c), (int)*(f32*)(*(u8**)(p + 0x254) + 0x10));
    if (*(u32*)(p + 0xb0) == 1) {
        (*(VObj_800723CC**)(p + 0x24c))->v2();
        fn_801C5D74(p + 0x264, *(void**)(*(u8**)(*(u8**)(p + 0x24c) + 0x84) + 0xc));
        fn_8000EC78(*(void**)(p + 0x24c));
    } else {
        fn_8000EBB8(*(void**)(p + 0x24c));
    }
    *(u32*)(*(u8**)(p + 0x24c) + 0xd8) = 0;
    return TRUE;
}

extern "C" BOOL fn_8007247C(void)
{
    return TRUE;
}

extern void* lbl_802473AC[];
extern "C" void fn_80072484(void* p);
extern "C" void fn_80072484(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_802473AC;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
}

extern char lbl_80280F90[];
extern u8 lbl_802FCA78;
extern u8 lbl_802FCA80;
extern u8 lbl_802FCA84;
extern u8 lbl_802FCA8C;
extern f32 lbl_80300544;
extern "C" int fn_80072570(u8* self);
extern "C" void fn_800724B4(u8* self) {
    fn_80072570(self);
}

extern "C" int fn_800183AC(void* p, void* f, void* a);
extern "C" int fn_800175B8(void* p);
extern "C" int fn_800726DC(u8* p);
extern void* lbl_8027F6DC[];
extern void* lbl_8027FDCC[];
#pragma dont_inline on
extern "C" int fn_800724D4(u8* p) {
    if ((*(u32*)(p + 0xf8) & 8) == 0) {
        if (p != nullptr) {
            fn_800175B8(p);
            *(void**)(p + 0x250) = lbl_8027F6DC;
            *(u32*)(p + 0x254) = 0;
            *(void**)(p + 0x250) = lbl_8027FDCC;
            *(u32*)(p + 0x25c) = 0;
        }
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_800724B4, 0)) {
        return fn_800726DC(p);
    }
    return 5;
}

extern "C" int fn_80072570(u8* self) {
    char* str = lbl_80280F90;
    char* ctrl = lbl_802B7CA0 + 0x2200;
    void* res = fn_800638A4(&lbl_802FCA78, 0x46, ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 194, &lbl_802FCA80, str + 0x28);
        OSPanic(str + 0x18, 194, (char*)&lbl_802FCA84);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0, 0x11000222);
    if (!*(void**)(self + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 199, &lbl_802FCA80, str + 0x3c);
        OSPanic(str + 0x18, 199, (char*)&lbl_802FCA84);
    }
    void* anm = fn_800638A4(&lbl_802FCA78, 0x61, ctrl, 0x40);
    if (!fn_8000E448(self + 0x250, *(void**)(self + 0x24c), anm, 1, 2, 0, -1, 0, lbl_80300544)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 204, &lbl_802FCA80, &lbl_802FCA8C);
        OSPanic(str + 0x18, 204, (char*)&lbl_802FCA84);
    }
    return 1;
}

extern StateFunc_80072080 lbl_80280FDC;
extern StateFunc_80072080 lbl_80280FE8;
extern "C" BOOL fn_80072864(StateObj_80072080* self, StateFunc_80072080* func, int arg);
extern "C" void fn_800727C8(u8* p);
extern "C" int fn_800726DC(u8* p) {
    fn_801C5D74(lbl_80203B38, p + 0x264);
    if (*(u32*)(p + 0xb0) == 1) {
        StateFunc_80072080 f = lbl_80280FDC;
        fn_80072864((StateObj_80072080*)p, &f, 0);
    } else {
        StateFunc_80072080 f = lbl_80280FE8;
        fn_80072864((StateObj_80072080*)p, &f, 0);
    }
    fn_800727C8(p);
    *(f32*)(lbl_802BF814 + 0xc0) = *(f32*)(p + 0x100);
    *(f32*)(lbl_802BF814 + 0xc4) = *(f32*)(p + 0x104);
    *(f32*)(lbl_802BF814 + 0xc8) = *(f32*)(p + 0x108);
    *(f32*)(lbl_802BF814 + 0xcc) = *(f32*)(p + 0x144);
    *(f32*)(lbl_802BF814 + 0xd0) = *(f32*)(p + 0x148);
    *(f32*)(lbl_802BF814 + 0xd4) = *(f32*)(p + 0x14c);
    return 4;
}

#pragma dont_inline reset

extern "C" void fn_800727C8(u8* p) {
    u8* q = *(u8**)(p + 0x24c);
    s16 rot[3];
    *(f32*)(q + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_80115D38(rot, *(s16*)(p + 0x13c), 0, 0);
    fn_8000C8A4(g_mDoMtx_stack_now, rot[0], rot[1], rot[2]);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
}

extern "C" BOOL fn_80072864(StateObj_80072080* self, StateFunc_80072080* func, int arg)
{
    if (self->m_func) {
        if (self->m_func) {
            self->m_state = -1;
            (self->*self->m_func)(arg);
        }
        self->m_func = *func;
        self->m_state = 0;
        (self->*self->m_func)(arg);
    }
    return TRUE;
}

extern "C" BOOL fn_80072918(s8* p)
{
    if (p[0x294] == 0) {
        p[0x294]++;
    }
    return TRUE;
}

extern "C" int fn_80072934(u8* p) {
    s8 state = *(s8*)(p + 0x294);
    if (state == 0) {
        *(s8*)(p + 0x294) = state + 1;
        *(s16*)(p + 0x2a4) = 0xb4;
    } else if (state != -1) {
        if (fn_80015CA4(p + 0x2a4) == 0) {
            fn_80017FCC(p);
        } else {
            *(f32*)(p + 0x150) = *(f32*)(p + 0x230) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8));
            *(f32*)(p + 0x158) = *(f32*)(p + 0x230) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8) + 4);
            *(f32*)(p + 0x154) = *(f32*)(p + 0x154) - *(f32*)(p + 0x234);
            *(f32*)(p + 0x270) = *(f32*)(p + 0x270) + *(f32*)(p + 0x150);
            *(f32*)(p + 0x280) = *(f32*)(p + 0x280) + *(f32*)(p + 0x154);
            *(f32*)(p + 0x290) = *(f32*)(p + 0x290) + *(f32*)(p + 0x158);
            fn_801C5D74(p + 0x264, g_mDoMtx_stack_now);
            fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
            fn_801C5D74(g_mDoMtx_stack_now, p + 0x264);
        }
    }
    return 1;
}

extern "C" int fn_800724D4(u8* p);
extern "C" void fn_80072A5C(u8* p) {
    fn_800724D4(p);
}

extern "C" BOOL fn_80072A7C(void);
extern "C" BOOL fn_80072A7C(void)
{
    return TRUE;
}

extern StateFunc_80072080 lbl_80280FF4;
extern "C" BOOL fn_80072A84(u8* p)
{
    StateObj_80072080* self = (StateObj_80072080*)p;
    StateFunc_80072080* cur = &self->m_func;
    if (!*cur) {
        StateFunc_80072080 func = lbl_80280FF4;
        if (*cur != func) {
            if (*cur) {
                self->m_state = -1;
                (self->**cur)(0);
            }
            *cur = func;
            self->m_state = 0;
            (self->**cur)(0);
        }
    }
    (self->**cur)(0);
    fn_80071FE4(p);
    return TRUE;
}

extern "C" BOOL fn_80072BE8(u8* p)
{
    fn_80041268(*(void**)(p + 0x24c), p + 0x180, 0);
    fn_8000E774(p + 0x250, *(void**)(p + 0x24c), (int)*(f32*)(*(u8**)(p + 0x254) + 0x10));
    if (*(u32*)(p + 0xb0) == 1) {
        (*(VObj_800723CC**)(p + 0x24c))->v2();
        fn_801C5D74(p + 0x264, *(void**)(*(u8**)(*(u8**)(p + 0x24c) + 0x84) + 0xc));
        fn_8000EC78(*(void**)(p + 0x24c));
    } else {
        *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x142c);
        *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1430);
        fn_8000EBB8(*(void**)(p + 0x24c));
        *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x1434);
        *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1438);
    }
    *(u32*)(*(u8**)(p + 0x24c) + 0xd8) = 0;
    return TRUE;
}

extern "C" BOOL fn_80072CD8(void);
extern "C" BOOL fn_80072CD8(void)
{
    return TRUE;
}

extern void* lbl_8024756C[];
extern f32 lbl_80300548;
extern f32 lbl_8030054C;
extern f32 lbl_80300550;
extern f32 lbl_80300554;
extern f32 lbl_80300558;
extern f32 lbl_8030055C;
extern f32 lbl_80300560;
extern "C" void fn_80072CE0(void* p) {
    f32* f = (f32*)p;
    s16* h = (s16*)p;
    u8* b = (u8*)p;
    f32 zero = lbl_80300548;
    *(void**)p = lbl_8024756C;
    f[1] = zero;
    f[2] = zero;
    f[3] = zero;
    f32 one = lbl_8030054C;
    f[4] = one;
    f[5] = one;
    f[6] = one;
    f[7] = lbl_80300550;
    f[8] = lbl_80300554;
    f[9] = lbl_80300558;
    f[10] = lbl_8030055C;
    f[11] = lbl_80300560;
    h[24] = 0x3c;
    h[25] = 0xf0;
    h[26] = 0x15cc;
    h[27] = 0x3c;
    h[28] = 0x6800;
    b[0x3a] = 0;
    b[0x3b] = 0;
    b[0x3c] = 0;
}

extern "C" void fn_80072E68(void);
extern "C" void fn_80072D6C(void) {
    fn_80072E68();
}

extern void* lbl_8027FB48[];
extern void* lbl_8027FB70[];
extern "C" int fn_800733C0(u8* p);
#pragma dont_inline on
extern "C" int fn_80072D8C(u8* p) {
    int iVar1 = fn_80020EA4(p + 0x244, (int)&lbl_802FCAA8);
    if (iVar1 == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                *(void**)(p + 0x25c) = lbl_8027F6DC;
                *(u32*)(p + 0x260) = 0;
                *(void**)(p + 0x25c) = lbl_8027FB48;
                *(u32*)(p + 0x264) = 0;
                *(void**)(p + 0x268) = lbl_8027F6DC;
                *(u32*)(p + 0x26c) = 0;
                *(void**)(p + 0x268) = lbl_8027FB48;
                *(u32*)(p + 0x270) = 0;
                *(void**)(p + 0x274) = lbl_8027F6DC;
                *(u32*)(p + 0x278) = 0;
                *(void**)(p + 0x274) = lbl_8027FB70;
                *(u32*)(p + 0x27c) = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_80072D6C, (void*)0x52a0)) {
            iVar1 = fn_800733C0(p);
        } else {
            iVar1 = 5;
        }
    }
    return iVar1;
}

extern "C" void fn_80073DDC(u8* p);
extern "C" BOOL fn_80073ECC(StateObj_80073ECC* self, StateFunc_80073ECC* func, int arg);
extern "C" int fn_8002F0A8(int);
extern "C" void fn_80058A28(s32);
extern StateFunc_80073ECC lbl_802811C0;
#pragma fp_contract off
extern "C" int fn_800733C0(u8* p) {
    lbl_802FF190 = 1;
    lbl_802FF194 = 0;
    *(u8**)(p + 0x15c) = *(u8**)(*(u8**)(p + 0x254) + 4) + 0x24;
    s16 angleY = *(s16*)(lbl_802BF814 + 0x988);
    *(s16*)(p + 0x134) = 0;
    *(s16*)(p + 0x136) = angleY;
    *(s16*)(p + 0x138) = 0;
    *(s16*)(p + 0x13c) = *(s16*)(p + 0x134);
    *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
    *(s16*)(p + 0x140) = *(s16*)(p + 0x138);
    *(f32*)(p + 0x2d8) = *(f32*)(lbl_802BF814 + 0x97c);
    *(f32*)(p + 0x128) -= *(f32*)(p + 0x2d8) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8));
    *(f32*)(p + 0x130) -= *(f32*)(p + 0x2d8) * *(f32*)(lbl_802F0BC0 + ((*(s16*)(p + 0x136) >> 2) & 0x3ff8) + 4);
    p[0x2ee] = 1;
    p[0x2ec] = 0;
    p[0x2ed] = 0;
    *(f32*)(p + 0x28c) = *(f32*)(p + 0x128);
    *(f32*)(p + 0x290) = *(f32*)(p + 0x12c);
    *(f32*)(p + 0x294) = *(f32*)(p + 0x130);
    *(s16*)(p + 0x2bc) = *(s16*)(p + 0x13c);
    *(s16*)(p + 0x2be) = *(s16*)(p + 0x13e);
    *(s16*)(p + 0x2c0) = *(s16*)(p + 0x140);
    *(f32*)(p + 0x2b0) = 0.0f;
    *(f32*)(p + 0x2b4) = 0.0f;
    *(f32*)(p + 0x2b8) = 0.0f;
    fn_80073DDC(p);
    *(f32*)(lbl_802BF814 + 0x954) = *(f32*)(p + 0x128);
    *(f32*)(lbl_802BF814 + 0x958) = *(f32*)(p + 0x12c);
    *(f32*)(lbl_802BF814 + 0x95c) = *(f32*)(p + 0x130);
    *(f32*)(lbl_802BF814 + 0x960) = *(f32*)(p + 0x144);
    *(f32*)(lbl_802BF814 + 0x964) = *(f32*)(p + 0x148);
    *(f32*)(lbl_802BF814 + 0x968) = *(f32*)(p + 0x14c);
    p[0x2e5] = 1;
    StateFunc_80073ECC func = lbl_802811C0;
    fn_80073ECC((StateObj_80073ECC*)p, &func, 0);
    if (*(s8*)(p + 0x240) == 0) {
        fn_8002F0A8(0x1496);
        fn_80058A28(0x14b0);
    }
    return 4;
}
#pragma fp_contract reset
extern "C" void fn_8000DDAC(void*, void*, int);
extern "C" void mDoExt_McaMorf_updateDL(void*);
extern "C" void mDoExt_btkAnm_entry(void*, void*, f32);
extern "C" int fn_8007356C(u8* p) {
    if (p[0x2ee]) {
        u8* model = *(u8**)(*(u8**)(p + 0x254) + 4);
        u8* data = *(u8**)(model + 4);
        fn_80041268(model, p + 0x180, 0);
        fn_8000DDAC(p + 0x25c, data + 0x58, (int)*(f32*)(*(u8**)(p + 0x260) + 0x10));
        mDoExt_McaMorf_updateDL(*(u8**)(p + 0x254));
        fn_801C5D74(*(u8**)(*(u8**)(model + 0x84) + 0xc) + (s8)p[0x2eb] * 0x30, *(u8**)(p + 0x24c) + 0x24);
        fn_8000DDAC(p + 0x268, *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x58, (int)*(f32*)(*(u8**)(p + 0x26c) + 0x10));
        fn_8000EBB8(*(u8**)(p + 0x24c));
        f32* joint = (f32*)(*(u8**)(*(u8**)(model + 0x84) + 0xc) + (s8)p[0x2ea] * 0x30);
        f32 pos[3];
        pos[0] = joint[3];
        pos[1] = joint[7];
        pos[2] = joint[11];
        u8* sub = *(u8**)(*(u8**)(p + 0x258) + 4);
        *(f32*)(sub + 0x18) = *(f32*)(p + 0x144);
        *(f32*)(sub + 0x1c) = *(f32*)(p + 0x148);
        *(f32*)(sub + 0x20) = *(f32*)(p + 0x14c);
        fn_801C61AC(g_mDoMtx_stack_now, pos[0], pos[1], pos[2]);
        fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e) - 0x4000, *(s16*)(p + 0x140));
        fn_801C5D74(g_mDoMtx_stack_now, sub + 0x24);
        fn_80041268(sub, p + 0x180, 0);
        mDoExt_McaMorf_updateDL(*(u8**)(p + 0x258));
    }
    if (p[0x2ec]) {
        mDoExt_btkAnm_entry(p + 0x274, *(u8**)(*(u8**)(p + 0x250) + 4) + 0x58, *(f32*)(*(u8**)(p + 0x278) + 0x10));
        fn_8000EBB8(*(u8**)(p + 0x250));
    }
    return 1;
}

#pragma dont_inline reset

#pragma dont_inline on
extern "C" BOOL fn_80073720(u8* p) {
    u32 flags;
    if (lbl_802BB0FC[0xee]) {
        flags = lbl_802FF194 & ~4;
    } else {
        flags = lbl_802FF194 | 4;
    }
    lbl_802FF194 = flags;
    if (*(s32*)(p + 0x2c4) == 1 && lbl_8030054C == *(f32*)(*(u8**)(p + 0x254) + 0x1c)) {
        fn_8002F358(0x47, 0);
    }
    fn_80073AD8(p);
    fn_800187B0(p);
    fn_80018804(p, 0);
    fn_80073F80(p, 0);
    fn_80073DDC(p);
    return TRUE;
}

extern Entry_80281230 lbl_802811CC[];
extern u16 lbl_802FCAC8[4];
extern "C" BOOL fn_800738DC(u8*, s32);
extern "C" s32 fn_800737CC(u8* p, s32 mode) {
    if (*(s32*)(p + 0x2C4) != mode) {
        *(s32*)(p + 0x2C4) = mode;
        Entry_80281230* e = &lbl_802811CC[mode];
        f32 start = e->f0;
        f32 end = e->f1;
        *(u16*)(p + 0x2DC) = e->a;
        s32 idx = *(u16*)(p + 0x2DC);
        p[0x2E6] = 0;
        dNpc_setAnm(*(void**)(p + 0x254), lbl_802FCAA8, lbl_802FCAC8[idx], e->b, start, end, e->f2, e->f3);
        *(f32*)(p + 0x2D4) = *(f32*)(*(u8**)(p + 0x254) + 0x1C);
        if (*(s32*)(p + 0x2C4) == 0) fn_800738DC(p, 0);
        else if (*(s32*)(p + 0x2C4) == 1) fn_800738DC(p, 1);
        else if (*(s32*)(p + 0x2C4) == 2) fn_800738DC(p, 2);
        else if (*(s32*)(p + 0x2C4) == 3) fn_800738DC(p, 3);
        else if (*(s32*)(p + 0x2C4) == 4) fn_800738DC(p, 4);
    }
    return 0;
}

#pragma dont_inline reset

extern "C" BOOL fn_800738DC(u8* self, s32 idx)
{
    if (*(s32*)(self + 0x2c8) != idx) {
        Entry_80281230* e;
        f32 f0, f1;
        u16 k;
        *(s32*)(self + 0x2c8) = idx;
        e = &lbl_80281230[idx];
        f0 = e->f0;
        f1 = e->f1;
        *(u16*)(self + 0x2de) = e->a;
        k = lbl_802FCAD0[*(u16*)(self + 0x2de)];
        *(u8*)(self + 0x2e7) = 0;
        dNpc_setAnm(*(void**)(self + 0x258), lbl_802FCAA8, k, e->b, f0, f1, e->f2, e->f3);
    }
    return 0;
}

extern "C" BOOL fn_8007395C(u8* self, int idx)
{
    Entry_80281294* e;
    f32 f;
    void* r;
    *(int*)(self + 0x2cc) = idx;
    e = &lbl_80281294[idx];
    f = e->f;
    r = fn_800638A4(lbl_802FCAA8, lbl_802FCAD8[e->a], lbl_802B7CA0 + 0x2200, 0x40);
    if (r == NULL) {
        return FALSE;
    }
    fn_8000DABC(self + 0x25c, *(u8**)(*(u8**)(*(u8**)(self + 0x254) + 4) + 4) + 0x58, r, 1, e->b, e->c, e->d, f);
}

extern "C" BOOL fn_80073A1C(u8* self, int idx)
{
    Entry_80281294* e;
    f32 f;
    void* r;
    *(int*)(self + 0x2d0) = idx;
    e = &lbl_802812AC[idx];
    f = e->f;
    r = fn_800638A4(lbl_802FCAA8, lbl_802FCADC[e->a], lbl_802B7CA0 + 0x2200, 0x40);
    if (r == NULL) {
        return FALSE;
    }
    fn_8000DABC(self + 0x268, *(u8**)(*(u8**)(self + 0x24c) + 4) + 0x58, r, 1, e->b, e->c, e->d, f);
}

extern "C" void fn_80073AD8(u8* self)
{
    self[0x2e9] = fn_8000D6F4(self + 0x25c);
    self[0x2e8] = fn_8000D6F4(self + 0x268);
    self[0x2e6] = fn_80010C6C(*(void**)(self + 0x254), 0, 0, 0);
    self[0x2e7] = fn_80010C6C(*(void**)(self + 0x258), 0, 0, 0);
    fn_8000D6F4(self + 0x274);
    if (self[0x2e5] == 1) {
        if (*(s8*)(self + 0x2e8)) {
            if (*(int*)(self + 0x2d0) != 0) {
                fn_80073A1C(self, 0);
            }
            lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
            *(s16*)(self + 0x2e0) = lbl_801F9B60[lbl_802FC710 & 7];
            self[0x2e5] = 0;
        }
    } else if (!fn_80015CA4(self + 0x2e0)) {
        if (*(int*)(self + 0x2d0) != 1) {
            fn_80073A1C(self, 1);
        }
        self[0x2e5] = 1;
    }
    if (lbl_802FF194 & 2) {
        if (*(int*)(self + 0x2cc) != 1) {
            fn_8007395C(self, 1);
        }
    } else if (*(int*)(self + 0x2cc) != 0) {
        fn_8007395C(self, 0);
    }
}

extern "C" void fn_80073DDC(u8* p)
{
	u8* q = *(u8**)(*(u8**)(p + 0x254) + 4);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x144);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
	fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
	fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
	fn_801C5D74(g_mDoMtx_stack_now, q + 0x24);
	q = *(u8**)(p + 0x250);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x2b0);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x2b4);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x2b8);
	fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x28c), *(f32*)(p + 0x290), *(f32*)(p + 0x294));
	fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x2bc), *(s16*)(p + 0x2be), *(s16*)(p + 0x2c0));
	fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x250) + 0x24);
}

extern "C" BOOL fn_80073ECC(StateObj_80073ECC* self, StateFunc_80073ECC* func, int arg)
{
    if (self->m_func) {
        if (self->m_func) {
            self->m_state = -1;
            (self->*self->m_func)(arg);
        }
        self->m_func = *func;
        self->m_state = 0;
        (self->*self->m_func)(arg);
    }
    return TRUE;
}

extern "C" int fn_801E1070(void* p);
extern "C" int fn_801E10A0(void* p, void* f);
extern "C" void fn_801E10DC(void* self, s32 arg);
extern u8 lbl_802812C4[];
extern "C" void fn_80073F80(u8* p, s32 arg) {
    StateObj_80073ECC* self;
    s32 mode;
    StateFunc_80073ECC func;
    mode = arg;
    self = (StateObj_80073ECC*)p;
    if (fn_801E1070(&self->m_func) == 0) {
        func = *(StateFunc_80073ECC*)lbl_802812C4;
        if (fn_801E10A0(&self->m_func, &func) != 0) {
            if (fn_801E1070(&self->m_func) != 0) {
                self->m_state = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = func;
            self->m_state = 0;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(mode);
}

extern StateFunc_80073ECC lbl_802812D0;
extern StateFunc_80073ECC lbl_802812DC;
extern "C" BOOL fn_8007406C(StateObj_80073ECC* self) {
    u8* p = (u8*)self;
    if (self->m_state == 0) {
        fn_800737CC(p, 1);
        *(f32*)(p + 0x230) = *(f32*)(lbl_802BF814 + 0x96c);
        self->m_state++;
    } else if (self->m_state != -1) {
        *(f32*)(p + 0x2d8) -= *(f32*)(p + 0x230);
        if (*(f32*)(p + 0x2d8) <= 0.0f) {
            *(f32*)(p + 0x230) -= *(f32*)(lbl_802BF814 + 0x970);
            if (*(f32*)(p + 0x230) < 0.0f) {
                *(f32*)(p + 0x230) = 0.0f;
            }
            if (((s8*)p)[0x240] == 0) {
                StateFunc_80073ECC f = lbl_802812D0;
                if (self->m_func != f) {
                    if (self->m_func) {
                        self->m_state = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = f;
                    self->m_state = 0;
                    (self->*self->m_func)(0);
                }
            } else {
                StateFunc_80073ECC f = lbl_802812DC;
                if (self->m_func != f) {
                    if (self->m_func) {
                        self->m_state = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = f;
                    self->m_state = 0;
                    (self->*self->m_func)(0);
                }
            }
        }
    }
    return TRUE;
}

extern StateFunc_80073ECC lbl_802812E8;
extern StateFunc_80073ECC lbl_802812F4;
extern "C" BOOL fn_8007425C(StateObj_80073ECC* self) {
    u8* p = (u8*)self;
    if (self->m_state == 0) {
        fn_800737CC(p, 0);
        self->m_state++;
    } else if (self->m_state != -1) {
        *(f32*)(p + 0x230) -= *(f32*)(lbl_802BF814 + 0x970);
        if (*(f32*)(p + 0x230) < 0.0f) {
            *(f32*)(p + 0x230) = 0.0f;
        }
        fn_80116708(p + 0x136, *(s16*)(lbl_802BF814 + 0x984), *(s16*)(lbl_802BF814 + 0x980), 0x7fff, 16);
        *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
        if (lbl_802FF194 & 1) {
            if (lbl_802FF194 & 4) {
                StateFunc_80073ECC f = lbl_802812E8;
                if (self->m_func != f) {
                    if (self->m_func) {
                        self->m_state = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = f;
                    self->m_state = 0;
                    (self->*self->m_func)(0);
                }
            } else {
                StateFunc_80073ECC f = lbl_802812F4;
                if (self->m_func != f) {
                    if (self->m_func) {
                        self->m_state = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = f;
                    self->m_state = 0;
                    (self->*self->m_func)(0);
                }
            }
        }
    }
    return TRUE;
}

extern u8 lbl_80281300[];
extern "C" BOOL fn_8007444C(u8* p) {
    StateObj_80073ECC* self = (StateObj_80073ECC*)p;
    s8 state = self->m_state;
    if (state == 0) {
        fn_800737CC(p, 2);
        self->m_state++;
    } else if (state != -1) {
        struct Direction { f32 x, y, z; ~Direction() {} } dir;
        f32 delta[3];
        fn_801158C0(delta, *(u8**)(lbl_802B7CA0 + 0x13e4) + 0xd8, p + 0x128);
        dir.x = delta[0];
        dir.y = delta[1];
        dir.z = delta[2];
        s32 angle = fn_80115DF4(dir.x, dir.z);
        fn_80116708(p + 0x136, angle, *(s16*)(lbl_802BF814 + 0x980), 0x7fff, 16);
        *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
        if (*(s8*)(p + 0x2e6) != 0) {
            StateFunc_80073ECC func = *(StateFunc_80073ECC*)lbl_80281300;
            if (self->m_func != func) {
                if (self->m_func) {
                    self->m_state = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = func;
                self->m_state = 0;
                (self->*self->m_func)(0);
            }
        }
    }
    return TRUE;
}

extern "C" BOOL fn_800745A8(u8* param_1) {
    s8 state = *(s8*)(param_1 + 0x2e4);
    if (state == 0) {
        fn_800737CC(param_1, 3);
        *(s16*)(param_1 + 0x2fc) = *(s16*)(lbl_802BF814 + 0x986);
        *(s8*)(param_1 + 0x2e4) = *(s8*)(param_1 + 0x2e4) + 1;
    } else if (state != -1) {
        if (state == 1) {
            if (fn_80015CA4(param_1 + 0x2fc) == 0) {
                *(f32*)(param_1 + 0x234) = *(f32*)(lbl_802BF814 + 0x978);
                *(s16*)(param_1 + 0x2fc) = *(s16*)(lbl_802BF814 + 0x982);
                *(s8*)(param_1 + 0x2e4) = *(s8*)(param_1 + 0x2e4) + 1;
            }
        } else {
            if (fn_80015CA4(param_1 + 0x2fc) == 0) {
                fn_80017FCC(param_1);
            }
        }
    }
    return 1;
}

extern "C" void fn_801158C0(f32*, void*, void*);
extern "C" s16 fn_80115DF4(f32, f32);
extern "C" BOOL fn_8007466C(u8* p) {
    s8 state = *(s8*)(p + 0x2e4);
    if (state == 0) {
        fn_800737CC(p, 1);
        *(s16*)(p + 0x2fc) = *(s16*)(lbl_802BF814 + 0x982);
        *(f32*)(p + 0x234) = *(f32*)(lbl_802BF814 + 0x974);
        ++*(s8*)(p + 0x2e4);
    } else if (state != -1) {
        *(f32*)(p + 0x230) += *(f32*)(lbl_802BF814 + 0x970);
        if (*(f32*)(p + 0x230) > *(f32*)(lbl_802BF814 + 0x96c)) {
            *(f32*)(p + 0x230) = *(f32*)(lbl_802BF814 + 0x96c);
        }
        struct Direction { f32 x, y, z; ~Direction() {} } dir;
        f32 delta[3];
        fn_801158C0(delta, *(u8**)(lbl_802B7CA0 + 0x13e4) + 0xd8, p + 0x128);
        dir.x = delta[0];
        dir.y = delta[1];
        dir.z = delta[2];
        s32 angle = fn_80115DF4(dir.x, dir.z);
        fn_80116708(p + 0x136, angle, *(s16*)(lbl_802BF814 + 0x980), 0x7fff, 16);
        *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
        if (fn_80015CA4(p + 0x2fc) == 0) {
            fn_80017FCC(p);
        }
    }
    return 1;
}

extern "C" int fn_80072D8C(u8* p);
extern "C" void fn_80075550(u8* p) {
    fn_80072D8C(p);
}

extern "C" BOOL fn_80075570(u8* p) {
    fn_800636F4((void*)&lbl_802FCAA8, lbl_802B7CA0 + 0x2200, 0x40);
    if (*(s8*)(p + 0x240) == 0) {
        fn_80058B64(0x14b0);
    }
    lbl_802FF190 = 0;
    return TRUE;
}

extern "C" void fn_800755D0(u8* p) {
    fn_80073720(p);
}

extern "C" int fn_8007356C(u8*);
extern "C" void fn_800755F0(u8* p) {
    fn_8007356C(p);
}

extern "C" BOOL fn_80075610(void);
extern "C" BOOL fn_80075610(void)
{
    return TRUE;
}

extern "C" void fn_80075618(void* p) {
    if (lbl_802FF190 == 0) {
        Entry_801F9BAC entry;
        s32 off = *(s32*)(lbl_802BB0FC + 0x424) * 12;
        u8* base = (u8*)lbl_801F9BAC;
        entry.x = *(f32*)(base + off);
        entry.y = *(f32*)(base + off + 4);
        entry.z = *(f32*)(base + off + 8);
        fn_80017FEC(10, 0, &entry, 0, 0, p, 0);
    }
}

// Debug settings (HIO) of the NPC below; lbl_802C4E74 is the only instance.
struct NpcHIO_80075694 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // mDoHIO_createChild's result, -1: none
    /* 0x08 */ s32 refCount;
    /* 0x0C */ void* npcVtable; // the common NPC settings start here
    /* 0x10 */ s16 unk_0x10[6];
    /* 0x1C */ s16 unk_0x1C[6]; // upper limits
    /* 0x28 */ s16 unk_0x28[6]; // lower limits
    /* 0x34 */ s16 unk_0x34;
    /* 0x36 */ u8 unk_0x36;
    /* 0x38 */ f32 unk_0x38[3];
    /* 0x44 */ f32 unk_0x44[3];
    /* 0x50 */ s16 unk_0x50[3];
    /* 0x58 */ f32 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ f32 unk_0x70;
    /* 0x74 */ f32 unk_0x74;
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ s16 unk_0x7C[4];
    /* 0x84 */ s16 unk_0x84;
    /* 0x86 */ s16 unk_0x86;
    /* 0x88 */ s16 unk_0x88;
    /* 0x8A */ s16 unk_0x8A;
    /* 0x8C */ s16 unk_0x8C;
    /* 0x8E */ s16 unk_0x8E;
    /* 0x90 */ s16 unk_0x90;
    /* 0x92 */ s16 unk_0x92;
    /* 0x94 */ s16 unk_0x94;
    /* 0x96 */ s16 unk_0x96;
    /* 0x98 */ s16 unk_0x98;
    /* 0x9A */ s16 unk_0x9A;
    /* 0x9C */ s16 unk_0x9C;
    /* 0x9E */ s16 unk_0x9E;
    /* 0xA0 */ s16 unk_0xA0;
    /* 0xA2 */ s16 unk_0xA2;
    /* 0xA4 */ s16 unk_0xA4;
    /* 0xA6 */ s16 unk_0xA6;
    /* 0xA8 */ s16 unk_0xA8;
    /* 0xAA */ u8 unk_0xAA;
    /* 0xAB */ u8 unk_0xAB;
    /* 0xAC */ u8 unk_0xAC;
    /* 0xAD */ u8 unk_0xAD;
    /* 0xAE */ u8 unk_0xAE;
    /* 0xAF */ u8 unk_0xAF;
    /* 0xB0 */ u8 unk_0xB0;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 unk_0xB2;
    /* 0xB3 */ u8 unk_0xB3;
    /* 0xB4 */ u8 unk_0xB4;
    /* 0xB5 */ u8 unk_0xB5;
    /* 0xB6 */ u8 unk_0xB6;
    /* 0xB7 */ u8 unk_0xB7;
    /* 0xB8 */ u8 unk_0xB8;
    /* 0xB9 */ u8 unk_0xB9;
}; // size 0xBC

extern void* lbl_8028192C[];
extern const s16 lbl_801F9BE0[];

extern "C" void* fn_80075694(NpcHIO_80075694* self) {
    self->vtable = lbl_8028192C;
    self->npcVtable = lbl_80281904;
    self->childNo = -1;
    self->refCount = 0;
    self->unk_0x1C[0] = 0x7fff;
    self->unk_0x1C[1] = 0x7fff;
    self->unk_0x1C[2] = 0x7fff;
    self->unk_0x1C[3] = 0x7fff;
    self->unk_0x1C[4] = 0x7fff;
    self->unk_0x1C[5] = 0x7fff;
    self->unk_0x28[0] = -0x8000;
    self->unk_0x28[1] = -0x8000;
    self->unk_0x28[2] = -0x8000;
    self->unk_0x28[3] = -0x8000;
    self->unk_0x28[4] = -0x8000;
    self->unk_0x28[5] = -0x8000;
    self->unk_0x34 = 0x800;
    self->unk_0x10[0] = 0;
    self->unk_0x10[1] = 0;
    self->unk_0x10[2] = 0;
    self->unk_0x10[3] = 0;
    self->unk_0x10[4] = 0;
    self->unk_0x10[5] = 0;
    self->unk_0x36 = 0;
    self->unk_0x38[0] = 0.0f;
    self->unk_0x38[1] = 0.0f;
    self->unk_0x38[2] = 0.0f;
    self->unk_0x84 = 0;
    self->unk_0x86 = -4000;
    self->unk_0x88 = 0;
    self->unk_0xAA = 0;
    self->unk_0x68 = 0.7f;
    self->unk_0x8A = 0;
    self->unk_0x58 = 8.0f;
    self->unk_0x5C = 20.0f;
    self->unk_0x60 = 1.0f;
    self->unk_0xAB = 0;
    self->unk_0xAE = 0;
    self->unk_0xB9 = 0;
    self->unk_0xAC = 0;
    self->unk_0xB7 = 1;
    self->unk_0xB8 = 1;
    self->unk_0xAD = 4;
    self->unk_0xB3 = 0;
    self->unk_0x8C = 10;
    self->unk_0xAF = 1;
    self->unk_0xB0 = 0;
    self->unk_0x8E = 0;
    self->unk_0xB1 = 0;
    self->unk_0xB2 = 0;
    self->unk_0x90 = 300;
    self->unk_0x92 = 600;
    self->unk_0x64 = 0.0f;
    self->unk_0xB4 = 0;
    self->unk_0xB5 = 0;
    self->unk_0x94 = 0;
    self->unk_0x9A = -2500;
    self->unk_0x96 = 670;
    self->unk_0x98 = 190;
    self->unk_0x9C = -5000;
    self->unk_0x9E = 670;
    self->unk_0xA0 = 190;
    self->unk_0x44[0] = 0.0f;
    self->unk_0x44[1] = 110.0f;
    self->unk_0x44[2] = 180.0f;
    self->unk_0x50[0] = 0;
    self->unk_0x50[1] = 0;
    self->unk_0x50[2] = 0;
    self->unk_0x74 = 5.0f;
    self->unk_0xA6 = 0x200;
    self->unk_0xB6 = 0;
    self->unk_0x6C = 50.0f;
    self->unk_0x70 = -20.0f;
    self->unk_0xA2 = 0xf17;
    self->unk_0xA4 = 0x8f;
    self->unk_0x7C[0] = lbl_801F9BE0[0];
    self->unk_0x7C[1] = lbl_801F9BE0[1];
    self->unk_0x7C[2] = lbl_801F9BE0[2];
    self->unk_0x7C[3] = lbl_801F9BE0[3];
    self->unk_0xA8 = 120;
    self->unk_0x78 = 165.0f;
    return self;
}

extern "C" void* fn_80075890(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80281904;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" BOOL fn_800758D8(u8* p, s32 param_2) {
    u8* obj;
    u32 off;
    u8* w;
    s32 idx;
    if (param_2 == 0) {
        idx = *(u16*)(p + 0x14);
        obj = *(u8**)(g_j3dSys + 0x38);
        w = *(u8**)(obj + 0x14);
        off = idx * 0x30;
        fn_801C5D74(*(u8**)(*(u8**)(obj + 0x84) + 0xc) + off, lbl_802FDC98);
        if (idx == (s8)w[0x310]) {
            fn_8000CB28(lbl_802FDC98, -*(s16*)(w + 0x33a));
            fn_8000CA54(lbl_802FDC98, -*(s16*)(w + 0x33c));
            fn_8000CBFC(lbl_802FDC98, -*(s16*)(w + 0x33e));
        }
        if (idx == (s8)w[0x311]) {
            fn_8000CA54(lbl_802FDC98, (s16)*(s16*)(w + 0x340));
            fn_8000CB28(lbl_802FDC98, (s16)*(s16*)(w + 0x342));
            fn_8000CBFC(lbl_802FDC98, (s16)*(s16*)(w + 0x344));
        }
        fn_801C5D74(lbl_802FDC98, *(u8**)(*(u8**)(obj + 0x84) + 0xc) + off);
        fn_801C5D74(lbl_802FDC98, lbl_802EE58C);
    }
    return TRUE;
}

extern "C" BOOL fn_800759F0(u8* p, s32 param_2) {
    if (lbl_802C4E74[0xb7] != 0 && param_2 == 0) {
        u8* obj = *(u8**)(g_j3dSys + 0x38);
        u32 off = *(u16*)(p + 0x14) * 0x30;
        u8* r29 = *(u8**)(obj + 0x14);
        fn_801C5D74(*(u8**)(*(u8**)(obj + 0x84) + 0xc) + off, lbl_802FDC98);
        fn_8000CB28(lbl_802FDC98, (s16)*(s32*)(r29 + 0x3c8));
        fn_801C5D74(lbl_802FDC98, *(u8**)(*(u8**)(obj + 0x84) + 0xc) + off);
        fn_801C5D74(lbl_802FDC98, lbl_802EE58C);
    }
    return TRUE;
}

extern "C" BOOL fn_80075AA4(u8* p, s32 param_2) {
    if (param_2 == 0) {
        u8* obj = *(u8**)(g_j3dSys + 0x38);
        u32 off = *(u16*)(p + 0x14) * 0x30;
        u8* r29 = *(u8**)(obj + 0x14);
        fn_801C5D74(*(u8**)(*(u8**)(obj + 0x84) + 0xc) + off, lbl_802FDC98);
        fn_8000CB28(lbl_802FDC98, (s32)*(s16*)(r29 + 0x3f8));
        fn_801C5D74(lbl_802FDC98, *(u8**)(*(u8**)(obj + 0x84) + 0xc) + off);
        fn_801C5D74(lbl_802FDC98, lbl_802EE58C);
    }
    return TRUE;
}

extern "C" void fn_80075CB8(void);
extern "C" void fn_80075B40(void) {
    fn_80075CB8();
}

extern u8 lbl_802FCAF0;
extern void* lbl_8027FCD0[];
extern void* lbl_8027FCA8[];
extern "C" void fn_8003C2A4(void* p);
extern "C" int fn_80076250(u8* p);
extern "C" int fn_80075B60(u8* p) {
    int phase = fn_80020EA4(p + 0x244, (int)&lbl_802FCAF0);
    if (phase == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                *(void**)(p + 0x250) = lbl_8027F6DC;
                *(u32*)(p + 0x254) = 0;
                *(void**)(p + 0x250) = lbl_8027FCD0;
                *(u32*)(p + 0x258) = 0;
                *(void**)(p + 0x25c) = lbl_8027F6DC;
                *(u32*)(p + 0x260) = 0;
                *(void**)(p + 0x25c) = lbl_8027FCA8;
                *(u32*)(p + 0x264) = 0;
                *(void**)(p + 0x26c) = lbl_8027F6DC;
                *(u32*)(p + 0x270) = 0;
                *(void**)(p + 0x26c) = lbl_8027FB70;
                *(u32*)(p + 0x274) = 0;
                *(void**)(p + 0x278) = lbl_8027F6DC;
                *(u32*)(p + 0x27c) = 0;
                *(void**)(p + 0x278) = lbl_8027FCD0;
                *(u32*)(p + 0x280) = 0;
                *(void**)(p + 0x284) = lbl_8027F6DC;
                *(u32*)(p + 0x288) = 0;
                *(void**)(p + 0x284) = lbl_8027FCA8;
                *(u32*)(p + 0x28c) = 0;
                *(void**)(p + 0x294) = lbl_8027F6DC;
                *(u32*)(p + 0x298) = 0;
                *(void**)(p + 0x294) = lbl_8027FCD0;
                *(u32*)(p + 0x29c) = 0;
                fn_8003C2A4(p + 0x310);
                *(void**)(p + 0x398) = lbl_8027F6DC;
                *(u32*)(p + 0x39c) = 0;
                *(void**)(p + 0x398) = lbl_8027FCD0;
                *(u32*)(p + 0x3a0) = 0;
                *(void**)(p + 0x3a4) = lbl_8027F6DC;
                *(u32*)(p + 0x3a8) = 0;
                *(void**)(p + 0x3a4) = lbl_8027FB70;
                *(u32*)(p + 0x3ac) = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_80075B40, (void*)0x68d0)) {
            phase = fn_80076250(p);
        } else {
            phase = 5;
        }
    }
    return phase;
}

extern "C" void fn_80076890(u8* p);
extern "C" s32 mDoHIO_createChild(void*, void*, void*);
extern u8 g_mDoHIO_root[];
extern u8 lbl_80281584[];
extern "C" int fn_80076250(u8* p) {
	*(u8**)(lbl_802BB0FC + 0x3c) = p;
	*(f32*)(p + 0x144) = 0.7f;
	*(f32*)(p + 0x148) = 0.7f;
	*(f32*)(p + 0x14c) = 0.7f;
	*(u8**)(p + 0x15c) = *(u8**)(*(u8**)(p + 0x358) + 4) + 0x24;
	fn_80076890(p);
	*(u8*)(p + 0x2f5) = 0;
	*(u8*)(p + 0x405) = 0;
	*(u8*)(p + 0x401) = 4;
	*(s16*)(p + 0x3ea) = 10;
	*(u8*)(p + 0x403) = 0;
	*(u8*)(p + 0x404) = 0;
	*(s16*)(p + 0x3ec) = 0;
	*(s16*)(p + 0x3ee) = 0;
	*(u8*)(p + 0x406) = 1;
	*(f32*)(p + 0x3e0) = 0.0f;
	*(u8*)(p + 0x409) = 0;
	*(f32*)(p + 0x2e4) = 0.0f;
	*(f32*)(p + 0x2e8) = 1.0f;
	*(f32*)(p + 0x3e4) = 0.0f;
	if ((s8)lbl_802C4E74[4] < 0) {
		lbl_802C4E74[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_80281584, lbl_802C4E74);
	}
	*(s32*)(lbl_802C4E74 + 8) += 1;
	return 4;
}

extern "C" void fn_800766E0(f32*, u8*);
extern "C" void fn_800766CC(u8*, u8*);
extern "C" void fn_800766B0(f32*, u8*);
extern "C" void daNpcIshi_draw(u8*);
extern "C" void fn_801324FC(void*, void*, void*);
extern "C" void mDoExt_brkAnm_entry(void*, void*, f32);
extern s16 lbl_802FF04C[3];
extern f32 lbl_80300600;
#pragma push
#pragma dont_inline on
extern "C" int fn_8007634C(u8* p) {
    if (!(*(u32*)(lbl_802BB0FC + 0x428) & 8)) return 1;
    u8* model = *(u8**)(*(u8**)(p + 0x358) + 4);
    fn_80041268(model, p + 0x180, 0);
    mDoExt_McaMorf_updateDL(*(void**)(p + 0x358));
    volatile Vec pos;
    Vec tmp, offset, dest;
    fn_800766E0(&tmp.x, p);
    f32 tx = tmp.x, ty = tmp.y, tz = tmp.z;
    pos.x = tx; pos.y = ty; pos.z = tz;
    struct Angle { s16 x,y,z; } rot, angle;
    fn_800766CC((u8*)&angle, p);
    *(u32*)&rot = *(u32*)&angle;
    *(u16*)&rot.z = *(u16*)&angle.z;
    rot.y += *(s16*)(p + 0x2f0);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p+0x128), *(f32*)(p+0x12c), *(f32*)(p+0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p+0x13c), *(s16*)(p+0x13e), *(s16*)(p+0x140));
    fn_800766E0(&offset.x, p);
    fn_8000D318(offset.x, offset.y, offset.z);
    fn_8000C950(g_mDoMtx_stack_now, rot.x, rot.y, rot.z);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p+0x24c)+4)+0x24);
    f32 z = *(f32*)(g_mDoMtx_stack_now+44), y = *(f32*)(g_mDoMtx_stack_now+28);
    *(f32*)(p+0x2c4) = *(f32*)(g_mDoMtx_stack_now+12);
    *(f32*)(p+0x2c8) = y;
    *(f32*)(p+0x2cc) = z;
    fn_800766B0(&dest.x, p);
    fn_801C61AC(g_mDoMtx_stack_now, dest.x, dest.y, dest.z);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p+0x268)+4)+0x24);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p+0x290)+4)+0x24);
    daNpcIshi_draw(p);
    {
        s32 joint = (s8)p[0x40a];
        u8* mtx = *(u8**)(*(u8**)(model+0x84)+12) + joint * 48;
        u8* e = *(u8**)(p+0x360);
        if (e) fn_801324FC(mtx, e+0x68, e+0xa4);
    }
    {
        s32 joint = (s8)p[0x40a];
        u8* mtx = *(u8**)(*(u8**)(model+0x84)+12) + (s8)p[0x40b] * 48;
        u8* e = *(u8**)(p+0x384);
        if (e) fn_801324FC(mtx, e+0x68, e+0xa4);
    }
    {
        s32 joint = (s8)p[0x40a];
        u8* mtx = *(u8**)(*(u8**)(model+0x84)+12) + joint * 48;
        u8* e = *(u8**)(p+0x38c);
        if (e) fn_801324FC(mtx, e+0x68, e+0xa4);
    }
    {
        s32 joint = (s8)p[0x40a];
        u8* mtx = *(u8**)(*(u8**)(model+0x84)+12) + joint * 48;
        u8* e = *(u8**)(p+0x390);
        if (e) fn_801324FC(mtx, e+0x68, e+0xa4);
    }
    u8* q = p;
    for (int i=0; i<7; i++, q+=8) {
        u8* e = *(u8**)(q+0x360);
        if (e) {
            s16 b = lbl_802FF04C[2], g = lbl_802FF04C[1];
            e[0xb8] = lbl_802FF04C[0];
            e[0xb9] = g;
            e[0xba] = b;
        }
        e = *(u8**)(q+0x364);
        if (e) {
            s16 b = lbl_802FF04C[2], g = lbl_802FF04C[1];
            e[0xb8] = lbl_802FF04C[0];
            e[0xb9] = g;
            e[0xba] = b;
        }
    }
    *(void**)(g_j3dSys+0x48) = *(void**)(lbl_802B7CA0+0x142c);
    *(void**)(g_j3dSys+0x4c) = *(void**)(lbl_802B7CA0+0x1430);
    fn_80041268(*(void**)(p+0x35c), p+0x180, 4);
    u8* data = *(u8**)(*(u8**)(p+0x35c)+4);
    mDoExt_brkAnm_entry(p+0x398, data+0x58, lbl_80300600);
    mDoExt_btkAnm_entry(p+0x3a4, data+0x58, *(f32*)(*(u8**)(p+0x3a8)+16));
    fn_8000EBB8(*(void**)(p+0x35c));
    *(void**)(g_j3dSys+0x48) = *(void**)(lbl_802B7CA0+0x1434);
    *(void**)(g_j3dSys+0x4c) = *(void**)(lbl_802B7CA0+0x1438);
    return 1;
}
#pragma pop
#pragma push
#pragma dont_inline on
extern "C" void fn_800766B0(f32* out, u8* obj) {
    out[0] = *(f32*)(obj + 0x2c4);
    out[1] = *(f32*)(obj + 0x2c8);
    out[2] = *(f32*)(obj + 0x2cc);
}

extern "C" void fn_800766CC(u8* dst, u8* p) {
    *(u32*)dst = *(u32*)(p + 0x2d0);
    *(u16*)(dst + 4) = *(u16*)(p + 0x2d4);
}

extern "C" void fn_800766E0(f32* out, u8* obj) {
    out[0] = *(f32*)(obj + 0x2b8);
    out[1] = *(f32*)(obj + 0x2bc);
    out[2] = *(f32*)(obj + 0x2c0);
}
#pragma pop

extern "C" void fn_80076A80(u8* p, void* action);
extern "C" void fn_80076950(u8* p, s32 idx);
extern "C" BOOL fn_800769C4(u8* p);
extern "C" s16 fn_80064C40(s16, s16);
extern "C" s32 fn_80069CF4(s32, s32);
extern void* lbl_801F9D28[];
extern "C" BOOL fn_800766FC(u8* p) {
    s32 id = *(s32*)(p + 0x2d8);
    s8 ready = ((s8*)p)[0x400];
    if (*(void**)(p + 0x3d8)) ready = 1;
    if (((s8*)p)[0x2f6] == 0) {
        *(u32*)(lbl_802BB0FC + 0x468) |= 1;
        ((s8*)p)[0x2f6]++;
        fn_80076950(p, id);
        *(s16*)(p + 0x300) = fn_80064C40(*(s16*)(lbl_802C4E74 + 0x90), *(s16*)(lbl_802C4E74 + 0x92));
        *(s16*)(p + 0x302) = *(s16*)(p + 0x300);
    } else if (((s8*)p)[0x2f6] == -1) {
        *(u32*)(lbl_802BB0FC + 0x468) &= ~1;
    } else {
        if ((*(u32*)(lbl_802BB0FC + 0x468) & 0x200) || *(s32*)(p + 0x3b8) != id) {
            if ((s8)ready) {
                fn_80076950(p, id);
                *(u32*)(lbl_802BB0FC + 0x468) &= ~0x200;
                *(s16*)(p + 0x302) = fn_80064C40(*(s16*)(lbl_802C4E74 + 0x90), *(s16*)(lbl_802C4E74 + 0x92));
            }
        } else {
            fn_800769C4(p);
            if (!*(s32*)(p + 0x3b8) && (*(u32*)(lbl_802BB0FC + 0x468) & 8) &&
                !fn_80015CA4(p + 0x302) && ((s8*)p)[0x400] != 0) {
                fn_80076A80(p, lbl_801F9D28[fn_80069CF4(0, 8)]);
                *(s16*)(p + 0x302) = fn_80064C40(*(s16*)(lbl_802C4E74 + 0x90), *(s16*)(lbl_802C4E74 + 0x92));
            }
        }
    }
    return TRUE;
}

extern "C" void fn_80076890(u8* p)
{
	u8* q = *(u8**)(*(u8**)(p + 0x358) + 4);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x144);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
	q = *(u8**)(p + 0x35c);
	*(f32*)(q + 0x18) = *(f32*)(p + 0x144);
	*(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
	*(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
	fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
	fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
	fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x358) + 4) + 0x24);
	fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x35c) + 0x24);
}

extern void* lbl_80281428[];
extern "C" void fn_80076A80(u8* p, void* a);
extern "C" void fn_80076950(u8* p, s32 idx)
{
	s32* table;

	*(s32*)(p + 0x3b8) = idx;
	*(s32*)(p + 0x3bc) = 0;
	table = (s32*)lbl_80281428[*(s32*)(p + 0x3b8)];
	fn_80076A80(p, (void*)table[*(s32*)(p + 0x3bc) * 2]);
	*(s32*)(p + 0x3c0) = table[*(s32*)(p + 0x3bc) * 2 + 1];
}

extern void* lbl_8028192C[];
extern "C" BOOL fn_800769C4(u8* p)
{
	if (*(s8*)(p + 0x400) != 0) {
		s32* table = (s32*)lbl_80281428[*(s32*)(p + 0x3b8)];
		s32 n = *(s32*)(p + 0x3c0);
		if (n == 0) {
			*(s32*)(p + 0x3bc) += 1;
			fn_80076A80(p, (void*)table[*(s32*)(p + 0x3bc) * 2]);
			*(s32*)(p + 0x3c0) = table[*(s32*)(p + 0x3bc) * 2 + 1];
		} else if (n > 0) {
			*(s32*)(p + 0x3c0) = n - 1;
			fn_80076A80(p, (void*)table[*(s32*)(p + 0x3bc) * 2]);
		} else {
			return 1;
		}
	}
	return 0;
}

extern "C" void fn_8006FF4C(u8*);
extern "C" s8 fn_80010C6C(void*, int, int, int);
extern "C" s8 fn_8000D6F4(void*);
extern "C" void fn_80076E58(u8* p) {
    u16 id;
    u32 enabled = *(u32*)(lbl_802BB0FC + 0x468) & 4;
    u32 alt = *(u32*)(lbl_802BB0FC + 0x468) & 0x40;
    if (lbl_802C4E74[0xb4]) {
        enabled = lbl_802C4E74[0xb4];
        alt = lbl_802C4E74[0xb5];
    }
    id = *(u16*)(p + 0x3e8);
    if (id == 2 || (u32)id == 3 || id == 5 || id == 13 || (u16)(id - 16) <= 3 || id == 21) {
        enabled = 0;
    }
    s32& current = *(s32*)(p + 0x3c8);
    s32& target = *(s32*)(p + 0x3cc);
    s32& step = *(s32*)(p + 0x3d0);
    if (enabled) {
        if (current == target) {
            s32 limit, down, up;
            if (alt) {
                limit = *(s16*)(lbl_802C4E74 + 0x9c);
                down = *(s16*)(lbl_802C4E74 + 0x9e);
                up = *(s16*)(lbl_802C4E74 + 0xa0);
            } else {
                limit = *(s16*)(lbl_802C4E74 + 0x9a);
                down = *(s16*)(lbl_802C4E74 + 0x96);
                up = *(s16*)(lbl_802C4E74 + 0x98);
            }
            if (target == limit) {
                target = 0;
                step = down;
            } else {
                target = limit;
                step = up;
            }
        }
    } else {
        target = 0;
        step = *(s16*)(lbl_802C4E74 + 0x96);
    }
    if (current < target) {
        current += step;
        if (current > target) current = target;
    } else if (current > target) {
        current -= step;
        if (current < target) current = target;
    }
    fn_8006FF4C(p);
    p[0x400] = fn_80010C6C(*(void**)(p + 0x358), 0, 0, 0);
    f32* anim = *(f32**)(p + 0x358);
    if (anim[6] < 0.0f) {
        if (*(f32*)(p + 0x3dc) < anim[7]) p[0x400] = 1;
    } else if (*(f32*)(p + 0x3dc) > anim[7]) {
        p[0x400] = 1;
    }
    *(f32*)(p + 0x3dc) = (*(f32**)(p + 0x358))[7];
    fn_8000D6F4(p + 0x3a4);
}

extern u8 g_NaviCameraStatus;
extern "C" void fn_801145E8(void*, s32);
extern "C" void fn_80115A74(void*, void*);
extern "C" void fn_8007704C(u8* p) {
    if (p[0x405] == 0) {
        *(s16*)(p + 0x3f0) = lbl_801F9BE0[p[0x401]];
        *(s16*)(p + 0x3f2) = *(s16*)(p + 0x3f0);
        p[0x405]++;
        p[0x402] = p[0x401];
    } else if (p[0x405] != -1) {
        if ((*(s32*)(p + 0x3b4) == 0 || *(s32*)(p + 0x3b4) == 0x17 || *(s32*)(p + 0x3b4) == 0x19) && *(s8*)(p + 0x409) == 1) {
            *(s16*)(p + 0x3fa) = *(s16*)(lbl_802C4E74 + 0xa2);
            *(s16*)(p + 0x3f2) = *(s16*)(lbl_802C4E74 + 0xa4);
            p[0x405] = 1;
        } else {
            *(s16*)(p + 0x3fa) = 0;
            if (p[0x401] == 4 && *(s32*)(lbl_802BB0FC + 0x424) == 3) {
                Vec dir;
                Vec targetPos;
                Vec camTmp, diffTmp, normTmp;
                if (g_NaviCameraStatus == 0) {
                    fn_801145E8(&camTmp, 3);
                    targetPos = camTmp;
                } else {
                    Vec* cam = (Vec*)(*(u8**)(lbl_802B7CA0 + 0x13e4) + 0xd8);
                    targetPos.x = cam->x;
                    targetPos.y = cam->y;
                    targetPos.z = cam->z;
                }
                fn_801158C0(&diffTmp.x, &targetPos, p + 0x128);
                dir = diffTmp;
                fn_80115A74(&normTmp, &dir);
                *(s16*)(p + 0x3f2) = *(s16*)(p + 0x13e) - fn_80115DF4(dir.x, dir.z);
                p[0x405] = 1;
            }
        }
        if (p[0x402] != p[0x401]) {
            p[0x405] = 0;
        }
        if (p[0x405] == 1) {
            s16 rest;
            if (p[0x404] != 0) {
                rest = fn_80116708(p + 0x3ee, *(s16*)(p + 0x3f0), *(s16*)(p + 0x3ea), 0x1000, 0x10);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x3ee);
            } else {
                rest = fn_80116708(p + 0x3ec, *(s16*)(p + 0x3f2), *(s16*)(p + 0x3ea), 0x1000, 0x10);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x3ec);
            }
            if (rest == 0) {
                p[0x405]++;
            }
        } else if (p[0x405] == 2) {
            if (p[0x403] == 0 && p[0x404] == 0) {
                s16 rest = fn_80116708(p + 0x3ee, *(s16*)(p + 0x3f0), *(s16*)(p + 0x3ea), 0x1000, 0x10);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x3ee);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x3ec);
                if (rest == 0) {
                    p[0x405]++;
                }
            }
        }
        p[0x402] = p[0x401];
        fn_80116708(p + 0x3f8, *(s16*)(p + 0x3fa), *(s16*)(p + 0x3ea), 0x1000, 0x10);
        *(f32*)(p + 0x3e0) = *(s16*)(p + 0x3ec) / 4096.0f;
    }
}

extern "C" int fn_80075B60(u8* p);
extern "C" int fn_80077B10(u8* p) {
    return fn_80075B60(p);
}

extern "C" void mDoHIO_deleteChild(void*, s8);
extern "C" BOOL fn_80077B30(u8* p) {
    struct Obj {
        u8 pad[0x360];
        u8* em[14];
        void clearAll() {
            u8* e;
            int i;
            for (i = 0; i < 14; i++) {
                e = em[i];
                if (e != nullptr) {
                    *(u32*)(e + 0xf4) |= 1;
                    *(u32*)(e + 0x24) = 1;
                    em[i] = nullptr;
                }
            }
        }
    };
    ((Obj*)p)->clearAll();
    *(u32*)(lbl_802BB0FC + 0x3c) = 0;
    fn_800636F4(&lbl_802FCAF0, lbl_802B7CA0 + 0x2200, 0x40);
    u8* hio = lbl_802C4E74;
    if (*(s8*)(hio + 4) >= 0 && --*(s32*)(hio + 8) == 0) {
        mDoHIO_deleteChild(g_mDoHIO_root + 4, *(s8*)(hio + 4));
        *(s8*)(hio + 4) = -1;
    }
    return TRUE;
}

extern "C" void fn_80077314(void);
extern "C" void fn_80077CBC(void) {
    fn_80077314();
}

extern "C" int fn_8007634C(u8*);
extern "C" void fn_80077CDC(u8* p) {
    fn_8007634C(p);
}

extern "C" BOOL fn_80077CFC(void);
extern "C" BOOL fn_80077CFC(void)
{
    return TRUE;
}

extern "C" void* fn_80077D04(void* ptr, s16 param_2)
{
	if (ptr != nullptr) {
		*(void**)ptr = lbl_8028192C;
		if ((u8*)ptr + (u32)0xc != nullptr) {
			*(void**)((u8*)ptr + 0xc) = lbl_80281904;
		}
		if (param_2 > 0) {
			fn_8015AB1C(ptr);
		}
	}
	return ptr;
}

