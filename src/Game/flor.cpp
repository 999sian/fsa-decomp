// TU 0x8020db74-0x8020f798 (actor FLOR).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/Flor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JParticle/JPAEmitter.h"

// ---- fn_8020F474_dtor.cpp ----
extern "C" void* ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A6004[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_8020F474(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6004;
        ReleaseEmitter(*(void**)(p + 0x2b0));
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void Camera_AddFocusPoint(void* mgr, void* pos);
extern char* gGraphicsMgr;

extern "C" void fn_8020DDC4(char* this_) {
    if (*(s32*)(this_ + 0x248) != 0) {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), this_ + 0xc);
    }
}

extern "C" void* fn_801D0F40(void* this_);
extern "C" const f32 lbl_8053FA2C;

extern "C" void* fn_8020F510(char* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A6004;
    *(f32*)(this_ + 0x2a8) = lbl_8053FA2C;
    *(f32*)(this_ + 0x2ac) = lbl_8053FA2C;
    *(s32*)(this_ + 0x2b0) = 0;
    *(f32*)(this_ + 0x2b4) = lbl_8053FA2C;
    *(s32*)(this_ + 0x2b8) = -1;
    *(s32*)(this_ + 0x2bc) = 0;
    *(s32*)(this_ + 0x2c0) = -1;
    return this_;
}

extern "C" void Actor_CalcStepToTarget(void* this_, s32 id, f32 f, f32* out);
extern "C" const f32 lbl_8053FA28;

extern "C" void fn_8020E268(char* this_) {
    f32 v[2];
    *(f32*)(this_ + 0x3c) = lbl_8053FA2C;
    *(f32*)(this_ + 0x40) = lbl_8053FA2C;
    *(f32*)(this_ + 0x44) = lbl_8053FA2C;
    switch (*(s32*)(this_ + 0x248)) {
    case 1:
        if (*(s32*)(this_ + 0x2b8) >= 0) {
            Actor_CalcStepToTarget(this_, *(s32*)(this_ + 0x2b8), lbl_8053FA28, v);
            *(f32*)(this_ + 0x3c) = v[0];
            *(f32*)(this_ + 0x40) = v[1];
        }
        break;
    }
}

extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, u32 c);
extern "C" void Actor_PlaySound(void* this_, u32 id, u32 c);
extern "C" void fn_8020ED5C(char* this_, s32 st);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* p);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* this_, s32 a);
extern "C" u8 fn_80230AD4(s32 i);
extern "C" u8 fn_8022DE10(s32 id, s32 a);
extern "C" u8 fn_802300EC(s32 i);
extern "C" u8 fn_801CD1D0(s32 id);
extern "C" void fn_802316C8(s32 id, s32 room, void* v);
extern "C" void Area_TvToGbaPos(void* src, void* dst);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" s32 Actor_FindPlayerInRange(char* this_, char* pos, f32 f);
extern "C" u8 Player_ReleaseGrab(s32 player);
extern "C" u8 Player_IsGrabbed(s32 i);
extern "C" u8 fn_80230188(s32 i);
extern "C" void fn_80230224(s32 i, s32 b);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern const f32 lbl_8053FA58;
#define FLT_EPSILON_FLOR (*(f32*)__float_epsilon)
extern const f32 lbl_8053FA68;
extern const f32 lbl_8053FA6C;
extern "C" void Flor_UpdatePlayerTarget(char* this_);
extern const f32 lbl_8053FA28;
extern const f32 lbl_8053FA2C;
extern const f32 lbl_8053FA54;
extern const f32 lbl_8053FA5C;
extern const f32 lbl_8053FA60;
extern const f32 lbl_8053FA64;
extern const f32 lbl_8053FA70;

extern "C" u8 fn_8020DF4C(char* this_) {
    u8 r = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053FA2C &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053FA2C) {
        r = fn_801F2DB4(this_, *(u32*)(this_ + 0x1a0), 'NULL', 0);
        if (r) {
            Actor_PlaySound(this_, 0x5007d, 0);
            u8 ok = 0;
            switch (*(s32*)(this_ + 0x248)) {
            case 3:
            case 5:
            case 6:
            case 8:
                ok = 1;
                break;
            }
            if (ok) {
                fn_8020ED5C(this_, 4);
            }
        }
    }
    return r;
}

