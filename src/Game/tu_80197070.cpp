// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80197070-8019D12C (unknown). Remaining functions are not yet decompiled.
#include "types.h"
#include "std/math.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/FormationOrbit.h"
#undef GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/PalActorLayout.h"
#include "JSystem/JParticle/JPAEmitter.h"

// from src/Game/Actor_SetVec2_0x0.cpp
// Unnamed actor cluster, part 7/9. fn_8019C4F4 - trivial 2-float setter
// (0x0/0x4), no extab.
extern "C" {

extern "C" void ApproachClamped(f32* p, f32 target, f32 a, f32 b);
extern "C" const f32 gFormationUnitScale;
extern "C" const f32 lbl_8053E374;
extern "C" const f32 lbl_8053E378;
extern "C" const f32 lbl_8053E37C;
extern "C" const f32 lbl_8053E380;
extern "C" const f32 lbl_8053E384;
extern "C" const f32 gFormationZero;
extern "C" const f32 lbl_8053E38C;
extern "C" const f32 lbl_8053E390;
extern "C" const f32 lbl_8053E394;
extern "C" const f64 lbl_8053E398;
extern "C" s32 gFormationReadyCount;
extern "C" s32 gFormationPhase;
extern "C" u8 lbl_8053ABA8;
extern "C" u8 lbl_8053AB98;
extern "C" s32 lbl_8053AB9C;
extern "C" const f32 lbl_8053E3E8;
extern "C" const f32 lbl_8053E434;
extern "C" const f32 lbl_8053E438;
extern "C" const f32 lbl_8053E43C;
// Animation/timing tables at lbl_804A2700 (separate static arrays in the original).
struct Tbl_8019 {
    s32 t0[7];
    s32 t1c[7];
    s32 t38[3];
    s32 t44[7];
    s32 t60[7];
    s32 t7c[9];
    s32 ta0[9];
    s32 tc4[3];
    s32 td0[6];
    s32 te8[6];
    s32 t100[35];
    s32 t18c[4];
    s32 t19c[5];
    s32 t1b0[5];
};
// Animation frames and how long each one is shown, per scene.
static s32 sSummonFrames[7] = {0, 1, 2, 3, 4, 5, 9};
static s32 sSummonDelays[7] = {5, 5, 60, 5, 5, 5, 5};
static s32 sSummonLoopFrames[3] = {6, 7, 8};
static s32 sLandFrames[7] = {2, 3, 4, 5, 42, 43, 0};
static s32 sLandDelays[7] = {30, 5, 5, 5, 5, 60, 20};
static s32 sSummon2Frames[9] = {0, 1, 2, 3, 4, 5, 3, 4, 5};
static s32 sSummon2Delays[9] = {5, 5, 60, 5, 5, 5, 5, 5, 5};
static s32 sSummon2LoopFrames[3] = {44, 45, 46};
static s32 sRaiseFrames[6] = {0, 1, 2, 3, 4, 5};
static s32 sRaiseDelays[6] = {8, 8, 40, 5, 5, 5};
// Walking with the orb raised: 8 frames for each direction.
static s32 sCarryFrames[32] = {
    9, 10, 11, 12, 13, 14, 15, 16, 25, 26, 27, 28, 29, 30, 31, 32,
    17, 18, 19, 20, 21, 22, 23, 24, 33, 34, 35, 36, 37, 38, 39, 40,
};
static u16 sFormationAngles[6] = {0x1800, 0x4000, 0x6800, 0x9800, 0xc000, 0xe800};
static s32 sSpinDirections[4] = {0, 2, 1, 3};
static s32 sFaintFrames[5] = {32, 33, 34, 35, 36};
static s32 sFaintDelays[5] = {3, 5, 6, 7, 30};
// A temporary copy of a vector, for callees that take one by address.
struct VecCopy_8019 {
    f32 v[3];
    VecCopy_8019() {}
    void* set(const void* src);
};
extern "C" const f32 lbl_8053E3A0;
extern "C" const f32 lbl_8053E3A8;
extern "C" const f32 lbl_8053E3D0;
extern "C" const f32 lbl_8053E3EC;
extern "C" const f32 lbl_8053E3F0;
extern "C" const f32 lbl_8053E3F4;
extern "C" const f32 lbl_8053E3F8;
extern "C" const f32 lbl_8053E3FC;
extern "C" const f32 lbl_8053E400;
extern "C" const f32 lbl_8053E404;
extern "C" const f32 lbl_8053E408;
extern "C" const f32 lbl_8053E40C;
extern "C" const f32 lbl_8053E410;
extern "C" const f32 lbl_8053E414;
extern "C" const f32 lbl_8053E418;
extern "C" const f32 lbl_8053E41C;
extern "C" const f32 lbl_8053E420;
extern "C" const f32 lbl_8053E424;
extern "C" const f32 lbl_8053E428;
extern "C" const f32 lbl_8053E42C;
extern "C" const f32 lbl_8053E430;
extern "C" void* gSoundMgr;
extern "C" u8 lbl_804A28C4[];
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern "C" void Sound_StopBgm(void* p, s32 a);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 a, s32 b, s32 c);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" const u16 gFormationGcEffectIds[];
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" s32 SpawnParticleEffect(u32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" char* gGraphicsMgr;
extern "C" void Camera_AddFocusPoint(void* p, JGeometry::TVec3<f32>* v);
extern "C" void fn_80198828(u8*);
extern "C" void fn_80197EB0(u8*);
extern "C" void fn_801979C4(u8*);
extern "C" void FormationActor_UpdateGcMember(u8*);
extern "C" void Actor_DrawSprite(u8* a, void* p2, void* p3, const void* p4, void* p5, f32 f6, f32 f7);
extern "C" void Actor_DrawSobSprite(u8* a, void* p2, void* p3, void* p4, void* p5, s32 p6, s32 p7, f32 f8, f32 f9);
extern "C" void Actor_DrawShadow(s32 idx, f32* pos, u8* p3, u32 mask, u8* p5, u32 p6, u8* p7);

struct UnkDrawRec {
    u8 field_00[0x10];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    u8 field_1F;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 field_23;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    s32 field_28;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    s32 field_30;
    s32 field_34;
    s32 field_38;
};

static const s32 drawIndices0[6] = {0x1d0, 0x1e2, 0x1d6, 0x1dc, 0x1e8, 0x1ee};
static const s32 drawIndices1[6] = {0x17f, 0x1cd, 0x199, 0x1b3, 0x1e7, 0x201};
static const char drawName0[] = "enemy_both2_sob.bin";
static const char drawName1[] = "enemy_gc_sob.bin";

extern u8 lbl_80468428[];
// Selects the enemy sprite and animation frame and submits its room-specific draw passes.
extern "C" void fn_80197070(u8* enemy) {
    switch (*(s32*)(enemy + 0x90)) {
    case 0: {
        DrawRec drawParams;
        u32 baseFrame = 0x9b;
        s32 playerMask = 7;
        if (*(s32*)(enemy + 0x23c) == 0 || (*(u32*)(enemy + 0x23c) & 2) != 0) {
            drawParams.b1f = 0;
            if (*(u8*)(enemy + 0x268) == 1) {
                baseFrame = 0x274;
            }
            if (*(s32*)(enemy + 0x230) == 0x15) {
                playerMask = -1;
            }
            Actor_DrawSprite(enemy, (u8*)drawName0, (void*)(baseFrame + *(s32*)(enemy + 0x254)), &drawParams, (void*)playerMask,
                        gFormationUnitScale, gFormationUnitScale);
        }
        break;
    }
    case 2: {
        if (*(s32*)(enemy + 0x24c) == 0) {
            DrawRec drawParams;
            drawParams.b1d = 5;
            drawParams.w30 = 0x11;
            s32 spriteFrame = *(s32*)(enemy + 0x254) + drawIndices0[*(u16*)(enemy + 0x94)];
            Actor_DrawSobSprite(enemy, (u8*)drawName0, (void*)spriteFrame, &drawParams, (void*)-1, 0, 0, gFormationUnitScale, gFormationUnitScale);
            ((u8*)&drawParams.w10)[3] = (u8)(s32)*(f32*)(enemy + 0x270);
            spriteFrame = *(s32*)(enemy + 0x254) + drawIndices0[*(u16*)(enemy + 0x94)];
            if (*(u32*)(enemy + 0x138) == 0) {
                Actor_DrawShadow(*(s32*)(enemy + 4), (f32*)(enemy + 0xc), (u8*)&drawParams, 0x407, (u8*)drawName0,
                            spriteFrame, 0);
            }
        }
        break;
    }
    case 3: {
        DrawRec drawParams;
        drawParams.b1f = 0;
        drawParams.b1d = 5;
        s32 spriteFrame = *(s32*)(enemy + 0x254) + drawIndices1[*(u16*)(enemy + 0x94)];
        Actor_DrawSprite(enemy, (u8*)drawName1, (void*)spriteFrame, &drawParams, (void*)-1, gFormationUnitScale, gFormationUnitScale);
        ((u8*)&drawParams.w10)[3] = (u8)(s32)*(f32*)(enemy + 0x270);
        spriteFrame = *(s32*)(enemy + 0x254) + drawIndices1[*(u16*)(enemy + 0x94)];
        if (*(u32*)(enemy + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(enemy + 4), (f32*)(enemy + 0xc), (u8*)&drawParams, 0x407, (u8*)drawName1,
                        spriteFrame, 0);
        }
        break;
    }
    }
}

extern "C" void fn_80197550(u8* this_) {
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    *(s32*)(this_ + 0x108) = 10000;
    ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x274), lbl_8053E374, gFormationUnitScale);
    ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x278), lbl_8053E374, gFormationUnitScale);
    ApproachClamped((f32*)(this_ + 0x14), *(f32*)(this_ + 0x26c), lbl_8053E374, gFormationUnitScale);
    ((JGeometry::TVec3<f32>*)(this_ + 0xc))->add(*(JGeometry::TVec3<f32>*)(this_ + 0x3c));
    switch (*(s32*)(this_ + 0x90)) {
    case 0:
        fn_80198828(this_);
#if defined(VERSION_G4SP01)
        if (PAL_ACTOR_50HZ()) {
            gGraphicsMgr[GRAPHICS_EXTRA_PARTICLE_TICK] = 1;
        }
#endif
        break;
    case 1:
        fn_80197EB0(this_);
        break;
    case 2:
        fn_801979C4(this_);
        pos.x += lbl_8053E378;
        pos.y -= lbl_8053E37C;
        break;
    case 3:
        FormationActor_UpdateGcMember(this_);
        pos.x += lbl_8053E378;
        pos.y -= lbl_8053E37C;
        break;
    }
    Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &pos);
    for (s32 i = 0; i < 4; i++) {
        s32* t = (s32*)(this_ + i * 4);
        if (t[0x234 / 4] > 0) {
            t[0x234 / 4]--;
        }
    }
}

