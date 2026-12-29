#include "types.h"
#include "JSystem/J3D/J3DPE.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8008be14-0x8008db20 (36 functions). split_file divides it into the game's real files.

#include "Navi/d_naviMap.h"

struct cXyz {
    f32 x, y, z;
    cXyz() {}
    cXyz(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    cXyz(const cXyz& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    ~cXyz() {}
};

// The map is 1536 units wide and 120 wide in the world, with its middle at 0.
inline f32 naviMap_toWorldX(f32 x) { return 120.0f * x / 1536.0f - 60.0f; }
inline f32 naviMap_toWorldY(f32 y) { return 60.0f + 120.0f * -y / 1536.0f; }

extern char lbl_802C5408[];
inline f32 naviMap_scaleY(s16 y) { return y * *(f32*)(lbl_802C5408 + 0x24); }

struct NaviMapPoint {
    s16 x, y;
    NaviMapPoint(s16 ax, s16 ay) {
        x = ax;
        y = ay;
    }
    NaviMapPoint(const NaviMapPoint& o) {
        x = o.x;
        y = o.y;
    }
};

// Where a target is on the map.
inline s16 naviTarget_getX(const NaviPlayInfo* info, s32 slot) { return info->targets[slot % NAVI_TARGET_NUM].nextX; }
inline s16 naviTarget_getY(const NaviPlayInfo* info, s32 slot) { return info->targets[slot % NAVI_TARGET_NUM].nextY; }
inline s16 naviTarget_getMapX(const NaviPlayInfo* info, s32 slot) { return info->targets[slot % NAVI_TARGET_NUM].x; }
inline s16 naviTarget_getMapY(const NaviPlayInfo* info, s32 slot) { return info->targets[slot % NAVI_TARGET_NUM].y; }

extern void* lbl_80284C98[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" int fn_8008BE64(u8* p);
extern char lbl_802BB0FC[];
extern char lbl_801FDAC8[];
extern f32 lbl_802C53E4[];
extern void* lbl_8024751C[];
extern "C" void fn_8008BE14(void* p);
extern "C" void fn_80041268(void* a, void* b, s32 n);
extern "C" void mDoExt_btkAnm_entry(void* self, void* arg, f32 value);
extern "C" void fn_8000EBB8(void* a);
extern s16 lbl_802FF04C[3];
extern char lbl_802B7CA0[];
extern char lbl_80284B68[];
extern char lbl_802FCEF8[8];
extern char lbl_802FCF00[4];
extern char lbl_802FCF04[8];
extern "C" void* fn_800638A4(const char* name, s32 a, void* b, s32 c);
extern "C" void* fn_80011CF4(void* res, s32 a, u32 flags);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, const char* b, s32 c, const char* d, ...);
extern "C" void fn_80007AB8(const char* file, s32 line, const char* msg, ...);
struct Arg_8008CF88 { u32 a, b, c; };
extern const Arg_8008CF88 lbl_80284BCC;
extern const Arg_8008CF88 lbl_80284BD8;
extern u32 g_naviRuleFlags;
extern s32 lbl_802FEDE4;
extern Arg_8008CF88 lbl_802026C0;
extern f32 lbl_80300A7C;
extern f32 lbl_802FF1E8;
extern s32 lbl_802FF1EC;
extern "C" int fn_80020EA4(void* p, void* q);
extern "C" int fn_800175B8(void* p);
extern "C" void fn_80011688(void);
extern "C" void fn_8000CEC4(void);
extern "C" void fn_801E0DB8(void* self, void* a, void* b, s32 size, s32 count);
extern "C" int fn_800183AC(void* p, void* f, s32 n);
extern "C" int fn_8008C6E0(void* p);
struct StateObj_8008CF88;
typedef BOOL (StateObj_8008CF88::*StateFunc_8008CF88)(int);
struct StateObj_8008CF88 {
    u8 pad[0x2e0];
    s8 m_state;
    u8 pad2[3];
    StateFunc_8008CF88 m_func;
    u8 pad3[0xc];
    s32 m_unk2fc[4];
    f32 m_unk30c[2];
};
extern "C" s32 fn_801E10A0(void*);
extern "C" s32 fn_801E1070(void*);
extern "C" void fn_801E10DC(void*, void*);
extern "C" BOOL fn_8008CF88(void* self, Arg_8008CF88* arg, s32 n);
extern char lbl_802C5408[];
extern char lbl_801FDA98[];
extern s16 lbl_802FF1E0[3];
struct Vec3_8008C994 { f32 x, y, z; };
struct StateObj_8008C284;
typedef BOOL (StateObj_8008C284::*StateFunc_8008C284)(int);
struct StateObj_8008C284 {
    u8 pad[0x128];
    Vec3_8008C994 pos;
    u8 pad134[8];
    s16 shapeAngle[3];
    Vec3_8008C994 scale;
    u8 pad150[0xfc];
    u8* models[2];
    u8 anm[12];
    s8 step;
    StateFunc_8008C284 stateFunc;
};
extern StateFunc_8008C284 lbl_80284A90;
extern char g_mDoMtx_stack_now[];
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" void fn_801C5D74(void*, void*);
extern "C" void fn_8000C8A4(void*, s16, s16, s16);
extern u8 lbl_802FCEC8;
extern void* lbl_8027F6DC[];
extern void* lbl_8027FB70[];
extern u8 lbl_802BF814[];
extern f32 lbl_80300A70;
extern "C" void fn_8008CEDC(char* p);
extern "C" void fn_8008D058(StateObj_8008CF88* self, s32 param);
extern "C" void fn_8008D160(StateObj_8008CF88* self, s32 param);
struct VObj_8008C40C {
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
    virtual void* v24(s32);
};
extern "C" void fn_8008BE14(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_8024751C;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
}

extern "C" int fn_8008BE44(u8* p) {
    return fn_8008BE64(p);
}

extern char lbl_80284A20[];
extern char lbl_802FCED0;
extern char lbl_802FCED4;
extern char lbl_802FCEDC;
extern f32 lbl_80300A6C;
extern "C" int fn_8000DE00(void*, void*, void*, int, int, int, int, f32);
extern "C" int fn_8008BE64(u8* p) {
    char* str = lbl_80284A20;
    char* ctrl = lbl_802B7CA0 + 0x2200;
    void* res = fn_800638A4((char*)&lbl_802FCEC8, 4, ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 179, &lbl_802FCED0, str + 40);
        fn_80007AB8(str + 0x18, 179, &lbl_802FCED4);
    }
    *(void**)(p + 0x24c) = fn_80011CF4(res, 0, 0x11020203);
    if (!*(void**)(p + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 183, &lbl_802FCED0, str + 60);
        fn_80007AB8(str + 0x18, 183, &lbl_802FCED4);
    }
    void* data = fn_800638A4((char*)&lbl_802FCEC8, 5, ctrl, 0x40);
    if (!data) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 187, &lbl_802FCED0, str + 40);
        fn_80007AB8(str + 0x18, 187, &lbl_802FCED4);
    }
    *(void**)(p + 0x250) = fn_80011CF4(data, 0, 0x11020203);
    if (!*(void**)(p + 0x250)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 191, &lbl_802FCED0, str + 80);
        fn_80007AB8(str + 0x18, 191, &lbl_802FCED4);
    }
    void* anm = fn_800638A4((char*)&lbl_802FCEC8, 8, ctrl, 0x40);
    if (!anm) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 195, &lbl_802FCED0, str + 100);
        fn_80007AB8(str + 0x18, 195, &lbl_802FCED4);
    }
    if (!fn_8000DE00(p + 0x254, (u8*)data + 0x58, anm, 1, 2, 0, -1, lbl_80300A6C)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 197, &lbl_802FCED0, &lbl_802FCEDC);
        fn_80007AB8(str + 0x18, 197, &lbl_802FCED4);
    }
    return 1;
}

