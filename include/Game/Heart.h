#ifndef GAME_HEART_H
#define GAME_HEART_H

#include "Game/Actor.h"

struct Heart : Actor {
    s32 mState;
    s32 mLifetime;
    s32 mDriftDirection;
    s32 mDriftAngle;
    s32 mSpawnMode;
};

enum HeartState {
    HEART_RISE,
    HEART_FALL,
    HEART_SIDE_VIEW_RISE,
    HEART_SIDE_VIEW_FALL,
    HEART_WAIT_FOR_PICKUP
};

enum {
    HEART_DRIFT_ANGLE_STEP = 0x700,
    HEART_TIMED_SPAWN = 0
};

#endif