extern "C" void ItemBase_Init(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern void* lbl_804A5FE8[];
extern const f32 lbl_8053FA30;
extern const f32 lbl_8053FA40;

extern "C" void fn_8020F318(char* this_) {
    ItemBase_Init(this_);
    if (*(u32*)(this_ + 0x90) & 1) {
        *(u32*)(this_ + 0x230) |= 0x2000;
        f32 k = lbl_8053FA40;
        f32 y = k + (f32)((*(u32*)(this_ + 0x90) >> 5) & 0x1f8);
        f32 x = k + (f32)((*(u32*)(this_ + 0x90) >> 13) & 0x1f8);
        *(f32*)(this_ + 0x2a8) = x;
        *(f32*)(this_ + 0x2ac) = y;
    }
    *(f32*)(this_ + 0x60) = lbl_8053FA28;
    *(f32*)(this_ + 0x64) = lbl_8053FA28;
    *(f32*)(this_ + 0x68) = lbl_8053FA30;
    *(f32*)(this_ + 0x6c) = lbl_8053FA30;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    *(f32*)(this_ + 0x80) = lbl_8053FA28;
    *(f32*)(this_ + 0x84) = lbl_8053FA28;
    *(f32*)(this_ + 0x88) = lbl_8053FA30;
    *(f32*)(this_ + 0x8c) = lbl_8053FA30;
    *(u32*)(this_ + 0xb0) = 0x50303;
    *(s32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x380;
    *(s32*)(this_ + 0x108) = 1000;
    *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x108);
    *(u8*)(this_ + 0x194) = 1;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = RandomInt(0x3d) + 0x3c;
    *(f32*)(this_ + 0x254) = lbl_8053FA2C;
    *(f32*)(this_ + 0x258) = lbl_8053FA2C;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x270, lbl_804A5FE8, 7);
    AnmSeqCtrl_SetSeq(this_ + 0x270, 0, 0, 0);
}

extern "C" void fn_801CE4BC(void* this_);
extern const f32 lbl_8053FA34;
extern const f32 lbl_8053FA38;
extern const f32 lbl_8053FA3C;
extern const f32 lbl_8053FA44;
extern const f32 lbl_8053FA48;
extern const f32 lbl_8053FA4C;
extern const f32 lbl_8053FA50;
extern const f32 lbl_8053FA54;

extern "C" void fn_8020E2D8(char* this_) {
    if (*(s32*)(this_ + 0x248) == 4) {
        return;
    }
    fn_801CE4BC(this_);
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053FA2C &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053FA2C) {
        switch (*(s32*)(this_ + 0x280)) {
        case 2:
            *(f32*)(this_ + 0x60) = lbl_8053FA34;
            *(f32*)(this_ + 0x64) = lbl_8053FA38;
            *(f32*)(this_ + 0x68) = lbl_8053FA3C;
            *(f32*)(this_ + 0x6c) = lbl_8053FA40;
            break;
        case 3:
            *(f32*)(this_ + 0x60) = lbl_8053FA38;
            *(f32*)(this_ + 0x64) = lbl_8053FA44;
            *(f32*)(this_ + 0x68) = lbl_8053FA48;
            *(f32*)(this_ + 0x6c) = lbl_8053FA40;
            break;
        case 4:
            *(f32*)(this_ + 0x60) = lbl_8053FA38;
            *(f32*)(this_ + 0x64) = lbl_8053FA4C;
            *(f32*)(this_ + 0x68) = lbl_8053FA28;
            *(f32*)(this_ + 0x6c) = lbl_8053FA40;
            break;
        case 5:
            *(f32*)(this_ + 0x60) = lbl_8053FA50;
            *(f32*)(this_ + 0x64) = lbl_8053FA54;
            *(f32*)(this_ + 0x68) = lbl_8053FA3C;
            *(f32*)(this_ + 0x6c) = lbl_8053FA40;
            break;
        }
        if (*(u32*)(this_ + 0x230) & 0x8000) {
            f32 t = *(f32*)(this_ + 0x60);
            *(f32*)(this_ + 0x60) = -*(f32*)(this_ + 0x68);
            *(f32*)(this_ + 0x68) = -t;
        }
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    }
}

