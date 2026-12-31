#include "Game/Actor.h"
#define Vec SDKVec
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/FourPlayerPlatform.h"
#include "Game/ItemBase.h"
#undef Vec


extern "C" u8 Players_TryHoldAll();
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void SetPlayerPoseAtPosition(s32, const JGeometry::TVec3f&, s32, s32, s32, s32, s32);
extern "C" void PlayPlayerSoundByIndex(s32, u32);
extern "C" u8 Players_SetAllHoldMode(s32);
extern "C" const f32 sPlatformPoseYOffset;
extern "C" const s32 sPlatformPoseDurations[];
extern "C" char lbl_804AE5C8[];
extern "C" char lbl_804750AC[];
extern "C" const f32 lbl_80475060[];
extern "C" const f32 sPlatformZero;
extern "C" f32 lbl_80542E90;
extern "C" f32 lbl_80542E94;
extern "C" f32 lbl_80542E98;
extern "C" f32 lbl_80542E9C;
extern "C" void Actor_DrawSprite(Actor* a, const char* tbl, s32 idx, void* rec, s32 p5, f32 sx, f32 sy);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80373BD8(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AE5C8;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void FourPlayerPlatform_UpdatePlayerPoses(Actor* actor) {
    // Lift all four players, then advance their poses together on the platform timer.
    FourPlayerPlatform* platform = (FourPlayerPlatform*)actor;
    s32 player;
    s32 effectState = platform->effectState;
    if (effectState < 0) return;
    if (effectState < 4) {
        if (!Players_TryHoldAll()) return;
        platform->effectState = 4;
        platform->holdTimer = 50;
        platform->effectTimer = 0;
        for (player = 0; player < 4; player++) {
            JGeometry::TVec3f position = *GetPlayerPosition(player);
            SetPlayerPoseAtPosition(player, position + JGeometry::TVec3f(sPlatformZero, sPlatformPoseYOffset, sPlatformZero), FourPlayerPlatform::StartPose, 0xff, -128, -128, 1);
        }
        return;
    }
    if (platform->effectTimer == 0 && platform->holdTimer > 30) {
        for (player = 0; player < 4; player++) {
            JGeometry::TVec3f position = *GetPlayerPosition(player);
            SetPlayerPoseAtPosition(player, position, FourPlayerPlatform::StartPose, 0xff, -128, -128, 1);
        }
        return;
    }
    if (platform->effectTimer < FourPlayerPlatform::LastPoseIndex) {
        if (platform->holdTimer == 0) {
            platform->effectTimer += 1;
            platform->holdTimer = sPlatformPoseDurations[platform->effectTimer];
            for (player = 0; player < 4; player++) {
                JGeometry::TVec3f position = *GetPlayerPosition(player);
                SetPlayerPoseAtPosition(player, position, platform->effectTimer + FourPlayerPlatform::PoseBase, 0xff, -128, -128, 1);
                if (platform->effectTimer == 1) PlayPlayerSoundByIndex(player, 0x10001);
            }
            if (platform->effectTimer == FourPlayerPlatform::LastPoseIndex) platform->holdTimer = 25;
        }
    } else {
        if (platform->holdTimer == 0 && Players_SetAllHoldMode(0)) {
            platform->effectState = -1;
            actor->v10(0xff, 1);
        }
    }
}

extern "C" void fn_80373EC8(Actor* p) {
    JGeometry::TVec3f saved = *(JGeometry::TVec3f*)((u8*)p + 0xc);
    f32 angle = *(f32*)((u8*)p + 0x244);
    f32 rem = angle - 10.0f * (f32)(s32)(angle / 10.0f);
    s32 idx;
    if (rem < 1.0f) {
        idx = 0;
    } else if (rem < 3.0f) {
        idx = 1;
    } else if (rem < 6.0f) {
        idx = 2;
    } else {
        idx = 3;
    }
    p->field_0C.y -= angle;
    p->field_0C.y += lbl_80475060[idx];
    Actor_DrawSprite(p, lbl_804750AC, *(s32*)((u8*)p + 0x23c) + 0x469, 0, -1, 1.0f, 1.0f);
    if (idx == 0) {
        *(JGeometry::TVec3f*)((u8*)p + 0xc) = saved;
    } else {
        *(JGeometry::TVec3f*)((u8*)p + 0xc) = saved - JGeometry::TVec3f(0.0f, *(f32*)((u8*)p + 0x244), 0.0f);
        Actor_DrawSprite(p, lbl_804750AC, idx + 0x469, 0, -1, 1.0f, 1.0f);
        *(JGeometry::TVec3f*)((u8*)p + 0xc) = saved;
    }
}

extern "C" void FourPlayerPlatform_UpdatePlayerPoses(Actor*);
extern "C" s32 fn_80239470(void*, s32, s32);
extern "C" s32 fn_80238A68(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void Player_AddDisplacement(s32, void*);
extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" u8 Players_TryHoldAll();
extern "C" void SetPlayerPoseAtPosition(s32, const JGeometry::TVec3f&, s32, s32, s32, s32, s32);
// Updates platform height, player contact, and the effects triggered at the top.
extern "C" void fn_80374074(Actor* actor) {
    FourPlayerPlatform* platform = (FourPlayerPlatform*)actor;
    f32 previousHeight = platform->riseHeight;
    f32 period = 10.0f;
    f32 stepHeight = previousHeight - period * (f32)(s32)(previousHeight / period);
    actor->mVel.x = 0.0f;
    actor->mVel.y = 0.0f;
    actor->mVel.z = 0.0f;
    if (platform->holdTimer > 0) --platform->holdTimer;
    FourPlayerPlatform_UpdatePlayerPoses(actor);
    JGeometry::TBox2f contactBox = *(JGeometry::TBox2f*)((u8*)actor + 0x60);
    JGeometry::TVec3f playerPosition;
    contactBox.addPos(*(JGeometry::TVec2f*)((u8*)actor + 0xc));
    s32 contactPlayer;
    s32 groupSize = 0;
    contactPlayer = fn_80239470(&contactBox, actor->mRoom, *(s32*)((u8*)actor + 0x198));
    if (contactPlayer >= 0) groupSize = fn_80238A68(*(s32*)((u8*)actor + 0x198));
    if (groupSize >= 4) {
        f32 dx = actor->mPos.x - GetPlayerPosition(contactPlayer)->x;
        if (__fabsf(dx) >= 2.0f) {
            JGeometry::TVec3f centerOffset(dx, 0.0f, 0.0f);
            Player_AddDisplacement(contactPlayer, &centerOffset);
        }
        Players_RegisterArea(&contactBox, actor->mRoom, *(s32*)((u8*)actor + 0x198));
        if (platform->riseHeight >= 36.0f) {
            platform->riseHeight += 0.5f;
            if (platform->riseHeight >= 40.0f) {
                platform->riseHeight = 40.0f;
                if (platform->reachedTop == 0) {
                    platform->holdAtTop = 1;
                    Actor_PlaySound(actor, 0x3004b, 0);
                    actor->mPos.y = actor->field_24.y + platform->riseHeight;
                    platform->reachedTop = 1;
                    if (Players_TryHoldAll()) {
                        platform->holdTimer = 50;
                        platform->effectState = 4;
                        platform->effectTimer = 0;
                        for (s32 player = 0; player < 4; ++player) {
                            playerPosition = *GetPlayerPosition(player);
                            SetPlayerPoseAtPosition(player, playerPosition + JGeometry::TVec3f(0.0f, 7.0f, 0.0f), 0x2e2, 0xff, -0x80, -0x80, 1);
                        }
                    } else platform->effectState = 0;
                }
            }
        } else {
            if (platform->riseHeight <= 0.0f) {
                *(JGeometry::TVec3f*)platform->effectOrigin = *(JGeometry::TVec3f*)((u8*)actor + 0xc);
                platform->effectOrigin[1] += 16.0f;
            }
            if (stepHeight < 2.0f) {
                platform->riseHeight += 0.03f;
                if (stepHeight >= 1.97f) Actor_PlaySound(actor, 0x5007a, 0);
            } else platform->riseHeight += 0.5f;
        }
    } else {
        if (platform->holdAtTop && platform->holdTimer > 0) {
            platform->riseHeight = 40.0f;
        } else {
            platform->riseHeight -= 1.25f;
            if (platform->riseHeight < 0.0f) platform->riseHeight = 0.0f;
            else Actor_PlaySound(actor, 0x5007b, 0);
        }
    }
    f32 delta = platform->riseHeight - previousHeight;
    actor->mVel.x = 0.0f;
    actor->mVel.y = delta;
    actor->mVel.z = 0.0f;
    actor->mPos.y = actor->field_24.y + platform->riseHeight;
    f32 height = platform->riseHeight;
    if (height < 10.0f) platform->spriteFrame = 0;
    else if (height < 20.0f) platform->spriteFrame = 4;
    else if (height < 30.0f) platform->spriteFrame = 5;
    else if (height < 40.0f) platform->spriteFrame = 6;
    else platform->spriteFrame = 7;
}

extern "C" const f32 lbl_80542ED0;
extern "C" const f32 lbl_80542ED4;
extern "C" const f32 sPlatformZero;
#pragma opt_strength_reduction off
extern "C" void fn_803744C4(ItemBase* this_) {
    u8* p = (u8*)this_;
    *(f32*)(p + 0x60) = lbl_80542ED0;
    *(f32*)(p + 0x64) = lbl_80542ED0;
    *(f32*)(p + 0x68) = lbl_80542ED4;
    *(f32*)(p + 0x6c) = lbl_80542ED4;
    *(f32*)(p + 0x80) = sPlatformZero;
    *(f32*)(p + 0x84) = sPlatformZero;
    *(f32*)(p + 0x88) = sPlatformZero;
    *(f32*)(p + 0x8c) = sPlatformZero;
    *(s32*)(p + 0x108) = 0;
    *(s32*)(p + 0x23c) = 0;
    p[0x240] = p[0x254] = this_->v11();
    *(f32*)(p + 0x244) = sPlatformZero;
    *(f32*)(p + 0x3c) = sPlatformZero;
    *(f32*)(p + 0x40) = sPlatformZero;
    *(f32*)(p + 0x44) = sPlatformZero;
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = -1;
    *(s32*)(p + 0x250) = 0;
}
#pragma opt_strength_reduction reset


