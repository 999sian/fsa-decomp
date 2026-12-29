#ifndef NAVI_D_A_TUBO_H
#define NAVI_D_A_TUBO_H

#include "types.h"
#include "Navi/f_op_actor.h"

// How long a flying pot lives, in frames.
#define NAVI_TUBO_FLY_TIME 180

// Values of NaviTubo::step: how far the current state function is. Any other value means it is running.
enum NaviTuboStep {
    NAVI_TUBO_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_TUBO_STEP_ENTER       // first call
};

// Value of NaviTubo's parameters for a pot that flies away; any other pot stays where it is.
#define NAVI_TUBO_TYPE_FLY 1

// Where the pot's tuning values are in lbl_802BF814.
#define NAVI_TUBO_HIO_OFFSET 0xbc

// Tuning values of the pot. They start as those of the last pot created.
struct NaviTuboHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec scale;
};

struct NaviTubo;
typedef BOOL (NaviTubo::*NaviTuboStateFunc)(int);

// The pot ("tubo") of d_a_tubo.cpp. It is a state machine run by a single state function.
struct NaviTubo : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ void* model;
    /* 0x250 */ u8 modelAnm[0x14];
    /* 0x264 */ f32 modelMtx[3][4];
    /* 0x294 */ s8 step;                    // NaviTuboStep
    /* 0x295 */ u8 unk_0x295[3];
    /* 0x298 */ NaviTuboStateFunc stateFunc;
    /* 0x2A4 */ s16 timer;                  // frames left before a flying pot is deleted
};

#endif
