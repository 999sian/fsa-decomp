#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry.h"


extern "C" void ReleaseEmitter(void*);
extern "C" void __dl__FPv(void*);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern const f32 lbl_8053FC38;

extern "C" int __float_epsilon[];
struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

extern "C" void fn_8021775C(void** p, f32 t) {
    JGeometry::TVec3<f32> cur(*(JGeometry::TVec3<f32>*)((u8*)p[6] + 0x60c));
    JGeometry::TVec3<f32> target(*(JGeometry::TVec3<f32>*)((u8*)p[6] + 0x600));
    if (t < *(f32*)__float_epsilon) {
        cur.x = target.x;
    } else {
        cur.x = cur.x + (target.x - cur.x) * (1.0f / t);
    }
    f32 ty = target.y;
    if (t < *(f32*)__float_epsilon) {
        cur.y = ty;
    } else {
        cur.y += (ty - cur.y) * (1.0f / t);
    }
    f32 tz = target.z;
    if (t < *(f32*)__float_epsilon) {
        cur.z = tz;
    } else {
        cur.z = cur.z + (tz - cur.z) * (1.0f / t);
    }
    UpdateEmitterPosition(p[4], &cur, 1, 1, 1);
    UpdateEmitterPosition(p[5], &cur, 1, 1, 1);
}

extern "C" void fn_80217874(char* this_, f32 t) {
    JGeometry::TVec3<f32>* pa = (JGeometry::TVec3<f32>*)(*(char**)(this_ + 0x18) + 0xc);
    JGeometry::TVec3<f32>* pb = (JGeometry::TVec3<f32>*)(*(char**)(this_ + 0x18) + 0x60c);
    JGeometry::TVec3<f32> a(*pa);
    JGeometry::TVec3<f32> b(*pb);
    if (t < *(f32*)__float_epsilon) {
        a.x = b.x;
    } else {
        a.x = (1.0f / t) * (b.x - a.x) + a.x;
    }
    f32 by = b.y;
    if (t < *(f32*)__float_epsilon) {
        a.y = by;
    } else {
        a.y += (by - a.y) * (1.0f / t);
    }
    f32 bz = b.z;
    if (t < *(f32*)__float_epsilon) {
        a.z = bz;
    } else {
        a.z = (1.0f / t) * (bz - a.z) + a.z;
    }
    UpdateEmitterPosition(*(void**)(this_ + 8), &a, 1, 1, 1);
    UpdateEmitterPosition(*(void**)(this_ + 0xc), &a, 1, 1, 1);
}

extern "C" void fn_8021798C(void** p) {
    UpdateEmitterPosition(p[0], (u8*)p[6] + 0xc, 1, 1, 1);
    UpdateEmitterPosition(p[1], (u8*)p[6] + 0xc, 1, 1, 1);
}

extern "C" void fn_802179EC(void** p) {
    ReleaseEmitter(p[4]);
    ReleaseEmitter(p[5]);
    p[4] = 0;
    p[5] = 0;
}

extern "C" void fn_80217A30(void** p) {
    ReleaseEmitter(p[2]);
    ReleaseEmitter(p[3]);
    p[2] = 0;
    p[3] = 0;
}

