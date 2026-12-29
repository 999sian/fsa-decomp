#include "types.h"
#include "dolphin/gx/GXStruct.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80041c10-0x8004dcf8 (82 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void*);
extern "C" int fn_801167D0(s16* p, s32 a, s32 b);
extern "C" int fn_8004DCDC(u32* p);
extern char lbl_80246FB8[];
extern char lbl_80247000[];
extern "C" void fn_8004C614(void*);
extern "C" void fn_8004C694(void*);

extern unsigned char lbl_80246BD8[];
extern unsigned char lbl_80246C0C[];
extern int lbl_802FC1B0;
extern int lbl_802FC1B4;
extern void* lbl_802FF0C0;
extern u8 g_j3dSys[];
extern "C" void fn_8012FDE0(void*);
extern "C" void fn_8012FE90(void*, void*, void*);
extern "C" void fn_80192688(void*);
extern "C" void fn_801DEE3C(s32);
extern "C" void fn_801DE24C(s32);
extern "C" void fn_801DE3E0(s32, s32, s32, s32, s32);
extern "C" void fn_8004D298(void);
extern "C" void fn_80040120(void);
extern "C" void fn_80040410(void);
extern "C" void fn_800404E8(void);
extern "C" void fn_800405C0(void);
extern "C" void fn_80130974(void*);
extern u8 lbl_802BF0E8[];
extern u8 lbl_802BF104[];
extern u8 lbl_802BF0F4[];
extern u8 lbl_802BF128[];
extern char lbl_802BF134[];

// One of the 30 effect slots that lbl_802BF128 + 8 points to.
struct NaviEffectSlot_8004A380 {
    /* 0x00 */ void* emitter;
    /* 0x04 */ u8 pad_0x04[0x20];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xC];
};  // Size: 0x34

struct NaviEffectSlots_8004A380 {
    /* 0x000 */ NaviEffectSlot_8004A380 slots[30];
    /* 0x618 */ s32 unk_0x618;
};  // Size: 0x61C

extern "C" f32 fn_8003C500(void);
extern "C" void fn_800493F4(void);
extern "C" void fn_8004940C(void);
extern "C" void fn_8004A174(void);
extern "C" void fn_8004A188(void);
extern "C" void* __nw__FUli(u32 size, int alignment); // operator new
extern "C" void* fn_80040628(void* ptr, s16 param_2);
extern "C" void fn_801E0DB8(void*, void*, void*, int, int);
extern f32 lbl_803000F8;

