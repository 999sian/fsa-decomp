#ifndef NAVI_D_PAD_H
#define NAVI_D_PAD_H

#include "types.h"

#define NAVI_PAD_NUM 4

// Buttons of a player's GBA, under the GameCube controller's names. X and Y are never set.
struct NaviPadButtons {
    /* 0x0 */ u8 left : 1;
    u8 right : 1;
    u8 down : 1;
    u8 up : 1;
    u8 z : 1; // the GBA's SELECT
    u8 r : 1;
    u8 l : 1;
    u8 a : 1;
    /* 0x1 */ u8 b : 1;
    u8 x : 1;
    u8 y : 1;
    u8 start : 1;
    u8 unused : 4;
}; // size 0x2

// One player's input, as far as it is known.
struct NaviPad {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ NaviPadButtons hold;
    /* 0x32 */ NaviPadButtons trig;   // pressed in this frame
    /* 0x34 */ NaviPadButtons repeat; // trig, and again at intervals while held
    /* 0x36 */ u8 repeatTimers[0x10]; // one for each button
    /* 0x46 */ u8 repeatDelay;        // frames until the first repeat
    /* 0x47 */ u8 repeatInterval;     // frames between the next ones
    /* 0x48 */ u8 unk_0x48[8];
}; // size 0x50

// The same, with the buttons as masks.
struct NaviPadMasks {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ u16 hold;
    /* 0x32 */ u16 trig;
    /* 0x34 */ u16 repeat;
    /* 0x36 */ u8 repeatTimers[0x10];
    /* 0x46 */ u8 repeatDelay;
    /* 0x47 */ u8 repeatInterval;
    /* 0x48 */ u8 unk_0x48[8];
}; // size 0x50

#endif
