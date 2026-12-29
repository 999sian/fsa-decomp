#ifndef NAVI_D_RESULT_H
#define NAVI_D_RESULT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_RESULT_TARGET_MAX 100

// Index of the state function to run, as far as the states are known.
enum NaviResultState {
    NAVI_RESULT_STATE_IDLE = 0x00,
    NAVI_RESULT_STATE_TARGETS_END_WAIT = 0x12 // all collected targets are shown
};

// Tuning values of the result screen, as far as they are known.
struct NaviResultHIO {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ s16 stateWaitFrames;
    /* 0x4A */ u8 unk_0x4A[0x4C];
};

// The result screen after a round, as far as it is known.
struct NaviResult {
    /* 0x000 */ u8 unk_0x000[0x5E0];
    /* 0x5E0 */ u8 targetRowNum; // rows of targetPanes the window has room for
    /* 0x5E1 */ u8 unk_0x5E1[7];
    /* 0x5E8 */ J2DPane* targetPanes[NAVI_RESULT_TARGET_MAX]; // one for each collected target
    /* 0x778 */ u8 unk_0x778[0x2FE];
    /* 0xA76 */ u8 state; // NaviResultState
    /* 0xA77 */ u8 unk_0xA77[0x25];
    /* 0xA9C */ u16 waitTimer; // frames until the state may go on
};

#endif
