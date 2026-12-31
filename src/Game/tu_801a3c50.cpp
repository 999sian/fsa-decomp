// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 801A3C50-801A6690 (unknown). Remaining functions are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SpriteDrawParam.h"
#include "JSystem/JGeometry/Vec.h"
#include "std/math.h"
#include "JSystem/JMath/JMath.h"
extern "C" s32 FindPlayerArrowTouchingBox(void*, s32, void*);
extern "C" s32 fn_8023B2B0(s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" s32 DirectionToAngle(s32);
extern "C" void fn_801F714C(u16*, u16, s32, s32);
extern "C" f32 Actor_GetEffectScale();

extern "C" u8* GetAreaManager(void);
extern "C" void* GetPlayerPosition(s32);
extern "C" void Actor_ApplyHit(void*, s32, void*, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);

extern "C" s32 FindPlayerPcdmTouchingBox(void* box, s32 room, void* out);
extern "C" s32 fn_8023B358(s32 id);
extern "C" s32 fn_8023B5B4(s32 id);
extern "C" void fn_80235B68(s32 id, s32 h);
extern "C" void fn_801F3780(void* a, s32 v);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);

class SayaActor {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
};

extern "C" void Actor_PlayDefeatSounds(void* this_);
extern s32 gLastTouchingPlayer;
extern s8 lbl_8053ABC8;
extern f32 lbl_8053E5D4;
extern u8 lbl_804C6640[0x30];

struct SayaCfg {
    u8 tbl[16];
    s32 w10;
    s32 w14;
    void* p18;
    u8 b1c[11];
    s32 w28;
    u8 b2c[3];
    s32 w30;
    s32 w34;
    s32 w38;
};

static inline void Saya_setTarget(u8* this_, s32 id) {
    *(s32*)(this_ + 0x108) = 0;
    *(s32*)(this_ + 0x10C) = id;
    JGeometry::TVec3<f32> v(1.4f, 0.4f, 0.4f);
    *(s32*)(this_ + 0xA0) = id;
    *(JGeometry::TVec3<f32>*)(this_ + 0x48) = v;
    *(s32*)(this_ + 0xD8) = 0;
    *(s32*)(this_ + 0xDC) = 0;
    *(s32*)(this_ + 0xA4) = 0;
    Actor_PlayDefeatSounds(this_);
    if (*(s32*)(this_ + 4) >= 8) {
        *(s32*)(this_ + 0xA8) = 0x1E;
    } else {
        *(s32*)(this_ + 0xA8) = 0x23;
    }
    gLastTouchingPlayer = id;
    ((SayaActor*)this_)->v44();
}

extern "C" void fn_801A3C50(u8* this_, s32 id) {
    Saya_setTarget(this_, id);
}

extern "C" void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern "C" void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
// Resets an actor's sprite draw parameters before it's drawn each frame, then adds the
// matrix for its state: scaled while it's defeated and squashed, or shaking a unit
// left and right during the last 100 frames of a stun. All actors share the one matrix.
extern "C" void fn_801A3CFC(Actor* actor) {
    ActorDrawParam param;
    u8 i;

    *(s32*)&param.mColor0R = -1;
    *(s32*)&param.mColor1R = -1;
    for (i = 0; i < 16; i++) {
        param.mPalettes[i] = i;
    }
    *(s32*)&param.mColor0R = -1;
    *(s32*)&param.mColor1R = 0;
    param.mMatrix = 0;
    param.mLayer = 0;
    param.mSubLayer = 0;
    param.mPaletteBank = 0;
    param.field_1F = 1;
    param.field_20 = 1;
    param.field_21 = 0;
    param.field_22 = 0;
    param.field_23 = 0;
    param.field_24 = 0;
    param.field_25 = 0;
    param.mZCompare = 1;
    param.mZFunc = 3;
    param.mZUpdate = 1;
    param.mAlphaUpdate = 0;
    param.mAlphaRef = 0;
    param.field_30 = -1;
    param.mBlendMode = 0;
    param.field_38 = 2;

    // Guard of the shared matrix, a function-local static in the original.
    if (lbl_8053ABC8 == 0) {
        lbl_8053ABC8 = 1;
    }
    *(ActorDrawParam*)actor->field_120 = param;
    if (actor->mAttachedTo >= 0 && 1.0f != actor->mScale.x) {
        param.field_30 = 8;
        PSMTXScale((f32(*)[4])lbl_804C6640, actor->mScale.x, actor->mScale.y, actor->mScale.y);
        ((f32(*)[4])lbl_804C6640)[0][3] = 0.0f;
        ((f32(*)[4])lbl_804C6640)[1][3] = 0.0f;
        ((f32(*)[4])lbl_804C6640)[2][3] = 0.0f;
        param.mMatrix = (f32(*)[4])lbl_804C6640;
        *(ActorDrawParam*)actor->field_120 = param;
    } else {
        if (actor->mStunTimer != 0) {
            PSMTXTrans((f32(*)[4])lbl_804C6640, 0.0f, 0.0f, 0.0f);
            if (actor->mStunTimer < 100) {
                if ((actor->mStunTimer & 2) == 0) {
                    ((f32(*)[4])lbl_804C6640)[0][3] = 1.0f;
                    ((f32(*)[4])lbl_804C6640)[1][3] = 0.0f;
                    ((f32(*)[4])lbl_804C6640)[2][3] = 0.0f;
                } else {
                    ((f32(*)[4])lbl_804C6640)[0][3] = -1.0f;
                    ((f32(*)[4])lbl_804C6640)[1][3] = 0.0f;
                    ((f32(*)[4])lbl_804C6640)[2][3] = 0.0f;
                }
            }
            param.mMatrix = (f32(*)[4])lbl_804C6640;
            *(ActorDrawParam*)actor->field_120 = param;
        }
    }
}

