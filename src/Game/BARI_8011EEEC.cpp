// BARI_8011EEEC: .text 0x8011EEEC-0x8011FFB8 — Actor 'BARI' (Electric / Energy Barrier).
#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* __ct__5ActorFv(void* this_);
extern void* lbl_8049DEE8[];

extern "C" void v01__5ActorFv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* p);

static inline void stopEmitter(JPABaseEmitter* e) {
    if (e != 0) {
        e->becomeInvalidEmitter();
    }
}

extern "C" JPABaseEmitter* SpawnParticleEffect(u32 id, void* pos, s32 type, s32 p4, s32 p5, u32 p6, u32 p7, u32 p8, f32 f);
extern "C" void SetParticleEmitterAngle(JPABaseEmitter* e, f32 angle);

enum BariState {
    BARI_ACTIVE,
    BARI_DISABLING,
    BARI_DISABLED,
    BARI_BREAKING,
    BARI_REMOVED
};

enum { BARI_BREAK_FRAMES = 55 };

struct Bari {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x60 - 0x18];
    /* 0x060 */ f32 mBounds60[4];
    /* 0x070 */ f32 mBounds70[4];
    /* 0x080 */ f32 mBounds80[4];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0xB0 - 0x94];
    /* 0x0B0 */ u32 mCollisionMask;
    /* 0x0B4 */ u32 mFieldB4;
    /* 0x0B8 */ u32 mFieldB8;
    /* 0x0BC */ u32 mFieldBC;
    /* 0x0C0 */ u8 _padC0[0xD8 - 0xC0];
    /* 0x0D8 */ u32 mDamageTimer;
    /* 0x0DC */ u8 _padDC[0x114 - 0xDC];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u32 mHitSubType;
    /* 0x11C */ u8 _pad11C[0x198 - 0x11C];
    /* 0x198 */ u32 mRoomHandle;
    /* 0x19C */ u8 _pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;          // 0 = active barrier, 1 = transition off, 2 = inactive, 3 = breaking, 4 = destroyed
    /* 0x234 */ s32 mOrientation;    // BariOrientation, from (spawnParam >> 4) & 0xF
    /* 0x238 */ s32 mSwitchFlagId;   // Unpacked from (spawnParam >> 22) & 0x1F
    /* 0x23C */ s32 mBreakTimer;
    /* 0x240 */ u8 mToggleable;      // Unpacked from spawnParam & 1
    /* 0x241 */ u8 mStrongVariant;   // Unpacked from (spawnParam >> 1) & 1
    /* 0x242 */ u8 _pad242[2];
    /* 0x244 */ JPABaseEmitter* mEmitters[3];
    /* 0x250 */ JPABaseEmitter* mPostEmitterA;
    /* 0x254 */ JPABaseEmitter* mPostEmitterB;
};

extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void* cfg, s32 id, s32 a, s32 b);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 a);
extern "C" void Actor_PlayJingle(void* this_, s32 a);
extern "C" void detach__5ActorFv(void* this_);

struct BVec {
    f32 x, y, z;
    BVec(f32 x_, f32 y_, f32 z_) { x = x_; y = y_; z = z_; }
};

enum BariOrientation {
    BARI_HORIZONTAL = 0,  // posts 32 units to the left and right, beams stacked between them
    BARI_VERTICAL = 1     // posts 32 units above and below, beams side by side
};

// Particle effects of the barrier going out.
enum BariOffEffect {
    BARI_EFFECT_POST_OFF = 0xca,
    BARI_EFFECT_STRONG_BEAM_OFF = 0x125,
    BARI_EFFECT_STRONG_POST_OFF = 0x126
};

// createRow: the strong barrier's going out effect on beam i (0-2, top to bottom).
// createA, createB: effect `id` at each of the two posts, where mPostEmitterA and B are.
static inline JPABaseEmitter* createRow(Bari* p, s32 i) {
    return SpawnParticleEffect(p->mRoomId, &BVec(p->mPos.x, 16.0f * (i - 1) + p->mPos.y, 0.0f), 0x125, 0, 0, 0, 0, 1, 1.0f);
}

static inline JPABaseEmitter* createA(Bari* p, s32 id) {
    BVec* pos;
    switch (p->mOrientation) {
    case 1:
        pos = &BVec(p->mPos.x, 32.0f + p->mPos.y, p->mPos.z);
        break;
    default:
        pos = &BVec(p->mPos.x - 32.0f, p->mPos.y, p->mPos.z);
        break;
    }
    return SpawnParticleEffect(p->mRoomId, pos, id, 0, 0, 0, 0, 1, 1.0f);
}

