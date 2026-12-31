// ICCL_8010B284: .text 0x8010B284-0x8010C294 (actor ICCL)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"

// ---- from Game/fn_8010BF7C_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_8049CFC8[];
extern void* lbl_8049CC34[];

extern "C" void* fn_8010BF7C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049CFC8;
        ReleaseEmitter(*(void**)(p + 0x27c));
        *(s32*)(p + 0x27c) = 0;
        if (p + 0x244 != 0) {
            if (p + 0x268 != 0) {
                *(void**)(p + 0x268) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}


#include "JSystem/JGeometry/Vec.h"
extern "C" void __ct__5ActorFv(void* this_);
extern "C" void v01__5ActorFv(void* this_);
extern "C" void fn_801D267C(void* anim);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* obj, f32 f);
extern "C" BOOL Icicle_SetState(char* this_, s32 state);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" void Area_TvToGbaPos(JGeometry::TVec3<f32>* in, JGeometry::TVec3<f32>* out);
extern "C" u16 getMapTileId(JGeometry::TVec3<f32>* pos, s32 room);
extern const f32 lbl_8053C45C;
extern const f32 lbl_8053C460;
extern const f32 sIcicleZero;
extern const f32 sIcicleFullScale;
extern const f32 sIcicleRegrowOffsetY;
extern const f32 lbl_8053C488;
extern u8 lbl_80539EE0[8];

#include "Game/Icicle.h"

struct IcclVT {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual s32 v13();
};

extern "C" void* fn_8010C00C(char* p) {
    __ct__5ActorFv(p);
    *(void**)p = lbl_8049CFC8;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(f32*)(p + 0x240) = sIcicleFullScale;
    fn_801D267C(p + 0x244);
    *(s32*)(p + 0x27c) = 0;
    return p;
}

extern "C" void fn_8010BEB8(char* p) {
    v01__5ActorFv(p);
    *(f32*)(p + 0x60) = lbl_8053C488;
    *(f32*)(p + 0x64) = lbl_8053C488;
    *(f32*)(p + 0x68) = sIcicleRegrowOffsetY;
    *(f32*)(p + 0x6c) = sIcicleRegrowOffsetY;
    *(f32*)(p + 0x70) = lbl_8053C488;
    *(f32*)(p + 0x74) = lbl_8053C488;
    *(f32*)(p + 0x78) = sIcicleRegrowOffsetY;
    *(f32*)(p + 0x7c) = sIcicleRegrowOffsetY;
    *(f32*)(p + 0x80) = lbl_8053C488;
    *(f32*)(p + 0x84) = lbl_8053C488;
    *(f32*)(p + 0x88) = sIcicleRegrowOffsetY;
    *(f32*)(p + 0x8c) = sIcicleRegrowOffsetY;
    AnmSeqCtrl_SetSequenceTable(p + 0x244, lbl_80539EE0, 2);
    AnmSeqCtrl_SetSeq(p + 0x244, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x244, sIcicleZero);
    if (((IcclVT*)p)->v13() > 0) {
        *(u8*)(p + 0x11d) = 0;
        Icicle_SetState(p, 5);
    }
}

#pragma auto_inline off
extern "C" bool fn_8010B284(char* p) {
    JGeometry::TVec3<f32> pl;
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
    for (s32 i = 0; i < 4; i++) {
        pl = *GetPlayerPosition(i);
        if (*(s32*)(p + 4) == 8 && GetPlayerRoom(i) == 0) {
            Area_TvToGbaPos(&pl, &pl);
        }
        if (!(*(f32*)(p + 0x10) > pl.y) && !(*(f32*)(p + 0xc) - 40.0f > pl.x) &&
            !(pl.x > 40.0f + *(f32*)(p + 0xc))) {
            s32 j;
            bool hit = false;
            for (j = 1; j <= 0x18; j++) {
                pos.y = 16.0f * j + *(f32*)(p + 0x10);
                if (pos.y >= pl.y) {
                    break;
                }
                u16 attr = getMapTileId(&pos, *(s32*)(p + 4));
                if (attr >= 999 || (attr >= 0x250 && attr <= 0x26f)) {
                    hit = true;
                    break;
                }
            }
            return !hit;
        }
    }
    return false;
}
#pragma auto_inline reset

extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" char* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* em);
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern const f32 sIcicleDestroyEffectScale;