// from src/Game/Saya_ForceState1_801A46FC.cpp
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, u32 id);
struct SayaRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
    f32 get_sfloat_1() {
        return 1.0f - 2.0f * get_ufloat_1();
    }
};
struct SayaGame { u8 pad[GAME_RNG_SEED]; SayaRandom rnd; };
extern SayaGame* gGameContext;
extern const f32 lbl_8053E5E0;
#pragma opt_propagation off
#pragma opt_lifetimes off
// Resolve an overlapping player attack and apply the matching damage, deflection, or actor removal.
extern "C" s32 Saya_HandlePlayerAttack(void* actor, void* hitBox, void* contactPosition) {
    u8* attack;
    s32 playerIndex;
    s32 hitKind;
    s32 hitResult;
    s32 room;
    s32 attackHandle;
    s32 hitMode;
    playerIndex = FindPlayerPcdmTouchingBox(hitBox, *(s32*)((u8*)actor+4), contactPosition);
    if (playerIndex < 0) return 0;
    room = *(s32*)((u8*)actor+4);
    u8 (*areaManager)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
    if (areaManager[1][room+0x31df] == 0 && *(f32*)((u8*)actor+0x14)>32.0f) return 0;
    attackHandle = fn_8023B358(playerIndex);
    attack = (u8*)ActorPool_GetByHandle(GetActorPool(), attackHandle);
    if (!attack || (s32&)((Actor*)attack)->mHealth==0) return 0;
    hitMode = 0;
    if (*(u16*)(attack+0x94)) hitKind = (*(u32*)((u8*)actor+0xb0)>>16)&0xff;
    else { hitMode = 1; hitKind = *(u32*)((u8*)actor+0xb0)&0xff; }
    if (hitKind==0) return 0;
    hitResult = 0;
    if (playerIndex>=0) gLastTouchingPlayer=playerIndex;
    ((SayaActor*)actor)->v44();
    if (hitMode==0) {
        if (hitKind==6) {
            f32 x = *(f32*)((u8*)actor+0xc)-*(f32*)(attack+0xc);
            f32 y = *(f32*)((u8*)actor+0x10)-*(f32*)(attack+0x10);
            s32 facing;
            bool wrongSide=false;
            hitKind=4;
            f32 hitAngle=JMath::atanTable_.atan2_(-x,-y);
            facing=*(s32*)((u8*)actor+0x98);
            if ((facing^1)!=ClassifyBamAngleToQuadrant((u16)(s32)(hitAngle*lbl_8053E5E0))) wrongSide=true;
            if (!wrongSide) hitKind=1;
            if (*(s32*)((u8*)actor+0xa4)) hitKind=1;
        }
        switch (hitKind) {
        default: case 0: case 4: case 6:
            for (s32 slot=0;slot<4;slot++) {
                s32 candidateHandle=fn_8023B358(slot);
                if (candidateHandle>=0) {
                    u8* candidate=(u8*)ActorPool_GetByHandle(GetActorPool(),candidateHandle);
                    if (candidate) (s32&)((Actor*)candidate)->mHealth=0;
                }
            }
        case 2: case 5: hitResult=0xff; break;
        case 1:
            if (*(f32*)((u8*)actor+0x14)==lbl_8053E5D4) {
                union { f32 f; u32 s; } randomBits;
                f32 one = 1.0f;
                SayaRandom* random = &gGameContext->rnd;
                random->seed = random->seed * 0x19660d + 0x3c6ef35f;
                randomBits.s = (random->seed >> 9) | 0x3f800000;
                f32 randomFraction = randomBits.f;
                randomFraction -= one;
                f32 velocityY = *(f32*)((u8*)actor+0x40);
                *(JGeometry::TVec3<f32>*)((u8*)actor+0x3c)=JGeometry::TVec3<f32>(*(f32*)((u8*)actor+0x3c),velocityY,4.0f+(one-2.0f*randomFraction));
                *(JGeometry::TVec3<f32>*)((u8*)actor+0xc)=JGeometry::TVec3<f32>(*(f32*)((u8*)actor+0xc),*(f32*)((u8*)actor+0x10),*(f32*)((u8*)actor+0x14)+*(f32*)((u8*)actor+0x44));
            }
            *(s32*)((u8*)actor+0xd8)=0;
            *(s32*)((u8*)actor+0xdc)=0;
            (s32&)((Actor*)attack)->mHealth=0;
            fn_801F3780(actor,0x12c);
            Actor_PlaySound(actor,0x30021,0);
            hitResult=0x32; break;
        case 7:
            ((Actor*)attack)->field_11C=0;
            *(s32*)((u8*)actor+0x108)=0;
            hitResult=0xff; break;
        case 3:
            ((Actor*)attack)->field_11C=0;
            *(s32*)((u8*)actor+0x10c)=playerIndex;
            Actor_PlayDefeatSounds(actor);
            ((SayaActor*)actor)->v24();
            break;
        }
    } else {
        if (hitKind==9) {
            hitKind=4;
            f32 x=*(f32*)((u8*)actor+0xc)-((f32*)GetPlayerPosition(playerIndex))[0];
            f32 y=*(f32*)((u8*)actor+0x10)-((f32*)GetPlayerPosition(playerIndex))[1];
            f32 hitAngle=JMath::atanTable_.atan2_(-x,-y);
            hitMode=*(s32*)((u8*)actor+0x98);
            if (hitMode!=ClassifyBamAngleToQuadrant((u16)(s32)(hitAngle*lbl_8053E5E0))) hitKind=5;
        }
        switch(hitKind) {
        case 8:
            *(s32*)((u8*)actor+0x108)=0; hitResult=0xff; break;
        case 1: case 2: case 5: {
            hitMode=*(s32*)((u8*)actor+0x108);
            s32 health=hitMode-fn_8023B5B4(playerIndex);
            ((Actor*)attack)->field_11C=0;
            if (health<=0) {
                *(s32*)((u8*)actor+0x108)=0;
                fn_80235B68(playerIndex,*(s32*)((u8*)actor+0x198));
                *(s32*)((u8*)actor+0x10c)=playerIndex;
                hitResult=0x14;
            } else { *(s32*)((u8*)actor+0x108)=health; hitResult=0xa; }
            break;
        }
        case 4: case 6: case 11: case 16: case 17: case 18:
            for (s32 slot=0;slot<4;slot++) {
                s32 candidateHandle=fn_8023B358(slot);
                if (candidateHandle>=0) {
                    u8* candidate=(u8*)ActorPool_GetByHandle(GetActorPool(),candidateHandle);
                    attack=candidate;
                    if (candidate) (s32&)((Actor*)candidate)->mHealth=0;
                }
            }
        default:
            hitResult=0xff; break;
        case 7:
            SpawnParticleEffect(*(s32*)(attack+4),attack+0xc,0x24a,0,1,0,0,1,1.0f);
            SpawnParticleEffect(*(s32*)(attack+4),attack+0xc,0x24b,0,1,0,0,1,1.0f);
            ((Actor*)attack)->field_11C=0;
            *(u8*)((u8*)actor+0x11c)=0;
            hitResult=0xff; break;
        }
        if (hitResult && (hitKind==1 || hitKind==2 || hitKind==5)) {
            JGeometry::TVec3<f32> impactPosition(*(JGeometry::TVec3<f32>*)((u8*)actor+0xc));
            impactPosition.sub(*(JGeometry::TVec3<f32>*)(attack+0x3c));
            Actor_ApplyHit(actor,0,&impactPosition,3,0,-1);
        }
    }
    return hitResult;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

// SAYA cluster, part 4/18 (88B). Vtable-slot wrapper that directly
// invokes state-handler Saya_HandlePlayerAttack (an external "force-run this
// specific behavior" entry point, separate from the update() dispatch
// chain through Saya_Update). Return value is passed through to callers
// that check it (e.g. extab_80145f60.s).
extern "C" s32 fn_801A46FC(void* this_, void* a4, void* a5) {
    void* base = GetActorPool();
    void* target = ActorPool_GetByHandle(base, (u32)this_);
    return Saya_HandlePlayerAttack(target, a4, a5);
}

// from src/Game/Saya_ForceState2_801A4D1C.cpp
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, u32 id);
extern "C" s32 Saya_HandlePlayerTouch(u8* this_, void* a4, void* a5);
extern "C" s32 FindPlayerTouchingBox(void*, s32, void*);
extern "C" s32 GetPlayerActorHandle(s32);
extern "C" u8 Cooldown_TryStartForPlayer(void*, s32);
extern "C" s32 IsPlayerLinked(void*);
extern "C" s32 GetPlayerLinkTargetIndex(void*);
#pragma opt_propagation on
#pragma opt_common_subs off
#pragma opt_lifetimes off
// What happens when a player touches the actor's hit box, by its touch kind (byte 2 of +0xB0):
// kinds 2, 7 and 8 make it follow the player that picked it up; 1, 4 and 6 bounce it off
// (6 only from the side it faces), 3 hands it to the player. Returns 0 (nothing), 0x32 or 0xFF.
extern "C" s32 Saya_HandlePlayerTouch(u8* this_, void* box, void* ofs) {
    u8* playerActor;
    s32 kind;
    s32 player = (s32)box;
    s32 result;
    s32 handle;
    s32 arg = (s32)ofs;
    kind = (*(u32*)(this_ + 0xB0) >> 16) & 0xFF;
    if (kind == 0) return 0;
    if (kind == 2 || kind == 7 || kind == 8) {
        u8* carrier;
        handle = *(s32*)(this_ + 0xA0);
        if (handle >= 0) {
            carrier = (u8*)ActorPool_GetByHandle(GetActorPool(), handle);
            if (carrier) {
                // Carried: stick to the carrier, offset by its facing.
                JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(carrier + 0xC));
                player = FindPlayerTouchingBox((void*)player, *(s32*)(this_ + 4), (void*)arg);
                if (player >= 0) gLastTouchingPlayer = player;
                ((SayaActor*)this_)->v44();
                if (kind == 8 && *(s32*)(carrier + 4) != 0) {
                    *(s32*)(this_ + 0xB0) = *(s32*)(this_ + 0xB4);
                    *(s32*)(this_ + 0xA0) = -1;
                    return 0;
                }
                s32 facing = *(s32*)(this_ + 0x198);
                if (((u32)(facing == 0) & 0x10) != 0) {
                    pos.x += 3.5f - (s32)(facing & 7);
                    pos.y += 3.5f - (s32)(facing & 7);
                } else {
                    pos.x -= 3.5f - (s32)(facing & 7);
                    pos.y -= 3.5f - (s32)(facing & 7);
                }
                *(JGeometry::TVec3f*)(this_ + 0xC) = pos;
                *(s32*)(this_ + 4) = *(s32*)(carrier + 4);
                if (kind == 2) return 0x32;
                return 0xFF;
            }
            // The carrier is gone: back to the previous state.
            if (kind == 7 || kind == 2 || kind == 8) {
                *(s32*)(this_ + 0xB0) = *(s32*)(this_ + 0xB4);
            }
            *(s32*)(this_ + 0xA0) = -1;
            return 0;
        }
    }
    result = *(s32*)(this_ + 4);
    u8 (*mgr)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
    if (mgr[1][result + 0x31df] == 0 && *(f32*)(this_ + 0x14) > 32.0f) return 0;
    player = FindPlayerTouchingBox((void*)player, *(s32*)(this_ + 4), (void*)arg);
    if (player < 0) return 0;
    result = 0;
    playerActor = (u8*)GetPlayerActorHandle(player);
    playerActor = (u8*)ActorPool_GetByHandle(GetActorPool(), (u32)playerActor);
    if (!playerActor) return 0;
    if (kind == 6) {
        // Touched from behind or while busy: a plain bounce instead.
        f32 dx = *(f32*)(this_ + 0xC) - *(f32*)(playerActor + 0xC);
        f32 dy = *(f32*)(this_ + 0x10) - *(f32*)(playerActor + 0x10);
        arg = 0;
        kind = 4;
        f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
        handle = *(s32*)(this_ + 0x98);
        if ((handle ^ 1) != ClassifyBamAngleToQuadrant((u16)(s32)(angle * lbl_8053E5E0))) arg = 1;
        if (playerActor && *(s32*)(playerActor + 0x254)) arg = 1;
        if (!(u8)arg) kind = 1;
        if (*(s32*)(this_ + 0xA4)) kind = 1;
    }
    if (player >= 0) gLastTouchingPlayer = player;
    ((SayaActor*)this_)->v44();
    switch (kind) {
    case 4:
        if (Cooldown_TryStartForPlayer(this_ + 0x1DC, player)) Actor_PlaySound(this_, 0x400D1, 0);
    case 1:
        if (playerActor) *(s32*)(playerActor + 0x254) = 1;
        *(s32*)(this_ + 0xD8) = 0;
        *(s32*)(this_ + 0xDC) = 0;
    case 5:
        result = 0xFF;
        if (kind != 1) break;
        if (*(f32*)(this_ + 0x14) == lbl_8053E5D4) {
            // On the ground: hop up with a random height.
            union { f32 f; u32 s; } bits;
            f32 one = 1.0f;
            SayaRandom* rnd = &gGameContext->rnd;
            rnd->seed = rnd->seed * 0x19660d + 0x3c6ef35f;
            bits.s = (rnd->seed >> 9) | 0x3f800000;
            f32 r = bits.f;
            r -= one;
            f32 vy = *(f32*)(this_ + 0x40);
            *(JGeometry::TVec3f*)(this_ + 0x3C) = JGeometry::TVec3f(*(f32*)(this_ + 0x3C), vy, 4.0f + (one - 2.0f * r));
            *(JGeometry::TVec3f*)(this_ + 0xC) = JGeometry::TVec3f(*(f32*)(this_ + 0xC), *(f32*)(this_ + 0x10), *(f32*)(this_ + 0x14) + *(f32*)(this_ + 0x44));
        }
        fn_801F3780(this_, 0x12C);
        result = 0x32;
        Actor_PlaySound(this_, 0x30021, 0);
        break;
    case 2:
        result = 0x32;
        *(s32*)(this_ + 0xA0) = GetPlayerActorHandle(player);
        *(u32*)(this_ + 0xB4) = *(u32*)(this_ + 0xB0);
        *(u32*)(this_ + 0xB0) = 0x20000;
        ((SayaActor*)this_)->v40();
        break;
    case 7:
        result = 0xFF;
        if (*(u8*)(this_ + 0xC4)) break;
        *(s32*)(this_ + 0xA0) = GetPlayerActorHandle(player);
        *(u32*)(this_ + 0xB4) = *(u32*)(this_ + 0xB0);
        *(u32*)(this_ + 0xB0) = 0x70000;
        ((SayaActor*)this_)->v40();
        break;
    case 8:
        // Only the owning player (1-based at +0x94, 0 = anyone) may pick it up.
        if (playerActor) {
            s32 owner = *(u16*)(this_ + 0x94) - 1;
            s32 isOwner = 0;
            if ((u8)IsPlayerLinked((void*)player)) {
                if (owner == GetPlayerLinkTargetIndex((void*)player)) isOwner = 1;
            } else {
                if (owner == player) isOwner = 1;
            }
            if ((*(u16*)(this_ + 0x94) == 0 || isOwner == 1) && *(s32*)(playerActor + 0x254) != 2) {
                *(s32*)(playerActor + 0x254) = 2;
                *(s32*)(this_ + 0xA0) = GetPlayerActorHandle(player);
                ((SayaActor*)this_)->v40();
                *(u32*)(this_ + 0xB4) = *(u32*)(this_ + 0xB0);
                *(u32*)(this_ + 0xB0) = 0x80000;
            }
        }
        result = 0xFF;
        break;
    case 3:
        *(s32*)(this_ + 0x10C) = player;
        Actor_PlayDefeatSounds(this_);
        ((SayaActor*)this_)->v24();
        break;
    }
    return result;
}
#pragma dont_inline reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_lifetimes reset

