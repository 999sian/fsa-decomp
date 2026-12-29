#include "types.h"
#include "types.h"
#include "dolphin/mtx.h"

struct VObj_8013E314 {
    virtual void fn_0();
    virtual void fn_1();
    virtual void fn_2();
    virtual void fn_3(s32);
    virtual u32 fn_4();
    virtual void fn_5(u32);
    virtual void fn_6();
    virtual void fn_7();
    virtual void fn_8();
    virtual void fn_9();
    virtual void fn_10();
    virtual void fn_11();
    virtual void fn_12();
    virtual void fn_13();
    virtual void fn_14(s32);
};
// Navi Trackers (framework.dol) code that had no source file yet.

#include "dolphin/mtx.h"

struct Light_8013E81C {
    virtual void fn_0();
    virtual void fn_1();
    virtual void fn_2();
    virtual void update();
    virtual void fn_4();
    virtual void fn_5();
    virtual void fn_6();
    virtual void fn_7();
    virtual void fn_8();
    virtual void fn_9();
    virtual void fn_10();
    virtual void fn_11();
    virtual void fn_12();
    virtual void fn_13();
    virtual void fn_14();
    virtual void getPosition(Vec*);
    virtual void setPosition(Vec*);
    virtual u32 getColor();
    virtual void setColor(u32*);
    virtual void fn_19();
    virtual void fn_20();
    virtual void fn_21();
    virtual void fn_22();
    virtual void getDirection(Vec*);
    virtual void setDirection(Vec*);
};
extern "C" void fn_801336CC(void*, void*, u32*);
extern "C" void fn_80133624(void*, void*, Vec*);
extern "C" void fn_801C68C8(Vec*, Vec*, Vec*);
extern "C" double fn_801E9F80(double, double);
extern "C" void fn_8013345C();
extern u8 lbl_80201ED0[], lbl_80201EE0[], lbl_80201EEC[];
extern f32 lbl_803018A0, lbl_803018C0;
extern f64 lbl_803018A8, lbl_803018B0, lbl_803018B8;
extern f32 lbl_802FEAB0[];
// .text 0x8013e314-0x8013eb20 (13 functions). split_file divides it into the game's real files.

struct PmfObj_8013E374;
typedef void (PmfObj_8013E374::*PmfFunc_8013E374)();

extern "C" void fn_8013BC94(void*, void*, void*, void*, void*);
extern "C" void fn_8013CD54(void*);
extern "C" void fn_801E0DB8(void*, void*, void*, u32, u32);
extern void* lbl_8029260C[];
extern void* lbl_802922F4[];
extern void* lbl_8029383C[];