static inline JPABaseEmitter* createB(Bari* p, s32 id) {
    BVec* pos;
    switch (p->mOrientation) {
    case 1:
        pos = &BVec(p->mPos.x, p->mPos.y - 32.0f, p->mPos.z);
        break;
    default:
        pos = &BVec(32.0f + p->mPos.x, p->mPos.y, p->mPos.z);
        break;
    }
    return SpawnParticleEffect(p->mRoomId, pos, id, 0, 0, 0, 0, 1, 1.0f);
}

struct BariVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual u8 v11(); // Actor::v11: is the actor's room switch (v13) set?
    u8 isSwitchSet() { return v11(); }
};

extern "C" void v03__5ActorFv(void* this_);
extern "C" u8 fn_801F2DB4(void* this_, u32 a, u32 b, s32 c);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" void Players_RegisterArea(void* box, u32 a, u32 b);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);

extern "C" void Bari_PlayOffEffects(Bari* p);
extern "C" void Bari_SpawnBarrierEffects(Bari* p);
extern "C" void Bari_SetState(Bari* p, s32 state);

// Plays the particle effects of the barrier going out, when it's switched off or broken: one on each post, and
// on the strong variant one on each beam too. A vertical barrier has its post effects turned 90 degrees, and
// uses the normal ones even when it's strong.
extern "C" void Bari_PlayOffEffects(Bari* p) {
    switch (p->mOrientation) {
    case BARI_VERTICAL: {
        JPABaseEmitter* postEffectA = createA(p, BARI_EFFECT_POST_OFF);
        JPABaseEmitter* postEffectB = createB(p, BARI_EFFECT_POST_OFF);
        if (postEffectA != 0) {
            SetParticleEmitterAngle(postEffectA, 1.5707964f);
        }
        if (postEffectB != 0) {
            SetParticleEmitterAngle(postEffectB, 1.5707964f);
        }
        break;
    }
    default:
        if (p->mStrongVariant) {
            for (s32 beam = 0; beam < 3; beam++) {
                createRow(p, beam);
            }
            createA(p, BARI_EFFECT_STRONG_POST_OFF);
            createB(p, BARI_EFFECT_STRONG_POST_OFF);
        } else {
            createA(p, BARI_EFFECT_POST_OFF);
            createB(p, BARI_EFFECT_POST_OFF);
        }
        break;
    }
}

// Arrange three beams between the two posts and rotate all five effects for vertical barriers.
extern "C" void Bari_SpawnBarrierEffects(Bari* barrier) {
    enum { BeamEffect = 200, PostEffect = 201 };
    s32 i;
    for (i = 0; i < 3; i++) {
        barrier->mEmitters[i] = SpawnParticleEffect(barrier->mRoomId, &barrier->mPos, BeamEffect, 0, 0, 0, 0, 1, 1.0f);
    }
    barrier->mPostEmitterA = SpawnParticleEffect(barrier->mRoomId, &barrier->mPos, PostEffect, 0, 0, 0, 0, 1, 1.0f);
    barrier->mPostEmitterB = SpawnParticleEffect(barrier->mRoomId, &barrier->mPos, PostEffect, 0, 0, 0, 0, 1, 1.0f);
    JGeometry::TVec3<f32> beamPos(barrier->mPos);
    JGeometry::TVec3<f32> postPos(barrier->mPos);
    switch (barrier->mOrientation) {
    case BARI_VERTICAL:
        for (i = 0; i < 3; i++) {
            beamPos.x = barrier->mPos.x + 16.0f * (i - 1);
            barrier->mEmitters[i]->setGlobalTranslation(beamPos);
            SetParticleEmitterAngle(barrier->mEmitters[i], 1.5707964f);
        }
        postPos.y -= 32.0f;
        barrier->mPostEmitterA->setGlobalTranslation(postPos);
        SetParticleEmitterAngle(barrier->mPostEmitterA, 1.5707964f);
        postPos.y += 64.0f;
        barrier->mPostEmitterB->setGlobalTranslation(postPos);
        SetParticleEmitterAngle(barrier->mPostEmitterB, 1.5707964f);
        break;
    case BARI_HORIZONTAL:
    default:
        for (i = 0; i < 3; i++) {
            beamPos.y = barrier->mPos.y + 16.0f * (i - 1);
            barrier->mEmitters[i]->setGlobalTranslation(beamPos);
        }
        postPos.x -= 32.0f;
        barrier->mPostEmitterA->setGlobalTranslation(postPos);
        postPos.x += 64.0f;
        barrier->mPostEmitterB->setGlobalTranslation(postPos);
        break;
    }
}