// SAYA cluster, part 6/18 (88B). Vtable-slot wrapper directly invoking
// state-handler Saya_HandlePlayerTouch (same external-entry-point pattern as
// fn_801A46FC). Return value is passed through to callers that check it.
extern "C" s32 fn_801A4D1C(void* this_, void* a4, void* a5) {
    void* base = GetActorPool();
    void* target = ActorPool_GetByHandle(base, (u32)this_);
    return Saya_HandlePlayerTouch((u8*)target, a4, a5);
}

extern "C" s32 FindPlayerTouchingBox(void* a, s32 room, void* b);
extern "C" s32 GetPlayerActorHandle(s32 id);
extern "C" u8 Cooldown_TryStartForPlayer(void* list, s32 idx);
extern "C" s32 IsPlayerLinked(void* a);
extern "C" s32 GetPlayerLinkTargetIndex(void* a);
extern "C" u8* GetAreaManager(void);
extern "C" s32 fn_8023AA18(void* a, s32 room, void* b);
extern "C" s32 fn_8023B520(void);
extern "C" void* GetPlayerPosition(s32 player);
extern "C" void Actor_ApplyHit(void* this_, s32 a, void* pos, s32 b, s32 c, s32 d);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 flag);

extern "C" s32 fn_801A4D74(u8* this_, void* a4, void* a5) {
    s32 room; u8* mgr; s32 t; s32 kind; s32 id;
    kind = (*(u32*)(this_ + 0xB0) >> 8) & 0xF;
    if (kind == 0) {
        return 0;
    }
    room = *(s32*)(this_ + 4);
    mgr = GetAreaManager();
    if (mgr[room + 0x131DF] == 0 && *(f32*)(this_ + 0x14) > 32.0f) {
        return 0;
    }
    id = fn_8023AA18(a4, *(s32*)(this_ + 4), a5);
    if (id < 0) {
        return 0;
    }
    if (kind != 3) {
        if (*(s32*)(this_ + 0xD8) == 0) {
            t = *(s32*)(this_ + 0x108);
            s32 d = t - fn_8023B520();
            *(s32*)(this_ + 0x10C) = id;
            if (d <= 0) {
                d = 0;
                if (*(s32*)(this_ + 0xBC) != 3) {
                    Saya_setTarget(this_, id);
                    return 0x28;
                }
            }
            *(s32*)(this_ + 0x108) = d;
            Actor_ApplyHit(this_, 0, GetPlayerPosition(id), 0, 4, -1);
            if (*(s32*)(this_ + 0xBC) == 3) {
                *(JGeometry::TVec3<f32>*)(this_ + 0x3C) = JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f);
            }
            if (id >= 0) {
                gLastTouchingPlayer = id;
            }
            ((SayaActor*)this_)->v44();
        }
    } else {
        return 0xFF;
    }
    Actor_PlaySound(this_, 0x4001E, 0);
    return 0x1E;
}

