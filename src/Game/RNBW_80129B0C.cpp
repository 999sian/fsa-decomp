// RNBW_80129B0C: .text 0x80129B0C-0x8012A5EC (actor RNBW)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#define Vec SDKVec
#include "JSystem/JGeometry/Vec.h"
#undef Vec
#include "Game/Actor.h"

extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* manager, s32 kind);
extern "C" void* SpawnParticleEffect(u32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 c);
extern const u16 lbl_80465098[];
extern const u16 lbl_804650A4[];
extern const f32 lbl_8053CB48;
extern const f32 lbl_8053CB4C;
extern const f32 lbl_8053CB50;
extern const f32 lbl_8053CB54;
extern const f32 lbl_8053CB58;

// ---- from Game/Rnbw_ctor_8012A364.cpp

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* __ct__5ActorFv(void* this_);
extern void* lbl_8049E610[];

extern "C" void* GetParticleSystem(void);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);

extern "C" void ReleaseEmitter(void* handle);
enum RnbwState {
    RNBW_STATE_HIDDEN = 0, /* waiting for the actor's trigger switch */
    RNBW_STATE_ACTIVE = 1  /* visible, carries the players standing on it */
};

enum {
    RNBW_EFFECT_COUNT = 5,
    RNBW_SOUND_APPEAR = 0x5004d,
    RNBW_SOUND_APPEAR_END = 0x5004e,
    RNBW_APPEAR_SOUND_FRAMES = 420
};

/* Rainbow platform. */
struct RnbwActor : public Actor {
#if defined(VERSION_G4SP01)
    void* mParticleSystem;
    s32 field_234;
#endif
    /* 0x230 */ s32 mAppearedSwitch; /* room switch recording that the rainbow has appeared */
    /* 0x234 */ s32 mSoundTimer;     /* frames since RNBW_SOUND_APPEAR, -1 when not counting */
    /* 0x238 */ s32 mState;          /* RnbwState */
    /* 0x23C */ void* mEmitters[RNBW_EFFECT_COUNT];
};

extern "C" void* fn_8012A364(void* this_) {
    __ct__5ActorFv(this_);
    *(void**)this_ = lbl_8049E610;
    RnbwActor* actor = (RnbwActor*)this_;
    actor->mAppearedSwitch = 0;
    actor->mSoundTimer = -1;
    actor->mState = RNBW_STATE_HIDDEN;
    actor->mEmitters[0] = 0;
    actor->mEmitters[1] = 0;
    actor->mEmitters[2] = 0;
    actor->mEmitters[3] = 0;
    actor->mEmitters[4] = 0;
    return this_;
}

enum { RNBW_EMITTER_SLOT = sizeof(RnbwActor) / sizeof(void*) - RNBW_EFFECT_COUNT };

inline void releaseHandle(void*& h) { ReleaseEmitter(h); h = 0; }

static inline void rnbwReleaseEffects(RnbwActor* actor) {
    void** p;
    s32 i;
    void* none;
    for (i = 0, p = (void**)actor, none = 0; i < RNBW_EFFECT_COUNT; i++, p++) {
        ReleaseEmitter(p[RNBW_EMITTER_SLOT]);
        p[RNBW_EMITTER_SLOT] = none;
    }
}

extern "C" s32 GetPlayerRoom(s32 player);
extern "C" void Players_GetCollisionProbePosition(s32 player, s32 index, JGeometry::TVec3f* out);
extern "C" void Players_MarkPlatformContact(s32 player);
extern "C" void Player_ApplyPlatformMove(s32 player, JGeometry::TVec3f* delta);
extern "C" void setRoomSwitch(void* mgr, s32 id, s32 state, s32 flag);
extern const f32 lbl_8053CB3C;


static inline void rnbwPolar(JGeometry::TVec3f& pos, const f32 radius, const s32 angle) {
    const f32* trig = &JMath::sincosTable_.mTable[(u16)angle >> 5].first;
    f32 y;
    f32 x;
    f32 sine;
    f32 cosine;
    cosine = *++trig;
    sine = *--trig;
    x = radius * cosine;
    y = radius * sine;
    pos.x = x;
    pos.y = y;
}

