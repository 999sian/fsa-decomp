#ifndef GAME_ROPE_H
#define GAME_ROPE_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// 'ROPE': a snake that wanders about and charges at players it's lined up with.
enum RopeState {
    ROPE_WAIT = 0,
    ROPE_MOVE = 1,
    ROPE_CHARGE = 2,
    ROPE_FALL = 3, // appeared in the air; until it lands
};

enum RopeDirection {
    ROPE_POSITIVE_X = 0,
    ROPE_NEGATIVE_X = 1,
    ROPE_POSITIVE_Y = 2,
    ROPE_NEGATIVE_Y = 3,
};

enum {
    ROPE_SEARCH_DELAY = 30,    // frames in a state before it looks for players
    ROPE_WALL_TURN_DELAY = 10, // frames a move or charge is prolonged by for each turn at a wall
};

struct Rope {
    /* 0x000 */ u8 pad000[0xc];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection; // RopeDirection
    /* 0x09C */ u8 pad09C[0x248 - 0x9c];
    /* 0x248 */ s32 mState;         // RopeState
    /* 0x24C */ s32 mStateTimer;    // frames spent in the state
    /* 0x250 */ s32 mStateDuration; // frames the state lasts, -1 if that isn't set beforehand
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mTargetSpeed;
};

#endif
