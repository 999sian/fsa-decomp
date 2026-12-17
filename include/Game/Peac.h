#ifndef GAME_PEAC_H
#define GAME_PEAC_H

#include "Game/Actor.h"

struct Peac : Actor {
    enum State { WAITING, PATROLLING, CHASING };
    enum Timer { ANIMATION_TIMER, STATE_TIMER, HOLD_TIMER, TIMER_COUNT };
    enum Direction { RIGHT, LEFT };

    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[TIMER_COUNT];
    /* 0x240 */ s32 mAnimationFrame;
    /* 0x244 */ s32 field_244;
    /* 0x248 */ s32 field_248;
};

#endif
