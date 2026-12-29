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

enum BogfState {
    BOGF_STATE_IDLE = 0,
    BOGF_STATE_INTRO_DESCEND = 1,
    BOGF_STATE_INTRO_WAIT = 2,
    BOGF_STATE_INTRO_ROAR = 3,
    BOGF_STATE_PHASE1_PAUSE = 4,
    BOGF_STATE_PHASE1_CHASE = 5,
    BOGF_STATE_PHASE2_ASCEND = 6,
    BOGF_STATE_PHASE2_WAIT_AIR = 7,
    BOGF_STATE_PHASE2_DESCEND = 8,
    BOGF_STATE_PHASE2_LAND = 9,
    BOGF_STATE_PHASE2_ROAM = 10,
    BOGF_STATE_STUNNED = 11,
    BOGF_STATE_ORBS_CHASE = 12,
    BOGF_STATE_ORBS_AIM = 13,
    BOGF_STATE_ORBS_RECOVER = 14,
    BOGF_STATE_GBA_ORBS_AIM = 15,
    BOGF_STATE_GBA_ORBS_RECOVER = 16,
    BOGF_STATE_CHARGE_PREPARE = 17,
    BOGF_STATE_CHARGE_RECOIL = 18,
    BOGF_STATE_CHARGE_DASH = 19,
    BOGF_STATE_CHARGE_RECOVER = 20,
    BOGF_STATE_EXIT_MOVE_TO_EDGE = 21,
    BOGF_STATE_EXIT_MOVE_OUT = 22,
    BOGF_STATE_ROOM_WARP = 23,
    BOGF_STATE_DEFEATED_START = 24,
    BOGF_STATE_DEFEATED_WAIT = 25,
    BOGF_STATE_DEFEATED_END = 26
};

// The boss 'BOGF' (Vaati/Gufuu).
struct Bogf {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ JGeometry::TVec3<f32> mPrevPos;
    /* 0x024 */ u8 pad024[0x3c - 0x24];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 pad048[0x114 - 0x48];
    /* 0x114 */ s32 mDamage;
    /* 0x118 */ u8 pad118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 pad234[0x248 - 0x234];
    /* 0x248 */ s32 mState;           // BogfState
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 mStateDuration;
    /* 0x254 */ f32 mMoveSpeed;
    /* 0x258 */ f32 mTargetSpeed;
    /* 0x25C */ u8 pad25C[0x2a8 - 0x25c];
    /* 0x2A8 */ BogfCaughtPlayer mPlayers[4];
    /* 0x308 */ BogfCaughtBomb mBombs[16];
    /* 0x448 */ u8 pad448[0x464 - 0x448];
    /* 0x464 */ u8 mVortex[0x14]; // starts the block fn_801EB00C reads, which the next two belong to
    /* 0x478 */ f32 mVortexTop;
    /* 0x47C */ f32 mVortexRadius;
    /* 0x480 */ u8 pad480[0x5b0 - 0x480];
    /* 0x5B0 */ s32 mTargetPlayer;    // player index to chase, or -1 to move toward mWanderTarget
    /* 0x5B4 */ s32 field_5B4;
    /* 0x5B8 */ s32 field_5B8;
    /* 0x5BC */ JGeometry::TVec2<f32> mWanderTarget;
    /* 0x5C4 */ JGeometry::TVec2<f32> mChargeTarget;
    /* 0x5CC */ u8 field_5CC[5];
    /* 0x5D1 */ u8 mKnockbackActive;
    /* 0x5D2 */ s16 mKnockbackAngle;
    /* 0x5D4 */ s16 mHoverPhase;
    /* 0x5D6 */ u8 pad5D6[0x5ec - 0x5d6];
    /* 0x5EC */ JGeometry::TVec2<f32> mExitEntryPos;
    /* 0x5F4 */ JGeometry::TVec2<f32> mExitTopPos;
};

#endif