extern "C" BOOL fn_8008C0A4(char* p) {
    if (p[0x260] == 0) {
        p[0x260]++;
    }
    return TRUE;
}

extern "C" int fn_8008C0C0(u8* p) {
    int phase = fn_80020EA4(p + 0x244, &lbl_802FCEC8);
    if (phase == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                *(void**)(p + 0x254) = lbl_8027F6DC;
                *(u32*)(p + 0x258) = 0;
                *(void**)(p + 0x254) = lbl_8027FB70;
                *(u32*)(p + 0x25c) = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_8008BE44, 0xe4e0)) {
            *(s16*)(p + 0x13e) = -0x8000;
            *(f32*)(p + 0x12c) = lbl_80300A70;
            u8* model = *(u8**)(p + 0x24c);
            *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
            *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
            *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
            model = *(u8**)(p + 0x250);
            *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
            *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
            *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
            fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
            fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
            fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
            fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x250) + 0x24);
            *(f32*)(lbl_802BF814 + 0x3c4) = *(f32*)(p + 0x100);
            *(f32*)(lbl_802BF814 + 0x3c8) = *(f32*)(p + 0x104);
            *(f32*)(lbl_802BF814 + 0x3cc) = *(f32*)(p + 0x108);
            *(f32*)(lbl_802BF814 + 0x3d0) = *(f32*)(p + 0x144);
            *(f32*)(lbl_802BF814 + 0x3d4) = *(f32*)(p + 0x148);
            *(f32*)(lbl_802BF814 + 0x3d8) = *(f32*)(p + 0x14c);
            return 4;
        }
        return 5;
    }
    return phase;
}