extern "C" void* fn_80041C10(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void* fn_80041C4C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" f64 fn_801EA338(f64 v);
extern f64 lbl_802FFED8;
extern f32 lbl_802FFEE0;
extern "C" void fn_80041C88(f64* param_1, f32* param_2) {
    f64 len = fn_801EA338(param_1[2] * param_1[2] + (param_1[0] * param_1[0] + param_1[1] * param_1[1]));
    if (len == lbl_802FFED8) {
        param_2[0] = lbl_802FFEE0;
        param_2[1] = lbl_802FFEE0;
        param_2[2] = lbl_802FFEE0;
    } else {
        param_2[0] = (f32)(param_1[0] / len);
        param_2[1] = (f32)(param_1[1] / len);
        param_2[2] = (f32)(param_1[2] / len);
    }
}

#pragma fp_contract off
extern "C" void fn_80041D30(f32* param_1, f32* param_2, f32* param_3) {
    f32 dx = param_2[0] - param_1[0];
    f32 dy = param_2[1] - param_1[1];
    f32 dz = param_2[2] - param_1[2];
    f64 len = fn_801EA338((f64)dz * dz + ((f64)dx * dx + (f64)dy * dy));
    if (lbl_802FFED8 != len) {
        param_3[0] = (f32)(dx / len);
        param_3[1] = (f32)(dy / len);
        param_3[2] = (f32)(dz / len);
    } else {
        f32 zero = lbl_802FFEE0;
        param_3[0] = zero;
        param_3[1] = zero;
        param_3[2] = zero;
    }
}

extern "C" f32 fn_80116314(f32* p, f32 target, f32 rate, f32 maxStep, f32 minStep);
extern "C" void fn_8003FBA4(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FC40(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void dKy_bg_addcol_amb_set(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FD78(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FE14(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FEB0(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FF4C(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8003FFE8(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_80040084(s16 red, s16 green, s16 blue, f32 ratio);
extern "C" void fn_8004A188(void) {
    struct Flash {
        u8 active;
        u8 state;
        s32 count;
        f32 ratio;
    };
    Flash* flash = (Flash*)lbl_802BF134;
    switch (flash->state) {
    case 0:
        flash->state++;
        flash->ratio = 0.0f;
        break;
    case 1:
        fn_80116314(&flash->ratio, 1.0f, 0.3f, 0.2f, 0.001f);
        if (flash->ratio >= 1.0f) {
            flash->state++;
        }
        break;
    case 2:
        fn_80116314(&flash->ratio, 0.0f, 0.1f, 0.05f, 0.001f);
        if (flash->ratio <= 0.0f) {
            flash->state = 0;
            flash->count--;
            if (flash->count == 0) {
                flash->active = 0;
            }
        }
        break;
    }
    if (flash->state != 0) {
        fn_8003FBA4(90, 160, 245, 0.5f * flash->ratio);
        fn_8003FC40(90, 160, 245, 0.5f * flash->ratio);
        dKy_bg_addcol_amb_set(50, 120, 255, 0.7f * flash->ratio);
        fn_8003FD78(50, 120, 255, 0.7f * flash->ratio);
        fn_8003FE14(90, 160, 245, 0.35f * flash->ratio);
        fn_8003FEB0(90, 160, 245, 0.35f * flash->ratio);
        fn_8003FFE8(90, 160, 245, 0.4f * flash->ratio);
        fn_80040084(90, 160, 245, 0.5f * flash->ratio);
        fn_8003FF4C(90, 160, 245, 0.3f * flash->ratio);
    }
}

extern "C" void fn_8004A37C(void) {
}

#pragma dont_inline on
extern "C" void fn_8004A380(void) {
    switch ((u8)lbl_802BF134[0]) {
    case 0:
        if (*(s32*)(lbl_802BF134 + 4) != 0) {
            fn_8004A174();
            lbl_802BF134[0] = 1;
        }
        break;
    case 1:
        fn_8004A188();
        break;
    }

    *(s32*)(lbl_802BF128 + 4) = 0;
    *(s32*)(lbl_802BF128 + 4) = (s32)(lbl_803000F8 * fn_8003C500());
    switch (lbl_802BF128[0]) {
    case 0:
        if (*(s32*)(lbl_802BF128 + 4) != 0) {
            void* p = __nw__FUli(sizeof(NaviEffectSlots_8004A380), 0x20);
            if (p != nullptr) {
                fn_801E0DB8(p, (void*)fn_8004A37C, (void*)fn_80040628, sizeof(NaviEffectSlot_8004A380), 30);
            }
            *(void**)(lbl_802BF128 + 8) = p;
            if (p != nullptr) {
                for (int i = 0; i < 30; i++) {
                    (*(NaviEffectSlots_8004A380**)(lbl_802BF128 + 8))->slots[i].unk_0x24 = 0;
                    (*(NaviEffectSlots_8004A380**)(lbl_802BF128 + 8))->slots[i].emitter = nullptr;
                }
                fn_800493F4();
                fn_8004940C();
                lbl_802BF128[0] = 1;
            }
        }
        break;
    case 1:
        fn_8004940C();
        break;
    }
}
#pragma dont_inline reset

extern u8 lbl_802BF11C[];
extern u8 lbl_802B7CA0[];
extern "C" void fn_801A79C4(void*, void*, int);
extern "C" void fn_8004ACA4(void)
{
    extern u8 lbl_802BF110[];
    void* packet;
    if (lbl_802BF104[0] && (packet = *(void**)(lbl_802BF104 + 8))) {
        *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1430);
        fn_801A79C4(*(void**)(g_j3dSys + 0x4c), packet, 0);
        void* opa = *(void**)(lbl_802B7CA0 + 0x1434);
        *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1438);
        *(void**)(g_j3dSys + 0x48) = opa;
    }
    if (lbl_802BF0F4[0] && lbl_802BF0F4[0] < 99 && (packet = *(void**)(lbl_802BF0F4 + 12))) {
        *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1428);
        *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1424);
        fn_801A79C4(*(void**)(g_j3dSys + 0x4c), packet, 0);
        *(void**)(g_j3dSys + 0x48) = *(void**)(lbl_802B7CA0 + 0x1434);
        *(void**)(g_j3dSys + 0x4c) = *(void**)(lbl_802B7CA0 + 0x1438);
    }
    if (lbl_802BF110[0] && (packet = *(void**)(lbl_802BF110 + 8))) {
        fn_801A79C4(*(void**)(lbl_802B7CA0 + 0x1444), packet, 0);
    }
    if (lbl_802BF11C[0] && (packet = *(void**)(lbl_802BF11C + 8))) {
        fn_801A79C4(*(void**)(lbl_802B7CA0 + 0x1444), packet, 0);
    }
}

extern "C" void fn_8004AE48(void) {
    u8* q;
    s32 i;
    if (lbl_802BF0E8[0] != 0) {
        fn_80040120();
    }
    if (lbl_802BF104[0] != 0) {
        fn_80040410();
    }
    if (lbl_802BF0F4[0] != 0) {
        fn_800404E8();
    }
    if (lbl_802BF128[0] != 0) {
        q = *(u8**)(lbl_802BF128 + 8);
        i = 0;
        do {
            if (*(void**)q != 0) {
                fn_80130974(*(void**)q);
                u8* r = *(u8**)q;
                *(u32*)(r + 0xf4) |= 1;
                *(u32*)(r + 0x24) = 1;
                *(void**)q = 0;
            }
            i++;
            q += 0x34;
        } while (i < 0x1e);
        fn_800405C0();
    }
}

extern "C" void fn_801303BC(void*, int);
extern "C" void fn_8003E748(void);
extern char lbl_80246FDC[];
extern char lbl_80247000[];
extern u32 lbl_802FF0C8;
extern char lbl_802BF42C[];
extern u8 lbl_802BF110;
extern u8 lbl_802BF188;
extern char lbl_802BF134[];
extern f32 lbl_8030011C;
extern "C" void* fn_8004AF1C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80247000;
        fn_801303BC(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80132450(s16, s16, s16, void*);
extern "C" void fn_8004AF7C(void* param_1, void* param_2) {
    void* obj = param_2;
    if (*(u8*)((char*)param_1 + 0x12) == 0 && (*(u8*)((char*)param_1 + 0x10) & 2) == 0) {
        void* src = *(void**)((char*)param_1 + 0x8);
        f32 x = *(f32*)((char*)src + 0x0);
        f32 y = *(f32*)((char*)src + 0x4);
        f32 z = *(f32*)((char*)src + 0x8);
        *(f32*)((char*)obj + 0xa4) = x;
        *(f32*)((char*)obj + 0xa8) = y;
        *(f32*)((char*)obj + 0xac) = z;
        void* s = *(void**)((char*)param_1 + 0xc);
        if (s != nullptr) {
            fn_80132450(*(s16*)((char*)s + 0x0), *(s16*)((char*)s + 0x2), *(s16*)((char*)s + 0x4), (char*)obj + 0x68);
        }
    }
    u8 cond = 0;
    if ((*(u32*)((char*)obj + 0xf4) & 8) != 0 && *(u32*)((char*)obj + 0xd0) + *(u32*)((char*)obj + 0xdc) == 0) {
        cond = 1;
    }
    if (cond) {
        (*(void(**)(void*))(*(char**)param_1 + 0x20))(param_1);
    }
    if ((*(u8*)((char*)param_1 + 0x10) & 1) != 0) {
        s16 local[1];
        local[0] = *(u8*)((char*)obj + 0xbb);
        fn_801167D0(local, 1, 4);
        *(u8*)((char*)obj + 0xbb) = local[0];
    }
}

struct Obj_8004B074 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

extern "C" void fn_8004B070(void) {
}

extern "C" void fn_8004B074(void* param_1, void* param_2, void* param_3, void* param_4) {
    ((Obj_8004B074*)param_1)->v6();

    if (*(u8*)((char*)param_1 + 0x13) == 0) {
        *(void**)((char*)param_1 + 0x4) = param_2;
        *(u32*)((char*)param_2 + 0xf4) = *(u32*)((char*)param_2 + 0xf4) | 0x40;
    }
    if (*(u8*)((char*)param_1 + 0x12) == 0) {
        if (*(u8*)((char*)param_1 + 0x11) != 0) {
            *(u32*)((char*)param_2 + 0x24) = 0x0;
        }
        *(void**)((char*)param_1 + 0x8) = param_3;
        *(void**)((char*)param_1 + 0xc) = param_4;
        *(u8*)((char*)param_1 + 0x10) = 0x0;
    }
}

extern "C" void fn_8004B11C(void* param_1) {
    void* obj = *(void**)((char*)param_1 + 0x4);
    if (obj == nullptr) {
        return;
    }
    *(u32*)((char*)obj + 0xf4) = *(u32*)((char*)obj + 0xf4) | 0x1;
    *(u32*)((char*)obj + 0x24) = 0x1;
    
    obj = *(void**)((char*)param_1 + 0x4);
    *(u32*)((char*)obj + 0xf4) = *(u32*)((char*)obj + 0xf4) & 0xffffffbf;
    
    obj = *(void**)((char*)param_1 + 0x4);
    *(u32*)((char*)obj + 0xec) = 0x0;
    
    *(u8*)((char*)param_1 + 0x10) = *(u8*)((char*)param_1 + 0x10) | 0x1;
    *(void**)((char*)param_1 + 0x4) = nullptr;
}

extern "C" void* fn_8004B16C(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_80246FDC;
        if (param_1 != nullptr) {
            param_1[0] = (void*)lbl_80247000;
            fn_801303BC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004B1DC(void* param_1, void* param_2, void* param_3, void* param_4) {
    ((Obj_8004B074*)param_1)->v6();

    if (*(u8*)((char*)param_1 + 0x13) == 0) {
        *(void**)((char*)param_1 + 0x4) = param_2;
        *(u32*)((char*)param_2 + 0xf4) = *(u32*)((char*)param_2 + 0xf4) | 0x40;
    }
    if (*(u8*)((char*)param_1 + 0x12) == 0) {
        if (*(u8*)((char*)param_1 + 0x11) != 0) {
            *(u32*)((char*)param_2 + 0x24) = 0x0;
        }
        *(void**)((char*)param_1 + 0x8) = param_3;
        *(void**)((char*)param_1 + 0xc) = param_4;
        *(u8*)((char*)param_1 + 0x10) = 0x0;
    }
    *(u8*)((char*)param_2 + 0x110) = 0x2;
    *(u32*)((char*)param_2 + 0xf0) = (u32)&lbl_802FF0C8;
    *(u32*)((char*)param_2 + 0xc0) = *(u8*)((char*)param_1 + 0x14);
}

extern "C" void GXInvalidateVtxCache(void);
extern "C" void GXLoadNrmMtxImm(void*, int);
extern "C" void GXLoadPosMtxImm(void*, int);
extern "C" void GXSetAlphaCompare(int, u8, int, int, u8);
extern "C" void fn_801D9F18(int, int);
extern "C" void fn_801DA39C(int, int, int, int, int);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetAlphaUpdate(int);
extern "C" void GXSetColorUpdate(int);
extern "C" void GXSetZCompLoc(int);
extern "C" void GXSetZMode(int, int, int);
extern "C" void fn_8004B29C(void *, s32, s32 *);
extern "C" u8 fn_80130C54(void *);
extern "C" void fn_801C5D48(void*);
extern "C" void fn_801DAFF4(void);
extern "C" void fn_8004B6DC(u8* p, u8* obj)
{
    void fn_801DA39C(int, int, int, int, int);
    void fn_801D9F18(int, int);
    void GXClearVtxDesc(void);
    f32 mtx[3][4];
    s32 data = *(s32*)(p + 0x1c);
    struct Color { u8 r, g, b, a; };
    Color color = *(Color*)(p + 0x15);
    fn_801DAFF4();
    fn_801C5D48(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 0);
    GXInvalidateVtxCache();
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801DA39C(0, 0xA, 0, 4, 0);
    fn_801DA39C(0, 0xB, 1, 5, 0);
    fn_801DA39C(0, 0xD, 1, 4, 0);
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    fn_801D9F18(0xA, 1);
    fn_801D9F18(0xB, 1);
    fn_801D9F18(0xD, 1);
    switch (fn_80130C54(obj)) {
    case 1:
        GXSetColorUpdate(0);
        GXSetAlphaUpdate(0);
        GXSetAlphaCompare(6, obj[0xbb], 1, 6, obj[0xbb]);
        GXSetZMode(1, 3, 1);
        GXSetZCompLoc(0);
        break;
    case 2:
    {
        Color copy = color;
        fn_8004B29C(obj, data, (s32*)&copy);
        break;
    }
    }
}

extern "C" void fn_8004B854(void* param_1) {
    void* obj = *(void**)((char*)param_1 + 0x4);
    if (obj == nullptr) {
        return;
    }
    *(u32*)((char*)obj + 0xf4) = *(u32*)((char*)obj + 0xf4) | 0x1;
    *(u32*)((char*)obj + 0x24) = 0x1;
    
    obj = *(void**)((char*)param_1 + 0x4);
    *(u32*)((char*)obj + 0xf4) = *(u32*)((char*)obj + 0xf4) & 0xffffffbf;
    
    obj = *(void**)((char*)param_1 + 0x4);
    *(void**)((char*)obj + 0xec) = (void*)lbl_802BF42C;
    
    *(u8*)((char*)param_1 + 0x10) = *(u8*)((char*)param_1 + 0x10) | 0x1;
    *(void**)((char*)param_1 + 0x4) = nullptr;
}

extern "C" void fn_8004C52C(void*, void* p) {
    bool flag = false;
    if (((*(unsigned int*)((char*)p + 0xf4) & 0x8) != 0) &&
        ((*(unsigned int*)((char*)p + 0xd0) + *(unsigned int*)((char*)p + 0xdc)) == 0)) {
        flag = true;
    }
    if (flag) {
        *(unsigned int*)((char*)p + 0xf4) &= 0xffffffbf;
        *(unsigned int*)((char*)p + 0xec) = 0;
        *(unsigned int*)((char*)p + 0xf0) = 0;
        fn_8004C614(p);
    } else {
        fn_8004C694(p);
    }
}

extern "C" void fn_8004C5A0(void*, void* p) {
    extern void* lbl_802FF0A0;
    extern unsigned char lbl_802FF0A4;
    extern unsigned char lbl_802FF0A5;
    extern int lbl_802FF09C;
    
    *(unsigned int*)((char*)p + 0xec) = 0;
    
    void* base = lbl_802FF0A0;
    if (base == 0) return;
    
    unsigned char max_count = lbl_802FF0A4;
    if (max_count <= 0) return;
    
    unsigned char current_idx = lbl_802FF0A5;
    unsigned char rem = current_idx % max_count;
    lbl_802FF0A5 = rem;
    
    unsigned char cnt = max_count;
    while (true) {
        int val = *(int*)((char*)base + rem * 0xc4);
        if (val == 0) {
            rem++;
            lbl_802FF0A5 = rem;
            *(unsigned int*)((char*)p + 0xc0) = rem - 1;
            *(unsigned int*)((char*)p + 0xf0) = (unsigned int)&lbl_802FF09C;
            return;
        }
        rem++;
        if (--cnt == 0) break;
    }
}

extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void*, void*, int, void*, void*, ...);
extern "C" void fn_80007AB8(void*, int, void*, ...);
extern "C" u32 fn_8000F6A8(u32, u32);
extern "C" void fn_80130C64(void*, unsigned char, int);
extern "C" void fn_8003C510(void*, void*, void*);
extern "C" void cXyz_scale(void*, void*);
extern "C" void fn_801E0DB8(void*, void*, void*, int, int);
extern "C" void* fn_8004C970(void*);
extern "C" void fn_8004C614(void* p) {
    if (p == 0) {
        void* tmp = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(tmp, lbl_80246BD8, 0x42e, &lbl_802FC1B0, lbl_80246C0C);
        fn_80007AB8(lbl_80246BD8, 0x42e, &lbl_802FC1B4);
    }
    void* result = fn_8004C970(p);
    if (result != 0) {
        *(unsigned int*)result = 0;
    }
}

extern int lbl_802FF6E0;
extern "C" void fn_801ACE2C(void*, void*);
extern "C" void fn_801B0240(void*, void*);
extern "C" void fn_801A8538(void*);
extern "C" void fn_801A850C(void*);
extern "C" void OSPanic(void*, int, void*, ...);
extern "C" void fn_8004C694(void* p) {
    extern char lbl_80246BC0[];
    char* str = lbl_80246BC0;
    if (!p) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x43f, &lbl_802FC1B0, str + 0x4c);
        OSPanic(str + 0x18, 0x43f, &lbl_802FC1B4);
    }
    u8** obj = (u8**)fn_8004C970(p);
    if (obj) {
        if (!obj[0]) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x35f, &lbl_802FC1B0, str + 0x28);
            OSPanic(str + 0x18, 0x35f, &lbl_802FC1B4);
        }
        if (obj[1]) {
            fn_801ACE2C(obj[1], obj[0]);
            *(f32*)(obj[1] + 8) = ((u8*)obj)[0xc1];
            fn_801B0240(obj[0] + 0x58, obj[1]);
        }
        u8* model = obj[0];
        fn_801A8538(model);
        fn_801A850C(model);
        lbl_802FF6E0 = 0;
    }
}

extern "C" void GXSetTevColor(int id, GXColor color);
extern "C" void GXSetTevKColor(int id, GXColor color);
extern "C" void fn_801969C8(void*);
extern "C" void fn_80193A1C(void*, u16, int);
extern "C" void fn_8003C7DC(void);
extern "C" void fn_801C5DA8(void*, void*, void*);

struct Mat_8004C7B0;
struct MatAnm_8004C7B0 {
    virtual void v0();
    virtual void calc(Mat_8004C7B0*);
};
struct TevBlock_8004C7B0 {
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
    virtual u16 getTexNo(u32);
};
struct Shape_8004C7B0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void simpleDrawCache();
};
struct Mat_8004C7B0 {
    virtual void calc(void*);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void loadSharedDL();
    Mat_8004C7B0* mNext;           // 0x04
    Shape_8004C7B0* mShape;        // 0x08
    u8 pad0c[0x20];                // 0x0c
    TevBlock_8004C7B0* mTevBlock;  // 0x2c
    u8 pad30[0x0c];                // 0x30
    MatAnm_8004C7B0* mMaterialAnm; // 0x3c

    inline MatAnm_8004C7B0* getMaterialAnm() const {
        if ((u32)mMaterialAnm < 0xC0000000) {
            return mMaterialAnm;
        } else {
            return nullptr;
        }
    }
};
struct Joint_8004C7B0 {
    u8 pad[0x58];
    Mat_8004C7B0* mpMesh;
};
struct ModelData_8004C7B0 {
    u8 pad00[0x28];
    Joint_8004C7B0** mpJointNode;  // 0x28
    u8 pad2c[0x40];
    void* mpTexture;               // 0x6c
};
struct ModelEntry_8004C7B0 {
    ModelData_8004C7B0* mModelData; // 0x00
    void* mBtk;                     // 0x04
    GXColor mColor;                 // 0x08
    GXColor mKColor;                // 0x0c

    inline void draw(void* mtx) {
        for (Mat_8004C7B0* mat = mModelData->mpJointNode[0]->mpMesh; mat != nullptr; mat = mat->mNext) {
            mat->loadSharedDL();
            fn_801969C8(mat->mShape);
            if (mat->getMaterialAnm() != nullptr) {
                mat->getMaterialAnm()->calc(mat);
            }
            mat->calc(mtx);
            fn_80193A1C(mModelData->mpTexture, mat->mTevBlock->getTexNo(0), 0);
            GXSetTevColor(1, mColor);
            GXSetTevKColor(0, mKColor);
            fn_8003C7DC();
            f32 outMtx[3][4];
            fn_801C5DA8(g_j3dSys, mtx, outMtx);
            GXLoadPosMtxImm(outMtx, 0);
            GXLoadNrmMtxImm(outMtx, 0);
            mat->mShape->simpleDrawCache();
        }
    }
};
#pragma use_lmw_stmw off
extern "C" void fn_8004C7B0(void* p, void* mtx) {
    if (p == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80246BD8, 0x451, &lbl_802FC1B0, lbl_80246C0C);
        OSPanic(lbl_80246BD8, 0x451, &lbl_802FC1B4);
    }
    ModelEntry_8004C7B0* entry = (ModelEntry_8004C7B0*)fn_8004C970(p);
    if (entry != nullptr) {
        entry->draw(mtx);
    }
}
#pragma use_lmw_stmw reset

extern "C" void* fn_8004C970(void* param_1) {
    extern void* lbl_802FF0A0;
    extern unsigned char lbl_802FF0A4;
    extern unsigned char lbl_80246BD8[];
    extern unsigned char lbl_80246C1C[];
    extern int lbl_802FC1B0;
    extern int lbl_802FC1B4;
    
    void* base = lbl_802FF0A0;
    if (base == 0 || param_1 == 0) {
        return 0;
    }
    
    unsigned int value = *(unsigned int*)((char*)param_1 + 0xc0);
    
    if (value == 0xffffffff) {
        return 0;
    }
    
    unsigned char max_val = lbl_802FF0A4;
    if (value >= (unsigned int)max_val) {
        void* tmp = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(tmp, (void*)lbl_80246BD8, 0x477, (void*)lbl_80246C1C, (void*)lbl_802FC1B0);
        fn_80007AB8((void*)lbl_80246BD8, 0x477, (void*)lbl_802FC1B4);
    }
    
    return (void*)((char*)base + value * 0xc4);
}

extern "C" int fn_8004CA1C(void* p) {
    extern char lbl_80246BC0[];
    extern char* lbl_802FF0A0;
    extern unsigned char lbl_802FF0A4;
    char* str = lbl_80246BC0;
    char* result;
    if (p == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x488, &lbl_802FC1B0, str + 0x4c);
        fn_80007AB8(str + 0x18, 0x488, &lbl_802FC1B4);
    }
    if (lbl_802FF0A0 != 0 && p != 0 && *(u32*)((char*)p + 0xc0) != 0xffffffff) {
        if (*(u32*)((char*)p + 0xc0) >= lbl_802FF0A4) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x477, &lbl_802FC1B0, str + 0x5c);
            fn_80007AB8(str + 0x18, 0x477, &lbl_802FC1B4);
        }
        result = lbl_802FF0A0 + *(u32*)((char*)p + 0xc0) * 0xc4;
    } else {
        result = 0;
    }
    return result != 0 ? *(unsigned char*)(result + 0xc0) : 0;
}

