#ifndef GAME_SLK2_H
#define GAME_SLK2_H

#include "types.h"

// Shadow Link ('SLK2').

// Slk2::mState, as far as the combat code uses it.
enum Slk2State {
    SLK2_STATE_0F = 0xf,              // one of the two states he falls back to without a target
    SLK2_STATE_11 = 0x11,             // the other one
    SLK2_STATE_EVADE_HOP = 0x1c,      // hops along mMoveAngle
    SLK2_STATE_CLOSE_IN = 0x22,       // runs at the target until it is in attack range
    SLK2_STATE_ATTACK_23 = 0x23,      // close-range attacks (SLK2_CAN_CLOSE_IN), picked 60/40
    SLK2_STATE_ATTACK_24 = 0x24,
    SLK2_STATE_SPIN_ATTACK = 0x25,    // attack loop on the spot, 5 animation cycles
    SLK2_STATE_MOVING_SPIN = 0x26     // the same loop for 20 cycles while homing in on the target
};

// Slk2::mAbilities
enum Slk2Ability {
    SLK2_CAN_CLOSE_IN = 0x8,
    SLK2_CAN_SPIN = 0x10,
    SLK2_CAN_MOVING_SPIN = 0x20,
    SLK2_NO_EVADE = 0x40
};

// Directions taken by Actor_IsBlockedInDirection.
enum Slk2Direction {
    SLK2_DIR_RIGHT = 0,
    SLK2_DIR_LEFT = 1
};

// Binary angles: 0x10000 is a full turn.
enum Slk2Angle {
    SLK2_ANGLE_RIGHT = 0x4000,
    SLK2_ANGLE_LEFT = -0x4000,
    SLK2_ANGLE_HALF_TURN = 0x8000
};

struct Slk2 {
    /* 0x000 */ u8 unk_000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ f32 mPrevPos[3];
    /* 0x024 */ u8 unk_024[0x60 - 0x24];
    /* 0x060 */ f32 mBounds[3][4];
    /* 0x090 */ u8 unk_090[8];
    /* 0x098 */ s32 mDirection;           // Slk2Direction in side-view rooms
    /* 0x09C */ u8 unk_09C[0x1AC - 0x9C];
    /* 0x1AC */ f32 mPlayerPos[4][3];
    /* 0x1DC */ u8 unk_1DC[0x230 - 0x1DC];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_250[0x338 - 0x250];
    /* 0x338 */ s32 mTargetPlayer;
    /* 0x33C */ s16 mMoveAngle;
    /* 0x33E */ u8 unk_33E[0x358 - 0x33E];
    /* 0x358 */ u8 mRail[0x524 - 0x358];
    /* 0x524 */ u32 mAbilities;
    /* 0x528 */ u8 unk_528[4];
    /* 0x52C */ f32 mBounds52C[4];
    /* 0x53C */ u8 unk_53C[0x20];
    /* 0x55C */ u8 mStateFrames;
    /* 0x55D */ u8 field_55D;
    /* 0x55E */ u8 unk_55E[2];
    /* 0x560 */ s32 field_560;
    /* 0x564 */ u8 unk_564[0x18];
    /* 0x57C */ s32 mSavedRoom;
    /* 0x580 */ f32 mSavedPos[3];
    /* 0x58C */ u8 unk_58C[4];
    /* 0x590 */ s32 field_590;
    /* 0x594 */ u8 unk_594;
    /* 0x595 */ u8 mTurnTimer;            // frames since he last chose a new mMoveAngle
    /* 0x596 */ u8 mTurnInterval;         // frames until he chooses the next one
    /* 0x597 */ u8 mAttackCooldown;
    /* 0x598 */ u8 field_598;
    /* 0x599 */ u8 field_599;
    /* 0x59A */ u8 mEvadeCooldown;
    /* 0x59B */ u8 field_59B;
    /* 0x59C */ u8 unk_59C[0x10];
    /* 0x5AC */ f32 mSightRadius;
};

enum {
    SLK2_STATE_HIT = 0x10,
    SLK2_FLAG_HIT_AGAIN = 0x800000,
    SLK2_HIT_ARROW = 3,
    SLK2_HIT_PLAYER_BOX_5B0 = 4
};

#endif