// from src/Game/Saya_ForceState3_801A4F5C.cpp
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, u32 id);
extern "C" s32 fn_801A4D74(u8* this_, void* a4, void* a5);

// SAYA cluster, part 8/18 (88B). Vtable-slot wrapper directly invoking
// state-handler fn_801A4D74 (same external-entry-point pattern). Return
// value is passed through to callers that check it.
#pragma dont_inline on
extern "C" s32 fn_801A4F5C(void* this_, void* a4, void* a5) {
    void* base = GetActorPool();
    void* target = ActorPool_GetByHandle(base, (u32)this_);
    return fn_801A4D74((u8*)target, a4, a5);
}
#pragma dont_inline reset

extern "C" u8 Player_IsEnabled(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32 player);
extern "C" s32 fn_8023725C(s32 player);
extern "C" f32* fn_8023A478(s32 player);
extern "C" void fn_801F3780(void* this_, s32 a);

// Checks for a player trigger, then advances the actor's hop until it lands.
extern "C" s32 Saya_UpdateHop(u8* work) {
    Actor* actor = (Actor*)work;
    enum { Grounded, LaunchPending, Airborne };
    s32 room;
    s32 player;
    f32 launchVelocity;
    s32 hopMode = (actor->mFlagsB0 >> 12) & 0xF;
    if (hopMode == 0) {
        return 0;
    }
    if (actor->field_D4 == Grounded) {
        f32 range = 0.0f;
        for (player = 0; player < 4; player++) {
            if (!Player_IsEnabled(player)) {
                continue;
            }
            room = (s32)actor->mRoom;
            if (room == GetPlayerRoom(player) && PlayerMgr_HasAnyStatusFlagSet(player) && actor->mPos.z == lbl_8053E5D4) {
                if (fn_8023725C(player) == 1) {
                    range = 50.0f;
                } else if (fn_8023725C(player) == 2) {
                    range = 777.0f;
                }
                if (range > 0.0f) {
                    f32 dx = fn_8023A478(player)[0] - actor->mPos.x;
                    f32 dy = fn_8023A478(player)[1] - actor->mPos.y;
                    f32 distance = std::sqrtf(dx * dx + dy * dy);
                    if (distance < range || range == 777.0f) {
                        actor->field_D4 = LaunchPending;
                        if (player >= 0) {
                            gLastTouchingPlayer = player;
                        }
                        ((SayaActor*)work)->v44();
                    }
                }
            }
        }
    }
    launchVelocity = 0.0f;
    if (actor->field_D4 == LaunchPending) {
        switch (hopMode) {
        case 1:
            launchVelocity = 5.0f + gGameContext->rnd.get_sfloat_1();
            break;
        case 2:
            launchVelocity = 2.0f + gGameContext->rnd.get_sfloat_1();
            break;
        case 3:
            if ((s32)actor->mHealth - 10 <= 0) {
                actor->mHealth = 0;
            }
            actor->field_D4 = Grounded;
            break;
        }
        *(JGeometry::TVec3<f32>*)(work + 0x3C) = JGeometry::TVec3<f32>(actor->mVel.x, actor->mVel.y, launchVelocity);
        actor->field_D4 = Airborne;
    }
    if (actor->field_D4 == Airborne) {
        *(JGeometry::TVec3<f32>*)(work + 0xC) = JGeometry::TVec3<f32>(actor->mPos.x, actor->mPos.y, actor->mPos.z + actor->mVel.z);
        *(JGeometry::TVec3<f32>*)(work + 0x3C) = JGeometry::TVec3<f32>(actor->mVel.x, actor->mVel.y, actor->mVel.z - 0.5f);
        if (actor->mPos.z <= 0.0f) {
            *(JGeometry::TVec3<f32>*)(work + 0x3C) = JGeometry::TVec3<f32>(actor->mVel.x, actor->mVel.y, 0.0f);
            *(JGeometry::TVec3<f32>*)(work + 0xC) = JGeometry::TVec3<f32>(actor->mPos.x, actor->mPos.y, 0.0f);
            actor->field_D4 = Grounded;
            if ((s32)((actor->mFlagsB0 >> 16) & 0xFF) == 1) {
                fn_801F3780(work, 0x12C);
            }
        }
    }
    return actor->field_D4;
}

