#include "types.h"
// Construct the nine shared JAS pools once and register their destructors.
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#include "Game/DMMD.h"
#include "dolphin/mtx.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JParticle/JPAEmitter.h"

enum {
#if defined(VERSION_G4SP01)
    DMMD_DESTINATION = 0x2dc,
#else
    DMMD_DESTINATION = 0x254,
#endif
    DMMD_ANIM = DMMD_DESTINATION + 0xc,
    DMMD_EMITTERS = DMMD_ANIM + 0x38
};

extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__13Base_8010E074Fv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" void fn_8010E074(u8* this_);
extern "C" void fn_801D267C(u8* p);
extern u8 lbl_8049D740[];
extern u8 lbl_8049CC34[];
extern const f32 lbl_8053C628;
extern const f32 lbl_8053C65C;

extern const f32 lbl_8053C644;
extern const f32 lbl_8053C64C;
extern const f32 lbl_8053C650;
extern const f32 lbl_8053C654;
extern "C" void fn_8010F668(f32 m[3][4], f32 axis[3], f32 angle);
typedef struct MtxBox {
    Mtx m;
} MtxBox;
typedef struct MtxD {
    f64 d[6];
} MtxD;
extern "C" void* fn_801902C0(void);

// { frame, time } pairs, ended by -1
static const s16 sAnim0[7][2] = { { 0, 9 }, { 1, 9 }, { 2, 9 }, { 3, 9 }, { 4, 9 }, { 5, 9 }, { -1, -1 } };
static const s16 sAnim1[2][2] = { { 6, 20 }, { -1, -1 } };
static const s16 sAnim2[2][2] = { { 7, 20 }, { -1, -1 } };
static const s16 sAnim3[2][2] = { { 8, 20 }, { -1, -1 } };
static const s16 sAnim4[2][2] = { { 9, 20 }, { -1, -1 } };
static const s16 sAnim5[2][2] = { { 8, 9 }, { -1, -1 } };
static const s16 sAnim6[5][2] = { { 8, 5 }, { 21, 6 }, { 22, 6 }, { 23, 60 }, { -1, -1 } };
static const s16 sAnim7[4][2] = { { 8, 9 }, { 12, 9 }, { 13, 40 }, { -1, -1 } };
static const s16 sAnim8[7][2] = { { 14, 9 }, { 15, 9 }, { 16, 9 }, { 17, 9 }, { 18, 9 }, { 19, 9 }, { -1, -1 } };
static const s16 sAnim9[4][2] = { { 8, 6 }, { 20, 9 }, { 14, 9 }, { -1, -1 } };
static const s16 sAnim10[4][2] = { { 8, 1 }, { 10, 30 }, { 11, 10 }, { -1, -1 } };
static const s16 sAnim11[4][2] = { { 19, 9 }, { 20, 9 }, { 8, 40 }, { -1, -1 } };
static const void* sAnims[12] = { sAnim0, sAnim1, sAnim2, sAnim3, sAnim4, sAnim5, sAnim6, sAnim7, sAnim8, sAnim9, sAnim10, sAnim11 };

// first frame of each maiden
static const s32 sMaidenFrames[6] = { 0x199, 0x1e7, 0x17f, 0x201, 0x1cd, 0x1b3 };
// demo time each state starts at, with the delays added per maiden
static const s32 sStateTimes[16] = { 0, 0, 0, 0x276, 0x2b2, 0x47e, 0x76c, 0x83e, 0x848, 0xa3c, 0xaf0, 0xc9e, 0xd5c, 0xd66, 0xe24, 0 };
static const s32 sAppearDelays[6] = { 10, 30, 50, 0, 20, 40 };
static const s32 sFlyDelays[6] = { 20, 55, 75, 0, 40, 65 };
static const s32 sTurnDelays[6] = { 5, 10, 0, 0, 15, 20 };

