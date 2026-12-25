#ifndef GAME_SYKY_H
#define GAME_SYKY_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"

struct SykyFlyingArrow : Actor {
    s32 mFlightState;
    u8 unk_0x234[4];
    s32 mCycleTimer;
    s32 mTurnTimer;
    s32 mHitTimer;
    s32 unk_0x244;
    s32 mHitPlayer;
    u8 unk_0x24c[0x264 - 0x24c];
    s32 mCyclePhase;
    s32 mSplitOnHit;
    u8 unk_0x26c[0x2a0 - 0x26c];
    f32 mTargetVelocityX;
    f32 mTargetVelocityY;
};

enum {
    SYKY_FLIGHT_START = 9,
    SYKY_FLIGHT_ACTIVE = 10,
    SYKY_DEBRIS_LAUNCH = 11, // pick a random drift and upward speed
    SYKY_DEBRIS_RISE = 12,   // under gravity until it reaches the ground, then bounce once
    SYKY_DEBRIS_FALL = 13,   // under gravity until it reaches the ground, then disappear
    SYKY_FLIGHT_CYCLE_MIN_FRAMES = 60,
    SYKY_FLIGHT_TURN_MIN_FRAMES = 80,
    SYKY_SPLIT_ARROW_COUNT = 20,
    SYKY_ACTOR_ID = 'SYKY'
};

#endif