// Update for a formation member of kind 3 (the GC-sprite one). It checks in once
// (gFormationReadyCount), loops its 6-frame animation every 9 ticks, and follows the
// shared gFormationPhase: at phase 2 it spawns its effects (members 0, 1 and 5 keep
// their emitters at +0x304) and waits eight seconds before moving the scene on to phase 3;
// at phase 4 it lands and drops its emitters; at phase 5 it takes its place beside
// the anchor (+0x280) and shows frame 8.
extern "C" void FormationActor_UpdateGcMember(u8* this_) {
    s32 effectBase = *(u16*)(this_ + 0x94) * 6;
    s32 i;
    u8* emitters;
    ApproachClamped((f32*)(this_ + 0x270), lbl_8053E380, lbl_8053E374, lbl_8053E384);
    switch (*(s32*)(this_ + 0x230)) {
    case 0x4f:
        gFormationReadyCount++;
        *(s32*)(this_ + 0x230) = 0x4f;
        // fall through
    case 0x50:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 9;
            *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x254) + 1;
            if (*(s32*)(this_ + 0x254) > 5) *(s32*)(this_ + 0x254) = 0;
        }
        if (gFormationPhase == 2) {
            for (i = 0, emitters = this_; i < 6; i++, emitters += 4) {
                if ((u32)i <= 1 || i == 5) {
                    if (*(u32*)(emitters + 0x304) == 0) {
                        *(s32*)(emitters + 0x304) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, gFormationGcEffectIds[effectBase + i], 0, 5, 0, 0, 1);
                    }
                } else {
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, gFormationGcEffectIds[effectBase + i], 0, 5, 0, 0, 1);
                }
            }
            *(s32*)(this_ + 0x238) = actorFrames(this_, 0x1e0);
            *(s32*)(this_ + 0x230) = 0x51;
        }
        break;
    case 0x51:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 9;
            *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x254) + 1;
            if (*(s32*)(this_ + 0x254) > 5) *(s32*)(this_ + 0x254) = 0;
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            gFormationPhase = 3;
            *(s32*)(this_ + 0x230) = 0x52;
        }
        break;
    case 0x52:
        if (gFormationPhase == 4) {
            *(f32*)(this_ + 0x26c) = gFormationZero;
            *(f32*)(this_ + 0x14) = gFormationZero;
            for (i = 0; i < 6; i++) {
                if (*(u32*)(this_ + 0x304 + i * 4) != 0) {
                    void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(this_ + 0x304 + i * 4));
                    *(s32*)(this_ + 0x304 + i * 4) = 0;
                }
            }
        }
        if (gFormationPhase == 5) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x284) - lbl_8053E38C;
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x280);
            *(f32*)(this_ + 0xc) = lbl_8053E390 * (lbl_8053E394 - (f32)*(u16*)(this_ + 0x94)) + *(f32*)(this_ + 0xc);
            *(s32*)(this_ + 0x254) = 8;
        } else if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 9;
            *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x254) + 1;
            if (*(s32*)(this_ + 0x254) > 5) *(s32*)(this_ + 0x254) = 0;
        }
        break;
    }
}

extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" s32 Actor_PlaySound(void*, u32, u32);
extern "C" const u16 lbl_804A2880[];
extern "C" const u16 lbl_804A28D8[][3];
extern "C" const f32 lbl_8053E3A0;
static inline void orbitPoint(f32& x, f32& y, const u8* p, const s16 angle, const f32 radius) {
    f32 cosine;
    f32 sine;
    x = *(const f32*)(p + 0x280);
    y = *(const f32*)(p + 0x284);
    sine = JMASinShort(angle);
    cosine = JMACosShort(angle);
    x += radius * sine;
    y += radius * cosine;
}
extern "C" const f32 lbl_8053E3A4;
extern "C" const f32 lbl_8053E3A8;
extern "C" void fn_801979C4(u8* formationActor) {
    // Move into formation, then fade out and spawn the next ZLD2 actor.
    f32 deltaY;
    f32 deltaX;
    s32 successorHandle;
    for (s32 i = 0; i < 13; i++) {
        UpdateEmitterPosition(*(void**)(formationActor + 0x304 + i * 4), formationActor + 0xc, 0, 4, 1);
    }
    *(s32*)(formationActor + 0x254) += 1;
    if (*(s32*)(formationActor + 0x254) > 5) *(s32*)(formationActor + 0x254) = 0;
    switch (*(s32*)(formationActor + 0x230)) {
    case 0x4a:
        *(f32*)(formationActor + 0x26c) = lbl_8053E38C;
        *(s32*)(formationActor + 0x230) = 0x4a;
        // Fall through to the height check.
    case 0x4b:
        if ((f32)fabs(*(f32*)(formationActor + 0x26c) - *(f32*)(formationActor + 0x14)) < gFormationUnitScale) {
            Actor_PlaySound(formationActor, 0x50009, 0);
            *(s32*)(formationActor + 0x230) = 0x4c;
        }
        break;
    case 0x4c: {
        u16 angle = sFormationAngles[*(u16*)(formationActor + 0x94)];
        deltaX = *(f32*)(formationActor + 0x280);
        deltaX += lbl_8053E3A0 * JMASinShort(angle);
        deltaY = *(f32*)(formationActor + 0x284);
        deltaY += lbl_8053E3A0 * JMACosShort(angle);
        f32 groundY = *(f32*)(formationActor + 0x10) - *(f32*)(formationActor + 0x14);
        f32 positionX = *(f32*)(formationActor + 0xc);
        deltaX -= positionX;
        deltaY -= groundY;
        f32 headingRadians = JMAAtan2Radian(deltaX, deltaY);
        s16 headingAngle = headingRadians * lbl_8053E3A4;
        *(f32*)(formationActor + 0x274) = lbl_8053E3A8 * JMASinShort(headingAngle);
        headingRadians = JMAAtan2Radian(deltaX, deltaY);
        headingAngle = headingRadians * lbl_8053E3A4;
        *(f32*)(formationActor + 0x278) = lbl_8053E3A8 * JMACosShort(headingAngle);
        if (std::sqrtf(deltaX * deltaX + deltaY * deltaY) < lbl_8053E3A8) {
            gFormationReadyCount++;
            *(s32*)(formationActor + 0x230) = 0x4d;
            *(f32*)(formationActor + 0x27c) = gFormationZero;
            *(f32*)(formationActor + 0x278) = gFormationZero;
            *(f32*)(formationActor + 0x274) = gFormationZero;
            *(f32*)(formationActor + 0x44) = gFormationZero;
            *(f32*)(formationActor + 0x40) = gFormationZero;
            *(f32*)(formationActor + 0x3c) = gFormationZero;
        }
        break;
    }
    case 0x4d:
        if (gFormationPhase == 1) {
            s32 effectOffset = *(u16*)(formationActor + 0x94) * 3;
            SpawnParticleEffect(*(u32*)(formationActor + 4), formationActor + 0xc, gFormationUnitScale, ((const u16*)((const u8*)lbl_804A28D8 + 0))[effectOffset], 0, 5, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(formationActor + 4), formationActor + 0xc, gFormationUnitScale, ((const u16*)((const u8*)lbl_804A28D8 + 2))[effectOffset], 0, 5, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(formationActor + 4), formationActor + 0xc, gFormationUnitScale, ((const u16*)((const u8*)lbl_804A28D8 + 4))[effectOffset], 0, 5, 0, 0, 1);
            *(s32*)(formationActor + 0x248) = 0;
            *(s32*)(formationActor + 0x230) = 0x4e;
        }
        break;
    case 0x4e:
        *(s32*)(formationActor + 0x248) += 1;
        Actor_PlaySound(formationActor, 0x5000b, 0);
        ApproachClamped((f32*)(formationActor + 0x270), gFormationZero, lbl_8053E374, lbl_8053E384);
        if (*(s32*)(formationActor + 0x248) == actorFrames(formationActor, 60)) {
            *(s32*)(formationActor + 0x24c) = 1;
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(formationActor + 0x304);
            if (emitter) {
                emitter->mFlags |= JPAEMIT_StopEmitting;
                emitter->mMaxFrame = 1;
                *(void**)(formationActor + 0x304) = 0;
            }
            emitter = *(JPABaseEmitter**)(formationActor + 0x308);
            if (emitter) {
                emitter->mFlags |= JPAEMIT_StopEmitting;
                emitter->mMaxFrame = 1;
                *(void**)(formationActor + 0x308) = 0;
            }
        }
        if (*(s32*)(formationActor + 0x248) == actorFrames(formationActor, 330)) {
            successorHandle = Actor_CreateByID(GetActorPool(), 0x5a4c4432, *(s32*)(formationActor + 4), formationActor + 0xc, (*(u16*)(formationActor + 0x94) << 4) | 3, -1, -1);
            if (successorHandle >= 0) {
                u8* successor = (u8*)ActorPool_GetByHandle(GetActorPool(), successorHandle);
                if (successor) {
                    *(f32*)(successor + 0x280) = *(f32*)(formationActor + 0x280);
                    *(f32*)(successor + 0x284) = *(f32*)(formationActor + 0x284);
                    *(f32*)(successor + 0x288) = *(f32*)(formationActor + 0x288);
                }
            }
            *(u8*)(formationActor + 0x11c) = 0;
        }
        break;
    }
}

extern "C" u8 IsOutsideAreaBounds(f32* p, f32 r, s32 room);

extern "C" const f32 lbl_8053E3C8;
extern "C" const f32 lbl_8053E3CC;
extern "C" const f32 lbl_8053E3D0;
extern "C" const f32 lbl_8053E3D4;
extern "C" const f32 lbl_8053E3D8;
extern "C" void gGameSharedState();
extern "C" int IsPlayerLinked(int);
extern "C" int GetPlayerLinkTargetIndex(int);
static inline void orbitSqrt(f32& squared)
{
if (squared > 0.0f) {
                    f64 guess = __frsqrte((f64)squared);
                    guess = 0.5 * guess * (3.0 - guess*guess*squared);
                    guess = 0.5 * guess * (3.0 - guess*guess*squared);
                    guess = 0.5 * guess * (3.0 - guess*guess*squared);
                    squared = (f32)(squared * guess);
                } else if (squared < 0.0) {
                    squared = NAN;
                } else if (isnan(squared)) {
                    squared = NAN;
                }
}
static inline void captureOrbitTarget(u8* p) {
    s32 id = *(s32*)(p + 0x25c);
    if (id >= 0) {
        u8* target = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (target && *(s32*)(p + 0x250) != 0) {
            f32 x = *(f32*)(target + 0xc) - *(f32*)(p + 0xc);
            f32 y = *(f32*)(target + 0x10) - *(f32*)(p + 0x10);
            f32 distance = std::sqrtf(x*x + y*y);
            if (*(s32*)(p + 0x250) >= 1 && distance <= lbl_8053E3D4) {
                *(u16*)(target + 0x94) = 5;
                --*(s32*)(p + 0x250);
                if (*(s32*)(p + 0x250) < 0) *(s32*)(p + 0x250) = 0;
                if ((u8)IsPlayerLinked(*(s32*)(p + 0x250))) {
                    *(s32*)((u8*)gGameSharedState + SHARED_STATE_OFFSET(0x1a4)) = GetPlayerLinkTargetIndex(*(s32*)(p + 0x250));
                } else {
                    *(s32*)((u8*)gGameSharedState + SHARED_STATE_OFFSET(0x1a4)) = *(s32*)(p + 0x250);
                }
                *(s32*)(p + 0x238) = 50;
                *(s32*)(p + 0x230) = 0x49;
                if (*(void**)(p + 0x304)) {
                    void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(p + 0x304));
                    *(void**)(p + 0x304) = 0;
                }
                if (*(void**)(p + 0x308)) {
                    void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(p + 0x308));
                    *(void**)(p + 0x308) = 0;
                }
            } else {
                *(s32*)(p + 0x258) = 0;
            }
        }
    }
}