static inline void florSetBox(char* this_, f32 x0, f32 y0, f32 x1, f32 y1) {
    *(f32*)(this_ + 0x60) = x0;
    *(f32*)(this_ + 0x64) = y0;
    *(f32*)(this_ + 0x68) = x1;
    *(f32*)(this_ + 0x6c) = y1;
}

static inline u8 florTryGrab(char* this_) {
    u8 grabbed = FALSE;
    if (*(s32*)(this_ + 0x248) == 3 && *(s32*)(this_ + 0x2b8) >= 0 && !fn_80230188(*(s32*)(this_ + 0x2b8)) &&
        fn_802300EC(*(s32*)(this_ + 0x2b8)) && !Player_IsGrabbed(*(s32*)(this_ + 0x2b8)) &&
        !fn_801CD1D0(*(s32*)(this_ + 0x2b8))) {
        florSetBox(this_, lbl_8053FA68, lbl_8053FA54, lbl_8053FA6C, lbl_8053FA6C);
        if (Actor_GetOverlappingPlayerMask(this_, -1) & (1 << *(s32*)(this_ + 0x2b8))) {
            grabbed = TRUE;
        }
        florSetBox(this_, lbl_8053FA70, lbl_8053FA54, lbl_8053FA40, lbl_8053FA40);
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    }
    return grabbed;
}