// Select the particle ID for this effect slot, falling back to the sixth maiden.
extern "C" s32 DMMD_GetMaidenEffectId(s32 effectSlot, s32 maidenIndex)
{
    switch (effectSlot) {
        case DMMD_STATE3_EMITTER_A:
            switch (maidenIndex) {
                case 0: return 0x2fd;
                case 1: return 0x307;
                case 2: return 0x301;
                case 3: return 0x2ff;
                case 4: return 0x305;
                case 5:
                default: return 0x303;
            }
        case DMMD_STATE3_EMITTER_B:
            switch (maidenIndex) {
                case 0: return 0x2fe;
                case 1: return 0x308;
                case 2: return 0x302;
                case 3: return 0x300;
                case 4: return 0x306;
                case 5:
                default: return 0x304;
            }
        case DMMD_STATE4_BURST_A:
            switch (maidenIndex) {
                case 0: return 0x2cf;
                case 1: return 0x2de;
                case 2: return 0x2d5;
                case 3: return 0x2d2;
                case 4: return 0x2db;
                case 5:
                default: return 0x2d8;
            }
        case DMMD_STATE4_BURST_B:
            switch (maidenIndex) {
                case 0: return 0x2d0;
                case 1: return 0x2df;
                case 2: return 0x2d6;
                case 3: return 0x2d3;
                case 4: return 0x2dc;
                case 5:
                default: return 0x2d9;
            }
        case DMMD_STATE4_BURST_C:
            switch (maidenIndex) {
                case 0: return 0x2d1;
                case 1: return 0x2e0;
                case 2: return 0x2d7;
                case 3: return 0x2d4;
                case 4: return 0x2dd;
                case 5:
                default: return 0x2da;
            }
        case DMMD_STATE4_EMITTER:
        default:
            switch (maidenIndex) {
                case 0: return 0x2e4;
                case 1: return 0x2e9;
                case 2: return 0x2e6;
                case 3: return 0x2e5;
                case 4: return 0x2e8;
                case 5:
                default: return 0x2e7;
            }
    }
}

// Starts the animation and particle effects for a DMMD state transition.
extern "C" void fn_80112654(u8* actor, s32 nextState) {
    extern s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
    extern void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
    extern void AnmSeqCtrl_SetFrame(void* p, f32 f);
    extern const f32 lbl_8053C648;

    switch ((u32)nextState) {
    case 3:
        *(s32*)(actor + DMMD_EMITTERS) = SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(0, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        *(s32*)(actor + DMMD_EMITTERS + 4) = SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(1, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 0xa, 0, 0);
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        break;
    case 4:
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(2, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(3, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(4, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        *(s32*)(actor + DMMD_EMITTERS + 8) = SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, DMMD_GetMaidenEffectId(5, *(s32*)(actor + 0x234)), 0, 0, 0, 0, 1);
        break;
    case 5:
        AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 0x8, 0x2, 0);
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        break;
    case 6: {
        JPABaseEmitter* emitter;
        emitter = *(JPABaseEmitter**)(actor + DMMD_EMITTERS);
        if (emitter != 0) {
            emitter->becomeInvalidEmitter();
            *(s32*)(actor + DMMD_EMITTERS) = 0;
        }
        emitter = *(JPABaseEmitter**)(actor + DMMD_EMITTERS + 4);
        if (emitter != 0) {
            emitter->becomeInvalidEmitter();
            *(s32*)(actor + DMMD_EMITTERS + 4) = 0;
        }
        emitter = *(JPABaseEmitter**)(actor + DMMD_EMITTERS + 8);
        if (emitter != 0) {
            emitter->becomeInvalidEmitter();
            *(s32*)(actor + DMMD_EMITTERS + 8) = 0;
        }
        AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 0xb, 0, 0);
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        break;
    }
    case 7: {
        JGeometry::TVec3<f32> effectPos(*(JGeometry::TVec3<f32>*)(actor + 0xc));
        effectPos.y += lbl_8053C648;
        SpawnParticleEffect(*(s32*)(actor + 0x4), &effectPos, lbl_8053C644, 0x33b, 0, 0, 0, 0, 1);
        break;
    }
    case 8:
        switch (*(s32*)(actor + 0x234)) {
        case 0:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 1, 2, 0);
            break;
        case 1:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 1, 2, 0);
            break;
        case 2:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 3, 2, 0);
            break;
        case 3:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 3, 2, 0);
            break;
        case 4:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 2, 2, 0);
            break;
        case 5:
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 2, 2, 0);
            break;
        }
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        break;
    case 9:
        AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 3, 2, 0);
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        break;
    case 10:
        AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 6, 0, 0);
        AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, 0xc1, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, 0xc2, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, 0xc3, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_8053C644, 0xc4, 0, 0, 0, 0, 1);
        break;
    case 11:
        actor[0x230] = 1;
        break;
    case 0:
    case 1:
    case 2:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    *(s32*)(actor + 0x238) = nextState;
}

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" f64 __psq_l(void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);
extern "C" void fn_80112AE8(u8* this_) {
    Mtx m1;
    Mtx m2;
    u8* e;
    s32 idx;
    s32 n;
    f32 z;

    *(f32*)(this_ + 0x248) = *(f32*)(this_ + 0x248) + lbl_8053C64C;
    PSMTXTrans(m1, *(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10), *(f32*)(this_ + 0x14));
    Vec v1;
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    fn_8010F668(m1, (f32*)&v1, lbl_8053C650);
    m2[2][3] = lbl_8053C628;
    m2[1][3] = lbl_8053C628;
    m2[0][3] = lbl_8053C628;
    m2[2][2] = lbl_8053C628;
    m2[1][2] = lbl_8053C628;
    m2[0][2] = lbl_8053C628;
    m2[2][1] = lbl_8053C628;
    m2[1][1] = lbl_8053C628;
    m2[0][1] = lbl_8053C628;
    m2[2][0] = lbl_8053C628;
    m2[1][0] = lbl_8053C628;
    m2[0][0] = lbl_8053C628;
    Vec v2;
    v2.x = lbl_8053C628;
    v2.y = lbl_8053C628;
    v2.z = lbl_8053C644;
    fn_8010F668(m2, (f32*)&v2, *(f32*)(this_ + 0x248));
    PSMTXConcat(m1, m2, m1);

    n = *(s32*)(this_ + 0x244) + 1;
    *(s32*)(this_ + 0x244) = n;
    if (*(s32*)(this_ + 0x244) >= 0xc8) {
        *(s32*)(this_ + 0x244) = 0;
    }
    n = *(s32*)(this_ + 0x244);
    idx = *(s32*)(this_ + 0x234);
    z = *(f32*)(this_ + 0x250);
    e = (u8*)fn_801902C0() + idx * 0x60 + 8;
    if (*(u32*)(e + 0x3c) != 0 && e[0x5c] == 0) {
        e[0x5c] = 1;
        *(f32*)(e + 0x0) = z;
        *(f32*)(e + 0x4) = z;
        *(f32*)(e + 0x8) = z;
        JMath::gekko_ps_copy12(e + 0xc, m1);
        *(f32*)(e + 0x48) = lbl_8053C654;
        *(s32*)(e + 0x4c) = n;
        *(s32*)(e + 0x54) = 0;
        *(s32*)(e + 0x58) = 1;
    }
}