extern u8 lbl_802FCEC8;
extern "C" void fn_800636F4(void*, void*, s32);
extern char lbl_802B7CA0[];
extern char g_j3dSys[];
extern "C" int fn_8008C24C(void)
{
    fn_800636F4(&lbl_802FCEC8, lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern "C" void fn_8000D6F4(void*);
extern "C" void fn_8000C8A4(void*,s16,s16,s16);
extern "C" BOOL fn_8008C284(u8* p) {
    StateObj_8008C284* self = (StateObj_8008C284*)p;
    fn_8000D6F4(&self->anm[0]);
    StateFunc_8008C284* stateFunc = &self->stateFunc;
    if (!*stateFunc) {
        StateFunc_8008C284 newFunc = lbl_80284A90;
        if (*stateFunc != newFunc) {
            if (*stateFunc) {
                self->step = -1;
                (self->**stateFunc)(0);
            }
            *stateFunc = newFunc;
            self->step = 0;
            (self->**stateFunc)(0);
        }
    }
    (self->**stateFunc)(0);
    *(Vec3_8008C994*)(self->models[0] + 0x18) = self->scale;
    *(Vec3_8008C994*)(self->models[1] + 0x18) = self->scale;
    fn_801C61AC(g_mDoMtx_stack_now, self->pos.x, self->pos.y, self->pos.z);
    fn_8000C8A4(g_mDoMtx_stack_now, self->shapeAngle[0], self->shapeAngle[1], self->shapeAngle[2]);
    fn_801C5D74(g_mDoMtx_stack_now, self->models[0] + 0x24);
    fn_801C5D74(g_mDoMtx_stack_now, self->models[1] + 0x24);
    return TRUE;
}

extern "C" int fn_8008C40C(char* p) {
    char* m = p + 0x180;
    fn_80041268(*(void**)(p + 0x24c), m, 5);
    fn_8000EBB8(*(void**)(p + 0x24c));
    fn_80041268(*(void**)(p + 0x250), m, 2);
    char* c = *(char**)(*(char**)(*(char**)(p + 0x250) + 4) + 0x60);
    VObj_8008C40C* e = *(VObj_8008C40C**)(*(char**)c + 0x2c);
    s16* dst = (s16*)e->v24(0);
    dst[0] = lbl_802FF04C[0];
    dst[1] = lbl_802FF04C[1];
    dst[2] = lbl_802FF04C[2];
    mDoExt_btkAnm_entry(p + 0x254, *(char**)(*(char**)(p + 0x250) + 4) + 0x58, *(f32*)(*(char**)(p + 0x258) + 0x10));
    fn_8000EBB8(*(void**)(p + 0x250));
    return 1;
}

extern "C" BOOL fn_8008C4D4(void);
extern "C" BOOL fn_8008C4D4(void)
{
    return TRUE;
}

extern "C" s32 fn_8008C5F4(u8* self);
extern "C" void fn_8008C4DC(u8* self) {
    fn_8008C5F4(self);
}

#pragma dont_inline on
extern "C" int fn_8008C4FC(u8* p) {
    int r = fn_80020EA4(p + 0x244, lbl_802FCEF8);
    if (r == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                fn_801E0DB8(p + 0x250, (void*)fn_80011688, (void*)fn_8000CEC4, 0xc, 9);
                Arg_8008CF88 a = lbl_802026C0;
                *(Arg_8008CF88*)(p + 0x2e4) = a;
                *(Arg_8008CF88*)(p + 0x2f0) = a;
                lbl_802FF1E8 = lbl_80300A7C;
                lbl_802FF1EC = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_8008C4DC, 0x6830)) {
            return fn_8008C6E0(p);
        }
        return 5;
    }
    return r;
}
#pragma dont_inline reset