#pragma opt_propagation off
extern "C" void fn_8020E438(char* this_) {
    Flor_UpdatePlayerTarget(this_);
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
        if (*(u32*)(this_ + 0x230) & 0x4000) {
            break;
        }
        if (*(s32*)(this_ + 0x24c) >= *(s32*)(this_ + 0x250)) {
            *(s32*)(this_ + 0x2bc) = 0;
            *(s32*)(this_ + 0x2b8) = Actor_FindPlayerInRange(this_, this_ + 0xc, lbl_8053FA58);
            if (*(s32*)(this_ + 0x2b8) >= 0) {
                fn_8020ED5C(this_, 1);
            }
        }
        break;
    case 1:
        if (*(s32*)(this_ + 0x24c) >= 0x3c) {
            if (*(s32*)(this_ + 0x2b8) >= 0) {
                fn_8020ED5C(this_, 2);
            } else {
                fn_8020ED5C(this_, 0xa);
            }
            break;
        }
        {
            f32 cur;
            f32 t = (f32)(0x3c - *(s32*)(this_ + 0x24c));
            if (t < FLT_EPSILON_FLOR) {
                *(f32*)(this_ + 0x2b4) = lbl_8053FA28;
            } else {
                cur = *(f32*)(this_ + 0x2b4);
                f32 inv = lbl_8053FA28 / t;
                *(f32*)(this_ + 0x2b4) = inv * (lbl_8053FA28 - cur) + cur;
            }
        }
        if (*(void**)(this_ + 0x2b0) != 0) {
            char* obj = *(char**)(this_ + 0x2b0);
            u8 c = (u8)(*(f32*)(this_ + 0x2b4) * lbl_8053FA60 + lbl_8053FA5C);
            obj[0xb8] = c;
            obj[0xb9] = c;
            obj[0xba] = c;
            s32 blue = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA2C + lbl_8053FA5C);
            s32 red = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA64 + lbl_8053FA5C);
            c = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA60 + lbl_8053FA5C);
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(this_ + 0x2b0);
            emitter->setGlobalEnvColor(red, c, blue);
        }
        Actor_PlaySound(this_, 0x50089, 0);
        break;
    case 2:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            if (*(s32*)(this_ + 0x2b8) >= 0) {
                fn_8020ED5C(this_, 3);
            } else {
                fn_8020ED5C(this_, 8);
            }
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            Actor_PlaySound(this_, 0x50088, 0);
            if (*(s32*)(this_ + 0x2b8) >= 0 && florTryGrab(this_)) {
                if (fn_80230AD4(*(s32*)(this_ + 0x2b8))) {
                    fn_8020ED5C(this_, 5);
                } else {
                    fn_8020ED5C(this_, 8);
                }
            } else {
                fn_8020ED5C(this_, 8);
            }
        }
        break;
    case 4:
        if (*(s32*)(this_ + 0x24c) >= 0x78) {
            *(s32*)(this_ + 0x2bc) = 0;
            *(s32*)(this_ + 0x2b8) = Actor_FindPlayerInRange(this_, this_ + 0xc, lbl_8053FA58);
            if (*(s32*)(this_ + 0x2b8) >= 0) {
                fn_8020ED5C(this_, 3);
            } else {
                fn_8020ED5C(this_, 9);
            }
        }
        break;
    case 5:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_80230224(*(s32*)(this_ + 0x2b8), 0);
            if (fn_8022DE10(*(s32*)(this_ + 0x2b8), 2)) {
                fn_8020ED5C(this_, 6);
            } else {
                fn_8020ED5C(this_, 9);
            }
        }
        break;
    case 6:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020ED5C(this_, 7);
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            JGeometry::TVec3f v2;
            JGeometry::TVec3f v1;
            f32 tmp[3];
            if (!(*(u32*)(this_ + 0x230) & 0x2000)) {
                Area_TvToGbaPos(this_ + 0xc, tmp);
                f32 y = tmp[1];
                *(f32*)(this_ + 0x2a8) = tmp[0];
                *(f32*)(this_ + 0x2ac) = y;
            }
            v1.set(*(f32*)(this_ + 0x2a8), *(f32*)(this_ + 0x2ac), lbl_8053FA2C);
            v2 = v1;
            fn_802316C8(*(s32*)(this_ + 0x2b8), 8, &v2);
            if (Player_ReleaseGrab(*(s32*)(this_ + 0x2b8))) {
                *(u32*)(this_ + 0x230) &= ~0x4000;
                *(s32*)(this_ + 0x2c0) = -1;
            } else {
                *(u32*)(this_ + 0x230) |= 0x4000;
                *(s32*)(this_ + 0x2c0) = *(s32*)(this_ + 0x2b8);
            }
            SpawnParticleEffect(*(s32*)(this_ + 0x4), this_ + 0xc, 0x1b0, 0, 0, 0, 0, 1, lbl_8053FA28);
            SpawnParticleEffect(*(s32*)(this_ + 0x4), this_ + 0xc, 0x548, 0, -1, 0, 0, 1, lbl_8053FA28);
            fn_8020ED5C(this_, 0xa);
        }
        break;
    case 8:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020ED5C(this_, 9);
        }
        break;
    case 9:
        if (*(s32*)(this_ + 0x24c) > 1 && AnmSeqCtrl_IsEndStop(this_ + 0x270)) {
            fn_8020ED5C(this_, 0xa);
        }
        break;
    case 10:
        if (*(s32*)(this_ + 0x24c) >= 0x3c) {
            if (*(void**)(this_ + 0x2b0) != 0) {
                void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(this_ + 0x2b0));
                *(s32*)(this_ + 0x2b0) = 0;
            }
            fn_8020ED5C(this_, 0);
            break;
        }
        {
            f32 cur;
            f32 t = (f32)(0x3c - *(s32*)(this_ + 0x24c));
            if (t < FLT_EPSILON_FLOR) {
                *(f32*)(this_ + 0x2b4) = lbl_8053FA2C;
            } else {
                f32 inv = lbl_8053FA28 / t;
                f32 delta = lbl_8053FA2C - *(f32*)(this_ + 0x2b4);
                cur = *(f32*)(this_ + 0x2b4);
                *(f32*)(this_ + 0x2b4) = inv * delta + cur;
            }
        }
        if (*(void**)(this_ + 0x2b0) != 0) {
            char* obj = *(char**)(this_ + 0x2b0);
            u8 c = (u8)(*(f32*)(this_ + 0x2b4) * lbl_8053FA60 + lbl_8053FA5C);
            obj[0xb8] = c;
            obj[0xb9] = c;
            obj[0xba] = c;
            s32 blue = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA2C + lbl_8053FA5C);
            s32 red = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA64 + lbl_8053FA5C);
            c = (s32)(*(f32*)(this_ + 0x2b4) * lbl_8053FA60 + lbl_8053FA5C);
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(this_ + 0x2b0);
            emitter->setGlobalEnvColor(red, c, blue);
        }
        break;
    }
}
#pragma opt_propagation reset
extern "C" void UpdateEmitterPosition(void* a, char* b, s32 c, s32 d, s32 e);
extern "C" s32 Actor_FindPlayerInRange(char* this_, char* pos, f32 f);
extern "C" void LerpToward(f32* out, f32 v, f32 lo, f32 hi);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void Player_AddDisplacement(s32 i, void* pos);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 fn_8023CBC0(s32 i);
extern "C" u8 Player_ReleaseGrab(s32 player);
extern "C" const f32 lbl_8053FA3C;
extern "C" const f32 lbl_8053FA80;
extern const f32 lbl_8053FA5C;
extern const f32 lbl_8053FA60;
extern const f32 lbl_8053FA64;
extern const f32 lbl_8053FA70;
extern const f32 lbl_8053FA84;
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" u8 Player_IsGrabbed(s32 i);
extern "C" u8 fn_80230188(s32 i);
extern "C" void fn_80230224(s32 i, s32 b);
#pragma inline_depth(5)
extern "C" void Flor_UpdatePlayerTarget(char* flor) {
    // Track a nearby player, pull them toward Flor during capture, and retry pending releases.
    FlorState* state = (FlorState*)(flor + 0x248);
    FlorTarget* target = (FlorTarget*)(flor + 0x2b4);
    JGeometry::TVec3<f32> pull;
    JGeometry::TVec3<f32> displacement;
    JGeometry::TVec3<f32> nextPos;
    JGeometry::TVec3<f32> playerPos;
    f32 y;
    f32 z;
    f32 x;
    s32 candidate;
    UpdateEmitterPosition(*(void**)(flor + 0x2b0), flor + 0xc, 0, 0, 1);
    switch (state->current) {
    case 1:
    case 2:
    case 3:
        if (target->player >= 0) {
            target->unk_2bc += 1;
        }
        candidate = Actor_FindPlayerInRange(flor, flor + 0xc, 0.0f);
        if (candidate != target->player) {
            if (target->player < 0) {
                target->player = candidate;
                target->unk_2bc = 0;
            } else if (candidate < 0) {
                target->player = -1;
                target->unk_2bc = 0;
            } else if (target->unk_2bc >= 45) {
                target->player = candidate;
                target->unk_2bc = 0;
            }
        }
        break;
    }
    {
        u8 pullPlayer = 0;
        switch (state->current) {
        case 5:
        case 6:
        case 7:
            pullPlayer = 1;
            break;
        }
        if (pullPlayer) {
            playerPos = *(JGeometry::TVec3<f32>*)GetPlayerPosition(target->player);
            nextPos = playerPos;
            if (state->current == 6) {
                x = *(f32*)(flor + 0xc);
                y = *(f32*)(flor + 0x10);
                z = 16.0f;
            } else {
                x = *(f32*)(flor + 0xc);
                y = *(f32*)(flor + 0x10);
                z = 0.0f;
            }
            LerpToward(&nextPos.x, x, 0.2f, 0.0f);
            LerpToward(&nextPos.y, y, 0.2f, 0.0f);
            LerpToward(&nextPos.z, z, 0.2f, 0.0f);
            if (state->current == 5) {
                SetPlayerPoseAtPosition(target->player, &nextPos, (u16)fn_8023CBC0(target->player), 0xff, -0x80, -0x80, 1);
            } else {
                JGeometry::TVec3<f32> delta(nextPos);
                delta.sub(playerPos);
                pull = delta;
                displacement = pull;
                Player_AddDisplacement(target->player, &displacement);
            }
        }
    }
    if (*(u32*)(flor + 0x230) & 0x4000) {
        if (Player_ReleaseGrab(target->linkedPlayer)) {
            *(u32*)(flor + 0x230) &= ~0x4000;
            target->linkedPlayer = -1;
        }
    }
}
#pragma opt_propagation off
extern "C" void fn_8020ED5C(char* flor, s32 nextState) {
    // Set FLOR's bounds and animation on state entry and face the targeted player.
    FlorBounds& bounds = *(FlorBounds*)(flor + 0x60);
    FlorBounds& secondaryBounds = *(FlorBounds*)(flor + 0x70);
    FlorState& state = *(FlorState*)(flor + 0x248);
    FlorTarget& target = *(FlorTarget*)(flor + 0x2b4);

    switch (nextState) {
    case 0:
        target.colorBlend = lbl_8053FA2C;
        target.player = -1;
        target.unk_2bc = 0;
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.delay = RandomInt(0x3d) + 0x3c;
        *(f32*)(flor + 0xc) = *(f32*)(flor + 0x24);
        *(f32*)(flor + 0x10) = *(f32*)(flor + 0x28);
        *(f32*)(flor + 0x14) = *(f32*)(flor + 0x2c);
        state.unk_254 = lbl_8053FA2C;
        state.unk_258 = lbl_8053FA2C;
        break;
    case 1:
        target.colorBlend = lbl_8053FA2C;
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA28;
        *(void**)(flor + 0x2b0) = SpawnParticleEffect(*(s32*)(flor + 4), flor + 0xc, 0x1af, 0, 0, 0, 0, 1, lbl_8053FA28);
        if (*(void**)(flor + 0x2b0) != 0) {
            char* emitterBytes = *(char**)(flor + 0x2b0);
            u8 intensity = (u8)(target.colorBlend * lbl_8053FA60 + lbl_8053FA5C);
            emitterBytes[0xb8] = intensity;
            emitterBytes[0xb9] = intensity;
            emitterBytes[0xba] = intensity;
            s32 blue = (s32)(target.colorBlend * lbl_8053FA2C + lbl_8053FA5C);
            s32 red = (s32)(target.colorBlend * lbl_8053FA64 + lbl_8053FA5C);
            intensity = (s32)(target.colorBlend * lbl_8053FA60 + lbl_8053FA5C);
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(flor + 0x2b0);
            emitter->setGlobalEnvColor(red, intensity, blue);
        }
        break;
    case 2:
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 0, 0, 0);
        break;
    case 3:
        bounds.left = lbl_8053FA70;
        bounds.top = lbl_8053FA54;
        bounds.right = lbl_8053FA40;
        bounds.bottom = lbl_8053FA40;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 1, 0, 0);
        break;
    case 4:
        if (target.player >= 0) {
            if (Player_IsGrabbed(target.player)) {
                if (Player_ReleaseGrab(target.player)) {
                    *(u32*)(flor + 0x230) &= ~0x4000;
                    target.linkedPlayer = -1;
                } else {
                    *(u32*)(flor + 0x230) |= 0x4000;
                    target.linkedPlayer = target.player;
                }
            } else if (fn_80230188(target.player)) {
                fn_80230224(target.player, 0);

            }
        }
        bounds.left = lbl_8053FA70;
        bounds.top = lbl_8053FA54;
        bounds.right = lbl_8053FA40;
        bounds.bottom = lbl_8053FA40;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        break;
    case 5:
        bounds.left = lbl_8053FA70;
        bounds.top = lbl_8053FA54;
        bounds.right = lbl_8053FA40;
        bounds.bottom = lbl_8053FA40;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 2, 0, 0);
        break;
    case 6:
        bounds.left = lbl_8053FA70;
        bounds.top = lbl_8053FA54;
        bounds.right = lbl_8053FA40;
        bounds.bottom = lbl_8053FA40;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 3, 0, 0);
        break;
    case 7:
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 4, 0, 0);
        break;
    case 8:
        bounds.left = lbl_8053FA70;
        bounds.top = lbl_8053FA54;
        bounds.right = lbl_8053FA40;
        bounds.bottom = lbl_8053FA40;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 5, 0, 0);
        break;
    case 9:
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        AnmSeqCtrl_SetSeq(flor + 0x270, 6, 0, 0);
        break;
    case 10:
        target.player = -1;
        bounds.left = lbl_8053FA28;
        bounds.top = lbl_8053FA28;
        bounds.right = lbl_8053FA30;
        bounds.bottom = lbl_8053FA30;
        secondaryBounds.left = bounds.left;
        secondaryBounds.top = bounds.top;
        secondaryBounds.right = bounds.right;
        secondaryBounds.bottom = bounds.bottom;
        state.unk_258 = lbl_8053FA2C;
        break;
    }
    state.frames = 0;
    state.current = nextState;
    if (target.player >= 0) {
        switch (state.current) {
        case 2:
        case 3:
            f32* playerPos = (f32*)GetPlayerPosition(target.player);
            if (*(f32*)(flor + 0xc) < playerPos[0] - lbl_8053FA84) {
                *(u32*)(flor + 0x230) &= ~0x8000;
            } else {
                f32 rightLimit = lbl_8053FA84;
                rightLimit += playerPos[0];
                if (rightLimit < *(f32*)(flor + 0xc)) {
                    *(u32*)(flor + 0x230) |= 0x8000;
                }
            }
            break;
        }
    }
}
#pragma opt_propagation reset
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, f32* pos, void* out, s32 a, s32 idx);
extern "C" void fn_8023B6CC(s32 idx);
extern "C" u8 fn_801EAC20(void* list, s32 idx);
extern "C" void fn_801CB538(u32 room, f32* pos, s32 a, s32 b);

