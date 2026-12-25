#ifndef GAME_RY02_H
#define GAME_RY02_H

#include "Game/Actor.h"

// 'RY02': a rupee (the English game calls them Force Gems) that moves about by itself: it floats back and
// forth or in circles, or runs away from the players. Spawn parameter: bits 0-2 kind, 16-23 movement.
enum Ry02State {
    RY02_FLOATING = 0,
    RY02_TAKEN = 1,     // sets up RY02_SHOWN
    RY02_SHOWN = 2,     // held over the player who took it, for 30 frames
    RY02_WAITING = 3,   // on the ground until a player comes within 100 units
    RY02_FLEEING = 4,   // runs from the nearest player
    RY02_FALLING = 5,   // fell into a hole: spins and shrinks away
    RY02_SINKING = 6    // the same, in water
};

// Movement, bits 16-23 of the spawn parameter (kept in field_94).
enum Ry02Movement {
    RY02_MOVE_NONE = 0,
    RY02_MOVE_BACK_FORTH_Y = 1, // floats up and down the screen
    RY02_MOVE_BACK_FORTH_X = 2, // floats left and right
    RY02_MOVE_CIRCLE_CW = 3,    // circles mHomePos, mCircleSpeed -100
    RY02_MOVE_CIRCLE_CCW = 4,   // circles mHomePos, mCircleSpeed 100
    RY02_MOVE_WAIT_FLEE = 5,    // waits on the ground until a player comes near, then runs
    RY02_MOVE_FLEE = 6          // runs from the nearest player at once
};

struct Ry02 : Actor {
    /* 0x230 */ s32 mState;         // Ry02State
    /* 0x234 */ f32 mCircleRadius;
    /* 0x238 */ f32 mScale;         // 1 to 0.1 while falling or sinking
    /* 0x23C */ f32 mSpinAngle;     // radians, while falling or sinking
    /* 0x240 */ s32 mFrameTimer;
    /* 0x244 */ s32 mStateTimer;
    /* 0x248 */ s32 mSinkDelay;
    /* 0x24C */ s32 mFrame;         // 0-3, the glint
    /* 0x250 */ s32 mBobAngle;
    /* 0x254 */ s32 mCircleAngle;
    /* 0x258 */ s32 mCircleSpeed;
    /* 0x25C */ s32 _25C;
    /* 0x260 */ s32 mPlayer;        // who took it, -1 none
    /* 0x264 */ s32 mKind;          // 0-7, worth 1, 5, 20, 50, 100, 150, 200 or 300
    /* 0x268 */ u16 mFleeAngle;
    /* 0x26C */ Vec mTargetVel;
    /* 0x278 */ Vec mHomePos;
    /* 0x284 */ void* mSplashEmitter;
};

#endif