extern "C" s32 fn_80112C8C(void) {
    return 1;
}

extern "C" s32 fn_80112C94(u8* this_) {
    return *(s32*)(this_ + 0x238);
}

#pragma opt_propagation off
extern "C" void fn_80112C9C(u8* this_) {
    extern s32* GetDemoState(void);

    const s32* demo = GetDemoState();
    s32 time = demo[2];
    switch (*(s32*)(this_ + 0x23c)) {
    case 0:
        if (time == sStateTimes[2]) {
            fn_80112654(this_, 2);
        } else if (demo[2] == sStateTimes[3] + sAppearDelays[*(s32*)(this_ + 0x234)]) {
            fn_80112654(this_, 3);
        } else if (demo[2] == sStateTimes[4]) {
            fn_80112654(this_, 4);
        } else if (demo[2] == sStateTimes[5]) {
            fn_80112654(this_, 5);
        } else if (demo[2] == sStateTimes[6]) {
            fn_80112654(this_, 6);
        } else if (demo[2] == sStateTimes[7]) {
            fn_80112654(this_, 7);
        } else if (demo[2] == sStateTimes[8]) {
            fn_80112654(this_, 8);
        } else if (demo[2] == sStateTimes[9] + sTurnDelays[*(s32*)(this_ + 0x234)]) {
            fn_80112654(this_, 9);
        } else if (demo[2] == sStateTimes[10]) {
            fn_80112654(this_, 10);
        } else if (demo[2] == sStateTimes[11]) {
            fn_80112654(this_, 11);
        } else if (demo[2] == sStateTimes[12] + sFlyDelays[*(s32*)(this_ + 0x234)]) {
            fn_80112654(this_, 12);
        } else if (demo[2] == sStateTimes[14]) {
            fn_80112654(this_, 15);
        }
        break;
    }
}
#pragma opt_propagation reset
extern "C" void fn_8010DF58(void* this_);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern const char lbl_804647B0[];
extern const f32 lbl_8053C644;
extern "C" void fn_80112E68(u8* this_) {
    fn_8010DF58(this_);
    if (this_[0x230] == 0) {
        s32 id = sMaidenFrames[*(s32*)(this_ + 0x234)];
        DrawRec rec;
        Actor_DrawSprite(this_, lbl_804647B0, id + *(s32*)(this_ + DMMD_ANIM + 0x10), &rec, 7, lbl_8053C644, lbl_8053C644);
    }
}

