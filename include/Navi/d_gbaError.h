#ifndef NAVI_D_GBAERROR_H
#define NAVI_D_GBAERROR_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

// What to do with a pane's alpha while it moves.
enum NaviGbaErrorFade {
    NAVI_GBA_ERROR_FADE_IN,
    NAVI_GBA_ERROR_FADE_OUT,
    NAVI_GBA_ERROR_FADE_NONE
};

// How a movement's rate follows its time t, which goes from 0 to 1.
enum NaviGbaErrorCurve {
    NAVI_GBA_ERROR_CURVE_SQUARE, // t * t
    NAVI_GBA_ERROR_CURVE_SQRT,
    NAVI_GBA_ERROR_CURVE_LINEAR,
    NAVI_GBA_ERROR_CURVE_3, // 2 * (2 * t - 1) - 1
    NAVI_GBA_ERROR_CURVE_4, // square of the sine table over 0x8000 * t
    NAVI_GBA_ERROR_CURVE_5 // the same over 0xFFFF * t
};

// Steps of the screen, in the order of its state functions.
enum NaviGbaErrorState {
    NAVI_GBA_ERROR_STATE_OPEN,
    NAVI_GBA_ERROR_STATE_WAIT,
    NAVI_GBA_ERROR_STATE_CLOSE,
    NAVI_GBA_ERROR_STATE_RESET,
    NAVI_GBA_ERROR_STATE_END
};

// Tuning values of the "gba_connect_error.blo" screen, registered with the HIO debug tool.
struct NaviGbaErrorHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 messageOffsetY; // where the message slides in from; it leaves the other way
    /* 0x10 */ u8 slideFrames;
    /* 0x11 */ u8 settleFrames; // of the small movement after the slide-in
    /* 0x14 */ s16 waitFrames; // how long the message stays
};

// The "GBA not connected" screen laid out by "gba_connect_error.blo". The comments give the
// names of the panes.
struct NaviGbaErrorScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* archive; // JKRArchive with the layout
    /* 0x08 */ void* drawVtable;
    /* 0x0C */ void* screen; // J2DScreen
    /* 0x10 */ void* message; // writes message texts into the text panes
    /* 0x14 */ J2DPane* messagePane; // Ndatag01
    /* 0x18 */ u8 messageAlpha;
    /* 0x1C */ f32 messageX;
    /* 0x20 */ f32 messageY;
    /* 0x24 */ J2DPane* backPane; // Pwblk01
    /* 0x28 */ u8 backAlpha;
    /* 0x2A */ s16 frame; // of the current state's movements
    /* 0x2C */ s16 waitTimer;
    /* 0x2E */ u8 state; // NaviGbaErrorState, index of the state function to run
}; // size 0x30

#endif
