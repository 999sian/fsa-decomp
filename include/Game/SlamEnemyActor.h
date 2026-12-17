#ifndef GAME_SLAMENEMYACTOR_H
#define GAME_SLAMENEMYACTOR_H

#include "types.h"
#include "JSystem/JGeometry.h"

enum SlamEnemyState {
    SLAM_ENEMY_INITIAL = 0,
    SLAM_ENEMY_WIND_UP = 1,
    SLAM_ENEMY_MOVE_TO_TARGET = 2,
    SLAM_ENEMY_WAIT_TO_SLAM = 3,
    SLAM_ENEMY_BOUNCE = 4,
    SLAM_ENEMY_CROUCH = 5,
    SLAM_ENEMY_RAISE_ARMS = 6,
    SLAM_ENEMY_SLAM = 7,
    SLAM_ENEMY_RECOVER = 8
};

struct SlamSub270 {
    u8 _pad00[0x24];
    void* mVtable; // +0x294 on SlamEnemyActor
    u8 _pad28[0x10];
};

struct SlamEnemyActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x44 - 0x18];
    /* 0x044 */ f32 mVelZ;
    /* 0x048 */ u8 _pad48[0x98 - 0x48];
    /* 0x098 */ s32 mFacingDir;
    /* 0x09C */ u8 _pad9C[0x230 - 0x9C];
    /* 0x230 */ u32 mItemFlags;
    /* 0x234 */ u8 _pad234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 mStateDuration;
    /* 0x254 */ f32 mSpeedX;
    /* 0x258 */ f32 mSpeedY;
    /* 0x25C */ u8 _pad25C[0x270 - 0x25C];
    /* 0x270 */ SlamSub270 mAnimSub;
    /* 0x2A8 */ u8 _pad2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ s32 mSlamCount;
    /* 0x2BC */ u8 mShockwaveSub[0x0C];
    /* 0x2C8 */ char mSubFlag2C8;
};

#endif
