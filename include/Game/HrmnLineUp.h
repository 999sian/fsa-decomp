#ifndef GAME_HRMN_LINE_UP_H
#define GAME_HRMN_LINE_UP_H

#include "types.h"

// A looping animation of the 'HRMN' minigame.
struct HrmnSlotState {
    /* 0x00 */ u32 value;   // frame to show now
    /* 0x04 */ u32 index;   // step in the list of frames
    /* 0x08 */ s32 counter; // game frames this step has been shown
};

enum {
    HRMN_LINE_UP_FRAMES = 30,
    HRMN_LINE_UP_POSE = 0x33a, // player animation frame that HrmnSlotState::value counts from
};

// Walks a player who finished to the column at the left of the screen, where the row is their place.
struct HrmnLineUp {
    /* 0x00 */ u8 mStarted;
    /* 0x01 */ u8 mRequested;
    /* 0x02 */ u8 mFramesLeft; // counts down from HRMN_LINE_UP_FRAMES
    /* 0x04 */ HrmnSlotState mPose;
};

#endif
