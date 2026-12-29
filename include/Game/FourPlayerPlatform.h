#ifndef GAME_FOUR_PLAYER_PLATFORM_H
#define GAME_FOUR_PLAYER_PLATFORM_H

#include "Game/Actor.h"

// Actor that rises while four players share its platform.
struct FourPlayerPlatform {
    Actor actor;
    f32 effectOrigin[3];
    s32 spriteFrame;
    u8 holdAtTop;
    u8 unk_241[3];
    f32 riseHeight;
    s32 holdTimer;
    s32 effectState;
    s32 effectTimer; // Index into sPlatformPoseDurations during the pose sequence.
    enum {
        StartPose = 0x2E2,
        PoseBase = 0xDB,
        LastPoseIndex = 13
    };
    u8 reachedTop;
};

#endif
