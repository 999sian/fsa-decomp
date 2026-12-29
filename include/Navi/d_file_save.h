#ifndef NAVI_D_FILE_SAVE_H
#define NAVI_D_FILE_SAVE_H

#include "types.h"

// The save screen (d_fileSave.cpp): asks whether to save, writes the memory card,
// then asks whether to go on playing.

// What the save screen is doing: index into its table of state functions.
enum dFileSave_State {
    /* 0x00 */ FILESAVE_SAVE_SELECT,        // "Save?": waiting for yes or no
    /* 0x01 */ FILESAVE_SAVING_MSG,         // yes/no slides out, the next message fades in
    /* 0x02 */ FILESAVE_NOT_SAVED_MSG,      // answered no: on to the continue question
    /* 0x03 */ FILESAVE_WRITE_START,        // checks it's the same card, then starts writing
    /* 0x04 */ FILESAVE_OVERWRITE_OPEN,     // yes/no slides in
    /* 0x05 */ FILESAVE_OVERWRITE_SELECT,   // waiting for yes or no
    /* 0x06 */ FILESAVE_WRONG_CARD_MSG,     // the card was changed
    /* 0x07 */ FILESAVE_WRONG_CARD_INPUT,   // waiting for a button
    /* 0x08 */ FILESAVE_WRITE_WAIT,         // the card is being written
    /* 0x09 */ FILESAVE_WRITE_OK_MSG,
    /* 0x0A */ FILESAVE_WRITE_ERROR_MSG,
    /* 0x0B */ FILESAVE_RESULT_WAIT,        // keeps the result on screen for a moment
    /* 0x0C */ FILESAVE_RESULT_INPUT,       // waiting for a button
    /* 0x0D */ FILESAVE_CONTINUE_OPEN,      // yes/no slides in
    /* 0x0E */ FILESAVE_CONTINUE_SELECT,    // waiting for yes or no
    /* 0x0F */ FILESAVE_QUIT_MSG,           // asks to confirm quitting without a save
    /* 0x10 */ FILESAVE_QUIT_SELECT,        // waiting for yes or no
    /* 0x11 */ FILESAVE_RETURN_MSG,         // back to the "Save?" message
    /* 0x12 */ FILESAVE_RETURN_OPEN,        // the same, with yes/no sliding in
    /* 0x13 */ FILESAVE_RETURN_WAIT,        // short wait before FILESAVE_SAVE_SELECT
    /* 0x14 */ FILESAVE_CARD_READ_WAIT,     // the card's save data is being read
    /* 0x15 */ FILESAVE_END,                // finished, does nothing
    /* 0x16 */ FILESAVE_CLOSE_WAIT,
    /* 0x17 */ FILESAVE_RESET_WAIT          // quitting the game
};

// Answers of a yes/no question (dFileSave_c::mCursor).
enum { FILESAVE_YES, FILESAVE_NO };

// What the slide and fade functions return.
enum { FILESAVE_ANIME_BUSY, FILESAVE_ANIME_DONE };

// How an element's alpha changes while it slides.
enum { FILESAVE_FADE_IN, FILESAVE_FADE_OUT, FILESAVE_FADE_NONE };

// The part of J2DPane the save screen uses.
struct dFileSave_Pane {
    /* vt 0x08 */ virtual void v0();
    /* vt 0x0C */ virtual void v1();
    /* vt 0x10 */ virtual void move(f32 x, f32 y);
    /* vt 0x14 */ virtual void v3();
    /* vt 0x18 */ virtual void v4();
    /* vt 0x1C */ virtual void v5();
    /* vt 0x20 */ virtual void v6();
    /* vt 0x24 */ virtual void setAlpha(u8 alpha);

