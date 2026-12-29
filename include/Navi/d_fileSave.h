#ifndef NAVI_D_FILESAVE_H
#define NAVI_D_FILESAVE_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_FILE_SAVE_ANSWER_NUM 2

// Index of the state function to run, as far as the states are known.
enum NaviFileSaveState {
    NAVI_FILE_SAVE_STATE_SELECT = 0x00, // yes or no is being chosen
    NAVI_FILE_SAVE_STATE_ANSWERS_CLOSE = 0x01, // the answers slide out
    NAVI_FILE_SAVE_STATE_CHECK_CARD = 0x03, // is it the card the file was loaded from?
    NAVI_FILE_SAVE_STATE_CARD_READ_WAIT = 0x14, // the card's contents are being read
    NAVI_FILE_SAVE_STATE_END = 0x15 // does nothing; the owner moves on
};

// What to do with the panes' alpha while they slide.
enum NaviFileSaveFade {
    NAVI_FILE_SAVE_FADE_IN,
    NAVI_FILE_SAVE_FADE_OUT,
    NAVI_FILE_SAVE_FADE_NONE
};

// Tuning values of the "save.blo" screen, registered with the HIO debug tool.
struct NaviFileSaveHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 backFadeFrames;
    /* 0x10 */ f32 messageWindowOffsetY; // where the message window slides in from
    /* 0x14 */ u8 messageWindowSlideFrames;
    /* 0x18 */ f32 titleOffsetY; // where the title slides in from
    /* 0x1C */ u8 titleSlideFrames;
    /* 0x1D */ u8 messageWindowDelay;
    /* 0x1E */ u8 messageFadeFrames; // cross-fade of the two message panes
    /* 0x20 */ f32 answerOffsetY; // where the answers slide in from
    /* 0x24 */ u8 answerSlideFrames;
    /* 0x25 */ u8 answerDelay; // frames between one answer and the next
    /* 0x26 */ u8 cursorBlinkFrames;
    /* 0x27 */ u8 cursorAlphaMax;
    /* 0x28 */ u8 cursorAlphaMin;
    /* 0x29 */ u8 unk_0x29[2];
    /* 0x2B */ u8 messageWaitFrames; // shortest time a message stays
}; // size 0x2C

// The screen that asks whether to save and writes the file. The comments give the names of the panes.
struct NaviFileSave {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* drawVtable;
    /* 0x08 */ void* screen; // J2DScreen
    /* 0x0C */ void* message; // writes message texts into the text panes
    /* 0x10 */ void* archive; // JKRArchive with the layout
    /* 0x14 */ J2DPane* wipePane; // p_wipew
    /* 0x18 */ u8 wipeAlpha;
    /* 0x1C */ J2DPane* messageWindowPane; // p_kamiw
    /* 0x20 */ f32 messageWindowX;
    /* 0x24 */ f32 messageWindowY;
    /* 0x28 */ u8 messageWindowAlpha;
    /* 0x2C */ J2DPane* messagePanes[2]; // txt_01, txt_02; cross-faded
    /* 0x34 */ u8 messageAlphas[2];
    /* 0x38 */ char* messageBuffers[2];
    /* 0x40 */ u8 messageSide; // which message pane of the two is shown
    /* 0x44 */ J2DPane* titlePane; // p_stitw
    /* 0x48 */ f32 titleX;
    /* 0x4C */ f32 titleY;
    /* 0x50 */ u8 titleAlpha;
    /* 0x54 */ J2DPane* answerPanes[NAVI_FILE_SAVE_ANSWER_NUM]; // p_yw (yes), p_nw (no)
    /* 0x5C */ f32 answerX[NAVI_FILE_SAVE_ANSWER_NUM];
    /* 0x64 */ f32 answerY[NAVI_FILE_SAVE_ANSWER_NUM];
    /* 0x6C */ u8 answerAlphas[NAVI_FILE_SAVE_ANSWER_NUM];
    /* 0x70 */ J2DPane* cursorPane; // p_curw
    /* 0x74 */ f32 cursorX;
    /* 0x78 */ f32 cursorY;
    /* 0x7C */ u8 answer; // under the cursor: 0 yes, 1 no
    /* 0x7D */ u8 cursorFrame; // of its blinking
    /* 0x7E */ u8 cursorFadingIn;
    /* 0x80 */ J2DPane* backPane; // p_mw
    /* 0x84 */ u8 backAlpha;
    /* 0x86 */ s16 frame; // of the current state's animation
    /* 0x88 */ u8 state; // NaviFileSaveState
    /* 0x89 */ u8 unk_0x89;
    /* 0x8A */ u8 unk_0x8A;
    /* 0x8B */ u8 waitTimer; // frames until the state may go on
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 unk_0x8D;
    /* 0x8E */ u8 unk_0x8E;
    /* 0x8F */ u8 unk_0x8F;
    /* 0x90 */ u8* cardData; // the save's contents, with all files
    /* 0x94 */ void* unk_0x94;
};

#endif
