#ifndef NAVI_D_ENVBLEND_H
#define NAVI_D_ENVBLEND_H

#include "types.h"

// The colors and fog of the course are a blend of two environment palettes. A state machine run by a single
// state function moves the blend ratio between them: 1 is the first palette, 0 the second.

// What the symbols that still have placeholder names are:
//   fn_80040664   loads the palettes, then runs the blend; called every frame
//   fn_80040DE4   runs the state function, starting with fn_80040E90
//   fn_80040E90   state: the first palette is shown
//   fn_80040F64   state: blending to the second palette
//   fn_800410BC   state: the second palette is shown
//   fn_80041190   state: blending to the first palette
//   fn_8003E7A4   computes the blended colors and fog from the ratio
//   lbl_802FEF5C  the blend ratio
//   lbl_802FF05C  the current state function
//   lbl_802FF060  its step (NaviEnvBlendStep)
//   lbl_802FF062, lbl_802FF064, lbl_802FF066, lbl_802FF068, lbl_802FF070
//                 cleared when the state changes; the states known so far don't use them
//   lbl_802FF06C  change of the ratio per frame
//   lbl_802FFDD0  1.0f
//   lbl_802FFDD4  0.0f
//   lbl_802FFED0  1.0f / 240.0f, the speed of a blend

// Values of lbl_802FF060: how far the current state function is. Any other value means it is running.
enum NaviEnvBlendStep {
    NAVI_ENV_BLEND_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_ENV_BLEND_STEP_ENTER       // first call
};

// Where the number of the current game event is in lbl_802BB0FC (s32, 0 for none).
#define NAVI_EVENT_OFFSET 0xf4

// Where its flags are (u32).
#define NAVI_EVENT_STATUS_OFFSET 0x4c
#define NAVI_EVENT_STATUS_SET 1 // while it's clear, the event number is put back to 0

#define NAVI_EVENT_NONE 0
// Set while a reset of the console waits for the players' GBAs.
#define NAVI_EVENT_RESET_WAIT 0xf

// Events that start a blend.
#define NAVI_EVENT_ENV_TO_FIRST 0x27
#define NAVI_EVENT_ENV_TO_SECOND 0x28

#endif
