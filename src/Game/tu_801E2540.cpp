#include "types.h"
#include "Game/ThnkWork.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#undef GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" void fn_802397B4(void* rect, u32 id, s32 v);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" const f32 lbl_8053F4D0;

extern "C" void fn_802397B4(void* rect, u32 id, s32 v);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" const f32 lbl_8053F4D0;
extern "C" u8* GetAreaManager(void);

inline u16 getGroundKind(u8* actor) { return getMapCellType(actor + 0xc, *(s32*)(actor + 4)); }
extern "C" const f32 lbl_8053F4D4;
extern "C" void Actor_GetProjectedBox70(u8* this_, void* buf);
extern "C" s32 FindPlayerArrowTouchingBox(void* buf, s32 room, void* out);
extern "C" s32 fn_8023AA18(void* buf, s32 room, void* out);
extern "C" s32 FindPlayerTouchingBox(void* buf, s32 room, void* out);
extern "C" s32 FindPlayerPcdmTouchingBox(void* buf, s32 room, void* out);
extern "C" u8 Slk2_GetArrowVelocity(s32 h, void* pos);
extern "C" u8 Slk2_ResolveBoomerangHit(s32 h, void* a, void* b, s32 c);
extern "C" s32 Slk2_ConsumePcdmHit(s32 h, s32 c, void* pos);
extern "C" u8 fn_801E1DE8(u8* this_);
extern "C" void Thnk_SetState(u8* this_, s32 id);
extern "C" u8 Thnk_CanBeHit(u8* this_);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* p, s32 idx);
extern "C" void* GetPlayerPosition(s32 h);
extern "C" s32 Actor_ApplyHit(u8* this_, s32 a, void* v, s32 b, s32 mode, s32 h);
extern "C" s32 fn_801E2540(u8* this_) {
    s32 kind;
    s32 ret = 0;

    if ((*(u32*)(this_ + 0x230) & 0x1000) == 0) {
        u8* p;
        f32 lo;
        f32 hi;

        kind = *(s32*)(this_ + 4);
        p = GetAreaManager();
        if (kind < 8) {
            p += 0xcc;
        } else {
            p += 0xdc;
        }
        lo = *(f32*)(p + 0xc) - 8.0f;
        if (*(f32*)(this_ + 0x10) > lo) {
            *(f32*)(this_ + 0x10) = lo;
            ret = 1;
            *(f32*)(this_ + 0x264) = 0.0f;
            *(f32*)(this_ + 0x268) = -1.0f;
            *(f32*)(this_ + 0x26c) = 0.0f;
        } else {
            hi = 24.0f + *(f32*)(p + 0x4);
            if (*(f32*)(this_ + 0x10) < hi) {
                *(f32*)(this_ + 0x10) = hi;
                ret = 1;
                *(f32*)(this_ + 0x264) = 0.0f;
                *(f32*)(this_ + 0x268) = 1.0f;
                *(f32*)(this_ + 0x26c) = 0.0f;
            }
        }
    }
    return ret;
}