// Start the new icicle state and reset its animation frame and state timer.
extern "C" BOOL Icicle_SetState(char* icicle, s32 state) {
    switch (state) {
    case ICICLE_STATE_HANGING:
        break;
    case ICICLE_STATE_FALLING:
        ((IcicleActor*)icicle)->mFallTime = sIcicleZero;
        Actor_PlaySound(icicle, ICICLE_SOUND_FALL, 0);
        break;
    case ICICLE_STATE_DESTROYED:
        if (((IcicleActor*)icicle)->mEmitters[0] != NULL) {
            void* emitterManager = *(void**)(GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(emitterManager, ((IcicleActor*)icicle)->mEmitters[0]);
            ((IcicleActor*)icicle)->mEmitters[0] = NULL;
        }
        if (((IcicleActor*)icicle)->mEmitters[1] != NULL) {
            void* emitterManager = *(void**)(GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(emitterManager, ((IcicleActor*)icicle)->mEmitters[1]);
            ((IcicleActor*)icicle)->mEmitters[1] = NULL;
        }
        if (((IcicleActor*)icicle)->mRoom == 0) {
            SpawnParticleEffect((u32)((IcicleActor*)icicle)->mRoom, icicle + 0xc, sIcicleDestroyEffectScale, ICICLE_EFFECT_DESTROY_A, 0, 0, 0, 0, 1);
            ((IcicleActor*)icicle)->mDestroyEmitter = SpawnParticleEffect((u32)((IcicleActor*)icicle)->mRoom, icicle + 0xc, sIcicleDestroyEffectScale, ICICLE_EFFECT_DESTROY_B, 0, 0, 0, 0, 1);
        }
        ((IcicleActor*)icicle)->mFallTime = sIcicleZero;
        Actor_PlaySound(icicle, ICICLE_SOUND_DESTROY, 0);
        break;
    case ICICLE_STATE_SHATTERING:
        SpawnParticleEffect((u32)((IcicleActor*)icicle)->mRoom, icicle + 0xc, sIcicleFullScale, ICICLE_EFFECT_SHATTER_A, 0, 0, 0, 0, 1);
        SpawnParticleEffect((u32)((IcicleActor*)icicle)->mRoom, icicle + 0xc, sIcicleFullScale, ICICLE_EFFECT_SHATTER_B, 0, 0, 0, 0, 1);
        AnmSeqCtrl_SetSeq(icicle + 0x244, 1, 0, 0);
        ((IcicleActor*)icicle)->mFallTime = sIcicleZero;
        Actor_PlaySound(icicle, ICICLE_SOUND_SHATTER, 0);
        break;
    case ICICLE_STATE_GONE:
        ((IcicleActor*)icicle)->mVisible = 0;
        ((IcicleActor*)icicle)->mGrowth = sIcicleZero;
        AnmSeqCtrl_SetSeq(icicle + 0x244, 0, 2, 0);
        ((IcicleActor*)icicle)->mPos.x = ((IcicleActor*)icicle)->mHomePos.x;
        ((IcicleActor*)icicle)->mPos.y = ((IcicleActor*)icicle)->mHomePos.y;
        ((IcicleActor*)icicle)->mPos.z = ((IcicleActor*)icicle)->mHomePos.z;
        ((IcicleActor*)icicle)->mPos.y = ((IcicleActor*)icicle)->mHomePos.y - sIcicleRegrowOffsetY;
        break;
    case ICICLE_STATE_REGROWING:
        ((IcicleActor*)icicle)->mHitTimer = 0;
        ((IcicleActor*)icicle)->mRegrowTimer = 0;
        break;
    }
    AnmSeqCtrl_SetFrame(icicle + 0x244, sIcicleZero);
    ((IcicleActor*)icicle)->mState = state;
    ((IcicleActor*)icicle)->mStateTimer = 0;
    return TRUE;
}

struct IcclDrawParam {
    IcclDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};
extern "C" void v06__5ActorFv(void* this_);
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, IcclDrawParam* prm, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern const char lbl_804642F0[];

// Draws the icicle's sprite at its current animation frame. While it regrows the sprite is scaled up
// with the actor; as long as the scale is zero it is drawn with mVisible off.
extern "C" void Icicle_Draw(IcicleActor* icicle) {
    v06__5ActorFv(icicle);
    IcclDrawParam drawParam;
    f32 scaleMtx[3][4];
    drawParam.reset();
    if (icicle->mState == ICICLE_STATE_REGROWING && !icicle->mScale.isZero()) {
        scaleMtx[0][3] = sIcicleZero;
        scaleMtx[1][3] = sIcicleZero;
        scaleMtx[2][3] = sIcicleZero;
        f32 scaleX = icicle->mScale.x;
        f32 scaleY = icicle->mScale.y;
        f32 scaleZ = icicle->mScale.z;
        scaleMtx[0][0] = scaleX;
        scaleMtx[0][1] = sIcicleZero;
        scaleMtx[0][2] = sIcicleZero;
        scaleMtx[1][0] = sIcicleZero;
        scaleMtx[1][1] = scaleY;
        scaleMtx[1][2] = sIcicleZero;
        scaleMtx[2][0] = sIcicleZero;
        scaleMtx[2][1] = sIcicleZero;
        scaleMtx[2][2] = scaleZ;
        drawParam.mMtx = scaleMtx;
    }
    if (icicle->mScale.isZero()) {
        icicle->mVisible = 0;
    }
    // lbl_804642F0 is "enemy_both2_sob.bin"; the icicle's frames start at 0x19c
    Actor_DrawSobSprite(icicle, lbl_804642F0, icicle->mAnimFrame + 0x19c, &drawParam, 7, 0, 0, sIcicleFullScale, sIcicleFullScale);
    if (icicle->mScale.isZero()) {
        icicle->mVisible = 1;
    }
}

#include "JSystem/JGeometry/Box.h"
extern "C" void v03__5ActorFv(void* this_);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 fn_8023AA18(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" s32 FindPlayerArrowTouchingBox(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" s32 FindPlayerTouchingBox(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" s32 FindPlayerPcdmTouchingBox(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" s32 fn_8023AB94(JGeometry::TBox2<f32>* box, s32 room, JGeometry::TVec2<f32>* out);
extern "C" void Slk2_GetArrowVelocity(s32 player, s32 a);
extern "C" void Slk2_ResolveBoomerangHit(s32 player, JGeometry::TVec2<f32>* v, JGeometry::TVec3<f32>* out, s32 a);
extern "C" void Slk2_ConsumePcdmHit(s32 player, s32 a, s32 b);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, void* out, s32 a);
extern "C" void fn_802A381C(void* mgr, JGeometry::TVec3<f32>* pos, s32 room, s32 id);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* anim);
extern "C" void ApproachByStep(f32* value, f32 target, f32 step);
extern "C" void fn_801D1C18(void* anim);
extern void* lbl_8053AC98;
extern const f32 lbl_8053C450;
extern const f32 lbl_8053C454;
extern const f32 lbl_8053C458;
extern const f32 lbl_8053C484;

struct IcclVT2 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual u8 v11();
    virtual void v12();
    virtual s32 v13();
};

static inline bool icclHitPlayer(char* p) {
    JGeometry::TVec2<f32> dir(sIcicleZero, sIcicleZero);
    JGeometry::TVec2<f32> off(*(f32*)(p + 0xc), *(f32*)(p + 0x10) - *(f32*)(p + 0x14));
    JGeometry::TBox2<f32> box(*(JGeometry::TVec2<f32>*)(p + 0x70), *(JGeometry::TVec2<f32>*)(p + 0x78));
    box.addPos(off);
    s32 pl;
    if (fn_8023AA18(&box, *(s32*)(p + 4), &dir) >= 0) {
        return true;
    }
    pl = FindPlayerArrowTouchingBox(&box, *(s32*)(p + 4), &dir);
    if (pl >= 0) {
        Slk2_GetArrowVelocity(pl, 0);
        return true;
    }
    pl = FindPlayerTouchingBox(&box, *(s32*)(p + 4), &dir);
    if (pl >= 0) {
        JGeometry::TVec3<f32> out;
        Slk2_ResolveBoomerangHit(pl, &dir, &out, 0);
        return true;
    }
    pl = FindPlayerPcdmTouchingBox(&box, *(s32*)(p + 4), &dir);
    if (pl >= 0) {
        Slk2_ConsumePcdmHit(pl, 0, 0);
        return true;
    }
    return false;
}

static inline bool icclTouchPlayer(char* p) {
    JGeometry::TVec2<f32> dir;
    JGeometry::TBox2<f32> box(*(JGeometry::TVec2<f32>*)(p + 0x60), *(JGeometry::TVec2<f32>*)(p + 0x68));
    box.i.x += *(f32*)(p + 0xc);
    box.i.y += *(f32*)(p + 0x10);
    box.f.x += *(f32*)(p + 0xc);
    box.f.y += *(f32*)(p + 0x10);
    u8 r = fn_8023AB94(&box, *(s32*)(p + 4), &dir) >= 0;
    return r;
}

// Update the icicle as it falls, breaks, and regrows, then advance its animation.
extern "C" void fn_8010B8B0(char* icicle) {
    v03__5ActorFv(icicle);
    switch (*(s32*)(icicle + 0x230)) {
    case 0:
        if (fn_8010B284(icicle)) {
            Icicle_SetState(icicle, 1);
        } else if (Actor_FindOverlappingPlayer(icicle, 0, 0, 1, -1) >= 0) {
            Icicle_SetState(icicle, 1);
        } else if (icclHitPlayer(icicle)) {
            Icicle_SetState(icicle, 1);
        } else if (icclTouchPlayer(icicle)) {
            Icicle_SetState(icicle, 2);
        }
        break;
    case 1: {
        *(f32*)(icicle + 0x23c) = *(f32*)(icicle + 0x23c) + lbl_8053C450;
        f32 fallTime = *(f32*)(icicle + 0x23c);
        *(f32*)(icicle + 0x10) = lbl_8053C454 * (lbl_8053C458 * (fallTime * fallTime)) + *(f32*)(icicle + 0x28);
        u8 collisionNormal[0xc];
        if (Actor_HitOverlappingPlayers(icicle, *(s32*)(icicle + 0x114), -1, 0x18)) {
            Icicle_SetState(icicle, 3);
        } else if (Actor_ResolveTerrainCollision(icicle, collisionNormal, 0)) {
            JGeometry::TVec3<f32> impactPosition = *(JGeometry::TVec3<f32>*)(icicle + 0xc);
            impactPosition.y = impactPosition.y + lbl_8053C460;
            u16 tileAttribute = getMapTileId(&impactPosition, *(s32*)(icicle + 4));
            if (tileAttribute >= 0x3f0 || (tileAttribute >= 0x250 && tileAttribute <= 0x26f) || tileAttribute == 0x3ed) {
                fn_802A381C(lbl_8053AC98, &impactPosition, *(s32*)(icicle + 4), 0x34);
            }
            Icicle_SetState(icicle, 3);
        } else if ((*(s32*)(icicle + 0x234))++, *(s32*)(icicle + 0x234) >= 0x1e) {
            if (Actor_FindOverlappingPlayer(icicle, 0, 0, 1, -1) >= 0) {
                Icicle_SetState(icicle, 3);
            } else if (icclHitPlayer(icicle)) {
                Icicle_SetState(icicle, 3);
            } else if (icclTouchPlayer(icicle)) {
                Icicle_SetState(icicle, 2);
            }
        }
        break;
    }
    case 2:
        Icicle_SetState(icicle, 4);
        break;
    case 3:
        if (AnmSeqCtrl_IsEndStop(icicle + 0x244)) {
            Icicle_SetState(icicle, 4);
        }
        break;
    case 4:
        (*(s32*)(icicle + 0x238))++;
        if (*(s32*)(icicle + 0x238) > 300) {
            Icicle_SetState(icicle, 5);
        }
        break;
    case 5:
        if (((IcclVT2*)icicle)->v13() <= 0 || ((IcclVT2*)icicle)->v11()) {
            *(u8*)(icicle + 0x11d) = 1;
            ApproachByStep((f32*)(icicle + 0x240), sIcicleFullScale, lbl_8053C484);
            *(f32*)(icicle + 0x10) = *(f32*)(icicle + 0x28) - sIcicleRegrowOffsetY * (sIcicleFullScale - *(f32*)(icicle + 0x240));
            if (*(f32*)(icicle + 0x240) >= sIcicleFullScale) {
                Icicle_SetState(icicle, 0);
            }
        }
        break;
    }
    f32 scale = *(f32*)(icicle + 0x240);
    *(f32*)(icicle + 0x54) = scale;
    *(f32*)(icicle + 0x58) = scale;
    *(f32*)(icicle + 0x5c) = scale;
    fn_801D1C18(icicle + 0x244);
}

// MWCC emits __sinit_ICCL_8010B284_cpp here to initialize the nine shared JAS pools once.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