extern "C" void fn_80197EB0(u8* p)
{
    s32 id;
    u8* target;
    switch (*(s32*)(p + 0x230)) {
    case 0x46:
        *(s32*)(p + 0x230) = 0x47;
    case 0x47: {
        Actor_PlaySound(p, 0x30056, 0);
        if (*(s32*)(p + 0x250) == 0 &&
            *(f32*)(p + 0x3c) == gFormationZero &&
            *(f32*)(p + 0x40) == gFormationZero) break;
        JPABaseEmitter* e = *(JPABaseEmitter**)(p + 0x30c);
        if (e) {
            e->becomeInvalidEmitter();
            *(void**)(p + 0x30c) = 0;
        }
        if (IsOutsideAreaBounds((f32*)(p + 0xc), lbl_8053E38C, *(s32*)(p + 4))) {
            *(s32*)(p + 0x258) = 0;
            break;
        }
        id = *(s32*)(p + 0x25c);
        if (id >= 0 && (target = (u8*)ActorPool_GetByHandle(GetActorPool(), id)) != 0) {
            f32 x = *(f32*)(target + 0xc) - *(f32*)(p + 0xc);
            f32 y = *(f32*)(target + 0x10) - *(f32*)(p + 0x10);
            f32 squared = x*x + y*y;
            if (std::sqrtf(squared) <= lbl_8053E3C8) {
                *(f32*)(p + 0x27c) = gFormationZero;
                *(f32*)(p + 0x278) = gFormationZero;
                *(f32*)(p + 0x274) = gFormationZero;
                *(f32*)(p + 0x44) = gFormationZero;
                *(f32*)(p + 0x40) = gFormationZero;
                *(f32*)(p + 0x3c) = gFormationZero;
                f32 direction = JMAAtan2Radian(x, y);
                direction *= lbl_8053E3A4;
                *(s32*)(p + 0x248) = (s16)direction + 0x8000;
                orbitSqrt(squared);
                *(s32*)(p + 0x24c) = (s32)squared;
                for (s32 i=0; i<13; ++i) {
                    JPABaseEmitter* emitter = *(JPABaseEmitter**)(p + 0x304 + i*4);
                    if (emitter) {
                        *(f32*)((u8*)emitter + 0xb0) = lbl_8053E3CC;
                        *(f32*)((u8*)emitter + 0xb4) = lbl_8053E3CC;
                    }
                }
                *(f32*)(p + 0x60) = lbl_8053E3D0;
                *(f32*)(p + 0x64) = lbl_8053E3D0;
                *(f32*)(p + 0x68) = lbl_8053E384;
                *(f32*)(p + 0x6c) = lbl_8053E384;
                *(s32*)(p + 0x230) = 0x48;
            }
            captureOrbitTarget(p);
        } else {
            *(s32*)(p + 0x258) = 0;
        }
        break;
    }
    case 0x48:
        Actor_PlaySound(p, 0x30056, 0);
        id = *(s32*)(p + 0x25c);
        if (id >= 0 && (target = (u8*)ActorPool_GetByHandle(GetActorPool(), id)) != 0) {
            if ((*(u32*)(target + 0xb0) & 0xff) != 0xe) {
                *(s32*)(p + 0x258) = 0;
                break;
            }
            if (*(s32*)(p + 0x250) == 0) {
                ApproachClamped((f32*)(p + 0xc),
                    *(f32*)(target + 0xc) + (f32)*(s32*)(p + 0x24c)*JMASinShort(*(s32*)(p + 0x248)),
                    lbl_8053E3D8, lbl_8053E384);
                ApproachClamped((f32*)(p + 0x10),
                    *(f32*)(target + 0x10) + (f32)*(s32*)(p + 0x24c)*JMACosShort(*(s32*)(p + 0x248)),
                    lbl_8053E3D8, lbl_8053E384);
                *(s32*)(p + 0x248) += 0x150;
            } else {
                captureOrbitTarget(p);
            }
        } else {
            *(s32*)(p + 0x258) = 0;
        }
        break;
    case 0x49:
        if (*(s32*)(p + 0x238) == 0) *(s32*)(p + 0x258) = 0;
        break;
    }
    if (*(s32*)(p + 0x258) <= 0) {
        for (s32 i=0; i<13; ++i) {
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(p + 0x304 + i*4);
            if (emitter) {
                emitter->becomeInvalidEmitter();
                *(void**)(p + 0x304 + i*4) = 0;
            }
        }
        *(u8*)(p + 0x11c) = 0;
    } else {
        for (s32 i=0; i<13; ++i) UpdateEmitterPosition(*(void**)(p + 0x304 + i*4), p + 0xc, 1, 5, 1);
    }
}