extern const f32 lbl_8053C63C;
static inline f32 dmmdAngle(const f32 angle) {
 return angle*lbl_8053C63C;
}
#pragma opt_propagation off
// Updates DMMD player interaction, animation, and movement toward its scripted destination.
extern "C" void fn_80112FC8(u8* actor) {
    extern void fn_8010DF78(u8*);
    extern void Players_RegisterArea(void*, s32, s32);
    extern void Camera_AddFocusPoint(void*, void*);
    extern void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
    extern s32 Talk_GetRequestingPlayer(s32);
    extern u8 Msg_OpenMessage(s32, s32, s32, s32, JGeometry::TVec3f, s32);
    extern void fn_8022FF8C(s32, void*, s32, s32, s32, s32);
    extern u8 Talk_IsFinished(s32, s32);
    extern u8 fn_801D208C(void*);
    extern void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
    extern void AnmSeqCtrl_SetFrame(void*, f32);
    extern s32 ApproachByStep(f32*, f32, f32);
    extern void fn_801D1C18(void*);
    extern void* gGraphicsMgr;
    extern void* gGameContext;
    extern const f32 lbl_8053C62C;
    extern const f32 lbl_8053C630;
    extern const f32 lbl_8053C634;
    extern const f32 lbl_8053C638;
    extern const f32 lbl_8053C640;
    extern const f32 lbl_8053C658;

    fn_8010DF78(actor);
    f32 worldBounds[4];
    worldBounds[0] = *(f32*)(actor + 0x60);
    worldBounds[1] = *(f32*)(actor + 0x64);
    worldBounds[2] = *(f32*)(actor + 0x68);
    worldBounds[3] = *(f32*)(actor + 0x6c);
    worldBounds[0] += *(f32*)(actor + 0xc);
    worldBounds[1] += *(f32*)(actor + 0x10);
    worldBounds[2] += *(f32*)(actor + 0xc);
    worldBounds[3] += *(f32*)(actor + 0x10);

    if (*(s32*)(actor + 0x238) == 0 || *(s32*)(actor + 0x238) == 1) {
        Players_RegisterArea(worldBounds, *(s32*)(actor + 0x4), *(s32*)(actor + 0x198));
    }
    if (*(s32*)(actor + 0x238) >= 2 && *(s32*)(actor + 0x238) <= 5) {
        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), actor + 0xc);
    }

    switch (*(s32*)(actor + 0x238)) {
    case 0: {
        Players_OfferInteractionInArea(worldBounds, *(s32*)(actor + 0x4), *(s32*)(actor + 0x198), 1, 0);
        s32 playerIndex = Talk_GetRequestingPlayer(*(s32*)(actor + 0x198));
        if (playerIndex >= 0 && playerIndex < 4 && (((u8*)gGameContext)[0x82] & (u8)(1 << playerIndex))) {
            JGeometry::TVec3f effectPosition = *(JGeometry::TVec3f*)(actor + 0xc);
            effectPosition.y += lbl_8053C658;
            s32 actorHandle = *(s32*)(actor + 0x198);
            s32 room = *(s32*)(actor + 0x4);
            if (Msg_OpenMessage(playerIndex, 0x23e, actorHandle, room, effectPosition, 0x20)) {
                *(s32*)(actor + 0x240) = playerIndex;
                fn_80112654(actor, 1);
            }
        }
        break;
    }
    case 1:
        fn_8022FF8C(*(s32*)(actor + 0x240), worldBounds, *(s32*)(actor + 0x4), *(s32*)(actor + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(actor + 0x240), *(s32*)(actor + 0x198))) {
            *(s32*)(actor + 0x240) = -1;
            fn_80112654(actor, 0);
        }
        break;
    case 2:
        break;
    case 3:
        if (fn_801D208C(actor + DMMD_ANIM) && *(s32*)(actor + DMMD_ANIM + 8) == 0xa) {
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 0, 2, 0);
            AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        }
        break;
    case 4:
        if (fn_801D208C(actor + DMMD_ANIM) && *(s32*)(actor + DMMD_ANIM + 8) == 0xa) {
            AnmSeqCtrl_SetSeq(actor + DMMD_ANIM, 0, 2, 0);
            AnmSeqCtrl_SetFrame(actor + DMMD_ANIM, lbl_8053C628);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    case 12: {
        *(f32*)(actor + 0x248) += lbl_8053C630;
        ApproachByStep((f32*)(actor + 0x24c), lbl_8053C634, lbl_8053C638);
        f32 headingRadians = JMath::atanTable_.atan2_(*(f32*)(actor + DMMD_DESTINATION) - *(f32*)(actor + 0xc), *(f32*)(actor + DMMD_DESTINATION + 4) - *(f32*)(actor + 0x10));
        headingRadians *= 10430.378f;
        s32 heading = (s32)headingRadians;
        *(f32*)(actor + 0x3c) = *(f32*)(actor + 0x24c) * JMath::sincosTable_.sinShort(heading);
        f32 speed = *(f32*)(actor + 0x24c);
        *(f32*)(actor + 0x40) = speed * JMath::sincosTable_.cosShort(heading);
        s32 xRemaining = ApproachByStep((f32*)(actor + 0xc), *(f32*)(actor + DMMD_DESTINATION), *(f32*)(actor + 0x3c));
        s32 yRemaining = ApproachByStep((f32*)(actor + 0x10), *(f32*)(actor + DMMD_DESTINATION + 4), *(f32*)(actor + 0x40));
        ApproachByStep((f32*)(actor + 0x250), lbl_8053C638, lbl_8053C640);
        u8 reachedTarget;
        if (xRemaining == 0 && yRemaining == 0) {
            reachedTarget = 1;
        } else {
            reachedTarget = 0;
        }
        if (reachedTarget) {
            fn_80112654(actor, 0xd);
        }
        break;
    }
    case 13:
        ApproachByStep((f32*)(actor + 0x250), lbl_8053C628, lbl_8053C62C);
        break;
    case 14:
        break;
    case 15:
        actor[0x11d] = 0;
        break;
    }

    fn_801D1C18(actor + DMMD_ANIM);
    if (actor[0x230] != 0) {
        fn_80112AE8(actor);
    }
}
#pragma opt_propagation reset
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_FindFirstOfType(void* a, u32 b);
extern "C" void* ActorPool_GetByHandle(void* a, void* b);
extern "C" void fn_80113358(u8* self) {
    void* p = ActorPool_GetByHandle(GetActorPool(), ActorPool_FindFirstOfType(GetActorPool(), 0x444d474c));
    if (p != 0) {
        JGeometry::setTVec3f((f32*)((u8*)p + 0xc), (f32*)(self + DMMD_DESTINATION));
    }
}