static inline s32 getQuadrant(s32 angle) { return ClassifyBamAngleToQuadrant(angle); }

static inline f32 getSway(u8* actor) { return 3.5f - (s32)(*(s32*)(actor + 0x198) & 7); }


#pragma opt_common_subs on
extern "C" s32 fn_801A5400(void* self, void* a4, void* a5) {
    u8* other;
    s32 result;
    s32 heading;
    u8* this_ = (u8*)self;
    s32 id;
    s32 kind;
    if ((*(u32*)(this_ + 0xB0) & 0xFF) == 0) return 0;
    result = 0;
    id = FindPlayerArrowTouchingBox(a4, *(s32*)(this_ + 4), a5);
    s32 room = *(s32*)(this_ + 4);
    u8 (*mgr)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
    if (mgr[1][room + 0x31df] == 0 && *(f32*)(this_ + 0x14) > 32.0f) return 0;
    if (*(s32*)(this_ + 0xA0) < 0) {
        if (id < 0) return 0;
        kind = *(u32*)(this_ + 0xB0) & 0xFF;
        if (kind != 3) {
            *(s32*)(this_ + 0xA0) = fn_8023B2B0(id);
            other = (u8*)ActorPool_GetByHandle(GetActorPool(), *(u32*)(this_ + 0xA0));
        } else {
            s32 h = fn_8023B2B0(id);
            other = (u8*)ActorPool_GetByHandle(GetActorPool(), h);
        }
        if (!other) {
            *(s32*)(this_ + 0xA0) = -1;
            return 0;
        }
        if (*(s32*)(other + 0x108) == 0) {
            *(s32*)(this_ + 0xA0) = -1;
            return 0;
        }
        *(s32*)(this_ + 0x10C) = id;
        if (kind == 9) {
            kind = 4;
            f32 x = *(f32*)(this_ + 0xC) - ((f32*)GetPlayerPosition(id))[0];
            f32 y = *(f32*)(this_ + 0x10) - ((f32*)GetPlayerPosition(id))[1];
            f32 angle = JMath::atanTable_.atan2_(-x, -y);
            s32 dir = *(s32*)(this_ + 0x98);
            if (dir != ClassifyBamAngleToQuadrant((u16)(s32)(angle * lbl_8053E5E0))) kind = 5;
            if (*(s32*)(this_ + 0xA4)) kind = 5;
        }
        if (kind == 16) {
            f32 x = *(f32*)(this_ + 0xC) - ((f32*)GetPlayerPosition(id))[0];
            f32 y = *(f32*)(this_ + 0x10) - ((f32*)GetPlayerPosition(id))[1];
            f32 angle = JMath::atanTable_.atan2_(-x, -y);
            s32 dir = *(s32*)(this_ + 0x98);
            if (dir != ClassifyBamAngleToQuadrant((u16)(s32)(angle * lbl_8053E5E0))) kind = 4;
        }
        u16 status = *(u16*)(other + 0x94);
        if (status != 0 && status != 4) {
            if (kind == 1 || kind == 8) kind = 2;
            if (kind == 10 || kind == 17) {
                *(s32*)(this_ + 0xA0) = -1;
                return 0;
            }
        }
        if (kind == 11 && *(s32*)(this_ + 0xAC) >= 3) kind = 4;
        switch (kind) {
        case 1:
            ++*(s32*)(other + 0x270);
            *(s32*)(this_ + 0xD8) = 0;
            *(s32*)(this_ + 0xDC) = 0;
            *(s32*)(this_ + 0x10C) = id;
        case 8:
            if (this_[0xC4]) {
                *(s32*)(this_ + 0xA0) = -1;
                result = 0xFF;
                break;
            }
            if (kind == 8 && (*(f32*)(this_ + 0x14) != lbl_8053E5D4 || *(f32*)(this_ + 0x44) != lbl_8053E5D4)) {
                *(s32*)(this_ + 0xA0) = -1;
                result = 0xFF;
                break;
            }
            *(JGeometry::TVec3f*)(this_ + 0x24) = JGeometry::TVec3f(*(f32*)(this_ + 0xC) - *(f32*)(other + 0xC), *(f32*)(this_ + 0x10) - *(f32*)(other + 0x10), *(f32*)(this_ + 0x14) - *(f32*)(other + 0x14));
            if (kind == 8) break;
        case 0: case 9: default:
            if ((*(u32*)(other + 0x98) & 2) == 0) *(JGeometry::TVec3f*)(this_ + 0x48) = JGeometry::TVec3f(0.5f, 1.4f, 0.0f);
            else *(JGeometry::TVec3f*)(this_ + 0x48) = JGeometry::TVec3f(1.4f, 0.5f, 0.0f);
            break;
        case 16: {
            s32 hp = *(s32*)(this_ + 0x108);
            *(s32*)(this_ + 0x108) = hp - fn_8023B5B4(id);
            if (*(s32*)(this_ + 0x108) < 1000) {
                switch (*(s32*)(other + 0x98)) {
                case 0: {
                    s32 r = *(s32*)(other + 4);
                    f32 scale = ((f32 (*)(void*))Actor_GetEffectScale)(this_);
                    SpawnParticleEffect(r, this_ + 0xC, 375, 1, 1, 0, 0, 1, scale);
                    break;
                }
                case 1: {
                    s32 r = *(s32*)(other + 4);
                    f32 scale = ((f32 (*)(void*))Actor_GetEffectScale)(this_);
                    SpawnParticleEffect(r, this_ + 0xC, 374, 1, 1, 0, 0, 1, scale);
                    break;
                }
                case 2: {
                    s32 r = *(s32*)(other + 4);
                    f32 scale = ((f32 (*)(void*))Actor_GetEffectScale)(this_);
                    SpawnParticleEffect(r, this_ + 0xC, 373, 1, 1, 0, 0, 1, scale);
                    break;
                }
                case 3: {
                    s32 r = *(s32*)(other + 4);
                    f32 scale = ((f32 (*)(void*))Actor_GetEffectScale)(this_);
                    SpawnParticleEffect(r, this_ + 0xC, 376, 1, 1, 0, 0, 1, scale);
                    break;
                }
                }
            }
        }
        case 2:
            if (this_[0xC4]) {
                result = 0xFF;
                break;
            }
            if (kind != 16) {
                s32 hp = *(s32*)(this_ + 0x108);
                s32 remaining = hp - fn_8023B5B4(id);
                if (remaining <= 0) {
                    *(s32*)(this_ + 0x108) = 0;
                    result = 0x14;
                    other[0x11C] = 0;
                    break;
                }
                *(s32*)(this_ + 0x108) = remaining;
            }
        case 5:
        case 11: case 15: case 18:
            if (kind == 11) ++*(s32*)(this_ + 0xAC);
            other[0x11C] = 0;
            if (kind == 5 || kind == 16 || kind == 11 || kind == 18 || kind == 15) {
                s32 h = Actor_CreateByID(GetActorPool(), 'OKTM', *(s32*)(other + 4), other + 0xC, 1, -1, -1);
                if (h >= 0) {
                    u8* spawned = (u8*)ActorPool_GetByHandle(GetActorPool(), h);
                    if (spawned && *(s32*)(spawned + 0x230) != 4) {
                        heading = DirectionToAngle(*(s32*)(this_ + 0x98));
                        f32 x = 0.8f * (*(f32*)(this_ + 0xC) - *(f32*)(spawned + 0xC));
                        f32 y = 0.8f * (*(f32*)(this_ + 0x10) - *(f32*)(spawned + 0x10));
                        *(f32*)(spawned + 0x254) = std::sqrtf(x * x + y * y);
                        f32 radians = JMath::atanTable_.atan2_(-x, -y);
                        u16 angle = (s32)(radians * lbl_8053E5E0);
                        u16 goal = DirectionToAngle(*(s32*)(other + 0x98)) + 0x8000;
                        while (getQuadrant(angle) != getQuadrant(goal)) {
                            fn_801F714C(&angle, goal, 1, 0x1000);
                        }
                        s32 delta = heading - angle;
                        if (kind == 15) *(s32*)(spawned + 0x230) = 5;
                        else if (kind == 16 || kind == 18) *(s32*)(spawned + 0x230) = 6;
                        else *(s32*)(spawned + 0x230) = 4;
                        *(s32*)(spawned + 0x258) = *(s32*)(this_ + 0x198);
                        *(s16*)(spawned + 0x25C) = delta;
                    }
                }
            }
            *(s32*)(this_ + 0xA0) = -1;
            result = 0xA;
            *(s32*)(this_ + 0xD8) = 0;
            *(s32*)(this_ + 0xDC) = 0;
            if (kind == 15) result = 0xFF;
            break;
        case 10:
            result = 0xFF;
            break;
        case 17:
            result = 0xA;
            break;
        case 6:
            SpawnParticleEffect(*(s32*)(other + 4), other + 0xC, 0x117, 0, 1, 0, 0, 1, 1.0f);
            SpawnParticleEffect(*(s32*)(other + 4), other + 0xC, 0x118, 0, 1, 0, 0, 1, 1.0f);
            *(s32*)(this_ + 0x230) = 1;
        case 4:
            for (s32 i = 0; i < 4; i++) {
                s32 h = fn_8023B2B0(i);
                if (h >= 0) {
                    u8* player = (u8*)ActorPool_GetByHandle(GetActorPool(), h);
                    other = player;
                    if (player) *(s32*)(player + 0x108) = 0;
                }
            }
            *(s32*)(this_ + 0xA0) = -1;
        case 3:
            result = 0xFF;
            break;
        case 7:
            this_[0x11C] = 0;
        case 14:
            *(s32*)(this_ + 0xA0) = -1;
            SpawnParticleEffect(*(s32*)(other + 4), other + 0xC, 0x24A, 0, 1, 0, 0, 1, 1.0f);
            SpawnParticleEffect(*(s32*)(other + 4), other + 0xC, 0x24B, 0, 1, 0, 0, 1, 1.0f);
            other[0x11C] = 0;
            result = 0xFF;
            break;
        case 12:
            if (status == 1) *(u16*)(other + 0x94) = 2;
            if (*(u16*)(other + 0x94) == 0) *(u16*)(other + 0x94) = 4;
            *(s32*)(this_ + 0xA0) = -1;
            result = 0xFF;
            break;
        case 13:
            if (status == 2 || status == 4) *(u16*)(this_ + 0x94) = 1;
            *(s32*)(this_ + 0xA0) = -1;
            result = 0xFF;
            break;
        }
        if (id >= 0) gLastTouchingPlayer = id;
        if (kind != 4 && kind != 8) ((SayaActor*)this_)->v44();
        if (result) {
            if (kind == 1 || kind == 2 || kind == 5 || kind == 16) {
                JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(this_ + 0xC));
                pos.sub(*(JGeometry::TVec3f*)(other + 0x3C));
                Actor_ApplyHit(this_, 0, &pos, 0, 3, -1);
                if (*(s32*)(this_ + 0xBC) == 3 || kind == 5) *(JGeometry::TVec3f*)(this_ + 0x3C) = JGeometry::TVec3f(0.0f, 0.0f, 0.0f);
            }
            return result;
        }
    }
    s32 handle = *(s32*)(this_ + 0xA0);
    if (handle >= 0) {
        u8* target = (u8*)ActorPool_GetByHandle(GetActorPool(), handle);
        if (target) {
            if (*(u32*)(target + 0x1A0) == 'ARRW') {
                result = 0xA;
                switch (*(u32*)(this_ + 0xB0) & 0xFF) {
                case 10: case 17: {
                    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(target + 0xC));
                    if (id >= 0) gLastTouchingPlayer = id;
                    if (((u32)(*(s32*)(this_ + 0x198) == 0) & 16) != 0) {
                        pos.x += getSway(this_);
                        pos.y += getSway(this_);
                    } else {
                        pos.x -= getSway(this_);
                        pos.y -= getSway(this_);
                    }
                    *(JGeometry::TVec3f*)(this_ + 0xC) = pos;
                    *(s32*)(this_ + 4) = *(s32*)(target + 4);
                    ((SayaActor*)this_)->v44();
                    break;
                }
                case 8:
                    if (this_[0xC4] || *(f32*)(this_ + 0x14) != lbl_8053E5D4 || *(f32*)(this_ + 0x44) != lbl_8053E5D4) {
                        *(s32*)(this_ + 0xA0) = -1;
                        result = 0xFF;
                        break;
                    }
                    if (*(s32*)(target + 0x26C) == 1) {
                        *(s32*)(this_ + 0xA0) = -1;
                        *(s32*)(this_ + 0x108) = 0;
                        *(s32*)(this_ + 0xB0) = 0;
                    }
                    *(JGeometry::TVec3f*)(this_ + 0xC) = *(JGeometry::TVec3f*)(target + 0xC) + *(JGeometry::TVec3f*)(this_ + 0x24);
                    *(s32*)(this_ + 4) = *(s32*)(target + 4);
                    ((SayaActor*)this_)->v44();
                    if (*(s32*)(target + 0x26C) == 2) {
                        ((SayaActor*)this_)->v24();
                        result = 0x14;
                    }
                    break;
                case 1:
                    *(JGeometry::TVec3f*)(this_ + 0xC) = *(JGeometry::TVec3f*)(target + 0xC) + *(JGeometry::TVec3f*)(this_ + 0x24);
                    *(s32*)(this_ + 4) = *(s32*)(target + 4);
                    if (*(s32*)(target + 0x26C) == 2) {
                        ((SayaActor*)this_)->v24();
                        result = 0x14;
                    }
                    break;
                default:
                    break;
                }
            }
        } else {
            switch (*(u32*)(this_ + 0xB0) & 0xFF) {
            case 8:
                *(s32*)(this_ + 0x108) = 0;
                *(s32*)(this_ + 0xB0) = 0;
            case 10: case 17:
                break;
            default:
                ((SayaActor*)self)->v24();
                break;
            }
            *(s32*)(this_ + 0xA0) = -1;
            result = 0x14;
        }
    }
    return result;
}
#pragma opt_common_subs reset