struct Vec_8019;
struct Pos_8019;
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv(void*);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv(void*);
extern "C" void fn_801F3D94(u8* a, s32 b);
extern "C" u8 fn_801F2DB4(u8* a, s32 b, s32 c, s32 d);
extern "C" void fn_801546BC(void* p);
extern "C" u8* fn_8015445C(s32 a);
extern "C" s32 fn_801545E8(u8* a);
extern "C" s32 fn_8015461C(u8* a);
extern "C" void* fn_801546D0(const void* dst, const void* src);
}
// Where the players start and are shown during the scenes.
struct ScenePositions_8019 {
    u8 pad[0x2a4];
    JGeometry::TVec3<f32> start[4];
    JGeometry::TVec3<f32> shown[4];
};
extern "C" {
extern "C" f32* fn_801544DC(u8* a);
extern "C" f32 fn_801544E4(s16 a);
extern "C" f32 fn_801544FC(s16 a);
extern "C" s16 fn_8015465C(f32 x, f32 y);
extern "C" f32 fn_80154744(void);
extern "C" f32 fn_80154378(f32 x);
extern "C" f32 fn_8015436C(f32 x);
extern "C" u8 fn_801545C0(u8* a, s32 b, s32 c);
extern "C" void fn_80154590(void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" s32 fn_80154310(u32 type, s32 owner, void* pos, s32 param, s32 a, s32 b);
extern "C" void fn_801546F4(void* dst, const void* src);
extern "C" void fn_80154558(void* dst, const void* src);
extern "C" void fn_80154528(void* box, void* out);
extern "C" void fn_8017EB44(void* v);
extern "C" void fn_8017EB1C(f32 f);
extern "C" void fn_8017EC70(void* v, f32 f);
extern "C" void fn_8017EAF8(u8* a, void* v);
extern "C" void fn_8017EAB4(void* e);
extern "C" void fn_80182660(u8* a, void* v);
extern "C" s32 fn_8018A660(void);
extern "C" u16 fn_8018A590(u8* a);
extern "C" void* fn_8018A5F0(void);
extern "C" void fn_8018A5C8(void* e, u8 alpha);
extern "C" void fn_8018E8DC(s32 a, s32 b, s32 c);
extern "C" void fn_80196D30(s32 a, s32 b);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" s32 ResolveLinkedPlayerIndex(s32 a);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 Msg_OpenMessage(s32 a, s32 b, s32 c, s32 d, JGeometry::TVec3<f32> e, s32 f);
extern "C" u8 Talk_IsFinished(s32 a, s32 b);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 fn_80236B50(s32 i);
extern "C" void fn_8023764C(s32 i, s32 a);
extern "C" void SetPlayerPoseAtPosition(s32 i, Vec_8019* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_80230BF4(s32 a, s32 b);
extern "C" void fn_802303FC(s32 a, void* p, s32 b);
extern "C" void PlayPlayerSoundByIndex(s32 a, s32 b);
extern "C" void Players_RegisterArea(void* box, s32 a, s32 b);
extern "C" void Actor_FindNearestPlayer(u8* a, s32 b, u16* ang, s32* quad, f32* dist, s32* idx, s32 c, s32 d);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 a);
extern "C" s32 lbl_8053A0E8[2];
extern "C" s32 lbl_8053A0F0[2];
extern "C" void fn_8019CECC(f32* dst, const f32* src);
extern "C" void fn_8019CEF8(void* thisPtr, u32 a, f32 b, u32 c);
extern "C" void fn_8019CEE8(u8 val);
extern "C" BOOL fn_8019CE40(s32 a, s32 b);
extern "C" void fn_8019CDC4(s32 a);
extern "C" void fn_8019CDE4(s32 a, s32 b);
extern "C" void fn_8019CD9C(void* a);
extern "C" void fn_8019CEAC(void* thisPtr, u32 val);
extern "C" u32 fn_8019CEB4(void* thisPtr);
extern "C" void fn_8019CEBC(void* thisPtr, u32 val);
extern "C" void fn_8019CEC4(void* thisPtr, u32 val);
extern "C" void fn_8019C4F4(void* thisPtr, f32 a, f32 b);
extern "C" void fn_8019C500(Pos_8019* this_, int flag);

extern "C" void fn_80198828(u8* this_) {
    JGeometry::TVec3<f32> v;
    u16 angle = 0;
    JGeometry::TVec2<f32> t;
    f32 dist;
    s32 quad;
    u8* p;
    s32 i;
    u8* a;
    u8* b;
    f32 dx;
    f32 dy;
    s32 st;
    s32 row;
    fn_801F3D94(this_, 1);
    if (*(s32*)(this_ + 0x23c) == 0) {
        st = *(s32*)(this_ + 0x230);
        if (st == 0x1f || st == 0x21) {
            if (fn_801F2DB4(this_, 0x4e554c4c, 0x4e554c4c, 0) && *(s32*)(this_ + 0x108) != 10000) {
                fn_801546BC(this_ + 0x274);
                fn_801546BC(this_ + 0x3c);
                *(s32*)(this_ + 0x230) = 0x25;
            }
        }
    }
    if (*(s32*)(this_ + 0x260) >= 0) {
        *(s32*)(this_ + 0x258) += lbl_8053AB9C / 4;
        lbl_8053AB9C = 0;
        if (*(s32*)(this_ + 0x258) > 5) {
            *(s32*)(this_ + 0x258) = 5;
        }
        a = fn_8015445C(*(s32*)(this_ + 0x260));
        if (a) {
            fn_8019CEF8(a, fn_801545E8(this_), lbl_8053E3E8, *(s32*)(this_ + 0x258));
        }
        if (*(u32*)(this_ + 0x304) != 0) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
            Actor_PlaySound(this_, 0x30058, 0);
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        }
    }
    st = *(s32*)(this_ + 0x230);
    if (st == 3 || (u32)(st - 6) <= 0xc || st == 0x13) {
        fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
        v.y += lbl_8053E3EC;
        fn_8017EB44(&v);
        fn_8017EB1C(lbl_8053E3F0);
    }
    st = *(s32*)(this_ + 0x230);
    if (st == 0x2e || (int)st == 0x2f || (u32)(st - 0x33) <= 0x10 || st == 0x44) {
        if (fn_8019CE40(7, 3)) {
            fn_8019CDC4(0xc);
            fn_8019CEE8(1);
        }
    }
    st = *(s32*)(this_ + 0x230);
    if (st == 0x2e || (int)st == 0x2f || (u32)(st - 0x33) <= 0xc || st == 0x40) {
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        Actor_PlaySound(this_, 0x5000a, 0);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
    }

    switch (*(u32*)(this_ + 0x230)) {
    case 0:
        *(s32*)(this_ + 0x234) = 3;
        if (fn_8018A660() == 0) break;
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x4a8, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x4a9, 0, 0, 0, 0, 1);
        for (i = 0, p = this_; i < 4; i++, p += 0xc) {
            if (Player_IsEnabled(i)) {
                if (i == 0) {
                    fn_8019CECC((f32*)(p + 0x2a4), (f32*)GetPlayerPosition(i));
                    *(f32*)(p + 0x2a4) = *(f32*)(this_ + 0xc) - lbl_8053E3F4;
                } else {
                    fn_8019CECC((f32*)(p + 0x2a4), (f32*)(this_ + 0x2a4));
                    *(f32*)(p + 0x2a4) = lbl_8053E38C * (f32)i + *(f32*)(p + 0x2a4);
                }
                fn_8019CECC((f32*)(p + 0x2d4), (f32*)(p + 0x2a4));
                SetPlayerPoseAtPosition(i, (Vec_8019*)(p + 0x2a4), 0xc3, 0xff, -0x80, -0x80, 1);
            }
        }
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x244) = 4;
        *(s32*)(this_ + 0x234) = actorFrames(this_, 0xb4);
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        fn_8017EB44(this_ + 0xc);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) - 1;
        if (*(s32*)(this_ + 0x244) <= 0) {
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x234) = actorFrames(this_, 0x32);
            *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x230) = 2;
        } else {
            *(s32*)(this_ + 0x234) = sFaintDelays[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
        }
        break;
    case 2:
        fn_8017EB44(this_ + 0xc);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x98) = 0;
        *(s32*)(this_ + 0x234) = 3;
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        *(s32*)(this_ + 0x230) = 3;
        break;
    case 3:
        fn_8017EB44(this_ + 0xc);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x98) == 3) {
            *(f32*)(this_ + 0x278) = lbl_8053E3F8;
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x98) = 3;
            row = *(s32*)(this_ + 0x98) * 8;
            *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
        }
        if (*(f32*)(this_ + 0x10) > *(f32*)(this_ + 0x2a8) - lbl_8053E3FC) break;
        fn_801546BC(this_ + 0x274);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x244) = 0;
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0x32)) break;
        *(s32*)(this_ + 0x248) = 0;
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= lbl_8053E38C;
        Actor_PlaySound(this_, 0x400b5, 0);
        SpawnParticleEffect(*(u32*)(this_ + 4), &v, gFormationUnitScale, 0x33b, 0, 1, 0, 0, 1);
        *(s32*)(this_ + 0x230) = 4;
    case 4:
        fn_8017EB44(this_ + 0xc);
        fn_8017EB1C(lbl_8053E3F0);
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0x32)) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 5;
    case 5:
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0xc8)) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
            fn_8017EB44(&v);
            fn_8017EB1C(lbl_8053E3F0);
            break;
        }
        *(s32*)(this_ + 0x248) = actorFrames(this_, 0xc8);
        fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
        v.y += lbl_8053E3EC;
        fn_8017EB44(&v);
        fn_8017EB1C(lbl_8053E3F0);
        *(f32*)(this_ + 0x278) = lbl_8053E3F8;
        if (*(s32*)(this_ + 0x234) == 0) {
            row = *(s32*)(this_ + 0x98) * 8;
            *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
        }
        if (*(f32*)(this_ + 0x10) > *(f32*)(this_ + 0x2a8) - lbl_8053E3A0) break;
        fn_801546BC(this_ + 0x274);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x234) = 8;
        *(s32*)(this_ + 0x98) = 3;
        *(s32*)(this_ + 0x244) = 0;
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        {
            if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2d8, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                SetPlayerPoseAtPosition(i, (Vec_8019*)GetPlayerPosition(i), 0x3f, 0xff, -0x80, -0x80, 1);
            }
        }
        *(s32*)(this_ + 0x230) = 6;
        break;
    case 6:
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        *(s32*)(this_ + 0x98) = 0;
        *(s32*)(this_ + 0x244) = 0;
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        *(s32*)(this_ + 0x234) = 8;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 7;
    case 7:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 1;
        *(s32*)(this_ + 0x254) = sSummonFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x234) = sSummonDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x244) <= 2) break;
        *(s32*)(this_ + 0x230) = 8;
        break;
    case 8:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x254) = sSummonFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x234) = sSummonDelays[*(s32*)(this_ + 0x244)];
        if (*(s32*)(this_ + 0x244) == 3) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            v.y -= lbl_8053E3FC;
            *(s32*)(this_ + 0x264) = fn_80154310(0x5a4c4432, fn_8015461C(this_), &v, 1, -1, -1);
        }
        *(s32*)(this_ + 0x98) = 0;
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x244) <= 6) break;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x98) = 3;
        *(s32*)(this_ + 0x230) = 9;
        break;
    case 9:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummonLoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0x32)) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0xa;
    case 0xa:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummonLoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        {
            if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2d9, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        }
        *(s32*)(this_ + 0x230) = 0xb;
    case 0xb:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummonLoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x230) = 0xc;
    case 0xc:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummonLoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0xb4)) break;
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        {
            if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2da, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        }
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0xd;
        break;
    case 0xd:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummonLoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        *(s32*)(this_ + 0x244) = 0;
        if (*(s32*)(this_ + 0x264) >= 0) {
            a = fn_8015445C(*(s32*)(this_ + 0x264));
            if (a) *(s32*)(a + 0x258) = 0;
            *(s32*)(this_ + 0x264) = -1;
        }
        *(s32*)(this_ + 0x230) = 0xe;
    case 0xe:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = lbl_8053A0E8[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = lbl_8053A0F0[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 1) *(s32*)(this_ + 0x244) = 1;
        }
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0x64)) break;
        *(s32*)(this_ + 0x248) = 0;
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= lbl_8053E38C;
        SpawnParticleEffect(*(u32*)(this_ + 4), &v, gFormationUnitScale, 0x33b, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29a, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29b, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29c, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29d, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x310) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x292, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x314) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x293, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x318) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x294, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x31c) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x295, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x320) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x296, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x324) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x297, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x328) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x298, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x32c) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x299, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x24c) = actorFrames(this_, 0x140);
        *(s32*)(this_ + 0x98) = 3;
        *(s32*)(this_ + 0x230) = 0xf;
    case 0xf:
        Actor_PlaySound(this_, 0x30057, 0);
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) - 1;
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < 0x14) break;
        *(s32*)(this_ + 0x244) = 0;
        *(u8*)(this_ + 0x268) = 0;
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        *(s32*)(this_ + 0x234) = 0x14;
        *(s32*)(this_ + 0x230) = 0x10;
        break;
    case 0x10:
        Actor_PlaySound(this_, 0x30057, 0);
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) - 1;
        if (*(s32*)(this_ + 0x24c) < actorFrames(this_, 0x28)) {
            *(s32*)(this_ + 0x98) = 2;
            *(s32*)(this_ + 0x244) = 0;
            Actor_PlaySound(this_, 0x400b6, 0);
            *(s32*)(this_ + 0x230) = 0x11;
            break;
        }
        if (*(s32*)(this_ + 0x244) > 2) break;
        if (*(s32*)(this_ + 0x234) != 0) break;
        st = *(s32*)(this_ + 0x98);
        if (st == 3 || st == 1) {
            *(s32*)(this_ + 0x98) = 0;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        } else if (st == 0) {
            *(s32*)(this_ + 0x98) = 1;
        }
        *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x234) = 0x14;
        break;
    case 0x11:
        Actor_PlaySound(this_, 0x30057, 0);
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) - 1;
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 1;
        *(s32*)(this_ + 0x254) = sRaiseFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x234) = sRaiseDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x244) < 2) break;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 0x12;
        break;
    case 0x12:
        Actor_PlaySound(this_, 0x30057, 0);
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) - 1;
        if (*(s32*)(this_ + 0x24c) <= 0) {
            *(s32*)(this_ + 0x24c) = 0;
            *(f32*)(this_ + 0x26c) = lbl_8053E400;
            if (*(f32*)(this_ + 0x14) > lbl_8053E404) {
                *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x26c);
                *(s32*)(this_ + 0x248) = 0;
                *(s32*)(this_ + 0x230) = 0x13;
            }
        }
        for (i = 3; i < 13; i++) {
            UpdateEmitterPosition(*(void**)(this_ + 0x304 + i * 4), this_ + 0xc, 0, 0, 1);
        }
        break;
    case 0x13:
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < 0xa) break;
        *(s32*)(this_ + 0x248) = 0;
#if defined(VERSION_G4SP01)
        if (PAL_ACTOR_50HZ()) {
            *(s32*)(this_ + 0x24c) = 480;
        } else
