// TU 0x8033F448-0x8033F9A0.
#include "Game/RegionalOffsets.h"
#include "types.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

extern void* lbl_804AC388[];
extern "C" void* fn_8033F448(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AC388;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8033F4A8(void) {}

struct Vec3 {
    f32 x, y, z;
};
struct Vec2 {
    f32 x, y;
};
struct Box {
    f32 x0, y0, x1, y1;
};

extern "C" u8* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(void* mgr, s32 a, s32 b);
extern "C" void GameContext_RequestStateChange(void* game, s32 id, s32 arg);
extern "C" s32 fn_80237810(s32 player);
extern "C" void fn_8023764C(s32 player, s32 v);
extern "C" void SetPlayerFormation(s32 player, s32 a, s32 b);
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" u8 Players_GetField_0x454(s32 player);
extern "C" u8 fn_8022F478(s32 player);
extern "C" u8 fn_80236D14(s32 player);
extern "C" Vec3* GetPlayerPosition(s32 player);
extern "C" void HitPlayerGroup(s32 player, s32 a, Vec2* pos, s32 b);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 flag);
extern "C" void SpawnParticleEffect(u32 owner, Vec3* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" u8 IsPlayerLinked(s32 player);
extern "C" u8 fn_80236A18(s32 player);
extern void* gGameContext;
extern u8 gGameSharedState[];

#pragma opt_propagation off
// Damage vulnerable players every 300 frames and handle a pending area transition on the next update.
extern "C" void PeriodicDamage_Update(u8* actor) {
    enum { damageTimer = 0x230, transitionPending = 0x23c, damageInterval = 300 };
    u8 anyHit = 0;
    s32 player;
    if (actor[transitionPending] == 1) {
        AreaManager_SetDestination(GetAreaManager(), *(s32*)(actor + 0x234), *(s32*)(actor + 0x238));
        GameContext_RequestStateChange(gGameContext, 0x10, 1);
        for (player = 0; player < 4; player++) {
            fn_8023764C(player, fn_80237810(player) - 4);
            SetPlayerFormation(player, 0, 1);
        }
        actor[0x11c] = 0;
        return;
    }
    if (*(s32*)(actor + damageTimer) <= 0) {
        for (player = 0; player < 4; player++) {
            if (Player_IsEnabled(player) && GetPlayerRoom(player) < 8 && !Players_GetField_0x454(player) && !fn_8022F478(player) &&
                !fn_80236D14(player)) {
                Vec3* playerPos = GetPlayerPosition(player);
                Vec2 hitOrigin;
                hitOrigin.x = playerPos->x;
                hitOrigin.y = playerPos->y;
                hitOrigin.x += 0.1f;
                hitOrigin.y = hitOrigin.y - 0.1f;
                HitPlayerGroup(player, 1, &hitOrigin, 1);
                gGameSharedState[SHARED_FLAG_OFFSET(0x239)] |= (u8)(1 << player);
                anyHit = 1;
            }
        }
        *(s32*)(actor + damageTimer) = damageInterval;
    }
    if (anyHit) {
        Box bounds = *(Box*)(GetAreaManager() + 0xcc);
        f32 x = 0.5f * (bounds.x0 - bounds.x1) + bounds.x1;
        f32 y = 0.5f * (bounds.y0 - bounds.y1) + bounds.y1;
        Actor_PlaySound(actor, 0x30036, 0);
        Vec3 effectPos;
        effectPos.x = x;
        effectPos.y = y;
        effectPos.z = 0.0f;
        SpawnParticleEffect(*(u32*)(actor + 4), &effectPos, 0x1bc, 2, 2, 0, 0, 1, 1.0f);
    }
    for (player = 0; player < 4; player++) {
        if (!IsPlayerLinked(player) && fn_80236A18(player) && Player_IsEnabled(player)) {
            actor[transitionPending] = 1;
        }
    }
    (*(s32*)(actor + damageTimer))--;
}
#pragma opt_propagation reset
extern "C" void fn_8033F748(u8* this_) {
    *(s32*)(this_ + 0x230) = 300;
    *(u32*)(this_ + 0x234) = (*(u32*)(this_ + 0x90) >> 4) & 0xf;
    *(u32*)(this_ + 0x238) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(s32*)(this_ + 0x114) = 1;
    this_[0x23c] = 0;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

static u8 lbl_80509F64[0x94];