extern "C" s32 fn_8008C5F4(u8* self) {
    char* str = lbl_80284B68;
    void* res = fn_800638A4(lbl_802FCEF8, 10, lbl_802B7CA0 + 0x2200, 0x40);
    if (res == NULL) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x15b, lbl_802FCF00, str + 0x28);
        fn_80007AB8(str + 0x18, 0x15b, lbl_802FCF04);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0, 0x11000022);
    if (*(void**)(self + 0x24c) == NULL) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0x161, lbl_802FCF00, str + 0x38);
        fn_80007AB8(str + 0x18, 0x161, lbl_802FCF04);
    }
    return 1;
}

extern char lbl_802C53C0[];
extern char lbl_802FCF0C[8];
extern char g_mDoHIO_root[];
extern f32 lbl_80300A78, lbl_80300A84, lbl_80300A88;
extern u32 g_naviRuleFlags, lbl_802FF1F0;
extern "C" int fn_801E41AC(char*, const char*, ...);
extern "C" int fn_80119414(void*, const char*);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" s8 mDoHIO_createChild(void*, const char*, void*);
extern char lbl_802FCF0C[8];
#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" int fn_8008C6E0(void* self) {
    char* base = lbl_802C53C0;
    char* str = lbl_80284B68;
    
    lbl_802FF1EC = *(s32*)(lbl_802BB0FC + 0x424);
    char* data = *(char**)(*(char**)(((char*)self) + 0x24c) + 4);
    char* index = (char*)self;
    char* pos = (char*)self;
    char* table = *(char**)(data + 0x6c);
    ResTIMG* src = *(ResTIMG**)(lbl_802B7CA0 + 0x21dc);
    ResTIMG*& tex = *(ResTIMG**)(table + 4);
    *tex = *src;
    tex->mImageDataOffset = (u32)src + tex->mImageDataOffset - (u32)tex;
    tex->mPaletteOffset = (u32)src + tex->mPaletteOffset - (u32)tex;
    for (int i = 0; i < 9; i++, index += 4, pos += 12) {
        char name[16];
        fn_801E41AC(name, lbl_802FCF0C, i);
        s32& idx = *(s32*)(index + 0x2bc);
        idx = fn_80119414(*(void**)(data + 0x54), name);
        if (idx < 0) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 378, lbl_802FCF00, str + 0x44);
            OSPanic(str + 0x18, 378, lbl_802FCF04);
        }
        char* joint = (*(char***)(data + 0x28))[(u16)idx];
        *(Vec3_8008C994*)(pos + 0x250) = *(Vec3_8008C994*)(joint + 0x2c);
    }
    Vec3_8008C994* a = (Vec3_8008C994*)(base + 0xc);
    Vec3_8008C994* b = (Vec3_8008C994*)(base + 0x24);
    f32 scale, z, y, x;
    x = lbl_80300A78;
    y = lbl_80300A84;
    z = lbl_80300A88;
    *(f32*)(base + 0xc) = x;
    a->y = y;
    a->z = z;
    *(f32*)(base + 0x24) = x;
    b->y = y;
    b->z = z;
    lbl_802FF1E0[0] = 0;
    lbl_802FF1E0[1] = 0;
    lbl_802FF1E0[2] = 0;
    scale = lbl_80300A7C;
    *(f32*)((char*)self + 0x144) = scale;
    *(f32*)((char*)self + 0x148) = scale;
    *(f32*)((char*)self + 0x14c) = scale;
    *(Arg_8008CF88*)(((char*)self) + 0x2e4) = lbl_802026C0;
    *(f32*)(base + 0x48 + 0xc) = x;
    fn_8008CEDC(((char*)self));
    char* hio = base + 0x48;
    if (hio[4] < 0) hio[4] = mDoHIO_createChild(g_mDoHIO_root + 4, str + 0x58, hio);
    (*(int*)(base + 0x48 + 8))++;
    lbl_802FF1F0 = 0;
    return 4;
}
#pragma pop