#endif
        {
            *(s32*)(this_ + 0x24c) = 600;
        }
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x1c1, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x330) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x1c2, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x334) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x1c3, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x1c4, 0, 0, 0, 0, 1);
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        Actor_PlaySound(this_, 0x400b8, 0);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        *(s32*)(this_ + 0x230) = 0x14;
    case 0x14:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        Actor_PlaySound(this_, 0x30059, 0);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
        v.y -= lbl_8053E408;
        fn_8017EB44(&v);
        fn_8017EB1C(lbl_8053E3F0);
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) - 1;
        if (*(s32*)(this_ + 0x24c) >= 0) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        fn_80119998(getInstance__10ScreenFadeFv(), 0x64, 0, 0, 0, 0, 0, 0);
        {
            void* e = *(void**)(this_ + 0x330);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x330) = 0;
            }
        }
        {
            void* e = *(void**)(this_ + 0x334);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x334) = 0;
            }
        }
        *(s32*)(this_ + 0x25c) = fn_80154310(0x474e4f4e, fn_8015461C(this_), this_ + 0x280, 0, -1, -1);
        if (*(s32*)(this_ + 0x25c) < 0) break;
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a) {
            fn_8019CEC4(a, fn_801545E8(this_));
        }
        {
            void* e = *(void**)(this_ + 0x304);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x304) = 0;
            }
        }
        {
            void* e = *(void**)(this_ + 0x308);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x308) = 0;
            }
        }
        *(s32*)(this_ + 0x230) = 0x15;
        break;
    case 0x15:
        if (*(s32*)(this_ + 0x25c) >= 0 && (a = fn_8015445C(*(s32*)(this_ + 0x25c))) != 0) {
            if (fn_8018A590(a) != 1) {
                *(s32*)(this_ + 0x234) = 1;
            } else {
                Actor_FindNearestPlayer(this_, fn_801545E8(this_), 0, &quad, 0, 0, 0, 0);
                if (quad >= 0) *(s32*)(this_ + 0x98) = quad;
            }
        }
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a == 0) break;
        if (fn_8018A590(a) != 2) break;
        *(f32*)(this_ + 0x26c) = gFormationZero;
        fn_8019C500((Pos_8019*)this_, 0);
        *(s32*)(this_ + 0x230) = 0x16;
        break;
    case 0x16:
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x98) = 2;
        {
            void* e = *(void**)(this_ + 0x328);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x328) = 0;
            }
        }
        {
            void* e = *(void**)(this_ + 0x32c);
            if (e) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                *(void**)(this_ + 0x32c) = 0;
            }
        }
        *(s32*)(this_ + 0x328) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a4, 0, 0, 0, 0, 1);
        *(s32*)(this_ + 0x32c) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a5, 0, 0, 0, 0, 1);
        for (s32 n = 0; n < 4; n++) {
            if (Player_IsEnabled(n) && fn_8015461C(this_) == GetPlayerRoom(n)) {
                fn_8019CECC((f32*)(this_ + n * 0xc + 0x2d4), (f32*)GetPlayerPosition(n));
                if (fn_80236B50(n)) fn_8023764C(n, 1);
            }
        }
        *(u8*)(this_ + 0x268) = 1;
        *(s32*)(this_ + 0x230) = 0x17;
    case 0x17:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= v.z;
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        for (i = 3; i < 13; i++) {
            UpdateEmitterPosition(*(void**)(this_ + 0x304 + i * 4), this_ + 0xc, 0, 0, 1);
        }
        if (*(f32*)(this_ + 0x14) < gFormationUnitScale) {
            *(s32*)(this_ + 0x248) = 0xff;
            *(f32*)(this_ + 0x14) = gFormationZero;
            *(s32*)(this_ + 0x230) = 0x30;
            break;
        }
        Actor_PlaySound(this_, 0x50003, 0);
        break;
    case 0x30:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= v.z;
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        for (i = 3; i < 13; i++) {
            UpdateEmitterPosition(*(void**)(this_ + 0x304 + i * 4), this_ + 0xc, 0, 0, 1);
        }
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) - 4;
        if (*(s32*)(this_ + 0x248) <= 0) {
            *(s32*)(this_ + 0x248) = 0;
            *(s32*)(this_ + 0x230) = 0x31;
            break;
        }
        if (*(void**)(this_ + 0x328)) fn_8018A5C8(*(void**)(this_ + 0x328), *(s32*)(this_ + 0x248));
        if (*(void**)(this_ + 0x32c)) fn_8018A5C8(*(void**)(this_ + 0x32c), *(s32*)(this_ + 0x248));
        break;
    case 0x31:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= v.z;
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x254) = sLandFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x234) = sLandDelays[*(s32*)(this_ + 0x244)];
        if (*(s32*)(this_ + 0x244) == 1) {
            void* e;
            for (s32 n = 0; n < 13; n++) {
                e = *(void**)(this_ + 0x304 + n * 4);
                if (e) {
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), e);
                    *(void**)(this_ + 0x304 + n * 4) = 0;
                }
            }
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29e, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x29f, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a0, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a1, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a2, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, gFormationUnitScale, 0x2a3, 0, 0, 0, 0, 1);
            Actor_PlaySound(this_, 0x50068, 0);
        }
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x244) <= 6) break;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x230) = 0x32;
        break;
    case 0x32:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= v.z;
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        {
            if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2db, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        }
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x18;
        break;
    case 0x18:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x230) = 0x19;
        break;
    case 0x19:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummon2Frames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = sSummon2Delays[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 8) {
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x248) = 1;
            }
        }
        if (*(s32*)(this_ + 0x244) == 3 && *(s32*)(this_ + 0x234) == 0x28 && *(s32*)(this_ + 0x264) < 0) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            v.y -= lbl_8053E3FC;
            *(s32*)(this_ + 0x264) = fn_80154310(0x5a4c4432, fn_8015461C(this_), &v, 1, -1, -1);
        }
        if (*(s32*)(this_ + 0x248) == 0) break;
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummon2LoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2dc, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x1a;
        break;
    case 0x1a:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummon2LoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a) fn_8019CEBC(a, 0xb);
        *(s32*)(this_ + 0x230) = 0x1b;
        break;
    case 0x1b:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x254) = sSummon2LoopFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 5;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 0;
        }
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a == 0) break;
        if (fn_8018A590(a) == 4) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8017EC70(&v, gFormationUnitScale);
            fn_8017EB1C(lbl_8053E3F0);
        }
        fn_801544DC(a);
        fn_801544DC(a);
        if (fn_8018A590(a) != 3) break;
        fn_8019CECC((f32*)(this_ + 0x28c), (f32*)(this_ + 0xc));
        fn_80154590(this_ + 0x80, -16.0f, -16.0f, 16.0f, 16.0f);
        *(s32*)(this_ + 0x230) = 0x1c;
        break;
    case 0x1c:
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(s32*)(this_ + 0x23c) = 0;
        *(s32*)(this_ + 0x240) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x98) = 2;
        *(f32*)(this_ + 0x278) = gFormationUnitScale;
        *(s32*)(this_ + 0x230) = 0x1d;
    case 0x1d:
        if (*(s32*)(this_ + 0x264) >= 0) {
            a = fn_8015445C(*(s32*)(this_ + 0x264));
            if (a) {
                fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
                v.y -= lbl_8053E408;
                *(s32*)(a + 0x25c) = *(s32*)(this_ + 0x25c);
                fn_80182660(a, &v);
            }
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            row = *(s32*)(this_ + 0x98) * 8;
            *(s32*)(this_ + 0x254) = sCarryFrames[row + *(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
        }
        if (!fn_801545C0(this_, 0, 0)) break;
        fn_801546BC(this_ + 0x274);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x230) = 0x1e;
        break;
    case 0x1e:
        fn_8019CECC((f32*)(this_ + 0x298), (f32*)(this_ + 0x28c));
        *(f32*)(this_ + 0x298) += lbl_8053E410 - lbl_8053E414 * fn_80154744();
        *(f32*)(this_ + 0x29c) += lbl_8053E38C * fn_80154744() + lbl_8053E418;
        dx = *(f32*)(this_ + 0x298) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x29c) - *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x274) = lbl_8053E41C * fn_801544FC(fn_8015465C(dx, dy));
        *(f32*)(this_ + 0x278) = lbl_8053E41C * fn_801544E4(fn_8015465C(dx, dy));
        *(s32*)(this_ + 0x98) = ClassifyBamAngleToQuadrant(fn_8015465C(dx, dy));
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x238) = 0;
        if (*(s32*)(this_ + 0x264) < 0) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            v.y -= lbl_8053E3FC;
            *(s32*)(this_ + 0x264) = fn_80154310(0x5a4c4432, fn_8015461C(this_), &v, 1, -1, -1);
        }
        *(u8*)(this_ + 0x268) = 1;
        *(s32*)(this_ + 0x230) = 0x1f;
    case 0x1f:
        if (*(s32*)(this_ + 0x234) == 0) {
            row = *(s32*)(this_ + 0x98) * 8;
            *(s32*)(this_ + 0x254) = sCarryFrames[row + *(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
        }
        if (*(s32*)(this_ + 0x264) >= 0) {
            a = fn_8015445C(*(s32*)(this_ + 0x264));
            if (a) {
                fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
                v.y -= lbl_8053E408;
                *(s32*)(a + 0x25c) = *(s32*)(this_ + 0x25c);
                fn_80182660(a, &v);
            }
        }
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a && fn_8019CEB4(a) == 0xe && *(s32*)(this_ + 0x264) >= 0) {
            *(s32*)(this_ + 0x230) = 0x22;
            break;
        }
        if (fn_801545C0(this_, 0, 0)) {
            fn_801546BC(this_ + 0x274);
            fn_801546BC(this_ + 0x3c);
            *(s32*)(this_ + 0x230) = 0x20;
            break;
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) && fn_8015461C(this_) == GetPlayerRoom(i)) {
                dx = ((f32*)GetPlayerPosition(i))[0] - *(f32*)(this_ + 0xc);
                dy = ((f32*)GetPlayerPosition(i))[1] - *(f32*)(this_ + 0x10);
                if (fn_80154378(dx * dx + dy * dy) < lbl_8053E3F4) {
                    angle = fn_8015465C(dx, dy) + 0x8000;
                    quad = ClassifyBamAngleToQuadrant(fn_8015465C(dx, dy));
                    *(f32*)(this_ + 0x274) = lbl_8053E420 * fn_801544FC((s16)angle);
                    *(f32*)(this_ + 0x278) = lbl_8053E420 * fn_801544E4((s16)angle);
                    *(s32*)(this_ + 0x238) = 0x14;
                    *(s32*)(this_ + 0x98) = quad ^ 1;
                    return;
                }
            }
        }
        if (lbl_8053E418 + *(f32*)(this_ + 0x290) > *(f32*)(this_ + 0x10) || *(s32*)(this_ + 0x238) == 1) {
            s16 heading;
            s32 r = lbl_8053E424 - lbl_8053E428 * fn_80154744();
            heading = r;
            *(s32*)(this_ + 0x238) = 10;
            *(f32*)(this_ + 0x274) = lbl_8053E41C * fn_801544FC(heading);
            *(f32*)(this_ + 0x278) = lbl_8053E41C * fn_801544E4(heading);
            *(s32*)(this_ + 0x98) = ClassifyBamAngleToQuadrant((u16)r);
        }
        break;
    case 0x20:
        *(s32*)(this_ + 0x98) = 3;
        *(s32*)(this_ + 0x254) = sCarryFrames[*(s32*)(this_ + 0x98) * 8];
        *(s32*)(this_ + 0x230) = 0x21;
    case 0x21:
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a && fn_8019CEB4(a) == 0xe && *(s32*)(this_ + 0x264) >= 0) {
            *(s32*)(this_ + 0x230) = 0x22;
            break;
        }
        Actor_FindNearestPlayer(this_, fn_801545E8(this_), &angle, &quad, &dist, 0, 0, 0);
        if (quad < 0) break;
        if (dist > lbl_8053E3EC) {
            *(s32*)(this_ + 0x98) = quad;
            *(s32*)(this_ + 0x254) = sCarryFrames[*(s32*)(this_ + 0x98) * 8];
            *(s32*)(this_ + 0x230) = 0x1e;
        }
        break;
    case 0x22:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        v.y -= lbl_8053E38C;
        SpawnParticleEffect(*(u32*)(this_ + 4), &v, gFormationUnitScale, 0x33b, 0, 1, 0, 0, 1);
        fn_801546BC(this_ + 0x274);
        fn_801546BC(this_ + 0x3c);
        *(u8*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x230) = 0x23;
    case 0x23:
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a == 0) break;
        *(s32*)(this_ + 0x98) = 3;
        *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        if (*(s32*)(this_ + 0x264) >= 0) {
            b = fn_8015445C(*(s32*)(this_ + 0x264));
            if (b) {
                JGeometry::TVec3<f32> d;
                fn_801546BC(&d);
                dx = fn_801544DC(a)[0] - fn_801544DC(b)[0];
                dy = fn_801544DC(a)[1] - (fn_801544DC(b)[1] - fn_801544DC(b)[2]);
                d.x = lbl_8053E3A8 * fn_801544FC(fn_8015465C(dx, dy));
                d.y = lbl_8053E3A8 * fn_801544E4(fn_8015465C(dx, dy));
                fn_8017EAF8(b, &d);
                fn_8019CECC((f32*)(b + 0x274), &d.x);
                fn_8019CEAC(b, 0x11);
            }
        }
        *(s32*)(this_ + 0x234) = 0x14;
        *(s32*)(this_ + 0x230) = 0x24;
        break;
    case 0x24:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x98) = 3;
            *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        }
        a = fn_8015445C(*(s32*)(this_ + 0x25c));
        if (a) {
            if (fn_8018A590(a) == 6) {
                *(s32*)(this_ + 0x230) = 0x2e;
                break;
            }
            if (fn_8018A590(a) == 5) break;
        } else {
            *(s32*)(this_ + 0x230) = 0x2e;
            break;
        }
        if (*(s32*)(this_ + 0x264) < 0) break;
        if (fn_8015445C(*(s32*)(this_ + 0x264)) != 0) break;
        *(s32*)(this_ + 0x264) = -1;
        *(s32*)(this_ + 0x230) = 0x1e;
        break;
    case 0x25:
        *(u8*)(this_ + 0x268) = 0;
        fn_801546BC(this_ + 0x274);
        fn_801546BC(this_ + 0x3c);
        Actor_PlaySound(this_, 0x400b6, 0);
        *(f32*)(this_ + 0x44) = lbl_8053E384;
        *(s32*)(this_ + 0x230) = 0x26;
        break;
    case 0x26:
        if (*(s32*)(this_ + 0x264) >= 0) {
            a = fn_8015445C(*(s32*)(this_ + 0x264));
            if (a) *(s32*)(a + 0x258) = 0;
            *(s32*)(this_ + 0x264) = -1;
        }
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - gFormationUnitScale;
            break;
        }
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) - 1;
        if (*(s32*)(this_ + 0x258) > 0) {
            *(s32*)(this_ + 0x23c) = 300;
            *(s32*)(this_ + 0x230) = 0x1e;
            break;
        }
        *(s32*)(this_ + 0x230) = 0x27;
        break;
    case 0x27:
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(s32*)(this_ + 0x23c) = 0;
        *(s32*)(this_ + 0x240) = 0;
        Actor_PlaySound(this_, 0x400b7, 0);
        for (i = 0; i < 4; i++) {
            if (*(s32*)(this_ + 0x98) == sSpinDirections[i]) {
                *(s32*)(this_ + 0x244) = i;
                *(s32*)(this_ + 0x234) = 8;
                *(s32*)(this_ + 0x230) = 0x28;
                break;
            }
        }
        break;
    case 0x28:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 3;
            *(s32*)(this_ + 0x234) = 8;
            *(s32*)(this_ + 0x98) = sSpinDirections[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
            if (*(s32*)(this_ + 0x248) >= 0xc && *(s32*)(this_ + 0x98) == 0) {
                *(s32*)(this_ + 0x230) = 0x29;
                break;
            }
        }
        *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        break;
    case 0x29:
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x234) = sFaintDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x230) = 0x2a;
    case 0x2a:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x244) > 4) {
            *(s32*)(this_ + 0x244) = 0;
            lbl_8053ABA8 = 1;
            *(s32*)(this_ + 0x230) = 0x2b;
            break;
        }
        *(s32*)(this_ + 0x234) = sFaintDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
        break;
    case 0x2b:
        if (lbl_8053AB98 != 1) break;
        lbl_8053ABA8 = 0;
        lbl_8053AB98 = 0;
        *(s32*)(this_ + 0x230) = 0x2c;
        break;
    case 0x2c:
        *(s32*)(this_ + 0x244) = 4;
        *(s32*)(this_ + 0x234) = sFaintDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x230) = 0x2d;
    case 0x2d:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
        if (*(s32*)(this_ + 0x258) > 5) *(s32*)(this_ + 0x258) = 5;
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) - 1;
        if (*(s32*)(this_ + 0x244) < 0) {
            *(s32*)(this_ + 0x258) = 5;
            *(s32*)(this_ + 0x230) = 0x1e;
            break;
        }
        *(s32*)(this_ + 0x234) = sFaintDelays[*(s32*)(this_ + 0x244)];
        *(s32*)(this_ + 0x254) = sFaintFrames[*(s32*)(this_ + 0x244)];
        break;
    case 0x2e:
        *(s32*)(this_ + 0x258) = 5;
        *(u8*)(this_ + 0x268) = 0;
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        *(f32*)(this_ + 0x10) += lbl_8053E42C;
        *(s32*)(this_ + 0x98) = 2;
        *(f32*)(this_ + 0x284) -= lbl_8053E3EC;
        if (*(u32*)(this_ + 0x304) == 0) {
            *(s32*)(this_ + 0x304) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x40d, 0, 6, 0, 0, 1);
        }
        if (*(u32*)(this_ + 0x308) == 0) {
            *(s32*)(this_ + 0x308) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x40e, 0, 6, 0, 0, 1);
        }
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        fn_8019C500((Pos_8019*)this_, 1);
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(s32*)(this_ + 0x23c) = 0;
        *(s32*)(this_ + 0x240) = 0;
        *(s32*)(this_ + 0x234) = actorFrames(this_, 0x46);
        *(s32*)(this_ + 0x238) = actorFrames(this_, 0x46);
        *(s32*)(this_ + 0x230) = 0x2f;
    case 0x2f:
        if (*(u8*)(this_ + 0x268) == 0) {
            fn_8017EC70(this_ + 0xc, gFormationUnitScale);
            fn_8017EB1C(lbl_8053E3F0);
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(u8*)(this_ + 0x268) = 1;
            *(s32*)(this_ + 0x254) = sRaiseFrames[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x234) = sRaiseDelays[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) > 2) *(s32*)(this_ + 0x244) = 2;
        }
        if (*(u8*)(this_ + 0x268) != 1) break;
        if (*(s32*)(this_ + 0x238) != 0) break;
        {
            s32 k;
            ScenePositions_8019* scene = (ScenePositions_8019*)this_;
            s32 id;
            fn_8019CECC(&v.x, (f32*)(this_ + 0x2a4));
            v.y -= lbl_8053E38C;
            k = *(s32*)(this_ + 0x248) & 3;
            f32 zero = 0.0f;
            if (scene->start[k].x != zero || scene->start[k].y != zero) {
                fn_8019CECC(&v.x, &scene->start[k].x);
            }
            id = fn_80154310(0x5a4c4432, fn_8015461C(this_), &v, (*(s32*)(this_ + 0x248) << 4) | 2, -1, -1);
            if (id < 0) break;
            a = fn_8015445C(id);
            if (a) fn_8019CECC((f32*)(a + 0x280), (f32*)(this_ + 0x280));
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
            *(s32*)(this_ + 0x238) = actorFrames(this_, 0x32);
            if (*(s32*)(this_ + 0x248) > 5) *(s32*)(this_ + 0x230) = 0x33;
        }
        break;
    case 0x33:
        if (gFormationReadyCount < 6) break;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(s32*)(this_ + 0x234) = actorFrames(this_, 0x32);
        *(s32*)(this_ + 0x230) = 0x34;
        break;
    case 0x34:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 0;
        *(s32*)(this_ + 0x234) = actorFrames(this_, 0xf);
        if (*(s32*)(this_ + 0x98) == 2) {
            *(s32*)(this_ + 0x98) = 0;
        } else if (*(s32*)(this_ + 0x98) == 0) {
            *(s32*)(this_ + 0x98) = 3;
            *(s32*)(this_ + 0x234) = actorFrames(this_, 0x32);
            *(s32*)(this_ + 0x230) = 0x35;
        }
        *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        break;
    case 0x35:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 1;
        *(s32*)(this_ + 0x254) = sCarryFrames[*(s32*)(this_ + 0x98) * 8];
        gFormationReadyCount = 0;
        gFormationPhase = 1;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x36;
        break;
    case 0x36:
        if (gFormationReadyCount < 6) break;
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) <= actorFrames(this_, 0x3c)) break;
        gFormationReadyCount = 0;
        *(s32*)(this_ + 0x248) = 0;
        gFormationPhase = 2;
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        Actor_PlaySound(this_, 0x5000c, 0);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x230) = 0x37;
        break;
    case 0x37:
        if (gFormationPhase != 3) break;
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 0;
        st = *(s32*)(this_ + 0x98);
        if (st == 3) {
            *(s32*)(this_ + 0x98) = 0;
        } else if (st == 0) {
            *(s32*)(this_ + 0x98) = 2;
        } else if (st == 2) {
            *(s32*)(this_ + 0x230) = 0x38;
            break;
        }
        *(s32*)(this_ + 0x234) = 8;
        *(s32*)(this_ + 0x254) = *(s32*)(this_ + 0x98) * 8;
        break;
    case 0x38:
        fn_8017EC70(this_ + 0xc, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2de, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        *(s32*)(this_ + 0x230) = 0x39;
    case 0x39:
        fn_8017EC70(this_ + 0xc, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        *(s32*)(this_ + 0x244) = 0;
        *(s32*)(this_ + 0x234) = 0x14;
        *(s32*)(this_ + 0x230) = 0x3a;
    case 0x3a:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(u8*)(this_ + 0x268) = 0;
        if (*(s32*)(this_ + 0x98) == 2) {
            *(s32*)(this_ + 0x98) = 0;
            *(s32*)(this_ + 0x234) = 8;
        } else if (*(s32*)(this_ + 0x98) == 0) {
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
            *(f32*)(this_ + 0x274) = lbl_8053E41C;
            if (lbl_8053E3EC + *(f32*)(this_ + 0x280) < *(f32*)(this_ + 0xc)) {
                fn_801546BC(this_ + 0x274);
                fn_801546BC(this_ + 0x3c);
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x98) = 2;
                *(s32*)(this_ + 0x238) = 0x1e;
                for (i = 0; i < 4; i++) {
                    fn_8019CECC(&((ScenePositions_8019*)this_)->shown[i].x, &((ScenePositions_8019*)this_)->start[i].x);
                }
                *(s32*)(this_ + 0x230) = 0x3b;
            }
        }
        row = *(s32*)(this_ + 0x98) * 8;
        *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
        break;
    case 0x3b:
        fn_8019CECC(&v.x, (f32*)(this_ + 0x2a4));
        v.x = *(f32*)(this_ + 0x280) - lbl_8053E430;
        for (s32 n = 0; n < 4; n++) {
            if (Player_IsEnabled(n) && fn_8015461C(this_) == GetPlayerRoom(n)) {
                ApproachClamped(&((ScenePositions_8019*)this_)->shown[n].x, v.x, lbl_8053E374, gFormationUnitScale);
                ApproachClamped(&((ScenePositions_8019*)this_)->shown[n].y, v.y, lbl_8053E374, gFormationUnitScale);
                SetPlayerPoseAtPosition(n, (Vec_8019*)&((ScenePositions_8019*)this_)->shown[n], 0x3f, 0xff, -0x80, -0x80, 1);
            }
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        for (i = 1; i < 4; i++) {
            if (Player_IsEnabled(i) && fn_8015461C(this_) == GetPlayerRoom(i)) {
                SetPlayerPoseAtPosition(i, (Vec_8019*)GetPlayerPosition(i), 0x122, 0xff, -0x80, -0x80, 1);
            }
        }
        fn_8019CECC((f32*)(this_ + 0x2d4), (f32*)GetPlayerPosition(0));
        *(f32*)(this_ + 0x29c) = *(f32*)(this_ + 0x2d8) - lbl_8053E3EC;
        *(s32*)(this_ + 0x230) = 0x3c;
        break;
    case 0x3c:
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        ApproachClamped((f32*)(this_ + 0x2d8), *(f32*)(this_ + 0x29c), lbl_8053E374, gFormationUnitScale);
        fn_80230BF4(0, 3);
        fn_802303FC(0, this_ + 0x2d4, 0xff);
        if (fn_8015436C(*(f32*)(this_ + 0x29c) - *(f32*)(this_ + 0x2d8)) > gFormationUnitScale) break;
        *(s32*)(this_ + 0x238) = 8;
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x3d;
        break;
    case 0x3d:
        if (*(s32*)(this_ + 0x248) == 0) {
            SetPlayerPoseAtPosition(0, (Vec_8019*)GetPlayerPosition(0), 0x3f, 0xff, -0x80, -0x80, 1);
        } else if (*(s32*)(this_ + 0x248) == 1) {
            SetPlayerPoseAtPosition(0, (Vec_8019*)GetPlayerPosition(0), 0x3c, 0xff, -0x80, -0x80, 1);
        } else {
            SetPlayerPoseAtPosition(0, (Vec_8019*)GetPlayerPosition(0), 0x3e, 0xff, -0x80, -0x80, 1);
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x238) = 8;
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) == 2) *(s32*)(this_ + 0x238) = 0x14;
        if (*(s32*)(this_ + 0x248) < 3) break;
        *(s32*)(this_ + 0x238) = 0;
        *(s32*)(this_ + 0x248) = 0;
        PlayPlayerSoundByIndex(0, 0x2000e);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        *(s32*)(this_ + 0x230) = 0x3e;
        break;
    case 0x3e:
        if (*(s32*)(this_ + 0x238) != 0) break;
        SetPlayerPoseAtPosition(0, (Vec_8019*)GetPlayerPosition(0), *(s32*)(this_ + 0x248) + 0x31a, 0xff, -0x80, -0x80, 1);
        if (*(s32*)(this_ + 0x248) == 0) {
            *(s32*)(this_ + 0x238) = 8;
        } else if (*(s32*)(this_ + 0x248) == 1) {
            *(s32*)(this_ + 0x238) = 3;
        } else if (*(s32*)(this_ + 0x248) == 2) {
            *(s32*)(this_ + 0x238) = 0x1e;
        }
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < 3) break;
        *(s32*)(this_ + 0x230) = 0x3f;
        break;
    case 0x3f:
        if (*(s32*)(this_ + 0x238) != 0) break;
        fn_8017EC70(this_ + 0x280, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2df, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        *(s32*)(this_ + 0x230) = 0x40;
        break;
    case 0x40:
        fn_8017EC70(this_ + 0x280, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        if (*(void**)(this_ + 0x308)) {
            fn_8017EAB4(*(void**)(this_ + 0x308));
            *(void**)(this_ + 0x308) = 0;
        }
        fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
        fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
        Actor_PlaySound(this_, 0x50061, 0);
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f4, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f5, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f6, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f7, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f8, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3f9, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3fa, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x3fb, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), GetPlayerPosition(0), gFormationUnitScale, 0, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), GetPlayerPosition(0), gFormationUnitScale, 1, 0, 6, 0, 0, 1);
        *(s32*)(this_ + 0x30c) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x12, 0, 6, 0, 0, 1);
        *(s32*)(this_ + 0x310) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x13, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x40f, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x410, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x411, 0, 6, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0x280, gFormationUnitScale, 0x412, 0, 6, 0, 0, 1);
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x41;
        break;
    case 0x41:
        *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 600)) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
            Actor_PlaySound(this_, 0x5000a, 0);
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        }
#if defined(VERSION_G4SP01)
        // The 50 Hz sound cue precedes the emitter cutoff by 25 frames.
        if (PAL_ACTOR_50HZ()) {
            if (*(s32*)(this_ + 0x248) == 475) {
                fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
                fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
                Actor_PlaySound(this_, 0x5000e, 0);
                fn_8019CECC((f32*)(this_ + 0xc), &v.x);
            }
        } else if (*(s32*)(this_ + 0x248) == 600) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
            Actor_PlaySound(this_, 0x5000e, 0);
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        }
#endif
        if (*(s32*)(this_ + 0x248) == actorFrames(this_, 600)) {
            if (*(void**)(this_ + 0x304)) {
                fn_8017EAB4(*(void**)(this_ + 0x304));
                *(void**)(this_ + 0x304) = 0;
            }
#if !defined(VERSION_G4SP01)
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
            Actor_PlaySound(this_, 0x5000e, 0);
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
#endif
        }
        if (*(s32*)(this_ + 0x248) == actorFrames(this_, 0x29e)) {
            fn_80196D30(actorFrames(this_, 0x14a), 0);
        }
        if (*(s32*)(this_ + 0x248) == actorFrames(this_, 0x3de)) {
            gFormationPhase = 4;
            Actor_PlaySound(this_, 0x5000f, 0);
            fn_8018E8DC(1, 1, 0xff);
        }
        if (*(s32*)(this_ + 0x248) == actorFrames(this_, 1000)) {
            fn_8019CECC(&v.x, (f32*)(this_ + 0xc));
            fn_8019CECC((f32*)(this_ + 0xc), (f32*)(this_ + 0x280));
            Actor_PlaySound(this_, 0x50060, 0);
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        }
        if (*(s32*)(this_ + 0x248) < actorFrames(this_, 0x5a0)) break;
        fn_80119998(getInstance__10ScreenFadeFv(), actorFrames(this_, 0x64), 0, 2, 0, 0, actorFrames(this_, 0x64), 0);
        SetPlayerPoseAtPosition(0, (Vec_8019*)GetPlayerPosition(0), 0x3f, 0xff, -0x80, -0x80, 1);
        *(s32*)(this_ + 0x238) = actorFrames(this_, 200);
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x230) = 0x42;
        break;
    case 0x42:
        if (*(s32*)(this_ + 0x238) == actorFrames(this_, 0x32)) {
            gFormationPhase = 5;
            fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
            v.y += lbl_8053E38C;
            fn_8019CECC((f32*)(this_ + 0xc), &v.x);
            fn_8019C500((Pos_8019*)this_, 0);
        }
        if (*(s32*)(this_ + 0x238) != 0) {
            if (*(s32*)(this_ + 0x238) < actorFrames(this_, 0x32)) {
                fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
                v.y += lbl_8053E38C;
                fn_8019CECC((f32*)(this_ + 0xc), &v.x);
                fn_8017EC70(&v, gFormationUnitScale);
                fn_8017EB1C(lbl_8053E3F0);
            }
            break;
        }
        *(s32*)(this_ + 0x230) = 0x43;
    case 0x43:
        fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
        v.y += lbl_8053E38C;
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        fn_801546BC(&v);
        v.y = lbl_8053E3D0;
        if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2e0, fn_801545E8(this_), fn_8015461C(this_), v, 0x4102)) break;
        *(s32*)(this_ + 0x230) = 0x44;
        break;
    case 0x44:
        fn_8019CECC(&v.x, (f32*)(this_ + 0x280));
        v.y += lbl_8053E38C;
        fn_8019CECC((f32*)(this_ + 0xc), &v.x);
        fn_8017EC70(&v, gFormationUnitScale);
        fn_8017EB1C(lbl_8053E3F0);
        fn_8019C500((Pos_8019*)this_, 0);
        PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(this_), fn_801545E8(this_), 0, 0);
        if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(this_))) break;
        fn_8019CDE4(7, 3);
        fn_8019CD9C((void*)0xc);
        fn_8019CEE8(1);
        *(s32*)(this_ + 0x230) = 0x45;
    case 0x45:
        break;
    }

    st = *(s32*)(this_ + 0x230);
    if (st == 0x1f || st == 0x21 || (u32)(st - 0x23) <= 1 || st == 0x26 || st == 0x2d) {
        f32 box[4];
        f32 ofs[2];
        fn_801546F4(box, this_ + 0x60);
        fn_8019C4F4(ofs, *(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
        fn_80154558(&box[0], ofs);
        fn_80154558(&box[2], ofs);
        fn_80154528(box, &t);
        Players_RegisterArea(box, fn_8015461C(this_), fn_801545E8(this_));
    }
    if (*(s32*)(this_ + 0x230) == 3) {
        *(u8*)(this_ + 0x268) = 0;
        if (*(s32*)(this_ + 0x234) == 0) {
            row = *(s32*)(this_ + 0x98) * 8;
            *(s32*)(this_ + 0x254) = row + *(s32*)(this_ + 0x244);
            *(s32*)(this_ + 0x234) = 3;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) & 7;
        }
    }
}

