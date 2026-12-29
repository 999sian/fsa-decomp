#ifndef NAVI_D_BACKMODE_H
#define NAVI_D_BACKMODE_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_BACK_MODE_ANSWER_NUM 2

// What the player has decided.
enum NaviBackModeResult {
    NAVI_BACK_MODE_RESULT_NONE = 0,
    NAVI_BACK_MODE_RESULT_NO = 1, // stay in the current screen
    NAVI_BACK_MODE_RESULT_YES = 2 // return to the mode select
};

// Index of the state function to run, as far as the states are known.
enum NaviBackModeState {
    NAVI_BACK_MODE_STATE_SELECT = 0, // yes or no is being chosen
    NAVI_BACK_MODE_STATE_YES = 1, // waits for the navigator to finish speaking
    NAVI_BACK_MODE_STATE_YES_WAIT = 2, // waits for waitTimer
    NAVI_BACK_MODE_STATE_YES_END = 3,
    NAVI_BACK_MODE_STATE_NO = 4, // waits for the navigator to finish speaking
    NAVI_BACK_MODE_STATE_CONFIRM_OPEN = 5, // cross-fades to a second question, asked after some yeses
    NAVI_BACK_MODE_STATE_CONFIRM = 6, // yes or no to the second question is being chosen
    NAVI_BACK_MODE_STATE_CONFIRM_CLOSE = 7, // cross-fades back to the first question
    NAVI_BACK_MODE_STATE_IDLE = 8 // does nothing
};

// Values of NaviBackMode::answer.
enum NaviBackModeAnswer {
    NAVI_BACK_MODE_ANSWER_YES,
    NAVI_BACK_MODE_ANSWER_NO
};

#define NAVI_BACK_MODE_J2D_SCREEN_SIZE 0x118 // sizeof(J2DScreen)
#define NAVI_BACK_MODE_SCREEN_FLAGS 0x100000 // J2DScreen::setPriority's flags for mode.blo

// Tuning values of the screen, registered with the HIO debug tool.
struct NaviBackModeHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 maskFadeFrames; // of the mask and wipe panes
    /* 0x0D */ u8 textWindowSlideFrames;
    /* 0x10 */ f32 textWindowOffsetX; // where the text window slides in from
    /* 0x14 */ u8 messageFadeFrames; // cross-fade of the two message panes
    /* 0x18 */ f32 answerOffsetY; // where the answers slide in from
    /* 0x1C */ u8 answerSlideFrames;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 cursorBlinkFrames;
    /* 0x1F */ u8 cursorAlphaMax;
    /* 0x20 */ u8 cursorAlphaMin;
}; // size 0x24

// The screen that asks whether to return to the mode select ("mode.blo", d_backMode.cpp). The comments give
// the names of the panes.
struct NaviBackMode {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* archive; // JKRArchive with the layout
    /* 0x08 */ void* drawVtable;
    /* 0x0C */ void* screen; // J2DScreen
    /* 0x10 */ void* message; // writes message texts into the text panes
    /* 0x14 */ J2DPane* unk_0x14; // p_bw
    /* 0x18 */ f32 unk_0x18; // its x
    /* 0x1C */ f32 unk_0x1C; // its y
    /* 0x20 */ J2DPane* unk_0x20; // p_modew
    /* 0x24 */ f32 unk_0x24; // its x
    /* 0x28 */ f32 unk_0x28; // its y
    /* 0x2C */ J2DPane* textWindowPane; // p_mtxtw
    /* 0x30 */ f32 textWindowX;
    /* 0x34 */ f32 textWindowY;
    /* 0x38 */ u8 textWindowAlpha;
    /* 0x3C */ J2DPane* messagePanes[2]; // txt_01, txt_02; cross-faded
    /* 0x44 */ u8 messageAlphas[2];
    /* 0x48 */ char* messageBuffers[2];
    /* 0x50 */ u8 messageSide; // which message pane of the two is shown
    /* 0x54 */ J2DPane* answerPanes[NAVI_BACK_MODE_ANSWER_NUM]; // p_yw (yes), p_nw (no)
    /* 0x5C */ f32 answerX[NAVI_BACK_MODE_ANSWER_NUM];
    /* 0x64 */ f32 answerY[NAVI_BACK_MODE_ANSWER_NUM];
    /* 0x6C */ u8 answerAlphas[NAVI_BACK_MODE_ANSWER_NUM];
    /* 0x70 */ J2DPane* cursorPane; // p_curw
    /* 0x74 */ f32 cursorX;
    /* 0x78 */ f32 cursorY;
    /* 0x7C */ u8 answer; // under the cursor: 0 yes, 1 no
    /* 0x7D */ u8 cursorFrame; // of its blinking
    /* 0x7E */ u8 cursorFadingIn;
    /* 0x80 */ J2DPane* wipePane; // p_wipew
    /* 0x84 */ u8 wipeAlpha;
    /* 0x88 */ J2DPane* maskPane; // p_maskw
    /* 0x8C */ u8 maskAlpha;
    /* 0x90 */ f32 unk_0x90; // x offset of p_bw
    /* 0x94 */ f32 unk_0x94; // y offset of p_modew
    /* 0x98 */ s16 frame; // of the current state's animation
    /* 0x9A */ u8 state; // NaviBackModeState
    /* 0x9B */ u8 waitTimer; // frames until the state may go on
    /* 0x9C */ u8 result; // NaviBackModeResult
    /* 0x9D */ u8 buttonIconState; // state the owner hands to the button icon, 0 for no change
};

#endif
