#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/CarryableTile.h"
#include "JSystem/JParticle/JPAEmitter.h"

struct Vec3f {
    f32 x, y, z;
    Vec3f(f32 ax, f32 ay, f32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    operator void*() { return this; }
};

extern "C" void* lbl_8053AAF8;

/* 0x19660d/0x3c6ef35f LCG kept at lbl_8053AAF8+0xB4; returns a [0,1) float. */
static inline f32 rand01() {
    u8* s = (u8*)lbl_8053AAF8;
    *(u32*)(s + 0xb4) = *(u32*)(s + 0xb4) * 0x19660du + 0x3c6ef35fu;
    u32 a = (*(u32*)(s + 0xb4) >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}
extern "C" u8 lbl_8046CAD0[];
extern "C" void fn_801EFD34(Actor* p, void* obj, f32 x, f32 y, f32 z, void* buf, s32 n);


extern "C" char lbl_804A87A8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void fn_801EE434(void*);
extern "C" void* GetActorPool(void);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void fn_801F0E34(Actor* a, u32 code, u32 z);
extern "C" s32 fn_801F8544(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" Actor* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, u32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" s32 lbl_8046CAF0[];
extern const f32 lbl_80540A7C;
extern const f32 lbl_80540A80;
extern const f32 lbl_80540A84;
extern "C" void* fn_802D6A9C(void);
extern "C" void* fn_802D9C4C(void* mgr);
extern "C" u8 fn_802D7544(void* mgr, void* arg);
extern "C" void fn_8029D8F0(void* mgr, const Vec3f& pos, s32 room, s32 n, s32 flag);
extern "C" void* lbl_8053AC98;
#pragma opt_lifetimes off
extern "C" void fn_802B6A70(Actor* p) {
    s32 i;
    s32 c = **(char**)((char*)p + 0x248);

    if ((s16)c == 'r' || c == 's' || c == 'y') {
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xad, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xb1, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xb2, 1, 0, 0, 0, 1);
    } else if (c == 'u') {
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xae, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xb3, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xb4, 1, 0, 0, 0, 1);
    } else {
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xad, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xaf, 1, 0, 0, 0, 1);
        SpawnParticleEffect(p->field_04, &p->field_0C, 1.0f, 0xb0, 1, 0, 0, 0, 1);
    }
    fn_801F0E34(p, 0x30003, 0);
    if (*(s32*)((char*)p + 0x238) == 0) {
        i = 0;
        do {
            s32 slot = fn_801F8544(GetActorPool(), 0x52555059, p->field_04, (f32*)&p->field_0C, lbl_8046CAF0[i]);
            if (slot >= 0) {
                Actor* e = ActorPool_GetByHandle(GetActorPool(), slot);
                if (e) {
                    JGeometry::TVec3f v(2.0f - 4.0f * rand01(), 2.0f - 4.0f * rand01(), 3.0f * rand01() + 3.0f);
                    *(JGeometry::TVec3f*)&e->field_3C = v;
                }
            }
            i++;
        } while (i < 4);
    } else if (*(s32*)((char*)p + 0x238) == 2) {
        Actor_CreateByID(GetActorPool(), 0x46415259, p->field_04, &p->field_0C, 0, -1, -1);
    }
    p->field_11C = 0;
}
#pragma opt_lifetimes reset
extern "C" void fn_802B6DAC(Actor* p) {
    u8* q;
    u8* tbl;
    s32 i;
    void* mgr;
    void* obj;
    s32 c;

    tbl = lbl_8046CAD0;
    if (*(s32*)((char*)p + 0x234) == 1 || *(s32*)((char*)p + 0x234) >= 3) {
        DrawRec rec;
        rec.b1c = 0;
        rec.b1d = 1;

        c = **(char**)((char*)p + 0x248);
        if ((s16)c == 'r' || c == 's' || c == 'y') {
            mgr = *(void**)((char*)lbl_8053AAF8 + 0xa4);
            obj = ((JKRArchive*)mgr)->getResource(0x54494d47, (const char*) tbl + 0x30);
            fn_801EFD34(p, obj, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else if (c == 'l' || c == 'x' || c == 'p') {
            mgr = *(void**)((char*)lbl_8053AAF8 + 0xa4);
            obj = ((JKRArchive*)mgr)->getResource(0x54494d47, (const char*) tbl + 0x40);
            fn_801EFD34(p, obj, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else if (c == 'u') {
            mgr = *(void**)((char*)lbl_8053AAF8 + 0xa4);
            obj = ((JKRArchive*)mgr)->getResource(0x54494d47, (const char*) tbl + 0x50);
            fn_801EFD34(p, obj, 0.0f, -18.0f, 0.0f, &rec, 7);
        } else {
            mgr = *(void**)((char*)lbl_8053AAF8 + 0xa4);
            obj = ((JKRArchive*)mgr)->getResource(0x54494d47, (const char*) tbl + 0x60);
            fn_801EFD34(p, obj, 0.0f, -18.0f, 0.0f, &rec, 7);
        }
    }
}
#pragma peephole reset
extern "C" u8 fn_8023F264(s32);
extern "C" u8 fn_80236E3C(s32);
extern "C" u8 fn_80239C00(s32, void*, u32);
extern "C" f32* GetPlayerPosition(s32);
extern "C" s32 fn_80230CFC(s32);
extern "C" u8 fn_8022F9E4(s32, s32, s32, s32);
extern "C" void fn_802D7584(void*, s32, s32);
extern "C" s32 fn_8022CAF8(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" void fn_80230C6C(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" f32* fn_8023E7B0(s32);
extern "C" u8 fn_801F2B7C(Actor*, s32, s32, s32);
extern "C" u8 fn_801F2B20(Actor*, s32);
extern "C" void* lbl_8053AB10;
extern "C" void fn_8030C210(void*, void*);
extern "C" void fn_802B7044(Actor* p) {
    u8* b = (u8*)p;
    switch (*(s32*)(b + 0x234)) {
    case 0: {
        f32 box[4];
        s32 i = 0;
        p->field_60 = -30.0f;
        p->field_64 = -20.0f;
        p->field_68 = 30.0f;
        p->field_6C = 20.0f;
        box[0] = p->field_60;
        box[1] = p->field_64;
        box[2] = p->field_68;
        box[3] = p->field_6C;
        f32 x;
        f32 y = p->field_0C.y;
        x = p->field_0C.x;
        box[0] += x;
        box[1] += y;
        box[2] += x;
        box[3] += y;
        for (; i < 4; i++) {
            if (fn_8023F264(i) && fn_80236E3C(i) && fn_80239C00(i, box, p->field_04)) {
                f32* pos = GetPlayerPosition(i);
                f32 px = pos[0];
                f32 py = pos[1];
                s32 dir = fn_80230CFC(i);
                f32* off = (f32*)(lbl_8046CAD0 + dir * 8);
                px += off[0];
                py += off[1];
                u8 in = 0;
                if (px >= box[0] && py >= box[1] && px < box[2] && py < box[3]) {
                    in = 1;
                }
                if (in == 1 && fn_8022F9E4(i, p->field_198, 1, 0)) {
                    fn_802D7584(fn_802D6A9C(), p->field_16C, 1);
                    *(s32*)(b + 0x23c) = 50;
                    *(s32*)(b + 0x234) = 2;
                    break;
                }
            }
        }
        if (*(s32*)(b + 0x234) == 0 && *(s32*)(b + 0x23c) != 0) {
            *(s32*)(b + 0x23c) -= 1;
        }
        break;
    }
    case 1:
        *(s32*)(b + 0x234) = 0;
        *(s32*)(b + 0x23c) = 20;
        break;
    case 2:
        *(s32*)(b + 0x23c) -= 1;
        if (*(s32*)(b + 0x23c) == 0) {
            s32 n = *(s32*)(b + 0x244);
            s32 room = p->field_04;
            fn_8029D8F0(lbl_8053AC98, Vec3f(p->field_0C.x - 8.0f, p->field_0C.y, p->field_0C.z), room, n, 0);
            *(s32*)(b + 0x234) = 3;
            if (**(u8**)(b + 0x248) == 'u') {
                *(s32*)(b + 0x230) = SpawnParticleEffect(p->field_04, Vec3f(p->field_0C.x, p->field_0C.y, p->field_0C.z), 1.0f, 0x280, 0, 0, 0, 0, 1);
            } else {
                *(s32*)(b + 0x230) = SpawnParticleEffect(p->field_04, Vec3f(p->field_0C.x, p->field_0C.y, p->field_0C.z), 1.0f, 0x27f, 0, 0, 0, 0, 1);
            }
            *(s32*)(b + 0x240) = 50;
        }
        break;
    case 3:
        if (p->field_C4 != 0) {
            if ((fn_8022CAF8(p->field_C8) == 4 || fn_8022CAF8(p->field_C8) == 5) && fn_8022F478(p->field_C8)) {
                fn_80230C6C(p->field_C8);
            } else if (fn_8023DE58(p->field_C8) < 8) {
                f32* pos = fn_8023E7B0(p->field_C8);
                p->field_0C.x = pos[0];
                p->field_0C.y = pos[1];
                p->field_0C.z = pos[2];
                u8* emit = *(u8**)(b + 0x230);
                if (emit != 0) {
                    if (*(s32*)(b + 0x240) == 0) {
                        *(u32*)(emit + 0xf4) |= 1;
                        *(s32*)(emit + 0x24) = 1;
                        *(void**)(b + 0x230) = 0;
                    } else {
                        f32 x = p->field_0C.x;
                        f32 y = p->field_0C.y;
                        f32 z = p->field_0C.z;
                        *(f32*)(emit + 0xa4) = x;
                        *(f32*)(emit + 0xa8) = y;
                        *(f32*)(emit + 0xac) = z;
                        *(s32*)(b + 0x240) -= 1;
                    }
                }
            } else {
                fn_80230C6C(p->field_C8);
            }
        } else {
            p->field_3C.z += -0.15f;
            JMathInlineVEC::PSVECAdd(&p->field_0C, &p->field_3C, &p->field_0C);
            if (p->field_0C.z < 0.0f) {
                p->v07();
            } else if (fn_801F2B7C(p, 0, p->field_C8, 6) || fn_801F2B20(p, 0)) {
                p->v07();
            }
        }
        fn_8030C210(*(void**)((u8*)lbl_8053AB10 + 0x24), &p->field_0C);
        break;
    }
}

extern "C" Actor* fn_802B74F4(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A87A8;
        if (*(void**)((char*)p + 0x230)) {
            fn_801EE434(*(void**)((char*)p + 0x230));
        }
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_802B7568(u8* p) {
    f32 vec[3];
    void* mgr;
    s32 room;
    s32 n;

    *(s32*)(p + 0x238) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(f32*)(p + 0xc) += 8.0f;
    *(f32*)(p + 0x60) = -48.0f;
    *(f32*)(p + 0x64) = -16.0f;
    *(f32*)(p + 0x68) = 48.0f;
    *(f32*)(p + 0x6c) = 40.0f;
    *(s32*)(p + 0x1a4) = 1;
    if (*(s32*)(p + 4) < 8) {
        *(s32*)(p + 0x244) = 1;
    } else {
        *(s32*)(p + 0x244) = 8;
    }
    *(s32*)(p + 0x23c) = 2;
    *(s32*)(p + 0x234) = 0;
    mgr = fn_802D6A9C();
    *(void**)(p + 0x248) = fn_802D9C4C(mgr);
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x240) = 0;
    if (fn_802D7544(fn_802D6A9C(), *(void**)(p + 0x16c))) {
        n = *(s32*)(p + 0x244);
        room = *(s32*)(p + 4);
        fn_8029D8F0(lbl_8053AC98, Vec3f(*(f32*)(p + 0xc) - 8.0f, *(f32*)(p + 0x10), *(f32*)(p + 0x14)), room, n, 0);
        *(u8*)(p + 0x11c) = 0;
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