void fn_8019C4F4(void* thisPtr, f32 a, f32 b) { *(f32*)((char*)thisPtr + 0x0) = a; *(f32*)((char*)thisPtr + 0x4) = b; }

}

// from src/Game/SetField_0xb0.cpp
extern "C" {

// fn_8019CEAC(this, val) - trivial setter for this->0xb0.
void fn_8019CEAC(void* thisPtr, u32 val) {
	*(u32*)((char*)thisPtr + 0xb0) = val;
}

// fn_8019CEB4(this) - trivial getter for this->0xb0.
u32 fn_8019CEB4(void* thisPtr) {
	return *(u32*)((char*)thisPtr + 0xb0);
}

// fn_8019CEBC(this, val) - trivial setter for this->0x28c.
void fn_8019CEBC(void* thisPtr, u32 val) {
	*(u32*)((char*)thisPtr + 0x28c) = val;
}

// fn_8019CEC4(this, val) - trivial setter for this->0x2f8.
void fn_8019CEC4(void* thisPtr, u32 val) {
	*(u32*)((char*)thisPtr + 0x2f8) = val;
}

}

// from src/Game/GlobalMgr_SetByte_0x24d.cpp
// fn_8019CEE8(val) - writes a byte into the global manager struct
// (gGameSharedState) at +0x24d. Address-only reference (lis/addi, not
// @sda21) - declared as a zero-arg function to dodge MWCC's small-data-
// eligible heuristic, matching the established fix from fn_802150B8.
extern "C" void gGameSharedState();

