#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
#include "Game/SSTN.h"

class Actor;

inline bool isGbaRoom(s32 room) {
    return room >= 8;
}


extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, s32 a, s32 b, f32 sx, f32 sy);
extern "C" char lbl_8046CAB8[];
extern "C" char lbl_804A8750[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void* GetActorPool(Actor*);
extern "C" void* Actor_CreateByID(void*, u32, s32, Vec*, s32, s32, s32);
extern "C" u16 getMapCellType(Vec*);
extern "C" void* SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_PlaySound(Actor*, u32, s32);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" s32 FindPlayerInBox(void* a, void* b, f32 c, s32 d);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" u8 fn_801F305C(void* this_);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, void* out, s32 a);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* this_, u32 a);
extern "C" Actor* fn_802B61C8(Actor* this_, s16 n) {
    if (this_ != nullptr) {
        *(void**)this_ = lbl_804A8750;
        __dt__5ActorFv(this_, 0);
        if (n > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

#pragma optimization_level 3
extern "C" void fn_802B6228(char* p) {
    s32 room = *(s32*)(p + 4);
    if (room >= 8) {
        JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
        pos.z = 0.0f;
        Actor_CreateByID(((void* (*)(Actor*, s32))GetActorPool)((Actor*)p, room), 0x4b4d5249, *(s32*)(p + 4), &pos, 0, -1, -1);
    } else if (*(f32*)(p + 0x14) < 0.0f && getMapCellType((Vec*)(p + 0xc)) == 0xd) {
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 1.0f, 0x3d0, 0, 1, 0, 0, 1);
    } else {
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 1.0f, 0x8c, 1, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, 1.0f, 0x8d, 1, 0, 0, 0, 1);
    }
    Actor_PlaySound((Actor*)p, 0x30003, 0);
    *(u8*)(p + 0x11c) = 0;
}
extern "C" void fn_802B6358(void* this_) {
    Actor_DrawSprite(this_, lbl_8046CAB8, 0x29, 0, 0, 1.0f, 1.0f);
}

// MWCC emits deferred functions in reverse definition order.
#pragma defer_codegen on
extern "C" void fn_802B67F8(char* p) {
    SSTNWork* actor = (SSTNWork*)p;
    actor->mPlayerBox.set(-40.0f, -40.0f, 40.0f, 40.0f);
    ((JGeometry::TBox2f*)(p + 0x80))->set(-2.0f, -2.0f, 2.0f, 2.0f);
    actor->mTargetVelocity.zero();
    actor->mMaxSteeringStep = 0.75f;
    actor->mState = SSTNWork::WaitingForPlayer;
}

#pragma opt_common_subs on
// Retreat from a nearby player, pause, then leap toward that player until impact.
extern "C" void fn_802B6394(SSTNWork* actor) {
    switch (actor->mState) {
    case SSTNWork::WaitingForPlayer: {
        JGeometry::TBox2f box;
        JGeometry::TVec3f playerPos;
        box.set(actor->mPlayerBox);
        box.addPos(actor->mPos.x, actor->mPos.y);
        actor->mTargetPlayer = FindPlayerInBox(&box, (void*)actor->mRoom, 0.0f, 0);
        if (actor->mTargetPlayer >= 0) {
            actor->mTargetVelocity.z = 0.0f;
            actor->mTargetVelocity.y = 0.0f;
            actor->mTargetVelocity.x = 0.0f;
            playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(actor->mTargetPlayer);
            if (__fabsf(playerPos.x - actor->mPos.x) > __fabsf(playerPos.y - actor->mPos.y)) {
                if (playerPos.x < actor->mPos.x) {
                    actor->mTargetVelocity.x = 2.0f;
                } else {
                    actor->mTargetVelocity.x = -2.0f;
                }
            } else {
                if (playerPos.y < actor->mPos.y) {
                    actor->mTargetVelocity.y = 2.0f;
                } else {
                    actor->mTargetVelocity.y = -2.0f;
                }
            }
            actor->mVel.z = 0.0f;
            actor->mVel.y = 0.0f;
            actor->mVel.x = 0.0f;
            actor->mVel.z = 4.0f;
            actor->mState = SSTNWork::Retreating;
        }
        break;
    }
    case SSTNWork::Retreating: {
        ApproachClamped(&actor->mVel.x, actor->mTargetVelocity.x, 0.3f, 1.0f);
        ApproachClamped(&actor->mVel.y, actor->mTargetVelocity.y, 0.3f, 1.0f);
        f32 zero = 0.0f;
        actor->mPos += actor->mVel;
        if (actor->mPos.z > zero) {
            actor->mVel.z -= 0.3f;
        } else if (actor->mPos.z <= zero) {
            actor->mPos.z = zero;
            actor->mPauseTimer = SSTNWork::PauseFrames;
            actor->mState = SSTNWork::Pausing;
        }
        break;
    }
    case SSTNWork::Pausing: {
        actor->mPauseTimer -= 1;
        if (actor->mPauseTimer == 0) {
            actor->mState = SSTNWork::Pursuing;
            actor->mPursuitSpeed = 4.0f;
            actor->mVel.z = 0.0f;
            actor->mVel.y = 0.0f;
            actor->mVel.x = 0.0f;
            actor->mVel.z = 2.0f;
            actor->mPlayerBox.i.x = -8.0f;
            actor->mPlayerBox.i.y = -8.0f;
            actor->mPlayerBox.f.x = 8.0f;
            actor->mPlayerBox.f.y = 8.0f;
        }
        break;
    }
    case SSTNWork::Pursuing: {
        f32 directionStorage[2];
        JGeometry::TVec2<f32>& direction = *(JGeometry::TVec2<f32>*)directionStorage;
        direction.set(*(JGeometry::TVec2<f32>*)GetPlayerPosition(actor->mTargetPlayer));
        f32 deltaY = direction.y - actor->mPos.y;
        f32 deltaX = direction.x - actor->mPos.x;
        direction.x = deltaX;
        direction.y = deltaY;
        JGeometry::TVec2<f32> unitDirection(direction);
        unitDirection.normalize();
        f32 unitX = unitDirection.x, unitY = unitDirection.y;
        actor->mTargetVelocity.x = unitX * actor->mPursuitSpeed;
        actor->mTargetVelocity.y = unitY * actor->mPursuitSpeed;
        ApproachClamped(&actor->mVel.x, actor->mTargetVelocity.x, 0.3f, actor->mMaxSteeringStep);
        ApproachClamped(&actor->mVel.y, actor->mTargetVelocity.y, 0.3f, actor->mMaxSteeringStep);
        ApproachClamped(&actor->mMaxSteeringStep, 1.0f, 0.1f, 0.1f);
        actor->mVel.z -= 0.1f;
        actor->mPos += actor->mVel;
        JGeometry::TVec3f positionBeforeCollision;
        positionBeforeCollision = actor->mPos;
        if (fn_801F3D94(actor, 1) != 0 || fn_801F305C(actor)) {
            ((ItemBase*)actor)->v07();
        } else if (Actor_ResolveTerrainCollision(actor, 0, 0)) {
            actor->mPos = positionBeforeCollision;
            ((ItemBase*)actor)->v07();
        } else if (actor->mPos.z < 0.0f) {
            ((ItemBase*)actor)->v07();
        } else if (Actor_HitOverlappingPlayers(actor, actor->mHitType, -1, 4) || fn_801F2B20(actor, 0)) {
            ((ItemBase*)actor)->v07();
        }
        break;
    }
    }
}
#pragma opt_common_subs reset
#pragma defer_codegen reset

#include "JSystem/JAudio/JASFakeMatchFSA.h"
