#ifndef GAME_TKTA_H
#define GAME_TKTA_H

#include "types.h"

enum {
    TKTA_GROUNDED = 0,
    TKTA_HOPPING = 1,
    TKTA_LARGE_VARIANT = 1,
    TKTA_WAIT_FOR_TILE_CHANGE = 2,
    TKTA_TILE_UNSET = 0xFFFF,
    TKTA_LANDING_EFFECT = 0x3CF
};

struct Tkta {
    u8 unk_0x00[0x4];
    void* mRoom;
    u8 unk_0x08[0x4];
    f32 mPos[3];
    u8 unk_0x18[0x24];
    f32 mVel[3];
    u8 unk_0x48[0x48];
    u32 mSpawnMode;
    u8 unk_0x94[0x1C];
    u32 mCollisionFlags;
    u8 unk_0xB4[0x54];
    s32 mHealth;
    u8 unk_0x10C[0x8C];
    u32 mActorHandle;
    u8 unk_0x19C[0x94];
    s32 mState;
    s32 mFlapTimer;
    s32 mHopTimer;
    s32 unk_0x23C;
    u8 unk_0x240[0x10];
    s32 mAnimationFrame;
    u16 mInitialTile;
    u8 unk_0x256[2];
    f32 mTargetVelocity[3];
};

#endif