// Switches the barrier to a new BariState: shows or hides its beam and post effects, turns its collision on or
// off, plays the going-out effects and sound, and mirrors the change in its room switch (mSwitchFlagId).
extern "C" void Bari_SetState(Bari* barrier, s32 state) {
    barrier->mState = state;
    switch (state) {
    case BARI_ACTIVE:
        barrier->mCollisionMask = 0xa040304;
        if (barrier->mToggleable) {
            barrier->mEmitters[0]->clearStatus(JPAEMIT_StopDraw);
            barrier->mEmitters[1]->clearStatus(JPAEMIT_StopDraw);
            barrier->mEmitters[2]->clearStatus(JPAEMIT_StopDraw);
            barrier->mPostEmitterA->clearStatus(JPAEMIT_StopDraw);
            barrier->mPostEmitterB->clearStatus(JPAEMIT_StopDraw);
            s32 switchId = barrier->mSwitchFlagId;
            if (switchId > 0) {
                setRoomSwitch(GetAreaManager(), switchId, 0, 0xff);
            }
        }
        break;
    case BARI_DISABLING:
        Bari_PlayOffEffects(barrier);
        barrier->mEmitters[0]->setStatus(JPAEMIT_StopDraw);
        barrier->mEmitters[1]->setStatus(JPAEMIT_StopDraw);
        barrier->mEmitters[2]->setStatus(JPAEMIT_StopDraw);
        barrier->mPostEmitterA->setStatus(JPAEMIT_StopDraw);
        barrier->mPostEmitterB->setStatus(JPAEMIT_StopDraw);
        barrier->mBreakTimer = 0;
        break;
    case BARI_DISABLED: {
        Actor_PlaySound(barrier, 0x50011, 0);
        barrier->mCollisionMask = 0;
        s32 switchId = barrier->mSwitchFlagId;
        if (switchId > 0) {
            setRoomSwitch(GetAreaManager(), switchId, 1, 0xff);
        }
        break;
    }
    case BARI_BREAKING:
        if (!barrier->mStrongVariant) {
            Actor_PlaySound(barrier, 0x50011, 0);
        }
        barrier->mBreakTimer = 0;
        Bari_PlayOffEffects(barrier);
        for (s32 i = 0; i < 3; i++) {
            stopEmitter(barrier->mEmitters[i]);
        }
        stopEmitter(barrier->mPostEmitterA);
        stopEmitter(barrier->mPostEmitterB);
        break;
    case BARI_REMOVED: {
        s32 switchId = barrier->mSwitchFlagId;
        if (switchId > 0) {
            setRoomSwitch(GetAreaManager(), switchId, 1, 0xff);
        }
        if (!barrier->mStrongVariant) {
            Actor_PlayJingle(barrier, 3);
        }
        detach__5ActorFv(barrier);
        break;
    }
    }
}

// Per-frame update of the barrier (vtable slot 3). While active it hums, hurts players touching it and
// reports its area to them. When its room switch is set a toggleable barrier goes out (and comes back on
// once the switch clears); any other barrier breaks and removes itself.
extern "C" void Bari_Update(Bari* barrier) {
    v03__5ActorFv(barrier);
    f32 hitBox[4];
    hitBox[0] = barrier->mBounds80[0];
    hitBox[1] = barrier->mBounds80[1];
    hitBox[2] = barrier->mBounds80[2];
    hitBox[3] = barrier->mBounds80[3];
    hitBox[0] += barrier->mPos.x;
    hitBox[1] += barrier->mPos.y;
    hitBox[2] += barrier->mPos.x;
    hitBox[3] += barrier->mPos.y;
    switch (barrier->mState) {
    case BARI_ACTIVE: {
        Actor_PlaySound(barrier, 0x50010, 0);
        if (((BariVt*)barrier)->isSwitchSet()) {
            if (barrier->mToggleable) {
                Bari_SetState(barrier, BARI_DISABLING);
            } else {
                Bari_SetState(barrier, BARI_BREAKING);
            }
            break;
        }
        if (fn_801F2DB4(barrier, 'NULL', 'NULL', 0)) {
            barrier->mDamageTimer = 0;
        }
        u8 hitPlayers = Actor_HitOverlappingPlayers(barrier, barrier->mHitType, -1, 10);
        if (!hitPlayers) {
            Players_RegisterArea(hitBox, barrier->mRoomId, barrier->mRoomHandle);
        } else {
            for (s32 player = 0; player < 4; player++) {
                if (hitPlayers & (1 << player)) {
                    PlayPlayerSoundByIndex(player, 0x20042);
                }
            }
        }
        break;
    }
    case BARI_DISABLING:
        if (!barrier->mStrongVariant) {
            Bari_SetState(barrier, BARI_DISABLED);
        } else {
            barrier->mBreakTimer++;
            if (barrier->mBreakTimer >= BARI_BREAK_FRAMES) {
                barrier->mBreakTimer = 0;
                Bari_SetState(barrier, BARI_DISABLED);
            }
        }
        break;
    case BARI_DISABLED:
        if (!((BariVt*)barrier)->isSwitchSet()) {
            Bari_SetState(barrier, BARI_ACTIVE);
        }
        break;
    case BARI_BREAKING:
        if (barrier->mStrongVariant) {
            barrier->mBreakTimer++;
            if (barrier->mBreakTimer == BARI_BREAK_FRAMES) {
                Actor_PlaySound(barrier, 0x50011, 0);
                Bari_SetState(barrier, BARI_REMOVED);
            }
        } else if (barrier->mEmitters[0]->isEnableDeleteEmitter()) {
            Bari_SetState(barrier, BARI_REMOVED);
        }
        break;
    case BARI_REMOVED:
        break;
    }
}