extern "C" void fn_8010DF98(u8* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* p, void* a, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* p, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* p, f32 f);
extern "C" void fn_801133C0(u8* this_) {
    fn_8010DF98(this_);
    *(u32*)(this_ + 0x234) = *(u32*)(this_ + 0x90) & 0x1f;
    AnmSeqCtrl_SetSequenceTable(this_ + DMMD_ANIM, sAnims, 0xc);
    AnmSeqCtrl_SetSeq(this_ + DMMD_ANIM, 5, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + DMMD_ANIM, lbl_8053C628);
}

extern "C" void* fn_8011342C(char* p, s16 freeFlag) {
    if (p != 0) {
        *(void**)p = lbl_8049D740;
        ReleaseEmitter(*(void**)(p + DMMD_EMITTERS));
        *(s32*)(p + DMMD_EMITTERS) = 0;
        ReleaseEmitter(*(void**)(p + DMMD_EMITTERS + 4));
        *(s32*)(p + DMMD_EMITTERS + 4) = 0;
        ReleaseEmitter(*(void**)(p + DMMD_EMITTERS + 8));
        *(s32*)(p + DMMD_EMITTERS + 8) = 0;
        if (p + DMMD_ANIM != 0) {
            if (p + DMMD_ANIM + 0x24 != 0) {
                *(void**)(p + DMMD_ANIM + 0x24) = lbl_8049CC34;
            }
        }
        __dt__13Base_8010E074Fv(p, 0);
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_8010E074(u8* this_);
extern "C" void fn_801D267C(u8* p);
extern u8 lbl_8049D740[];
extern "C" u8* fn_801134DC(u8* this_) {
    fn_8010E074(this_);
    *(u8**)(this_ + 0x0) = lbl_8049D740;
    f32 b = lbl_8053C65C;
    *(u8*)(this_ + 0x230) = 0;
    f32 a = lbl_8053C628;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = -1;
    *(s32*)(this_ + 0x244) = 0;
    *(f32*)(this_ + 0x248) = a;
    *(f32*)(this_ + 0x24c) = a;
    *(f32*)(this_ + 0x250) = b;
    fn_801D267C(this_ + DMMD_ANIM);
    *(s32*)(this_ + DMMD_EMITTERS) = 0;
    *(s32*)(this_ + DMMD_EMITTERS + 4) = 0;
    *(s32*)(this_ + DMMD_EMITTERS + 8) = 0;
    return this_;
}