static inline bool rnbwContains(Actor* actor, s32 player, JGeometry::TVec3f& pos) {
    if (player < 0) return false;
    if ((s32)actor->field_04 != GetPlayerRoom(player)) return false;
    f32 y1, x1, y0, x0;
    x0 = actor->field_60;
    y0 = actor->field_64;
    x1 = actor->field_68;
    y1 = actor->field_6C;
    for (s32 j = 0; j < 8; j++) {
        Players_GetCollisionProbePosition(player, j, &pos);
        pos -= *(JGeometry::TVec3f*)&actor->field_0C;
        pos.z = 0.0f;
        f32 radians = JMath::atanTable_.atan2_(pos.y, pos.x);
        radians *= lbl_8053CB3C;
        s32 angle = radians;
        f32 radius = JGeometry::TUtilf::sqrt(pos.x * pos.x + pos.y * pos.y);
        pos.z = 0.0f;
        rnbwPolar(pos, radius, angle);
        bool hit = false;
        if (pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1) hit = true;
        if (hit) {
            Players_MarkPlatformContact(player);
            return true;
        }
    }
    return false;
}

static inline void* rnbwEffect(u16 id, Actor* actor) {
    return SpawnParticleEffect(actor->field_04, &actor->field_0C, id, 0, -1, 0, 0, 1, lbl_8053CB48);
}
static inline void rnbwSpawn(Actor* actor, const u16* ids) {
    s32 i = 0;
    const u16* table = ids;
    void** hp = (void**)actor;
    for (; i < 5; i++, hp++, table++) {
        if (hp[RNBW_EMITTER_SLOT] == 0) {
            u16 id = *table;
            hp[RNBW_EMITTER_SLOT] = rnbwEffect(id, actor);
        }
    }
}
static inline void rnbwSpawn(const u16* ids, Actor* actor) {
    const u16* table = ids;
    void** hp = (void**)actor;
    s32 i = 0;
    for (; i < 5; i++, hp++, table++) {
        if (hp[RNBW_EMITTER_SLOT] == 0) {
            u16 id = *table;
            hp[RNBW_EMITTER_SLOT] = rnbwEffect(id, actor);
        }
    }
}
static inline void rnbwUpdateSpawn(const u16* ids, Actor* actor) {
    s32 i = 0;
    const u16* table = ids;
    void** hp = (void**)actor;
    for (; i < 5; i++, hp++, table++) {
        if (hp[RNBW_EMITTER_SLOT] == 0) {
            u16 id = *table;
            hp[RNBW_EMITTER_SLOT] = rnbwEffect(id, actor);
        }
    }
}
static inline void rnbwUpdateSpawn(Actor* actor, const u16* ids) {
    const u16* table = ids;
    void** hp = (void**)actor;
    s32 i = 0;
    for (; i < 5; i++, hp++, table++) {
        if (hp[RNBW_EMITTER_SLOT] == 0) {
            u16 id = *table;
            hp[RNBW_EMITTER_SLOT] = rnbwEffect(id, actor);
        }
    }
}
/*
 * Rainbow update. While hidden, waits for the actor's trigger switch, then shows the rainbow: the first
 * time with the appearing effects and sound, later with just the idle effects. While active, moves every
 * player standing on it by the distance it moved this frame, ends the appearing sound after 420 frames,
 * and keeps its "has appeared" room switch on.
 */
