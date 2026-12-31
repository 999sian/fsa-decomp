#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JMath/JMath.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Peac.h"
#undef GAME_ACTOR_USE_SDK_VEC

struct PopoGame {
    u8 pad[GAME_RNG_SEED];
    JMARandFast rnd;
};
extern PopoGame* gGameContext;

extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, s32 a, s32 b, f32 sx, f32 sy);
extern const char lbl_80465B68[];
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_8049F3B0[];
extern "C" void* fn_80143874(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049F3B0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_801438D4(u8* this_) {
    Actor_DrawSprite(this_, lbl_80465B68, *(s32*)(this_ + 0x240) + 0x1a, 0, 0, 1.0f, 1.0f);
}

extern "C" s32 fn_801F3D94(void*, s32);
extern "C" u8 fn_801F305C(void*);
extern "C" u8 Actor_ResolveTerrainCollision(void*, void*, u8);
extern "C" u8 Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 Player_IsGrabbed(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" u8 Actor_SweepTerrainCollision(void*, s32, void*, void*, void*, f32*, f32*, s32);
// Advance PEAC's patrol and chase states and animate its walk cycle.
extern "C" void fn_80143914(u8* actorBytes) {
    Peac* enemy = (Peac*)actorBytes;
    if (fn_801F3D94(enemy, 1) != 0 || fn_801F305C(enemy)) {
        Actor_ResolveTerrainCollision(enemy, 0, 0);
        enemy->mTimers[Peac::HOLD_TIMER] = 0;
        if (enemy->mState != Peac::WAITING) {
            enemy->mTimers[Peac::STATE_TIMER] = 10;
            enemy->mState = Peac::WAITING;
        }
        return;
    }
    u8* timerBase = (u8*)enemy;
    for (int i = 0; i < Peac::TIMER_COUNT; i++) {
        if (((Peac*)timerBase)->mTimers[Peac::ANIMATION_TIMER] > 0) --((Peac*)timerBase)->mTimers[Peac::ANIMATION_TIMER];
        timerBase += sizeof(s32);
    }
    if (enemy->mTimers[Peac::HOLD_TIMER] != 0) return;
    *(JGeometry::TVec3f*)&enemy->mPos += *(JGeometry::TVec3f*)&enemy->mVel;
    Actor_HitOverlappingPlayers(enemy, -100, -1, 1);
    u8 hitTerrain = Actor_ResolveTerrainCollision(enemy, 0, 0);
    switch (enemy->mState) {
    case Peac::WAITING:
        enemy->mTimers[Peac::ANIMATION_TIMER] = 2;
        ((JGeometry::TVec3f*)&enemy->mVel)->scale(0.0f);
        if (enemy->mTimers[Peac::STATE_TIMER] == 0) {
            ++enemy->field_98;
            enemy->field_98 &= 1;
            switch (enemy->field_98) {
            case Peac::RIGHT: enemy->mVel.x = 1.0f; break;
            case Peac::LEFT: enemy->mVel.x = -1.0f; break;
            }
            PopoGame* game = gGameContext;
            enemy->mTimers[Peac::STATE_TIMER] = 20 + (s32)(100.0f * game->rnd.get_ufloat_1());
            enemy->mState = Peac::PATROLLING;
        }
        break;
    case Peac::PATROLLING:
        if (hitTerrain || enemy->mTimers[Peac::STATE_TIMER] == 0) {
            PopoGame* game = gGameContext;
            enemy->mTimers[Peac::STATE_TIMER] = 20 + (s32)(50.0f * game->rnd.get_ufloat_1());
            enemy->mState = Peac::WAITING;
        }
        s32 enemyRoom;
        for (s32 i = 0; i < 4; i++) {
            if (!Player_IsEnabled(i)) continue;
            enemyRoom = (s32)enemy->mRoom;
            if (enemyRoom != GetPlayerRoom(i)) continue;
            if (Players_GetField_0x454(i)) continue;
            if (Player_IsGrabbed(i)) continue;
            if (!((f32)__fabs(GetPlayerPosition(i)->x - enemy->mPos.x) < 200.0f)) continue;
            if (!((f32)__fabs(GetPlayerPosition(i)->y - enemy->mPos.y) < 40.0f)) continue;
            f32 collisionPosition[3], collisionNormal[3];
            if (!Actor_SweepTerrainCollision(actorBytes, (s32)enemy->mRoom, actorBytes + 0xc, GetPlayerPosition(i), actorBytes + 0x80, collisionPosition, collisionNormal, 0)) {
                enemy->mTimers[Peac::ANIMATION_TIMER] = 0;
                enemy->mVel.x = 2.0f;
                if (GetPlayerPosition(i)->x < enemy->mPos.x) enemy->mVel.x = -2.0f;
                PopoGame* game = gGameContext;
                enemy->mTimers[Peac::STATE_TIMER] = 50 + (s32)(100.0f * game->rnd.get_ufloat_1());
                enemy->mState = Peac::CHASING;
                break;
            }
        }
        break;
    case Peac::CHASING:
        if (hitTerrain || enemy->mTimers[Peac::STATE_TIMER] == 0) {
            PopoGame* game = gGameContext;
            enemy->mTimers[Peac::STATE_TIMER] = (s32)(50.0f * game->rnd.get_ufloat_1());
            enemy->mState = Peac::WAITING;
        }
        break;
    }
    if (enemy->mTimers[Peac::ANIMATION_TIMER] <= 0) {
        enemy->mTimers[Peac::ANIMATION_TIMER] = 8;
        if (enemy->mState == Peac::CHASING) enemy->mTimers[Peac::ANIMATION_TIMER] = 2;
        ++enemy->mAnimationFrame;
        enemy->mAnimationFrame &= 1;
    }
}

extern "C" void fn_80143DD8(u8* this_) {
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    *(f32*)(this_ + 0x80) = -8.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 8.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(s32*)(this_ + 0x98) = 0;
    PopoGame* g = gGameContext;
    s32 r = (s32)(2.0f * g->rnd.get_ufloat_1());
    switch (r) {
    case 0:
        *(f32*)(this_ + 0x3c) = 1.0f;
        break;
    case 1:
        *(f32*)(this_ + 0x3c) = -1.0f;
        *(s32*)(this_ + 0x98) = 1;
        break;
    }
    *(s32*)(this_ + 0x234) = 0;
    PopoGame* g2 = gGameContext;
    *(s32*)(this_ + 0x238) = (s32)(50.0f * g2->rnd.get_ufloat_1());
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0x230) = 0;
}

// MWCC initializes the shared JAudio memory pools once and registers their destructors.
void __sinit_PEAC_80143874_cpp(void) {}