// BARI init (vtable slot 1)
extern "C" void fn_8011FAF0(Bari* p) {
    v01__5ActorFv(p);
    if ((p->mSpawnParam & 1) == 1) {
        p->mToggleable = 1;
    }
    if (((p->mSpawnParam >> 1) & 1) == 1) {
        p->mStrongVariant = 1;
    }
    p->mOrientation = (p->mSpawnParam >> 4) & 0xf;
    p->mSwitchFlagId = (p->mSpawnParam >> 22) & 0x1f;
    switch (p->mOrientation) {
    case 1:
        p->mBounds60[0] = -16.0f;
        p->mBounds60[1] = -40.0f;
        p->mBounds60[2] = 16.0f;
        p->mBounds60[3] = 40.0f;
        p->mBounds70[0] = p->mBounds60[0];
        p->mBounds70[1] = p->mBounds60[1];
        p->mBounds70[2] = p->mBounds60[2];
        p->mBounds70[3] = p->mBounds60[3];
        p->mBounds80[0] = -14.0f;
        p->mBounds80[1] = -40.0f;
        p->mBounds80[2] = 14.0f;
        p->mBounds80[3] = 40.0f;
        break;
    case 0:
    default:
        p->mBounds60[0] = -40.0f;
        p->mBounds60[1] = -16.0f;
        p->mBounds60[2] = 40.0f;
        p->mBounds60[3] = 16.0f;
        p->mBounds70[0] = p->mBounds60[0];
        p->mBounds70[1] = p->mBounds60[1];
        p->mBounds70[2] = p->mBounds60[2];
        p->mBounds70[3] = p->mBounds60[3];
        p->mBounds80[0] = -40.0f;
        p->mBounds80[1] = -14.0f;
        p->mBounds80[2] = 40.0f;
        p->mBounds80[3] = 14.0f;
        break;
    }
    p->mHitType = 2;
    p->mHitSubType = 2;
    p->mFieldB8 = 1;
    p->mFieldBC = 3;
    p->mCollisionMask = 0xa040304;
    Bari_SpawnBarrierEffects(p);
    if (((BariVt*)p)->v11()) {
        Bari_SetState(p, 1);
    }
}

extern "C" void* fn_8011FC84(Bari* p, s16 flag) {
    if (p != 0) {
        p->vtbl = lbl_8049DEE8;
        for (s32 i = 0; i < 3; i++) {
            ReleaseEmitter(p->mEmitters[i]);
            p->mEmitters[i] = 0;
        }
        ReleaseEmitter(p->mPostEmitterA);
        p->mPostEmitterA = 0;
        ReleaseEmitter(p->mPostEmitterB);
        p->mPostEmitterB = 0;
        __dt__5ActorFv(p, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void* fn_8011FD28(Bari* this_) {
    __ct__5ActorFv(this_);
    this_->vtbl = lbl_8049DEE8;
    this_->mState = 0;
    this_->mOrientation = 0;
    this_->mSwitchFlagId = 0;
    this_->mBreakTimer = 0;
    this_->mToggleable = 0;
    this_->mStrongVariant = 0;
    this_->mPostEmitterA = 0;
    this_->mPostEmitterB = 0;
    this_->mEmitters[0] = 0;
    this_->mEmitters[1] = 0;
    this_->mEmitters[2] = 0;
    return this_;
}

// Initialize the nine shared JAS memory pools and register their destructors once.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
