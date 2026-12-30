#ifndef GAME_TILT_PLATFORM_H
#define GAME_TILT_PLATFORM_H

#include "Game/Actor.h"

enum {
    TILT_PROBE_COUNT = 8,
    TILT_EDGE_ON_MIN = 0x3C00,
    TILT_EDGE_ON_MAX = 0x4400
};

struct TiltPlatform : Actor {
    s16 angle;
    u8 unk_232[6];
    s16 angularVelocity;
    u8 unk_23A[6];
    f32 totalPlayerOffsetY;
    u8 flipped;
    u8 unk_245;
    s8 playerSide[4];
    u8 unk_24A[4];
    u8 useCenterBias;
};

#endif
