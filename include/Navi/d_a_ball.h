#ifndef NAVI_D_A_BALL_H
#define NAVI_D_A_BALL_H

#include "types.h"
#include "Navi/f_op_actor.h"

// How long a flying ball lives, in frames.
#define NAVI_BALL_FLY_TIME 180

// Values of NaviBall::step: how far the current state function is. Any other value means it is running.
enum NaviBallStep {
    NAVI_BALL_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_BALL_STEP_ENTER       // first call
};

// Value of NaviBall's parameters for a ball that flies away; any other ball stays where it is.
#define NAVI_BALL_TYPE_FLY 1

// Where the ball's tuning values are in lbl_802BF814.
#define NAVI_BALL_HIO_OFFSET 0x9c

// Tuning values of the ball. They start as those of the last ball created.
struct NaviBallHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec scale;
};

struct NaviBall;
typedef BOOL (NaviBall::*NaviBallStateFunc)(int);

// The ball of d_a_ball.cpp. It is a state machine run by a single state function.
struct NaviBall : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ void* model;
    /* 0x250 */ u8 modelAnm[0x14];
    /* 0x264 */ f32 modelMtx[3][4];
    /* 0x294 */ s8 step;                    // NaviBallStep
    /* 0x295 */ u8 unk_0x295[3];
    /* 0x298 */ NaviBallStateFunc stateFunc;
    /* 0x2A4 */ s16 timer;                  // frames left before a flying ball is deleted
};

#endif
