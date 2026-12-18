#ifndef GAME_TWEV_H
#define GAME_TWEV_H

#include "Game/Actor.h"

enum TwevMode {
    TWEV_BREAKABLE_FLOOR,
    TWEV_SINGLE_BURST,
    TWEV_CONTINUOUS_EFFECT
};

enum TwevPhase {
    TWEV_WAITING,
    TWEV_WARNING,
    TWEV_BREAKING
};

struct TwevFloor : Actor {
    s32 phase;
    s32 mode;
    f32 piecePosition[3][3];
    u32 completionFlag;
    void* emitter;
    s32 pieceYaw[3];
    u8 pad270[0x18];
    s32 phaseFrame;
    f32 pieceVelocityY[3];
};

#endif