    /* 0x04 */ u8 unk_0x4[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 mAlpha;
};

// Tuning values of the save screen's animations. Durations are in frames.
struct dFileSave_HIO_c {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 mNo; // debug menu entry, negative: none
    /* 0x05 */ u8 unk_0x5[3];
    /* 0x08 */ s32 mUseCount;
    /* 0x0C */ u8 mMaskFadeTime;
    /* 0x0D */ u8 unk_0xD[3];
    /* 0x10 */ f32 mWindowSlideY;
    /* 0x14 */ u8 mWindowSlideTime;
    /* 0x15 */ u8 unk_0x15[3];
    /* 0x18 */ f32 mTitleSlideY;
    /* 0x1C */ u8 mTitleSlideTime;
    /* 0x1D */ u8 mWindowSlideDelay;
    /* 0x1E */ u8 mMessageFadeTime;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ f32 mYesNoSlideY;
    /* 0x24 */ u8 mYesNoSlideTime;
    /* 0x25 */ u8 mYesNoSlideDelay; // extra delay of "no" after "yes"
    /* 0x26 */ u8 mCursorBlinkTime;
    /* 0x27 */ u8 mCursorAlphaStart;
    /* 0x28 */ u8 mCursorAlphaEnd;
    /* 0x29 */ u8 unk_0x29[2];
    /* 0x2B */ u8 mResultWaitTime;
}; // size 0x2C

struct dFileSave_c {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* unk_0x4;
    /* 0x08 */ void* mpScreen;                   // save.blo
    /* 0x0C */ void* mpMessage;                  // writes the messages into mpMessagePane
    /* 0x10 */ void* mpArchive;
    /* 0x14 */ dFileSave_Pane* mpWipePane;       // "p_wipew"
    /* 0x18 */ u8 mWipeAlpha;
    /* 0x1C */ dFileSave_Pane* mpWindowPane;     // "p_kamiw"
    /* 0x20 */ f32 mWindowX;
    /* 0x24 */ f32 mWindowY;
    /* 0x28 */ u8 mWindowAlpha;
    /* 0x2C */ dFileSave_Pane* mpMessagePane[2]; // "txt_01", "txt_02": they cross-fade
    /* 0x34 */ u8 mMessageAlpha[2];
    /* 0x38 */ char* mpMessageText[2];
    /* 0x40 */ u8 mMessageIdx;                   // the message pane on screen
    /* 0x44 */ dFileSave_Pane* mpTitlePane;      // "p_stitw"
    /* 0x48 */ f32 mTitleX;
    /* 0x4C */ f32 mTitleY;
    /* 0x50 */ u8 mTitleAlpha;
    /* 0x54 */ dFileSave_Pane* mpYesNoPane[2];   // "p_yw", "p_nw"
    /* 0x5C */ f32 mYesNoX[2];
    /* 0x64 */ f32 mYesNoY[2];
    /* 0x6C */ u8 mYesNoAlpha[2];
    /* 0x70 */ dFileSave_Pane* mpCursorPane;     // "p_curw"
    /* 0x74 */ f32 mCursorX;
    /* 0x78 */ f32 mCursorY;
    /* 0x7C */ u8 mCursor;                       // FILESAVE_YES or FILESAVE_NO
    /* 0x7D */ u8 mCursorBlinkTimer;
    /* 0x7E */ u8 mCursorBlinkReverse;
    /* 0x80 */ dFileSave_Pane* mpMaskPane;       // "p_mw"
    /* 0x84 */ u8 mMaskAlpha;
    /* 0x86 */ s16 mAnimeTimer;
    /* 0x88 */ u8 mState;                        // dFileSave_State
    /* 0x89 */ u8 unk_0x89;
    /* 0x8A */ u8 mNotSaved;                     // answered no: quitting needs confirming
    /* 0x8B */ u8 mWaitTimer;
    /* 0x8C */ u8 unk_0x8C;                      // 2 when the screen ends on its own
    /* 0x8D */ u8 unk_0x8D;
    /* 0x8E */ u8 mContinue;                     // the answer to the continue question
    /* 0x8F */ u8 unk_0x8F;
    /* 0x90 */ void* mpSaveBuffer;
    /* 0x94 */ s32 mWriteResult;                 // 0: writing, 1: written, 2: failed
};

#endif
