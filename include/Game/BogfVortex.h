#ifndef GAME_BOGF_VORTEX_H
#define GAME_BOGF_VORTEX_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

enum {
    BOGF_FLAG_VORTEX_ON = 0x4000, // in Bogf::mFlags

    BOGF_RUPEE_LOSS_INTERVAL = 40, // frames between the rupees a caught player loses
    BOGF_RUPEE_LOSS = 10,
    BOGF_RELEASE_COOLDOWN = 30, // frames before a released player can be caught again
    BOGF_HIT_COOLDOWN = 120,    // the same, when the release hurt or knocked them away
    BOGF_HIT_ACTION_THROWN = 23,
    BOGF_HIT_ACTION_DROPPED = 25,
};

// What the vortex does to one player.
struct BogfCaughtPlayer {
    /* 0x00 */ u8 mCaught;
    /* 0x04 */ s32 mCooldown;
    /* 0x08 */ s32 mCaughtFrames;
    /* 0x0C */ s32 mSpinFrame; // animation frame to show; with the next two, what fn_8021BCBC steps
    /* 0x10 */ u32 mSpinIndex;
    /* 0x14 */ s32 mSpinTick;
};

// What the vortex does to one bomb.
struct BogfCaughtBomb {
    /* 0x00 */ s32 mActorId;
    /* 0x04 */ u8 mCaught;
    /* 0x05 */ u8 mThrown;
    /* 0x08 */ JGeometry::TVec3<f32> mVelocity;
};

// The boss 'BOGF', as far as its vortex is concerned.
struct Bogf {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ JGeometry::TVec3<f32> mPrevPos;
    /* 0x024 */ u8 pad024[0x114 - 0x24];
    /* 0x114 */ s32 mDamage;
    /* 0x118 */ u8 pad118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 pad234[0x2a8 - 0x234];
    /* 0x2A8 */ BogfCaughtPlayer mPlayers[4];
    /* 0x308 */ BogfCaughtBomb mBombs[16];
    /* 0x448 */ u8 pad448[0x464 - 0x448];
    /* 0x464 */ u8 mVortex[0x14]; // starts the block fn_801EB00C reads, which the next two belong to
    /* 0x478 */ f32 mVortexTop;
    /* 0x47C */ f32 mVortexRadius;
};

#endif