extern "C" void* SpawnParticleEffect(u32, void*, u16, s32, f32, s32, s32, s32, s32);
extern "C" const f32 lbl_8053F0BC;
// Retail initialises this in __sinit before the JASPoolAllocObject pools (see the include at the end).
struct Vec3fArr {
    Vec3fArr(f32 a, f32 b, f32 c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
    operator f32*() { return v; }
    f32 v[3];
};
static Vec3fArr sParticleEffectScale(lbl_8053F0BC, lbl_8053F0BC, lbl_8053F0BC);

extern "C" void fn_80217A74(void** p)
{
    ReleaseEmitter(p[0]);
    ReleaseEmitter(p[1]);
    p[0] = 0;
    p[1] = 0;
}

struct Vec2F {
    f32 x;
    f32 y;
};

extern "C" void fn_80217AB8(u8* p) {
    u8* sub;
    void* obj;
    f32 y;
    f32 x;

    if (*(void**)(p + 0x10) == NULL) {
        sub = *(u8**)(p + 0x18);
        *(void**)(p + 0x10) = SpawnParticleEffect(*(u32*)(sub + 0x5fc), sub + 0x60c, 0x224, 1, 1.0f, 1, 0, 0, 1);
        obj = *(void**)(p + 0x10);
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
    if (*(void**)(p + 0x14) == NULL) {
        sub = *(u8**)(p + 0x18);
        *(void**)(p + 0x14) = SpawnParticleEffect(*(u32*)(sub + 0x5fc), sub + 0x60c, 0x225, 1, 1.0f, 1, 0, 0, 1);
        obj = *(void**)(p + 0x14);
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
}

#pragma opt_lifetimes off
extern "C" void fn_80217BC8(u8* p) {
    void* obj;
    f32 y;
    f32 x;

    if (*(void**)(p + 0x8) == NULL) {
        u32* a = *(u32**)(p + 0x18);
        void* pos = &a[3];
        a = (u32*)a[1];
        *(void**)(p + 0x8) = SpawnParticleEffect((u32)a, pos, 0x22f, 1, lbl_8053FC38, 1, 0, 0, 1);
        obj = *(void**)(p + 0x8);
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
    if (*(void**)(p + 0xc) == NULL) {
        u32* a = *(u32**)(p + 0x18);
        void* pos = &a[3];
        a = (u32*)a[1];
        *(void**)(p + 0xc) = SpawnParticleEffect((u32)a, pos, 0x230, 1, lbl_8053FC38, 1, 0, 0, 1);
        obj = *(void**)(p + 0xc);
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
}

extern "C" void fn_80217CD8(void** p) {
    void* obj;
    f32 y;
    f32 x;

    if (p[0] == NULL) {
        u32* a = (u32*)p[6];
        void* pos = &a[3];
        a = (u32*)a[1];
        p[0] = SpawnParticleEffect((u32)a, pos, 0x228, 1, lbl_8053FC38, 1, 0, 0, 1);
        obj = p[0];
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
    if (p[1] == NULL) {
        u32* a = (u32*)p[6];
        void* pos = &a[3];
        a = (u32*)a[1];
        p[1] = SpawnParticleEffect((u32)a, pos, 0x229, 1, lbl_8053FC38, 1, 0, 0, 1);
        obj = p[1];
        if (obj != NULL) {
            *(f32*)((u8*)obj + 0x98) = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0x9c) = sParticleEffectScale[1];
            *(f32*)((u8*)obj + 0xa0) = sParticleEffectScale[2];
            y = sParticleEffectScale[1];
            x = sParticleEffectScale[0];
            *(f32*)((u8*)obj + 0xb0) = x;
            *(f32*)((u8*)obj + 0xb4) = y;
        }
    }
}
#pragma opt_lifetimes reset

#pragma opt_propagation off
extern "C" void fn_80217DE8(const u8* p) {
    u8* sub = *(u8* const*)(p + 0x18) + 0xc;
    u8* r = (u8*)SpawnParticleEffect(*(u32*)(*(u8* const*)(p + 0x18) + 4), sub, 0x231, 1, lbl_8053FC38, 1, 0, 0, 1);
    sub = *(u8* const*)(p + 0x18) + 0xc;
    u8* r2 = (u8*)SpawnParticleEffect(*(u32*)(*(u8* const*)(p + 0x18) + 4), sub, 0x232, 1, lbl_8053FC38, 1, 0, 0, 1);
    if (r != 0) {
        *(f32*)(r + 0x98) = sParticleEffectScale[0];
        *(f32*)(r + 0x9c) = sParticleEffectScale[1];
        *(f32*)(r + 0xa0) = sParticleEffectScale[2];
        f32 y = sParticleEffectScale[1];
        *(f32*)(r + 0xb0) = sParticleEffectScale[0];
        *(f32*)(r + 0xb4) = y;
    }
    if (r2 != 0) {
        *(f32*)(r2 + 0x98) = sParticleEffectScale[0];
        *(f32*)(r2 + 0x9c) = sParticleEffectScale[1];
        *(f32*)(r2 + 0xa0) = sParticleEffectScale[2];
        f32 y = sParticleEffectScale[1];
        *(f32*)(r2 + 0xb0) = sParticleEffectScale[0];
        *(f32*)(r2 + 0xb4) = y;
    }
}
#pragma opt_propagation reset
extern "C" void* SpawnParticleEffect(u32, void*, u16, s32, f32, s32, s32, s32, s32);
extern u16 lbl_8046A5A0[];
extern const f32 lbl_8053FC38;

static inline void spawnEffects(u8* owner, u16* table) {
    s32 i;
    u8* obj;
    u16* ids;
    u8* pos;
    f32* tbl;
    i = 0;
    obj = *(u8**)(owner + 0x18);
    ids = table;
    pos = obj + 0xc;
    tbl = sParticleEffectScale;
    for (; i < 6; i++, ids++) {
        u16 id = *ids;
        u8* r = (u8*)SpawnParticleEffect(*(u32*)(obj + 4), pos, id, 1, lbl_8053FC38, 1, 0, 0, 1);
        if (r != 0) {
            *(f32*)(r + 0x98) = sParticleEffectScale[0];
            *(f32*)(r + 0x9c) = tbl[1];
            *(f32*)(r + 0xa0) = tbl[2];
            f32 y = tbl[1];
            *(f32*)(r + 0xb0) = sParticleEffectScale[0];
            *(f32*)(r + 0xb4) = y;
        }
    }
}
#pragma opt_propagation off
extern "C" void fn_80217ED4(u8* self) {
    spawnEffects(self, lbl_8046A5A0);
}
#pragma opt_propagation reset
extern "C" void** dtor_80217F80(void** p, s16 flag) {
    if (p != 0) {
        ReleaseEmitter(p[0]);
        ReleaseEmitter(p[1]);
        p[0] = 0;
        p[1] = 0;
        ReleaseEmitter(p[2]);
        ReleaseEmitter(p[3]);
        p[2] = 0;
        p[3] = 0;
        ReleaseEmitter(p[4]);
        ReleaseEmitter(p[5]);
        p[4] = 0;
        p[5] = 0;
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_80218020(void** p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
}

// Initialize the particle scale and register the nine JAS memory pools.
void __sinit_tu_8021775C_cpp(void) {}

#include "Game/SinitPoolChain.h"