// from src/Game/Saya_ForceState4_801A6108.cpp
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, u32 id);


// SAYA cluster, part 11/18 (88B). Vtable-slot wrapper directly invoking
// state-handler fn_801A5400 (same external-entry-point pattern). Return
// value is passed through to callers that check it.
extern "C" s32 fn_801A6108(void* this_, void* a4, void* a5) {
    void* base = GetActorPool();
    void* target = ActorPool_GetByHandle(base, (u32)this_);
    return fn_801A5400((u8*)target, a4, a5);
}

static u8 lbl_804C6640[0x30];

extern "C" f32 Actor_GetEffectScale(void);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" u8 fn_802242F4(void* this_);
extern "C" u8 fn_801F305C(void* this_);
extern "C" void Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);

struct SayaOfs;
struct SayaBox {
    inline void add(const SayaOfs& o);
    f32 x0, y0, x1, y1;
};
struct SayaOfs {
    SayaOfs(f32 ax, f32 ay) { x = ax; y = ay; }
    f32 x, y;
};
inline void SayaBox::add(const SayaOfs& o) {
    x0 += o.x;
    y0 += o.y;
    x1 += o.x;
    y1 += o.y;
}

// Per-frame update of a SAYA actor: runs its defeat countdown, otherwise tests its hit box
// (moved to its ground position) against player hits, touches and attacks, advances its hop
// and any knockback. Returns 0 when the actor is gone or inactive, else 1-3 for how it was hit.
extern "C" s32 Saya_Update(u8* this_) {
    s32 countdown;
    s32 result = 0;
    SayaBox box;
    box.x0 = ((SayaBox*)(this_ + 0x70))->x0;
    box.y0 = ((SayaBox*)(this_ + 0x70))->y0;
    box.x1 = ((SayaBox*)(this_ + 0x70))->x1;
    box.y1 = ((SayaBox*)(this_ + 0x70))->y1;
    SayaOfs groundPos(*(f32*)(this_ + 0xC), *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14));
    countdown = *(s32*)(this_ + 0xA8);
    if (countdown != 0) {
        if (countdown == 0x1E) {
            f32 scale = Actor_GetEffectScale();
            if (scale < 1.0f) {
                scale = 1.0f;
            }
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xC, 0x17C, 0, 1, 0, 0, 1, scale);
        }
        if (countdown - 1 <= 0) {
            ((SayaActor*)this_)->v24();
        }
        *(s32*)(this_ + 0xA8) = countdown - 1;
        return 1;
    }
    if (*(s32*)(this_ + 0x108) > 0 && fn_802242F4(this_)) {
        return 1;
    }
    if (*(u32*)(this_ + 0xB0) == 0 || *(s32*)(this_ + 0x108) <= 0) {
        return 0;
    }
    gLastTouchingPlayer = -1;
    box.add(groundPos);
    s32 hit;
    if ((hit = fn_801A5400(this_, &box, &groundPos)) != 0) {
        result = 3;
    } else if ((hit = fn_801A4D74(this_, &box, &groundPos)) != 0) {
        result = 3;
    } else if ((hit = Saya_HandlePlayerTouch(this_, &box, &groundPos)) != 0) {
        result = 1;
    } else if ((hit = Saya_HandlePlayerAttack(this_, &box, &groundPos)) == 0x32) {
        result = 1;
    }
    if (hit == 0xFF) {
        return 0;
    }
    if (result <= 1 && Saya_UpdateHop(this_)) {
        result = 2;
    }
    s32 knockback = *(s32*)(this_ + 0xA4);
    if (knockback != 0) {
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(JGeometry::TVec3<f32>*)(this_ + 0x3C) = JGeometry::TVec3<f32>(*(f32*)(this_ + 0x3C), *(f32*)(this_ + 0x40), 0.0f);
            *(JGeometry::TVec3<f32>*)(this_ + 0xC) = JGeometry::TVec3<f32>(*(f32*)(this_ + 0xC), *(f32*)(this_ + 0x10), *(f32*)(this_ + 0x14) - 1.0f);
        } else {
            *(JGeometry::TVec3<f32>*)(this_ + 0xC) = JGeometry::TVec3<f32>(*(f32*)(this_ + 0xC), *(f32*)(this_ + 0x10), 0.0f);
        }
        *(s32*)(this_ + 0xA4) = knockback - 1;
        result = 1;
        if (fn_801F305C(this_)) {
            if (*(s32*)(this_ + 0xBC) == 3) {
                *(JGeometry::TVec3<f32>*)(this_ + 0x3C) = JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f);
            }
            result = 2;
            Actor_ResolveTerrainCollision(this_, 0, 0);
        }
    }
    if (result > 1) {
        *(s32*)(this_ + 0xA4) = 0;
    }
    return result;
}

// The compiler initializes the nine shared JAS memory pools once and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