extern "C" void Rnbw_Update(RnbwActor* this_) {
    JGeometry::TVec3f movement;
    JGeometry::TVec3f testPos;
    JGeometry::TVec3f delta;
    s32 appearedSwitch;
    Actor* actor = this_;
    actor->Actor::v03();
    s32 state = this_->mState;
    switch (state) {
    case RNBW_STATE_HIDDEN:
        if ((u8)actor->v11()) {
            this_->mState = RNBW_STATE_ACTIVE;
            switch (this_->mState) {
            case RNBW_STATE_ACTIVE:
                if (isRoomSwitchSet(GetAreaManager(), this_->mAppearedSwitch) == 0) {
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39f, 0, -1, 0, 0, 1, lbl_8053CB48);
                    rnbwUpdateSpawn(lbl_80465098, actor);
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x3a0, 0, -1, 0, 0, 1, lbl_8053CB48);
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39b, 0, -1, 0, 0, 1, lbl_8053CB48);
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39c, 0, -1, 0, 0, 1, lbl_8053CB48);
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39d, 0, -1, 0, 0, 1, lbl_8053CB48);
                    SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39e, 0, -1, 0, 0, 1, lbl_8053CB48);
                } else {
                    rnbwUpdateSpawn(actor, lbl_804650A4);
                }
                if (isRoomSwitchSet(GetAreaManager(), this_->mAppearedSwitch) == 0) {
                    Actor_PlaySound(this_, RNBW_SOUND_APPEAR, 0);
                    this_->mSoundTimer = 0;
                }
                break;
            case RNBW_STATE_HIDDEN:
            default:
                break;
            }
        }
        break;
    case RNBW_STATE_ACTIVE:
        for (s32 player = 0; player < 4; player++) {
            if (rnbwContains(actor, player, testPos)) {
                delta = *(JGeometry::TVec3f*)&actor->mPos;
                delta -= *(JGeometry::TVec3f*)&actor->field_18; /* last frame's position */
                movement = delta;
                Player_ApplyPlatformMove(player, &movement);
            }
        }
        if (this_->mSoundTimer >= 0) {
            this_->mSoundTimer++;
            if (this_->mSoundTimer >= RNBW_APPEAR_SOUND_FRAMES) {
                Actor_PlaySound(this_, RNBW_SOUND_APPEAR_END, 0);
                this_->mSoundTimer = -1;
            }
        }
        {
            appearedSwitch = this_->mAppearedSwitch;
            if (appearedSwitch >= 0) setRoomSwitch(GetAreaManager(), appearedSwitch, 1, 0xff);
        }
        break;
    }
}

#pragma opt_propagation off
/*
 * Rainbow init: reads its "has appeared" room switch from the spawn parameter, shows the rainbow at
 * once if its trigger is already on (appearing effects and sound the first time, idle effects later),
 * and sets all three hit boxes to the rainbow's extent.
 */
extern "C" void Rnbw_Init(RnbwActor* this_) {
    Actor* actor = this_;
    actor->Actor::v01();
    this_->mAppearedSwitch = (actor->field_90 >> 22) & 0x1f;
    if ((u8)actor->v11()) {
        this_->mState = RNBW_STATE_ACTIVE;
        switch (this_->mState) {
        case RNBW_STATE_ACTIVE:
            if (isRoomSwitchSet(GetAreaManager(), this_->mAppearedSwitch) == 0) {
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39f, 0, -1, 0, 0, 1, lbl_8053CB48);
                rnbwSpawn(lbl_80465098, actor);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x3a0, 0, -1, 0, 0, 1, lbl_8053CB48);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39b, 0, -1, 0, 0, 1, lbl_8053CB48);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39c, 0, -1, 0, 0, 1, lbl_8053CB48);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39d, 0, -1, 0, 0, 1, lbl_8053CB48);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 0x39e, 0, -1, 0, 0, 1, lbl_8053CB48);
            } else {
                rnbwSpawn(actor, lbl_804650A4);
            }
            if (isRoomSwitchSet(GetAreaManager(), this_->mAppearedSwitch) == 0) {
                Actor_PlaySound(this_, RNBW_SOUND_APPEAR, 0);
                this_->mSoundTimer = 0;
            }
            break;
        case RNBW_STATE_HIDDEN:
        default:
            break;
        }
    }
    f32* box = &actor->field_60;
    box[0] = lbl_8053CB4C;
    box[1] = lbl_8053CB50;
    box[2] = lbl_8053CB54;
    box[3] = lbl_8053CB58;
    box[4] = box[0];
    box[5] = box[1];
    box[6] = box[2];
    box[7] = box[3];
    box[8] = box[0];
    box[9] = box[1];
    box[10] = box[2];
    box[11] = box[3];
#if defined(VERSION_G4SP01)
    this_->mParticleSystem = 0;
    this_->mParticleSystem = GetParticleSystem();
    this_->field_234 = 0;
#endif
}
#pragma optimization_level 4
extern "C" void* fn_8012A2E0(RnbwActor* p, s16 flag) {
    if (p != 0) {
        *(void**)p = lbl_8049E610;
        rnbwReleaseEffects(p);
        __dt__5ActorFv(p, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

// MWCC generates __sinit_RNBW_80129B0C_cpp here to initialize the nine shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