extern "C" u8 fn_8020DDFC(char* this_) {
    u8 r = 0;
    if (*(f32*)(this_ + 0x68) - *(f32*)(this_ + 0x60) > lbl_8053FA2C &&
        *(f32*)(this_ + 0x6c) - *(f32*)(this_ + 0x64) > lbl_8053FA2C) {
        for (s32 i = 0; i < 4; i++) {
            f32 pos[2];
            u8 tmp[4];
            if (i == Actor_FindOverlappingPlayer(this_, pos, tmp, 1, i)) {
                fn_8023B6CC(i);
                if (fn_801EAC20(this_ + 0x1dc, i)) {
                    r = 1;
                    f32 p3[3];
                    p3[0] = pos[0];
                    p3[1] = pos[1];
                    p3[2] = lbl_8053FA2C;
                    fn_801CB538(*(u32*)(this_ + 0x4), p3, 0, 0);
                }
            }
        }
        if (r) {
            Actor_PlaySound(this_, 0x5007d, 0);
            u8 ok = 0;
            switch (*(s32*)(this_ + 0x248)) {
            case 3:
            case 5:
            case 6:
            case 8:
                ok = 1;
                break;
            }
            if (ok) {
                fn_8020ED5C(this_, 4);
            }
        }
    }
    return r;
}