extern "C" s32 Actor_FindOverlappingPlayer(u8* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 Thnk_CanBeHit(u8* this_);
extern "C" u8 fn_80235448(s32 id);
extern "C" u8 fn_80235310(s32 id);
extern "C" void SpawnHitParticles24A24B(s32 a, void* b, s32 c, s32 d);
extern "C" u8 fn_801E1DE8(u8* this_);
extern "C" void Thnk_SetState(u8* this_, s32 a);
extern "C" void Actor_PlaySound(u8* this_, s32 a, s32 b);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" u8 Thnk_CanHitPlayers(u8* this_);
extern "C" void fn_8023B6CC(s32 id);
extern "C" void Player_HitGroupFromPosition(s32 id, void* pos);
extern "C" u8 sThnkHitCounter;
#pragma opt_propagation off
// Handle a player striking THNK or hit each overlapping player during THNK's attack.
extern "C" s32 Thnk_HandlePlayerContact(u8* actor) {
    ThnkWork* thnk = (ThnkWork*)actor;
    s32 handled = 0;
    s32 playerId = Actor_FindOverlappingPlayer(actor, 0, 0, 1, -1);
    s32 player;

    if (playerId >= 0) {
        if (Thnk_CanBeHit(actor) && (fn_80235448(playerId) || fn_80235310(playerId))) {
            SpawnHitParticles24A24B(thnk->mRoom, &thnk->mPosX, 0, 0);
            if (thnk->mState == 0xc && thnk->mStateFrame >= 6 && !fn_801E1DE8(actor)) {
                Thnk_SetState(actor, 0xd);
            } else if (Thnk_CanBeHit(actor) && (*(volatile u32*)&thnk->mFlags & THNK_FLAG_HIT) == 0) {
                thnk->mFlags |= THNK_FLAG_HIT;
                Actor_PlaySound(actor, THNK_HIT_SOUND, 0);
                sThnkHitCounter++;
                if (sThnkHitCounter >= THNK_HIT_COUNTER_MOD) {
                    sThnkHitCounter = 0;
                }
                thnk->mFlags &= ~THNK_FLAG_TARGET_READY;
                if ((thnk->mFlags & THNK_FLAG_INVULNERABLE) == 0 && thnk->mRupeeId >= 0) {
                    void* heldRupee;
                    Actor_PlaySound(actor, THNK_DROP_RUPEE_SOUND, 0);
                    heldRupee = ActorPool_GetByHandle(GetActorPool(), thnk->mRupeeId);
                    if (heldRupee != 0) {
                        *(u16*)((u8*)heldRupee + 0x94) = 0;
                        *(u8*)((u8*)heldRupee + 0x194) = 0;
                    }
                    thnk->mRupeeId = -1;
                    thnk->mRupeeValue = 0;
                    thnk->mFlags &= ~THNK_HAS_SECOND_TARGET;
                }
            }
            handled = 1;
        } else if (Thnk_CanHitPlayers(actor)) {
            for (player = 0; player < 4; player++) {
                if (Actor_FindOverlappingPlayer(actor, 0, 0, 1, player) == player) {
                    fn_8023B6CC(player);
                    Player_HitGroupFromPosition(player, &thnk->mPosX);
                }
            }
            if (thnk->mState == 0xc && thnk->mStateFrame >= 6 && !fn_801E1DE8(actor)) {
                Thnk_SetState(actor, 0xd);
            }
            handled = 1;
        }
    }
    return handled;
}
#pragma opt_propagation reset
extern "C" s32 fn_801F82CC(void* p, u8* this_, u8 kind, f32 r);
extern "C" u8 fn_801CC8E4(void* p);
extern "C" const f32 lbl_8053F4E4;
extern "C" const f32 lbl_8053F4E8;
// Tests the Thnk actor against overlapping attack/projectile actors from the
// actor pool. Ignores ground-only BMTY hazards while airborne in top-down
// rooms (z > 16); otherwise absorbs or applies the hit, marks the attacker as
// having connected, triggers hit audio/flags, and drops any carried Force Gem.
extern "C" s32 Thnk_CheckActorHit(u8* actor) {
    enum {
        AREA_SIDE_VIEW_FLAGS = 0x131df,
        ACTOR_ROOM = 0x4,
        ACTOR_POS = 0xc,
        ACTOR_POS_Z = 0x14,
        ACTOR_VEL = 0x3c,
        ACTOR_STATE_94 = 0x94,
        ACTOR_DAMAGE = 0x118,
        ACTOR_HIT_CONNECTED = 0x164,
        ACTOR_HIT_TYPE = 0x168,
        ACTOR_HELD_FLAG = 0x194,
        ACTOR_HIT_FILTER = 0x195,
        ACTOR_HANDLE = 0x198,
        THNK_FLAGS = 0x230,
        THNK_STATE = 0x248,
        THNK_STATE_FRAMES = 0x24c,
        THNK_RUPEE_HANDLE = 0x2bc,
        THNK_RUPEE_VALUE = 0x2c0,
        THNK_FLAG_CARRY_BONUS = 0x8000
    };

    s32 hitApplied = 0;
    s32 attackerHandle;
    s32 room;
    u8* attacker;
    s32 contact;

    attackerHandle = fn_801F82CC(GetActorPool(), actor, actor[ACTOR_HIT_FILTER], lbl_8053F4E4); // 32.0f max |dz|
    if (attackerHandle >= 0 && attackerHandle != *(s32*)(actor + ACTOR_HANDLE)) {
        attacker = (u8*)ActorPool_GetByHandle(GetActorPool(), attackerHandle);
        if (attacker != 0) {
            room = *(s32*)(actor + ACTOR_ROOM);
            if (*(u8*)((u32)GetAreaManager() + AREA_SIDE_VIEW_FLAGS + room) == 0 &&
                *(f32*)(actor + ACTOR_POS_Z) > lbl_8053F4E8 && fn_801CC8E4(attacker)) {
                contact = 0;
            } else if (!Thnk_CanBeHit(actor)) {
                contact = 1;
            } else {
                JGeometry::TVec3<f32> hitSource = *(JGeometry::TVec3<f32>*)(actor + ACTOR_POS);
                hitSource.sub(*(JGeometry::TVec3<f32>*)(attacker + ACTOR_VEL));
                contact = Actor_ApplyHit(actor, *(s32*)(attacker + ACTOR_DAMAGE), &hitSource, 0,
                                         *(s32*)(attacker + ACTOR_HIT_TYPE), -1);
                if ((u8)contact) {
                    hitApplied = 1;
                }
            }
            if ((u8)contact) {
                attacker[ACTOR_HIT_CONNECTED] = 1;
                if (*(s32*)(actor + THNK_STATE) == 0xc && *(s32*)(actor + THNK_STATE_FRAMES) >= 6 &&
                    !fn_801E1DE8(actor)) {
                    Thnk_SetState(actor, 0xd);
                } else if (Thnk_CanBeHit(actor) && (*(volatile u32*)(actor + THNK_FLAGS) & THNK_FLAG_HIT) == 0) {
                    *(u32*)(actor + THNK_FLAGS) |= THNK_FLAG_HIT;
                    Actor_PlaySound(actor, THNK_HIT_SOUND, 0);
                    sThnkHitCounter++;
                    if (sThnkHitCounter >= THNK_HIT_COUNTER_MOD) {
                        sThnkHitCounter = 0;
                    }
                    *(u32*)(actor + THNK_FLAGS) &= ~THNK_FLAG_TARGET_READY;
                    if ((*(u32*)(actor + THNK_FLAGS) & THNK_FLAG_INVULNERABLE) == 0 &&
                        *(s32*)(actor + THNK_RUPEE_HANDLE) >= 0) {
                        void* heldRupee;
                        Actor_PlaySound(actor, THNK_DROP_RUPEE_SOUND, 0);
                        heldRupee = ActorPool_GetByHandle(GetActorPool(), *(s32*)(actor + THNK_RUPEE_HANDLE));
                        if (heldRupee != 0) {
                            *(u16*)((u8*)heldRupee + ACTOR_STATE_94) = 0;
                            *(u8*)((u8*)heldRupee + ACTOR_HELD_FLAG) = 0;
                        }
                        *(s32*)(actor + THNK_RUPEE_HANDLE) = -1;
                        *(s32*)(actor + THNK_RUPEE_VALUE) = 0;
                        *(u32*)(actor + THNK_FLAGS) &= ~THNK_FLAG_CARRY_BONUS;
                    }
                }
            }
        }
    }
    return hitApplied;
}

#pragma opt_propagation off
// Tests the actor's hit box against each kind of player attack. A hit while vulnerable
// marks it as hit (sound, counter, drops anything it holds); then the hit is applied
// from the attacking player's position. Returns whether damage was applied.
extern "C" s32 Thnk_CheckPlayerHit(u8* this_) {
    f32 touchPos[3];
    JGeometry::TVec3<f32> offset;
    u8 box[0x10];
    JGeometry::TVec3<f32> sourcePos;
    s32 contact[2];
    s32 player;
    u8 hitA = 0;
    u8 hitB = 0;
    u8 hitTouch = 0;
    s32 result = 0;

    offset.x = lbl_8053F4D4;
    offset.y = lbl_8053F4D4;
    offset.z = lbl_8053F4D4;
    Actor_GetProjectedBox70(this_, box);
    player = FindPlayerArrowTouchingBox(box, *(s32*)(this_ + 4), contact);
    if (player >= 0) {
        hitA = Slk2_GetArrowVelocity(player, &offset);
    } else if ((player = fn_8023AA18(box, *(s32*)(this_ + 4), contact)) >= 0) {
        hitB = 1;
    } else if ((player = FindPlayerTouchingBox(box, *(s32*)(this_ + 4), contact)) >= 0) {
        hitTouch = Slk2_ResolveBoomerangHit(player, contact, touchPos, 0);
    } else if ((player = FindPlayerPcdmTouchingBox(box, *(s32*)(this_ + 4), contact)) >= 0) {
        result = Slk2_ConsumePcdmHit(player, 0, &offset);
    }
    if (hitA || hitTouch || (u8)result) {
        if (*(s32*)(this_ + 0x248) == 0xc && *(s32*)(this_ + 0x24c) >= 6 && !fn_801E1DE8(this_)) {
            Thnk_SetState(this_, 0xd);
        } else if (Thnk_CanBeHit(this_) && (*(volatile u32*)(this_ + 0x230) & 0x10000) == 0) {
            *(u32*)(this_ + 0x230) |= 0x10000;
            Actor_PlaySound(this_, 0x4003d, 0);
            sThnkHitCounter++;
            if (sThnkHitCounter >= 5) {
                sThnkHitCounter = 0;
            }
            *(u32*)(this_ + 0x230) &= ~0x100000;
            if ((*(u32*)(this_ + 0x230) & 0x80000) == 0 && *(s32*)(this_ + 0x2bc) >= 0) {
                void* held;
                Actor_PlaySound(this_, 0x5001a, 0);
                held = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x2bc));
                if (held != 0) {
                    *(u16*)((u8*)held + 0x94) = 0;
                    *(u8*)((u8*)held + 0x194) = 0;
                }
                *(s32*)(this_ + 0x2bc) = -1;
                *(s32*)(this_ + 0x2c0) = 0;
                *(u32*)(this_ + 0x230) &= ~0x8000;
            }
        }
    }
    result = 0;
    if (player >= 0) {
        s32 hitType;

        sourcePos = *(JGeometry::TVec3<f32>*)GetPlayerPosition(player);
        hitType = 0;
        if (hitB) {
            hitType = 4;
        } else if (hitTouch) {
            sourcePos.x = touchPos[0];
            sourcePos.y = touchPos[1];
            sourcePos.z = touchPos[2];
        } else {
            sourcePos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc) - offset);
            if (hitA) {
                hitType = 3;
            }
        }
        if (*(u32*)(this_ + 0x230) & 0x10000) {
            result = Actor_ApplyHit(this_, 0, &sourcePos, 0, hitType, player);
        }
    }
    return result;
}
#pragma opt_propagation reset
extern "C" u8 fn_801E1DB4(u8* this_);
extern "C" u8 fn_801D0DD4(u8* this_);
extern "C" const f32 lbl_8053F4D8;
extern "C" const f32 lbl_8053F4E0;
extern "C" const f32 lbl_8053F4EC;
extern "C" const f32 lbl_8053F4F0;
extern "C" const f32 lbl_8053F4F4;
extern "C" const f32 lbl_8053F4F8;
extern "C" const f32 lbl_8053F4FC;
extern "C" const f32 lbl_8053F500;
extern "C" const f32 lbl_8053F504;
extern "C" void fn_801E2D88(u8* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 0xe:
        *(f32*)(this_ + 0x60) = lbl_8053F4E0;
        *(f32*)(this_ + 0x64) = lbl_8053F4E0;
        *(f32*)(this_ + 0x68) = lbl_8053F4D8;
        *(f32*)(this_ + 0x6c) = lbl_8053F4D8;
        *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
        *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
        *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
        *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
        return;
    case 0xc:
        *(f32*)(this_ + 0x60) = lbl_8053F4EC;
        *(f32*)(this_ + 0x64) = lbl_8053F4EC;
        *(f32*)(this_ + 0x68) = lbl_8053F4D0;
        *(f32*)(this_ + 0x6c) = lbl_8053F4D0;
        *(f32*)(this_ + 0x70) = lbl_8053F4EC;
        *(f32*)(this_ + 0x74) = lbl_8053F4F0;
        *(f32*)(this_ + 0x78) = lbl_8053F4D0;
        *(f32*)(this_ + 0x7c) = lbl_8053F4D0;
        return;
    }
    if (fn_801E1DB4(this_)) {
        *(f32*)(this_ + 0x60) = lbl_8053F4F4;
        *(f32*)(this_ + 0x64) = lbl_8053F4F8;
        *(f32*)(this_ + 0x68) = lbl_8053F4FC;
        *(f32*)(this_ + 0x6c) = lbl_8053F500;
    } else {
        *(f32*)(this_ + 0x60) = lbl_8053F4EC;
        *(f32*)(this_ + 0x64) = lbl_8053F504;
        *(f32*)(this_ + 0x68) = lbl_8053F4D0;
        *(f32*)(this_ + 0x6c) = lbl_8053F500;
    }
    if (fn_801D0DD4(this_)) {
        *(f32*)(this_ + 0x64) += lbl_8053F500;
        *(f32*)(this_ + 0x6c) += lbl_8053F500;
    }
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
}

extern "C" void fn_801E2EE4(const Actor* this_) {
    JGeometry::TBox2<f32> rect(this_->field_0C.x - 8.0f, this_->field_0C.y - 8.0f,
                               8.0f + this_->field_0C.x, 8.0f + this_->field_0C.y);
    fn_802397B4(&rect, this_->field_04, this_->field_198);
}

#pragma opt_propagation off
extern "C" s32 fn_801E2F40(const Actor* this_) {
    BOOL result = FALSE;
    switch (getMapCellType((void*)&this_->field_0C, this_->field_04)) {
    case 3:
    case 13:
    case 14:
        result = TRUE;
        break;
    }
    return result;
}
#pragma opt_propagation reset
// MWCC generates the nine JAS pool constructors and destructor registrations from JASFakeMatchFSA.h.
void __sinit_tu_801E2540_cpp(void) {
}