extern "C" {

void fn_8019CEE8(u8 val) {
	*(u8*)((char*)gGameSharedState + SHARED_FLAG_OFFSET(0x24d)) = val;
}

// fn_8019CEF8(this, a, b, c) - trivial 3-field setter.
void fn_8019CEF8(void* thisPtr, u32 a, f32 b, u32 c) {
	char* p = (char*)thisPtr;
	*(u32*)(p + 0x250) = a;
	*(f32*)(p + 0x254) = b;
	*(u32*)(p + 0x24c) = c;
}

}

// Small (inline-style) accessors.
extern char* gGameContext;
extern "C" void fn_8013670C(void* game, void* a);
struct SaveSlot8050 { u8 pad[0x28]; u32 flags; u8 pad2[0xc8 - 0x2c]; };
struct Save8050 { u8 pad[0x10]; s32 cur; };
extern Save8050 gSaveSlots;

extern "C" void fn_8019CD9C(void* a) { fn_8013670C(gGameContext, a); }
extern "C" void fn_8019CDC4(s32 a) {
    char* g = gGameContext;
    *(u8*)(g + 0x85) = 1;
    *(s32*)(g + 0x74) = 0;
    *(s32*)(g + 0x78) = 0;
    *(s32*)(g + 0x54) = a;
}
extern "C" void fn_8019CDE4(s32 a, s32 b) {
    if (a < 0 || a > 7) return;
    if (b < 0 || b > 3) return;
    ((SaveSlot8050*)((u8*)&gSaveSlots + gSaveSlots.cur * 0xc8))->flags |= 1 << (b + a * 4);
}
inline SaveSlot8050* curSlot8050() { return (SaveSlot8050*)((u8*)&gSaveSlots + gSaveSlots.cur * 0xc8); }
extern "C" BOOL fn_8019CE40(s32 a, s32 b) {
    if (a < 0 || a > 7) return FALSE;
    if (b < 0 || b > 3) return FALSE;
    return (1 << (b + a * 4)) & curSlot8050()->flags ? TRUE : FALSE;
}
extern "C" void fn_8019CECC(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern u8 lbl_8053AB98;
extern u8 lbl_8053ABA8;

struct Handles_tu_80197070 { u8 pad[0x304]; void* h[13]; };
// TU_80197070 destructor
extern void* __vt__4ZLD2[];
extern "C" void* fn_8019C7EC(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4ZLD2;
        for (int i = 0; i < 13; i++) {
            ReleaseEmitter(((Handles_tu_80197070*)this_)->h[i]);
        }
        if (*(s32*)(this_ + 0x90) == 0) {
            fn_802D7440(GetAreaManager(), 1);
            lbl_8053AB98 = 0;
            lbl_8053ABA8 = 0;
#if defined(VERSION_G4SP01)
            if (PAL_ACTOR_50HZ()) {
                gGraphicsMgr[GRAPHICS_EXTRA_PARTICLE_TICK] = 0;
            }
#endif
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Initialize the actor's spawn variant, collision bounds, and particle effects.
extern "C" void fn_8019C8A4(u8* actor) {
    u8* self = actor;
    lbl_8053ABA8 = 0;
    *(f32*)(self + 0x60) = lbl_8053E434;
    *(f32*)(self + 0x64) = lbl_8053E434;
    *(f32*)(self + 0x68) = lbl_8053E438;
    *(f32*)(self + 0x6c) = lbl_8053E438;
    *(f32*)(self + 0x80) = lbl_8053E434;
    *(f32*)(self + 0x84) = lbl_8053E434;
    *(f32*)(self + 0x88) = lbl_8053E438;
    *(f32*)(self + 0x8c) = lbl_8053E438;
    *(s32*)(self + 0x244) = 0;
    *(s32*)(self + 0x248) = 0;
    *(s32*)(self + 0x24c) = 0;
    *(s32*)(self + 0x250) = 0;
    *(s32*)(self + 0x234) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(s32*)(self + 0x240) = 0;
    *(f32*)(self + 0x2ac) = gFormationZero;
    *(f32*)(self + 0x2a8) = gFormationZero;
    *(f32*)(self + 0x2a4) = gFormationZero;
    *(f32*)(self + 0x2dc) = gFormationZero;
    *(f32*)(self + 0x2d8) = gFormationZero;
    *(f32*)(self + 0x2d4) = gFormationZero;
    *(f32*)(self + 0x2b8) = gFormationZero;
    *(f32*)(self + 0x2b4) = gFormationZero;
    *(f32*)(self + 0x2b0) = gFormationZero;
    *(f32*)(self + 0x2e8) = gFormationZero;
    *(f32*)(self + 0x2e4) = gFormationZero;
    *(f32*)(self + 0x2e0) = gFormationZero;
    *(f32*)(self + 0x2c4) = gFormationZero;
    *(f32*)(self + 0x2c0) = gFormationZero;
    *(f32*)(self + 0x2bc) = gFormationZero;
    *(f32*)(self + 0x2f4) = gFormationZero;
    *(f32*)(self + 0x2f0) = gFormationZero;
    *(f32*)(self + 0x2ec) = gFormationZero;
    *(f32*)(self + 0x2d0) = gFormationZero;
    *(f32*)(self + 0x2cc) = gFormationZero;
    *(f32*)(self + 0x2c8) = gFormationZero;
    *(f32*)(self + 0x300) = gFormationZero;
    *(f32*)(self + 0x2fc) = gFormationZero;
    *(f32*)(self + 0x2f8) = gFormationZero;
    *(s32*)(self + 0x25c) = -1;
    *(s32*)(self + 0x264) = -1;
    *(f32*)(self + 0x27c) = gFormationZero;
    *(f32*)(self + 0x278) = gFormationZero;
    *(f32*)(self + 0x274) = gFormationZero;
    *(f32*)(self + 0x44) = gFormationZero;
    *(f32*)(self + 0x40) = gFormationZero;
    *(f32*)(self + 0x3c) = gFormationZero;
    *(u16*)(self + 0x94) = (*(u32*)(self + 0x90) >> 4) & 0xF;
    *(u32*)(self + 0x90) = *(u32*)(self + 0x90) & 3;
    *(f32*)(self + 0x26c) = gFormationZero;
    *(f32*)(self + 0x270) = gFormationZero;
    *(u8*)(self + 0x268) = 0;
    *(f32*)(self + 0x280) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x284) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x288) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x28c) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x290) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x294) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x298) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x29c) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x2a0) = *(f32*)(self + 0x14);
    for (int effectSlot = 0; effectSlot < 13; ++effectSlot) {
        *(s32*)(self + 0x304 + effectSlot * 4) = 0;
    }
    lbl_8053AB9C = 0;
    *(s32*)(self + 0xb0) = 0xa040004;
    *(s32*)(self + 0x254) = 0;
    *(s32*)(self + 0x258) = 5;
    switch (*(s32*)(self + 0x90)) {
    case 0:
        *(s32*)(self + 0x98) = 2;
        lbl_8053AB98 = 0;
        *(s32*)(self + 0x254) = 0x24;
        gFormationReadyCount = 0;
        gFormationPhase = 0;
        fn_802D7440(GetAreaManager(), 0);
        Sound_StopBgm(gSoundMgr, 0x3c);
        {
            s32 limitHandle = Actor_CreateByID(GetActorPool(), 'LIMT', *(s32*)(self + 4), self + 0xc, 0, -1, -1);
            *(s32*)(self + 0x260) = limitHandle;
            limitHandle = *(s32*)(self + 0x260);
            if (limitHandle >= 0) {
                u8* limitActor = (u8*)ActorPool_GetByHandle(GetActorPool(), limitHandle);
                if (limitActor != 0) {
                    s32 limitCount = *(s32*)(self + 0x258);
                    *(s32*)(limitActor + 0x250) = *(s32*)(self + 0x198);
                    *(f32*)(limitActor + 0x254) = lbl_8053E3E8;
                    *(s32*)(limitActor + 0x24c) = limitCount;
                }
            }
        }
        if (*(u32*)(self + 0x304) == 0) {
            *(s32*)(self + 0x304) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0x280, gFormationUnitScale, 0x1ca, 0, 0, 0, 0, 1);
        }
        if (*(u32*)(self + 0x308) == 0) {
            *(s32*)(self + 0x308) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0x280, gFormationUnitScale, 0x1cb, 0, 0, 0, 0, 1);
        }
        *(f32*)(self + 0x10) = *(f32*)(self + 0x10) + lbl_8053E43C;
        *(f32*)(self + 0xc) = *(f32*)(self + 0x280);
        *(s32*)(self + 0x230) = 0;
        break;
    case 1:
        *(s32*)(self + 0xb0) = 0xa000000;
        if (*(u32*)(self + 0x304) == 0) {
            *(s32*)(self + 0x304) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, gFormationUnitScale, 0x533, 1, 5, 0, 0, 1);
        }
        if (*(u32*)(self + 0x308) == 0) {
            *(s32*)(self + 0x308) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, gFormationUnitScale, 0x534, 1, 5, 0, 0, 1);
        }
        if (*(u32*)(self + 0x30c) == 0) {
            *(s32*)(self + 0x30c) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, gFormationUnitScale, 0x535, 1, 5, 0, 0, 1);
        }
        *(s32*)(self + 0x230) = 0x46;
        break;
    case 2:
        *(f32*)(self + 0x270) = lbl_8053E380;
        if (*(u32*)(self + 0x304) == 0) {
            *(s32*)(self + 0x304) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, gFormationUnitScale, 0x32c, 0, 4, 0, 0, 1);
            u8 (*colors)[3] = (u8 (*)[3])lbl_804A28C4;
            u16 colorIndex = *(u16*)(self + 0x94);
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(self + 0x304);
            emitter->setGlobalEnvColor(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);
        }
        if (*(u32*)(self + 0x308) == 0) {
            *(s32*)(self + 0x308) = (s32)SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, gFormationUnitScale, 0x184, 0, 4, 0, 0, 1);
            u8 (*colors)[3] = (u8 (*)[3])lbl_804A28C4;
            u16 colorIndex = *(u16*)(self + 0x94);
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(self + 0x308);
            emitter->setGlobalEnvColor(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);
        }
        *(s32*)(self + 0x230) = 0x4a;
        break;
    case 3:
        *(f32*)(self + 0x26c) = *(f32*)(self + 0x14);
        *(s32*)(self + 0x234) = 9;
        *(s32*)(self + 0x230) = 0x4f;
        break;
    }
}