extern "C" void fn_801F317C(void* this_, void* out);
extern "C" s32 fn_8023AE34(void* a, u32 id, void* out);
extern "C" s32 fn_8023AA18(void* a, u32 id, void* out);
extern "C" s32 FindPlayerTouchingBox(void* a, u32 id, void* out);
extern "C" s32 fn_8023AD54(void* a, u32 id, void* out);
extern "C" u8 fn_801CC820(s32 id, void* pos);
extern "C" u8 fn_801CC538(s32 id, void* a, void* pos, s32* out);
extern "C" void fn_801CC640(s32 id, s32* a, void* pos);
extern "C" void* GetActorPool(void);
extern "C" char* ActorPool_GetByHandle(void* base, s32 id);
extern "C" u8 fn_801EAC54(void* list, u32 v);

extern "C" u8 fn_8020E030(char* this_) {
    if (*(f32*)(this_ + 0x78) - *(f32*)(this_ + 0x70) <= lbl_8053FA2C ||
        *(f32*)(this_ + 0x7c) - *(f32*)(this_ + 0x74) <= lbl_8053FA2C) {
        return 0;
    }
    s32 n = -1;
    f32 pos[2];
    f32 buf24[3];
    f32 v[3];
    u8 bufC[16];
    s32 id;
    u8 hit = 0;
    u8 wall = 0;
    v[0] = lbl_8053FA2C;
    v[1] = lbl_8053FA2C;
    v[2] = lbl_8053FA2C;
    fn_801F317C(this_, bufC);
    id = fn_8023AE34(bufC, *(u32*)(this_ + 0x4), pos);
    if (id >= 0) {
        hit = fn_801CC820(id, v);
    } else {
        id = fn_8023AA18(bufC, *(u32*)(this_ + 0x4), pos);
        if (id >= 0) {
            wall = 1;
        } else {
            id = FindPlayerTouchingBox(bufC, *(u32*)(this_ + 0x4), pos);
            if (id >= 0) {
                fn_801CC538(id, pos, buf24, &n);
            } else {
                id = fn_8023AD54(bufC, *(u32*)(this_ + 0x4), pos);
                if (id >= 0) {
                    fn_801CC640(id, &n, v);
                }
            }
        }
    }
    u8 r = 0;
    if (id >= 0) {
    if (hit) {
        r = 1;
    } else if (wall) {
        if (fn_801EAC20(this_ + 0x1dc, id)) {
            r = 1;
        }
    } else {
        id = n;
        if (id >= 0) {
            char* a = ActorPool_GetByHandle(GetActorPool(), id);
            if (a != 0 && fn_801EAC54(this_ + 0x1dc, *(u32*)(a + 0x198))) {
                r = 1;
            }
        }
    }
    if (r) {
        f32 p3[3];
        p3[0] = pos[0];
        p3[1] = pos[1];
        p3[2] = lbl_8053FA2C;
        fn_801CB538(*(u32*)(this_ + 0x4), p3, 0, 0);
    }
    if (r) {
    Actor_PlaySound(this_, 0x5007d, 0);
    u8 ok = 0;
    switch (*(s32*)(this_ + 0x248)) {
    case 3:
    case 5:
    case 6:
    case 8:
        ok = 1;
        break;
    }
    if (ok) {
        fn_8020ED5C(this_, 4);
    }
    }
    }
    return r;
}