extern "C" s32 fn_8008C994(u8* p) {
    s32 flag = 1;
    fn_8008D058((StateObj_8008CF88*)p, 0);
    fn_8008D160((StateObj_8008CF88*)p, 0);
    s32 idx = *(s32*)(lbl_802BB0FC + 0x424);
    Vec3_8008C994* hioPos = (Vec3_8008C994*)(lbl_802C5408 + 0xc);
    Vec3_8008C994* posTbl = (Vec3_8008C994*)lbl_801FDA98;
    lbl_802C53E4[0] = hioPos->x + posTbl[idx].x;
    lbl_802C53E4[1] = hioPos->y + posTbl[idx].y;
    lbl_802C53E4[2] = hioPos->z + posTbl[idx].z;
    if (*(u8*)(lbl_802C5408 + 0x36) == 0) {
        flag = 0;
    }
    if (*(u8*)(lbl_802C5408 + 0x37) == 1) {
        flag = 0;
    }
    if ((g_naviRuleFlags & 1) && lbl_802FEDE4 == 1) {
        flag = 0;
    }
    if (flag != 0) {
        lbl_802FF1E0[0] = *(s16*)(lbl_802C5408 + 0x28);
        lbl_802FF1E0[1] = *(s16*)(lbl_802C5408 + 0x2a);
        lbl_802FF1E0[2] = *(s16*)(lbl_802C5408 + 0x2c);
    }
    if (*(s32*)(lbl_802BB0FC + 0x44) < 0xe) {
        Vec3_8008C994* hioScale = (Vec3_8008C994*)(lbl_802C5408 + 0x18);
        Vec3_8008C994* scaleTbl = (Vec3_8008C994*)lbl_801FDAC8;
        f32 sx = lbl_802FF1E8 * (hioScale->x * scaleTbl[idx].x);
        f32 sz = hioScale->z * scaleTbl[idx].z;
        f32 sy = lbl_802FF1E8 * (hioScale->y * scaleTbl[idx].y);
        *(f32*)(p + 0x144) = sx;
        *(f32*)(p + 0x148) = sy;
        *(f32*)(p + 0x14c) = sz;
    }
    fn_8008CEDC((char*)p);
    return 1;
}

extern "C" s32 fn_8008CB14(u8* self) {
    if (*(s8*)(self + 0x2e0) == 0) {
        (*(s8*)(self + 0x2e0))++;
    } else if (*(s8*)(self + 0x2e0) != -1) {
        if (*(s32*)(lbl_802BB0FC + 0x44) >= 0xe) {
            Arg_8008CF88 a = lbl_80284BCC;
            fn_8008CF88((StateObj_8008CF88*)self, &a, 0);
        } else if (g_naviRuleFlags & 1) {
            switch (lbl_802FEDE4) {
            case 1: {
                Arg_8008CF88 b = lbl_80284BD8;
                fn_8008CF88((StateObj_8008CF88*)self, &b, 0);
                break;
            }
            }
        }
    }
    return 1;
}

extern const Arg_8008CF88 lbl_80284BF0;
extern const Arg_8008CF88 lbl_80284BFC;
extern s32 lbl_802FEDEC;
extern u32 lbl_802FF1F0, g_naviRuleFlags;
extern "C" void fn_8002F358(int, int);
extern "C" BOOL fn_8008CBE4(u8* p) {
    s8& state = *(s8*)(p + 0x2e0);
    s32& mode = *(s32*)(p + 0x300);
    if (state == 0) {
        mode = lbl_802FEDEC;
        if (mode == 1) state = 2;
        else state = 1;
        fn_8002F358(0x94, 0);
        lbl_802FF1F0 |= 1;
    } else if (state == -1) {
        lbl_802FF1F0 &= ~1;
        lbl_802C5408[0x37] = 0;
    } else {
        switch (state) {
        case 1:
            if ((u16)(lbl_802FF1E0[1] += *(s16*)(lbl_802C5408 + 0x30)) >= 0x8000) {
                lbl_802FF1E0[1] = -0x8000;
                if (mode == 0) {
                    lbl_802FF1F0 &= ~1;
                    state = 3;
                } else state = 2;
            }
            break;
        case 2:
            if ((u16)(lbl_802FF1E0[0] += *(s16*)(lbl_802C5408 + 0x30)) >= 0x8000) {
                lbl_802FF1E0[0] = -0x8000;
                lbl_802FF1F0 &= ~1;
                state = 3;
            }
            break;
        case 3: {
            BOOL ready = FALSE;
            if (!(g_naviRuleFlags & 1)) ready = TRUE;
            if (ready) {
                if (mode == 0) state = 5;
                else state = 4;
                fn_8002F358(0x93, 0);
                lbl_802FF1F0 |= 1;
            }
            break;
        }
        case 4:
            if ((lbl_802FF1E0[0] -= *(s16*)(lbl_802C5408 + 0x30)) <= 0) {
                lbl_802FF1E0[0] = 0;
                if (mode == 1) {
                    Arg_8008CF88 arg = lbl_80284BF0;
                    fn_8008CF88(p, &arg, 0);
                } else state = 5;
            }
            break;
        case 5:
        default:
            if ((lbl_802FF1E0[1] -= *(s16*)(lbl_802C5408 + 0x30)) <= 0) {
                lbl_802FF1E0[1] = 0;
                Arg_8008CF88 arg = lbl_80284BFC;
                fn_8008CF88(p, &arg, 0);
            }
            break;
        }
    }
    return TRUE;
}