inline void* operator new(unsigned long, void* p) { return p; }
struct Elem_8013E3A4 {
    u8 data[0x14];
};
struct Base_8013E3A4 {
    void* vtbl;
    Elem_8013E3A4* items;
    s32 count;
    Base_8013E3A4(Elem_8013E3A4* p, s32 n) {
        vtbl = lbl_8029260C;
        items = p;
        count = n;
    }
};
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_80133414(void*, int);
extern char lbl_80293738[];
extern "C" void* fn_8013E314(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80293738;
        fn_80133414(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8013E374(void* param_1, void* param_2) {
    PmfFunc_8013E374* pmf = (PmfFunc_8013E374*)((u8*)param_1 + 8);
    (((PmfObj_8013E374*)*(void**)((u8*)param_2 + 0x88))->*(*pmf))();
}

extern "C" void* fn_8013E3A4(u32* self, u32 param_2, u32 param_3) {
    *(void**)self = lbl_8029260C;
    self[1] = (u32)(self + 3);
    self[2] = 0xd;
    *(void**)self = lbl_802922F4;
    fn_801E0DB8(self + 3, (void*)fn_8013CD54, 0, 0x14, 0xd);
    *(void**)self = lbl_8029383C;
    self[0x44] = param_2;
    self[0x45] = param_3;
    self[0x46] = 0;
    return self;
}

extern "C" void* fn_80134B3C(void* ptr, s16 param_2);
extern "C" void* fn_8013E44C(void* ptr, s16 param_2) {
    if (ptr) {
        *(void**)ptr = lbl_8029383C;
        ((VObj_8013E314*)ptr)->fn_3(0);
        fn_80134B3C(ptr, 0);
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma fp_contract off
extern "C" void fn_8013E50C(u8* self, void* arg) {
    Vec* pos;
    Vec local[2];
    Vec world[2];
    Vec target;
    VObj_8013E314* obj = *(VObj_8013E314**)(self + 0x114);
    obj->fn_5(obj->fn_4() | 1);
    u8* scene = *(u8**)((u8*)arg + 0x14);
    Light_8013E81C*& light = *(Light_8013E81C**)(self + 0x114);
    u32 color = light->getColor();
    fn_801336CC(self, lbl_80201ED0, &color);
    light->getPosition(local);
    light->getDirection(local + 1);
    if (!scene[0x75]) {
        pos = local;
    } else {
        PSMTXMultVec((MtxPtr)(scene + 0xc8), local, world);
        PSMTXMultVecSR((MtxPtr)(scene + 0xc8), local + 1, world + 1);
        pos = world;
    }
    fn_80133624(self, lbl_80201EE0, pos);
    f32 x = pos[1].x;
    f32 z = pos[1].z;
    f32 r = x*x + z*z;
    f32 y = pos[1].y;
    if (r > lbl_803018A0) {
        f64 t = __frsqrte(r);
        t = lbl_803018A8 * t * (lbl_803018B0 - r * (t*t));
        t = lbl_803018A8 * t * (lbl_803018B0 - r * (t*t));
        t = lbl_803018A8 * t * (lbl_803018B0 - r * (t*t));
        r = r * t;
    } else if (r < lbl_803018B8) {
        r = lbl_802FEAB0[0];
    } else {
        f32 value = r;
        int bits = *(int*)&value;
        int kind;
        switch (bits & 0x7f800000) {
        case 0x7f800000: if (bits & 0x7fffff) kind = 1; else kind = 2; break;
        case 0: if (bits & 0x7fffff) kind = 5; else kind = 3; break;
        default: kind = 4; break;
        }
        if (kind == 1) r = lbl_802FEAB0[0];
    }
    f32 yaw = fn_801E9F80(x, z);
    f32 pitch = fn_801E9F80(y, r);
    const f32 scale = lbl_803018C0;
    u8* angles = *(u8**)(self + 4);
    *(void**)(angles + 0xd0) = (void*)fn_8013345C;
    *(u32*)(angles + 0xcc) = 0;
    *(f32*)(angles + 0xd4) = scale * yaw;
    angles = *(u8**)(self + 4);
    *(void**)(angles + 0xe4) = (void*)fn_8013345C;
    *(u32*)(angles + 0xe0) = 0;
    *(f32*)(angles + 0xe8) = scale * pitch;
    fn_801C68C8(pos, pos + 1, &target);
    fn_80133624(self, lbl_80201EEC, &target);
}
#pragma fp_contract reset

extern "C" void fn_8013E7C8(void* param_1) {
    VObj_8013E314* o = *(VObj_8013E314**)((u8*)param_1 + 0x114);
    o->fn_5(o->fn_4() & 0xfffffffe);
}

extern "C" void fn_801337AC(void*, u32*, void*);
extern "C" void fn_80133694(void*, Vec*, void*);
extern "C" void fn_801C68EC(Vec*, Vec*, Vec*);
extern "C" double fn_801E98A8(double);
extern "C" double fn_801E9E10(double);
extern u8 lbl_80201ED0[];
extern u8 lbl_80201EE0[];
extern u8 lbl_80201EEC[];
extern f32 lbl_803018C4;
extern "C" void fn_8013E81C(void* ptr, u8* arg) {
    Vec local[2];
    Vec world[2];
    Vec target;
    u32 color;
    u8* scene = *(u8**)(arg + 0x14);
    u8* self = (u8*)ptr;
    Light_8013E81C*& light = *(Light_8013E81C**)(self + 0x114);
    fn_801337AC(self, &color, lbl_80201ED0);
    u32 value = color;
    light->setColor(&value);
    fn_80133694(self, local, lbl_80201EE0);
    switch (*(s32*)(self + 0x118)) {
    case 1: {
        u8* angles = *(u8**)(self + 4);
        f32 yaw = *(f32*)(angles + 0xc8);
        f32 radius;
        f32 pitch = lbl_803018C4 * *(f32*)(angles + 0xdc);
        radius = fn_801E98A8(pitch);
        f32 y = fn_801E9E10(pitch);
        yaw = lbl_803018C4 * yaw;
        f32 x = fn_801E9E10(yaw);
        local[1].y = y;
        local[1].x = radius * x;
        local[1].z = radius * (f32)fn_801E98A8(yaw);
        break;
    }
    case 2:
        fn_80133694(self, &target, lbl_80201EEC);
        fn_801C68EC(&target, local, local + 1);
        break;
    }
    Vec* pos;
    if (!scene[0x74]) {
        pos = local;
    } else {
        PSMTXMultVec(*(Mtx*)(scene + 0x98), local, world);
        PSMTXMultVecSR(*(Mtx*)(scene + 0x98), local + 1, world + 1);
        pos = world;
    }
    light->setPosition(pos);
    light->setDirection(pos + 1);
    light->update();
}

extern "C" void fn_8013E9E4(void* param_1, void* param_2, void* param_3, void* param_4, void* param_5, void* param_6) {
    fn_8013BC94(*(void**)((u8*)param_1 + 0x114), param_3, param_4, param_5, param_6);
}

extern "C" void fn_8013EA18(void* param_1, s32 param_2, s32* param_3) {
    s32 v;
    switch (param_2) {
    case 2:
        switch (*param_3) {
        case 0x301:
            v = 1;
            goto call;
        case 0x302:
            v = 2;
            goto call;
        case 0x303:
            v = 3;
        call:
            (*(VObj_8013E314**)((u8*)param_1 + 0x114))->fn_14(v);
            break;
        }
        break;
    }
}

struct PmfObj_8013E374;
typedef void (PmfObj_8013E374::*PmfFunc_8013E374)();
extern "C" void fn_8013BC94(void*, void*, void*, void*, void*);
extern "C" void fn_8013BD54(void*);
extern "C" void fn_8013EA90(void* param_1) {
    fn_8013BD54(*(void**)((u8*)param_1 + 0x114));
}

extern "C" void fn_8013EAB4(void* param_1, void* param_2) {
    *(u32*)((u8*)param_2 + 0x118) = *(u32*)((u8*)param_1 + 8);
}

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_80133414(void*, int);
extern char lbl_802937C0[];
extern "C" void* fn_8013EAC0(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_802937C0;
        fn_80133414(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}