struct FlorResMgr {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03();
    virtual void* getRes(u32 type, const char* name);
};
extern char* gGameContext;
extern char sFlorEnemySobName[];
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, void* data, f32 a, f32 b);

extern "C" void Flor_DrawSprite(char* flor) {
    // Shake the visible sprite after 60 frames in state 4 and mirror it when flagged.
    const FlorState* state = (const FlorState*)(flor + 0x248);
    switch (state->current) {
    case 0:
    case 1:
    case 10:
        break;
    default: {
        JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(flor + 0xc));
        if (state->current == 4 && state->frames >= 60) {
            if (state->frames % 4 < 2) {
                pos.x += 1.0f;
            } else {
                pos.x -= 1.0f;
            }
        }
            u8 draw[0x3c];
        f32 mirror[3][4];

        *(s32*)(draw + 0x10) = -1;
        *(s32*)(draw + 0x14) = -1;

        for (u8 i = 0; i < 16; i++) {
            draw[i] = i;
        }

        *(s32*)(draw + 0x10) = -1;
        *(s32*)(draw + 0x14) = 0;
        *(s32*)(draw + 0x18) = 0;
        draw[0x1c] = 0;
        draw[0x1d] = 0;
        draw[0x1e] = 0;
        draw[0x1f] = 1;
        draw[0x20] = 1;
        draw[0x21] = 0;
        draw[0x22] = 0;
        draw[0x23] = 0;
        draw[0x24] = 0;
        draw[0x25] = 0;
        draw[0x26] = 1;
        *(s32*)(draw + 0x28) = 3;
        draw[0x2c] = 1;
        draw[0x2d] = 0;
        draw[0x2e] = 0;
        *(s32*)(draw + 0x30) = -1;
        *(s32*)(draw + 0x34) = 0;
        *(s32*)(draw + 0x38) = 2;
        draw[0x1c] = 0;
        draw[0x1d] = 0;

        if (*(u32*)(flor + 0x230) & 0x8000) {
            f32 zero = 0.0f;
            mirror[0][3] = zero;
            mirror[1][3] = zero;
            mirror[2][3] = zero;
            mirror[0][0] = -1.0f;
            mirror[0][1] = zero;
            mirror[0][2] = zero;
            mirror[1][0] = zero;
            mirror[1][1] = 1.0f;
            mirror[1][2] = zero;
            mirror[2][0] = zero;
            mirror[2][1] = zero;
            mirror[2][2] = mirror[1][1];
            *(void**)(draw + 0x18) = mirror;
        }
        s32 frameId = *(s32*)(flor + 0x280) + 0x321;
        if (*(s32*)(flor + 0x4) < 8) {
            void* sprites = ((FlorResMgr*)*(void**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', sFlorEnemySobName);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &pos, sprites, frameId, draw, 1.0f, 1.0f);
        }
        break;
    }
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