extern f32 lbl_80300A8C;
extern f32 lbl_80300A90;
extern char lbl_802C5408[];
extern "C" void fn_80017FCC(void);
extern "C" BOOL fn_8008CE70(char* p) {
    if (p[0x2e0] == 0) {
        p[0x2e0]++;
    } else if (p[0x2e0] != -1) {
        f32* f = (f32*)lbl_802C5408;
        f[3] -= lbl_80300A8C;
        if (f[3] < lbl_80300A90) {
            fn_80017FCC();
        }
    }
    return TRUE;
}

extern char g_mDoMtx_stack_now[];
extern f32 lbl_802C53CC[];
extern s16 lbl_802FF1E0[];
extern "C" void fn_801C61AC(void* p, f32 x, f32 y, f32 z);
extern "C" void fn_8000CB28(void* p, s32 n);
extern "C" void fn_8000CA54(void* p, s32 n);
extern "C" void fn_8000CBFC(void* p, s32 n);
extern "C" void fn_801C5D74(void* p, void* q);
extern s16 lbl_802FF1E0[3];
extern "C" void fn_8008CEDC(char* p) {
    char* sub = *(char**)(p + 0x24c);
    *(f32*)(sub + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(sub + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(sub + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, lbl_802C53CC[0], lbl_802C53CC[1], lbl_802C53CC[2]);
    fn_8000CB28(g_mDoMtx_stack_now, lbl_802FF1E0[1]);
    fn_8000CA54(g_mDoMtx_stack_now, lbl_802FF1E0[0]);
    fn_8000CBFC(g_mDoMtx_stack_now, lbl_802FF1E0[2]);
    fn_801C5D74(g_mDoMtx_stack_now, *(char**)(p + 0x24c) + 0x24);
}

extern "C" BOOL fn_8008CF88(void* self, Arg_8008CF88* arg, s32 n) {
    StateObj_8008CF88* obj = (StateObj_8008CF88*)self;
    if (fn_801E10A0(&obj->m_func) != 0) {
        if (fn_801E1070(&obj->m_func) != 0) {
            obj->m_state = -1;
            (obj->*obj->m_func)(n);
        }
        obj->m_func = *(StateFunc_8008CF88*)arg;
        obj->m_state = 0;
        obj->m_unk2fc[0] = 0;
        obj->m_unk2fc[1] = 0;
        obj->m_unk2fc[2] = 0;
        obj->m_unk2fc[3] = 0;
        obj->m_unk30c[0] = 0.0f;
        obj->m_unk30c[1] = 0.0f;
        (obj->*obj->m_func)(n);
    }
    return TRUE;
}

extern StateFunc_8008CF88 lbl_80284C08;
extern f32 lbl_80300A78;
extern "C" void fn_8008D058(StateObj_8008CF88* self, s32 param) {
    if (!self->m_func) {
        StateFunc_8008CF88 f = lbl_80284C08;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_state = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_state = 0;
            self->m_unk2fc[0] = 0;
            self->m_unk2fc[1] = 0;
            self->m_unk2fc[2] = 0;
            self->m_unk2fc[3] = 0;
            self->m_unk30c[0] = lbl_80300A78;
            self->m_unk30c[1] = lbl_80300A78;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(param);
}

extern StateFunc_8008CF88 lbl_80284C14;
extern "C" void fn_8008D160(StateObj_8008CF88* self, s32 param) {
    if (!*(StateFunc_8008CF88*)self->pad3) {
        StateFunc_8008CF88 f = lbl_80284C14;
        if (*(StateFunc_8008CF88*)self->pad3 != f) {
            if (*(StateFunc_8008CF88*)self->pad3) {
                *((s8*)self + 0x2e1) = -1;
                (self->*(*(StateFunc_8008CF88*)self->pad3))(0);
            }
            *(StateFunc_8008CF88*)self->pad3 = f;
            *((s8*)self + 0x2e1) = 0;
            ((s16*)((u8*)self + 0x314))[0] = 0;
            ((s16*)((u8*)self + 0x314))[1] = 0;
            ((s16*)((u8*)self + 0x314))[2] = 0;
            ((s16*)((u8*)self + 0x314))[3] = 0;
            ((f32*)((u8*)self + 0x31c))[0] = 0.0f;
            ((f32*)((u8*)self + 0x31c))[1] = 0.0f;
            (self->*(*(StateFunc_8008CF88*)self->pad3))(0);
        }
    }
    (self->*(*(StateFunc_8008CF88*)self->pad3))(param);
}

extern u32 lbl_802FF1F0;
extern u8 g_NaviCameraStatus;
extern "C" void fn_8002FF80(f32*, int, f32);
extern "C" BOOL fn_8008D268(u8* p) {
    s8& state = *(s8*)(p + 0x2e1);
    f32& step = *(f32*)(p + 0x31c);
    if (state == 0) {
        lbl_802FF1EC = *(s32*)(lbl_802BB0FC + 0x424);
        state++;
    } else if (state == -1) {
        lbl_802FF1F0 &= ~2;
    } else {
        Vec3_8008C994* hioPos = (Vec3_8008C994*)(lbl_802C5408 + 0xc);
        Vec3_8008C994* posTbl = (Vec3_8008C994*)lbl_801FDA98;
        lbl_802C53CC[0] = hioPos->x + posTbl[lbl_802FF1EC].x;
        lbl_802C53CC[1] = hioPos->y + posTbl[lbl_802FF1EC].y;
        lbl_802C53CC[2] = hioPos->z + posTbl[lbl_802FF1EC].z;
        if (state == 1) {
            if (lbl_802FF1EC != *(s32*)(lbl_802BB0FC + 0x424)) {
                step = 1.0f / *(s16*)(lbl_802C5408 + 0x32);
                lbl_802FF1F0 |= 2;
                state++;
            }
            fn_8002FF80(lbl_802C53CC, 1, *(f32*)(p + 0x144));
        } else if (state == 2) {
            lbl_802FF1E8 -= step;
            if (lbl_802FF1E8 < 0.0f) {
                lbl_802FF1E8 = 0.0f;
                if (!g_NaviCameraStatus) {
                    lbl_802FF1EC = *(s32*)(lbl_802BB0FC + 0x424);
                    state++;
                }
            }
        } else {
            lbl_802FF1E8 += step;
            if (lbl_802FF1E8 > 1.0f) {
                lbl_802FF1E8 = 1.0f;
                lbl_802FF1F0 &= ~2;
                state = 1;
            }
        }
    }
    return TRUE;
}

#pragma dont_inline on
extern "C" int fn_8008C4FC(u8* p);
#pragma dont_inline reset
extern "C" void fn_8008D420(u8* p) {
    fn_8008C4FC(p);
}

extern "C" s32 fn_8008C994(u8* p);
extern "C" s32 fn_8008D4BC(u8* p) {
    return fn_8008C994(p);
}

#pragma use_lmw_stmw off
extern "C" int fn_8008D4DC(char* p) {
    u16 i;
    u8 v;
    char* obj;
    char* elem;
    char* o;
    char* r;
    *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x142c);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1430);
    if (*(u8*)(lbl_802C5408 + 0x34) == 0) {
        obj = *(char**)(*(char**)(p + 0x24c) + 4);
        for (i = 0; i < *(u16*)(obj + 0x5c); i++) {
            v = (u8)*(s16*)(lbl_802C5408 + 0x2e);
            elem = ((char**)*(char**)(obj + 0x60))[i];
            o = *(char**)(elem + 0x34);
            r = (char*)((J3DPEBlock*)o)->getAlphaComp();
            r[2] = v;
        }
        fn_8000EBB8(*(void**)(p + 0x24c));
    }
    *(u32*)(g_j3dSys + 0x48) = *(u32*)(lbl_802B7CA0 + 0x1434);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)(lbl_802B7CA0 + 0x1438);
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" BOOL fn_8008D5B4(void);
extern "C" BOOL fn_8008D5B4(void)
{
    return TRUE;
}

extern f32 lbl_80300AA0;
extern f32 lbl_80300AA4;
extern f32 lbl_80300AA8;
extern "C" void fn_8000CAD0(void*, s32);
#include <dolphin/mtx.h>
#include "JSystem/ResTIMG.h"
// Where a point of the map is in the world.
extern "C" cXyz fn_8008D5BC(NaviMapPoint point) {
    cXyz pos(0.0f, 0.0f, 0.0f);
    pos.x = naviMap_toWorldX(point.x);
    pos.y = naviMap_toWorldY(point.y);
    pos.x *= ((cXyz*)lbl_801FDAC8)[*(s32*)(lbl_802BB0FC + 0x424)].x;
    pos.y *= ((cXyz*)lbl_801FDAC8)[*(s32*)(lbl_802BB0FC + 0x424)].y;
    fn_8000CAD0(g_mDoMtx_stack_now, lbl_802FF1E0[1]);
    fn_8000CA54(g_mDoMtx_stack_now, lbl_802FF1E0[0]);
    fn_8000CBFC(g_mDoMtx_stack_now, lbl_802FF1E0[2]);
    PSMTXMultVec((MtxPtr)g_mDoMtx_stack_now, (Vec*)&pos, (Vec*)&pos);
    return pos;
}

extern "C" void fn_8008D6F8(f32* p) {
    f32 v[3] = {lbl_802C53E4[0], lbl_802C53E4[1], lbl_802C53E4[2]};
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
}

extern "C" cXyz fn_8008D72C(s32 idx) {
    const NaviPlayInfo* info = (const NaviPlayInfo*)lbl_802BB0FC;
    s32 slot = (idx - 1) % NAVI_TARGET_NUM;
    s32 height = naviTarget_getMapY(info, slot);
    cXyz pos(fn_8008D5BC(NaviMapPoint(naviTarget_getMapX(info, slot), height)));
    pos.z += naviMap_scaleY(height);
    return pos;
}

extern "C" void fn_801C68C8(f32* a, f32* b, f32* out);
extern "C" cXyz fn_8008D820(s32 idx) {
    const NaviPlayInfo* info = (const NaviPlayInfo*)lbl_802BB0FC;
    s32 slot = (idx - 1) % NAVI_TARGET_NUM;
    s32 height = naviTarget_getMapY(info, slot);
    cXyz pos(fn_8008D5BC(NaviMapPoint(naviTarget_getMapX(info, slot), height)));
    fn_801C68C8(&pos.x, lbl_802C53E4, &pos.x);
    pos.z += naviMap_scaleY(height);
    return pos;
}

extern "C" cXyz fn_8008D938(void) {
    return fn_8008D820(((const NaviPlayInfo*)lbl_802BB0FC)->collectedNum + 1);
}

extern "C" cXyz fn_8008D974(void) {
    const NaviPlayInfo* info = (const NaviPlayInfo*)lbl_802BB0FC;
    s32 slot = info->collectedNum % NAVI_TARGET_NUM;
    s16 x = naviTarget_getMapX(info, slot);
    s16 y = naviTarget_getMapY(info, slot);
    // The middle of the area the target is in.
    if (lbl_802FEDE4 == 2) {
        x = (x & 0xff00) + 0x80;
        y = (y & 0xff00) + 0x80;
    } else {
        x = (x & 0xfe00) + 0x100;
        y = (y & 0xfe00) + 0x100;
    }
    cXyz pos(fn_8008D5BC(NaviMapPoint(x, y)));
    return pos;
}

extern char lbl_802BB0FC[];
extern char lbl_801FDAC8[];
extern f32 lbl_802C53E4[];
struct Rec8008DA68 {
    u32 a, b, c;
    Rec8008DA68() {}
    Rec8008DA68(const Rec8008DA68& o) { a = o.a; b = o.b; c = o.c; }
    Rec8008DA68(u32 x, u32 y, u32 z) { a = x; b = y; c = z; }
};

extern "C" void fn_8008DA68(void* p) {
    s32 idx = *(s32*)(lbl_802BB0FC + 0x424);
    u32* src = (u32*)(lbl_801FDAC8 + (u32)idx * 12);
    u32* dst = (u32*)p;
    u32 a = src[0];
    u32 b = src[1];
    dst[0] = a;
    u32 c = src[2];
    dst[1] = b;
    dst[2] = c;
}

extern "C" void* fn_8008DAD8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80284C98;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