extern "C" void fn_8004CB14(void* param_1, void* param_2) {
    unsigned char byte = *(unsigned char*)((char*)param_1 + 4);
    fn_80130C64(param_2, byte, 0);
}

extern "C" void fn_8004CBF0(void);
extern "C" void* fn_8004CBB4(void* ptr, s16 param_2);
extern "C" void* fn_8004CB44(void* param_1) {
    extern unsigned char lbl_80247020[];
    extern unsigned char lbl_80246E48[];
    
    *(void**)param_1 = (void*)lbl_80247020;
    *(void**)param_1 = (void*)lbl_80246E48;
    fn_801E0DB8((void*)((char*)param_1 + 0x10), (void*)fn_8004CBF0, (void*)fn_8004CBB4, 0x14, 0x20);
    *(unsigned int*)((char*)param_1 + 4) = 0;
    *(unsigned short*)((char*)param_1 + 0xc) = 0;
    return param_1;
}

extern "C" void* fn_8004CBB4(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8004CBF0(void) {
}

extern "C" int fn_80130C44(u8*);
extern "C" u8* fn_80130754(u8*);
extern "C" int fn_801184E8(void*, void*, void*, f32);
extern u8 lbl_8029FD4C[];
#pragma use_lmw_stmw off
extern "C" void fn_8004CBF4(u8* p, u8* emitter) {
    struct Pos { f32 x, y, z; void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
    struct RGB { u8 r, g, b; void set(u8 x, u8 y, u8 z) { r = x; g = y; b = z; } };
    struct Entry { Pos pos; u8 color[8]; };
    int count = fn_80130C44(emitter);
    if (count <= 0) {
        *(s16*)(p + 0xc) = 0;
    } else {
        *(u32*)(emitter + 0xf4) &= ~1;
        Entry* e = (Entry*)(p + 0x10);
        while (*(s16*)(p + 0xc)) {
            Pos pos = e->pos;
            if (!fn_801184E8(lbl_8029FD4C, g_j3dSys, &pos, 200.0f)) {
                ((Pos*)(emitter + 0xa4))->set(e->pos.x, e->pos.y, e->pos.z);
                ((RGB*)(emitter + 0xb8))->set(e->color[0], e->color[1], e->color[2]);
                emitter[0xbb] = e->color[3];
                ((RGB*)(emitter + 0xbc))->set(e->color[4], e->color[5], e->color[6]);
                for (int i = 0; i < count; i++) {
                    u8* particle = fn_80130754(emitter);
                    if (!particle) break;
                    ((Pos*)(particle + 0x18))->set(e->pos.x, e->pos.y, e->pos.z);
                }
            }
            e++;
            --*(s16*)(p + 0xc);
        }
    }
    *(u32*)(emitter + 0xf4) |= 1;
}

extern "C" u8 fn_80130C54(void*);
extern "C" void fn_8004CD50(u8* p, u8* emitter) {
    if (!p[0xb]) return;
    struct Color { u8 r, g, b, a; };
    f32 mtx[3][4];
    Color color = { 0xa0, 0xa0, 0x80, 0xff };
    fn_801DAFF4();
    fn_801C5D48(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 0);
    GXInvalidateVtxCache();
    fn_801DA39C(0, 9, 1, 4, 0);
    fn_801DA39C(0, 10, 0, 4, 0);
    fn_801DA39C(0, 11, 1, 5, 0);
    fn_801DA39C(0, 13, 1, 4, 0);
    GXClearVtxDesc();
    fn_801D9F18(9, 1);
    fn_801D9F18(10, 1);
    fn_801D9F18(11, 1);
    fn_801D9F18(13, 1);
    switch (fn_80130C54(emitter)) {
    case 1:
        GXSetColorUpdate(0);
        GXSetAlphaUpdate(0);
        GXSetAlphaCompare(6, emitter[0xbb], 1, 6, emitter[0xbb]);
        GXSetZMode(1, 3, 1);
        GXSetZCompLoc(0);
        break;
    case 2:
        Color copy = color;
        fn_8004B29C(emitter, 0, (s32*)&copy);
        break;
    }
}

#pragma use_lmw_stmw reset
extern "C" void fn_8004CEC8(void* param_1, void* param_2, void* param_3) {
    extern float lbl_80300124;
    
    float arr1[3];
    arr1[0] = *(float*)((char*)param_3 + 0x18);
    arr1[1] = *(float*)((char*)param_3 + 0x1c);
    arr1[2] = *(float*)((char*)param_3 + 0x20);
    
    float arr2[3];
    float arr3[3];
    
    fn_8003C510(arr1, arr2, arr3);
    
    float scale = lbl_80300124 * arr1[0];
    
    cXyz_scale(param_2, arr2);
    
    *(float*)((char*)param_3 + 0x18) = arr1[0];
    *(float*)((char*)param_3 + 0x1c) = arr1[1];
    *(float*)((char*)param_3 + 0x20) = arr1[2];
}

extern "C" u32 fn_8000F6A8(u32, u32);
extern "C" void fn_8004D0B4(void);
extern u32 lbl_802FF0B4;
extern u32 lbl_802FF0B8;
extern void* g_dPa_control;
extern unsigned char lbl_80246C58[];
extern "C" void* fn_8004CFF0(void* param_1) {
    u8* p = (u8*)param_1;
    u32 r;

    fn_801E0DB8(p + 0x10, (void*)fn_8004CB44, (void*)fn_8004D0B4, 0x290, 0x19);
    r = fn_8000F6A8(0x100000, 0);
    lbl_802FF0B4 = r;
    if (r == 0) {
        void* tmp = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(tmp, lbl_80246BD8, 0x5fd, &lbl_802FC1B0, lbl_80246C58);
        fn_80007AB8(lbl_80246BD8, 0x5fd, &lbl_802FC1B4);
    }
    g_dPa_control = p;
    p[0xc] = 0xff;
    p[0xd] = 0;
    lbl_802FF0C0 = 0;
    p[0xe] = 0;
    lbl_802FF0B8 = 0;
    *(u32*)(p + 8) = 0;
    return param_1;
}

extern "C" void* fn_8015A9A8(u32, u32, s32);
extern "C" void* fn_801251B0(void*, void*, u32);
extern "C" void fn_80125248(u32, void*, void*);
extern "C" void* fn_8012FAF8(void*, s32, s32, u32, s32, s32);
extern "C" void fn_801300FC(void*, u32, s32);
extern void* lbl_802FEB2C;
extern "C" void fn_8004D130(u8* param_1, void* param_2) {
    extern char lbl_80246BC0[];
    char* str = lbl_80246BC0;
    void* p = fn_8015A9A8(0x14, lbl_802FF0B4, 0);
    if (p != nullptr) {
        p = fn_801251B0(p, param_2, lbl_802FF0B4);
    }
    lbl_802FF0B8 = (u32)p;
    if (p == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x639, &lbl_802FC1B0, str + 0xb8);
        OSPanic(str + 0x18, 0x639, &lbl_802FC1B4);
    }
    fn_80125248(lbl_802FF0B8, lbl_802FEB2C, str + 0xa4);
    void* q = fn_8015A9A8(0x30, lbl_802FF0B4, 0);
    if (q != nullptr) {
        q = fn_8012FAF8(q, 0x7d0, 0xc8, lbl_802FF0B4, 0x10, 8);
    }
    lbl_802FF0C0 = q;
    if (q == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x643, &lbl_802FC1B0, str + 0xcc);
        OSPanic(str + 0x18, 0x643, &lbl_802FC1B4);
    }
    fn_801300FC(lbl_802FF0C0, lbl_802FF0B8, 0);
    param_1[0xf] = param_1[0xe];
}