struct Vec_8019 { f32 x, y, z; };
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, Vec_8019* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
struct Pos_8019 { u32 vt; s32 id; u8 pad[0x2a4 - 8]; Vec_8019 p[4]; };

extern "C" void fn_8019C500(Pos_8019* this_, int flag) {
    int id;
    u8* p;
    s32 i;
    Vec_8019 pos;
    p=(u8*)this_;
    for(i=0;i<4;i++,p+=12) {
        if(Player_IsEnabled(i)) {
            id=this_->id;
            if(id==GetPlayerRoom(i)) {
                pos.x=*(f32*)(p+0x2a4);
                pos.y=*(f32*)(p+0x2a8);
                pos.z=*(f32*)(p+0x2ac);
                if(flag==0)pos.y=32.0f+*(f32*)((char*)this_+0x10);
                SetPlayerPoseAtPosition(i,&pos,0x3f,0xff,-0x80,-0x80,1);
            }
        }
    }
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" s32 SpawnParticleEffect(u32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void UpdateEmitterPosition(void* obj, void* pos, s32 a, s32 b, s32 c);
extern "C" s32 gLastTouchingPlayer;
extern "C" const f32 gFormationUnitScale;
extern "C" const f32 gFormationZero;

// Follow the attached arrow and switch to trail effects on first contact.
extern "C" void FormationOrbit_FollowArrow(u8* orbit) {
    u8* oldEffect;
    if (*(s32*)(orbit + 0x90) == 1 && *(s32*)(orbit + 0x230) != FormationOrbitActor::Captured) {
        u8* linkedActor = (u8*)ActorPool_GetByHandle(GetActorPool(), ((FormationOrbitActor*)orbit)->targetHandle);
        if (linkedActor != 0) {
            s32 arrowHandle = ((Actor*)orbit)->mAttachedTo;
            if (arrowHandle >= 0) {
                linkedActor = (u8*)ActorPool_GetByHandle(GetActorPool(), arrowHandle);
                if (linkedActor != 0 && *(u32*)(linkedActor + 0x1a0) == 'ARRW') {
                    *(f32*)(orbit + 0xc) = *(f32*)(linkedActor + 0xc);
                    *(f32*)(orbit + 0x10) = *(f32*)(linkedActor + 0x10);
                    *(f32*)(orbit + 0x14) = *(f32*)(linkedActor + 0x14);
                    if (*(s32*)(linkedActor + 0x26c) >= 1) {
                        ((FormationOrbitActor*)orbit)->playerPlusOne = -1;
                    } else {
                        s32 i;
                        if (((FormationOrbitActor*)orbit)->playerPlusOne == 0) {
                            ((FormationOrbitActor*)orbit)->playerPlusOne = gLastTouchingPlayer;
                            ((FormationOrbitActor*)orbit)->playerPlusOne += 1;
                            for (i = 0, oldEffect = orbit; i < 3; i++, oldEffect += 4) {
                                if (*(void**)(oldEffect + 0x304) != 0) {
                                    void* mgr = GetParticleSystem();
                                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)mgr + 0xc), *(void**)(oldEffect + 0x304));
                                    *(void**)(oldEffect + 0x304) = 0;
                                }
                            }
                            SpawnParticleEffect(*(u32*)(orbit + 4), orbit + 0xc, gFormationUnitScale, 0xb5, 1, 5, 0, 0, 1);
                            SpawnParticleEffect(*(u32*)(orbit + 4), orbit + 0xc, gFormationUnitScale, 0xb6, 1, 5, 0, 0, 1);
                            if (*(void**)(orbit + 0x304) == 0) {
                                *(s32*)(orbit + 0x304) = SpawnParticleEffect(*(u32*)(orbit + 4), orbit + 0xc, gFormationUnitScale, 0x199, 1, 5, 0, 0, 1);
                            }
                            if (*(void**)(orbit + 0x308) == 0) {
                                *(s32*)(orbit + 0x308) = SpawnParticleEffect(*(u32*)(orbit + 4), orbit + 0xc, gFormationUnitScale, 0x19a, 1, 5, 0, 0, 1);
                            }
                        }
                        *(f32*)(orbit + 0x44) = gFormationZero;
                        *(f32*)(orbit + 0x40) = gFormationZero;
                        *(f32*)(orbit + 0x3c) = gFormationZero;
                        *(f32*)(orbit + 0x27c) = gFormationZero;
                        *(f32*)(orbit + 0x278) = gFormationZero;
                        *(f32*)(orbit + 0x274) = gFormationZero;
                        {
                            s32 j;
                            u8* effect;
                            for (j = 0, effect = orbit; j < FormationOrbitActor::EmitterCount; j++, effect += 4) {
                                UpdateEmitterPosition(*(void**)(effect + 0x304), orbit + 0xc, 1, 5, 1);
                            }
                        }
                    }
                }
            }
        }
    }
}

// The compiler initializes the nine shared JAS memory pools once and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
