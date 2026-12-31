#ifndef GAME_PAME_H
#define GAME_PAME_H

#include "types.h"
#include "dolphin/mtx.h"

enum PameState {
    PAME_ROAM,
    PAME_JUMP_IN,
    PAME_WAIT,
    PAME_PAUSE,
    PAME_JUMP_OUT,
    PAME_BOUNCE
};

enum {
    PAME_FLAG_JUMPING_IN = 0x40,
    PAME_FLAG_TARGET_PLAYER = 0x4000,
    PAME_PLAYER_RANGE = 40,
    PAME_CONTACT_GRACE_FRAMES = 10,
    PAME_WALL_TURN_DELAY = 10,
    PAME_BOUNCE_SOUND = 0x4003c
};

enum { PAME_BOUNCE_BRAKE_FRAMES = 30 };
static const f32 PAME_MIN_BOUNCE_SPEED = 1.8f;
static const f32 PAME_MIN_BOUNCE_SPEED_SQ = PAME_MIN_BOUNCE_SPEED * PAME_MIN_BOUNCE_SPEED;

struct Pame {
    u8 unk_0x00[4];
    u32 mRoom;
    u8 unk_0x08[4];
    Vec mPos;
    u8 unk_0x18[0x24];
    Vec mVel;
    u8 unk_0x48[0x50];
    s32 mMoveDirection;
    u8 unk_0x9C[0x14];
    u32 mCollisionFlags;
    u8 unk_0xB4[0x17C];
    u32 mBehaviorFlags;
    u8 unk_0x234[0x14];
    s32 mState;
    s32 mStateTimer;
    s32 mStateDuration;
    f32 mBounceSpeed;
    u8 unk_0x258[0xC];
    Vec mWallNormal;
    u8 unk_0x270[0x38];
    s32 mTargetPlayer;
};

#endif