extern "C" void fn_8004D270(void) {
    fn_8012FDE0(lbl_802FF0C0);
    fn_8004D298();
}

extern "C" void fn_8004D298(void) {}

extern "C" void fn_8004D29C(void* param_1, void* param_2, void* param_3) {
    if (lbl_802FF0C0 != nullptr) {
        fn_80192688(g_j3dSys);
        fn_8012FE90(lbl_802FF0C0, param_2, param_3);
        fn_801DEE3C(0);
        fn_801DE24C(0);
    }
}

extern "C" u8* fn_8012FCFC(void*, void*, u16, u8, u8, void*, void*);
#pragma use_lmw_stmw off
extern "C" u8* dPa_control_set(void* control, u8 groupId, u16 userId, const f32* pos, const s16* angle, const f32* scale, u8 alpha,
                               void* callBack, const u8* pPrm, const u8* pEnv, const f32* scale2D) {
    struct Vec3 {
        f32 x, y, z;
        Vec3(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    };
    struct Vec2 {
        f32 x, y;
        void set(f32 a, f32 b) { x = a; y = b; }
    };
    struct RGB {
        u8 r, g, b;
        void set(u8 a, u8 c, u8 d) { r = a; g = c; b = d; }
    };
    struct CallBack {
        virtual ~CallBack();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void setup(u8*, const f32*, const s16*);
    };
    Vec3 local_pos(pos[0], pos[1], pos[2]);
    u8* em = fn_8012FCFC(lbl_802FF0C0, &local_pos, userId, groupId, 0, nullptr, nullptr);
    if (em == nullptr) {
        return nullptr;
    }
    if (angle != nullptr) {
        fn_80132450(angle[0], angle[1], angle[2], em + 0x68);
    }
    if (scale != nullptr) {
        f32 sx = scale[0];
        f32 sy = scale[1];
        f32 sz = scale[2];
        *(f32*)(em + 0x98) = sx;
        *(f32*)(em + 0x9c) = sy;
        *(f32*)(em + 0xa0) = sz;
        *(f32*)(em + 0xb0) = sx;
        *(f32*)(em + 0xb4) = sy;
    }
    em[0xbb] = alpha;
    if (callBack != nullptr) {
        *(void**)(em + 0xec) = callBack;
        ((CallBack*)callBack)->setup(em, pos, angle);
    }
    if (pPrm != nullptr) {
        ((RGB*)(em + 0xb8))->set(pPrm[0], pPrm[1], pPrm[2]);
    }
    if (pEnv != nullptr) {
        ((RGB*)(em + 0xbc))->set(pEnv[0], pEnv[1], pEnv[2]);
    }
    if (scale2D != nullptr) {
        ((Vec2*)(em + 0xb0))->set(scale2D[0], scale2D[1]);
    }
    return em;
}
#pragma use_lmw_stmw reset

extern "C" void fn_8004D468(void) {
    fn_801DE3E0(0, 7, 7, 7, 1);
}

extern "C" void fn_8004D49C(void* param_1, u8* param_2) {
    u32 local_c;
    s16 local_8;
    u32 uVar2;
    s16 uVar1;
    local_c = *(u32*)(param_2 + 0xc0) >> 16;
    uVar2 = (u8)*(u32*)(param_2 + 0xc0);
    uVar1 = (*(u32*)(param_2 + 0xc0) >> 8) & 0xff;
    if ((u32)fn_8004DCDC(&local_c) == 0) {
        local_8 = param_2[0xbb];
        if (fn_801167D0(&local_8, uVar2, uVar1) != 0) {
            *(u32*)(param_2 + 0xec) = 0;
        }
        param_2[0xbb] = local_8;
    }
    *(u32*)(param_2 + 0xc0) = (s16)uVar2 | (local_c << 16 | (s16)uVar1 << 8);
}

extern char lbl_80246D84[];
extern "C" void* fn_8004D550(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_80246D84;
        if (param_1 != nullptr) {
            param_1[0] = (void*)lbl_80247000;
            fn_801303BC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004D5C0(void) {}

extern "C" void fn_8004D5C4(void) {}

extern "C" void fn_8004D5C8(void) {}

extern "C" void fn_8004D5CC(void) {}

extern char lbl_80246DC4[];
extern "C" void* fn_8004D5D0(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80246DC4;
        fn_801303BC(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004D630(void) {}

extern "C" void fn_80130CB8(void*, int);
extern char lbl_80246E14[];
extern "C" void* fn_8004D634(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80246E14;
        fn_80130CB8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004D694(void) {}

extern char lbl_80246E90[];
extern "C" void* fn_8004D698(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_80246E90;
        if (param_1 != nullptr) {
            param_1[0] = (void*)lbl_80247000;
            fn_801303BC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004D708(void) {
}

extern char lbl_80246ED8[];
extern "C" void* fn_8004D70C(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_80246ED8;
        if (param_1 != nullptr) {
            param_1[0] = (void*)lbl_80247000;
            fn_801303BC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_801AFE98(void*, void*);
extern "C" void GXSetTevColorOp(int , int , int , int , int , int);
extern "C" void GXSetTevAlphaOp(int , int , int , int , int , int);
extern "C" void GXEnableTexOffsets(int , int , int);
extern "C" void GXSetCullMode(int value);
extern "C" void GXSetCoPlanar(int value);
extern "C" void GXClearVtxDesc();
extern "C" void fn_801D9F18(int , int);
extern "C" void fn_801DA39C(int , int , int , int , int);
extern "C" void GXSetCurrentMtx(int value);
extern "C" void GXSetChanCtrl(int , int , int , int , int , int , int);
extern "C" void GXSetNumChans(int value);
extern "C" void fn_8004D77C(void*, void* p) {
    extern char lbl_80246BC0[];
    extern char* lbl_802FF0A0;
    extern unsigned char lbl_802FF0A4;
    char* str = lbl_80246BC0;
    char* result;
    if (p == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x462, &lbl_802FC1B0, str + 0x4c);
        OSPanic(str + 0x18, 0x462, &lbl_802FC1B4);
    }
    if (lbl_802FF0A0 != 0 && p != 0 && *(u32*)((char*)p + 0xc0) != 0xffffffff) {
        if (*(u32*)((char*)p + 0xc0) >= lbl_802FF0A4) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x477, &lbl_802FC1B0, str + 0x5c);
            OSPanic(str + 0x18, 0x477, &lbl_802FC1B4);
        }
        result = lbl_802FF0A0 + *(u32*)((char*)p + 0xc0) * 0xc4;
    } else {
        result = 0;
    }
    if (!result) return;
    if (*(void**)(result + 4)) {
        fn_801AFE98(*(char**)result + 0x58, *(void**)(result + 4));
    }
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXEnableTexOffsets(0, 1, 1);
    GXEnableTexOffsets(1, 1, 1);
    GXEnableTexOffsets(2, 1, 1);
    GXSetCullMode(0);
    GXSetCoPlanar(0);
    GXClearVtxDesc();
    fn_801D9F18(9, 2);
    fn_801D9F18(0xD, 2);
    fn_801DA39C(0, 9, 1, 1, 0);
    fn_801DA39C(0, 0xD, 1, 1, 0);
    fn_801DA39C(1, 9, 1, 4, 0);
    fn_801DA39C(1, 0xD, 1, 4, 0);
    GXSetCurrentMtx(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetNumChans(0);
}

extern "C" void fn_80130CB8(void*, int);
extern char lbl_80246F18[];
extern "C" void* fn_8004D9C4(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80246F18;
        fn_80130CB8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8004DA24(void) {}

extern char lbl_80246F4C[];
extern "C" void* fn_8004DA28(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80246F4C;
        fn_80130CB8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_8004DA88(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80246FB8;
        (*(void (**)(void*))(*(u32*)param_1 + 0x20))(param_1);
        if (param_1 != nullptr) {
            *(void**)param_1 = (void*)lbl_80246FDC;
            *(void**)param_1 = (void*)lbl_80247000;
            fn_801303BC(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void GXSetTevColorOp(int, int, int, int, int, int);
extern "C" void GXSetTevAlphaOp(int, int, int, int, int, int);
extern "C" void GXEnableTexOffsets(int, int, int);
extern "C" void GXSetCullMode(int);
extern "C" void GXSetCoPlanar(int);
extern "C" void GXClearVtxDesc(void);
extern "C" void fn_801D9F18(int, int);
extern "C" void fn_801DA39C(int, int, int, int, int);
extern "C" void GXSetCurrentMtx(int);
extern "C" void GXSetChanCtrl(int, int, int, int, int, int, int);
extern "C" void GXSetNumChans(int);
extern "C" void fn_8004DB20(void) {
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXEnableTexOffsets(0, 1, 1);
    GXEnableTexOffsets(1, 1, 1);
    GXEnableTexOffsets(2, 1, 1);
    GXSetCullMode(0);
    GXSetCoPlanar(0);
    GXClearVtxDesc();
    fn_801D9F18(9, 2);
    fn_801D9F18(0xD, 2);
    fn_801DA39C(0, 9, 1, 1, 0);
    fn_801DA39C(0, 0xD, 1, 1, 0);
    fn_801DA39C(1, 9, 1, 4, 0);
    fn_801DA39C(1, 0xD, 1, 4, 0);
    GXSetCurrentMtx(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetNumChans(0);
}

extern void* lbl_80222428[];
extern void* lbl_80247088[];
extern "C" void* fn_8004DC80(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80247088;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80222428;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_8004DCDC(u32* p) {
    if (*p != 0) {
        *p = *p - 1;
    }
    return *p;
}

