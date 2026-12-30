#ifndef GAME_RESULT_SCREENS_H
#define GAME_RESULT_SCREENS_H

#include "types.h"

// Owner of the screens shown when a stage ends (lbl_8053AD68, 0x20 bytes). Only one of the three
// is created, depending on the bytes 0x7E and 0x7F of gGameContext.
struct ResultScreens {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mMenuMain;      // Menu_Main, also gMenuMain: 0x7F and 0x7E set
    /* 0x08 */ void* mStageScreen;   // also gStageScreen: 0x7F set, 0x7E clear
    /* 0x0C */ void* mTotalScreen;   // TotalScreen, also gTotalScreen: 0x7F clear
    /* 0x10 */ void* mMemCardMenu;   // also gMemCardMenu
    /* 0x14 */ void* mHeap;
    /* 0x18 */ void* mScreenHeap;
    /* 0x1C */ u8 mState;            // ResultState of the screen, as of the last update
    /* 0x1D */ u8 mFadedOut;         // the screen has made way for the memory card menu
    /* 0x1E */ u8 field_1E;
};

// State of each of the three screens, at these offsets in them.
enum {
    MENU_MAIN_STATE = 0x4C0,
    STAGE_SCREEN_STATE = 0x294,
    TOTAL_SCREEN_STATE = 0x76
};

enum ResultState {
    RESULT_WAIT = 0,
    RESULT_FADE_IN = 1,
    // 2 to 4: the screen's own pages
    RESULT_SAVE = 5,            // fades out, then the memory card menu runs
    RESULT_FADE_TO_SAVE = 6,
    RESULT_QUIT = 7,            // chosen in the memory card menu
    RESULT_CONTINUE = 8,        // on to the next stage
    RESULT_CONTINUE_UNSAVED = 9 // the same, without the memory card menu
};

// How the memory card menu ended (gMemCardMenu's byte 0x216C, its step).
enum {
    MEM_CARD_MENU_QUIT = 25,
    MEM_CARD_MENU_CONTINUE = 26
};

// The part of gGameSharedState that says which stage is played.
struct StageSelection {
    /* 0x000 */ u8 pad_000[0x118];
    /* 0x118 */ s32 mStage;          // 0-7 are the adventure's
    /* 0x11C */ s32 mArea;           // 0-3
    /* 0x120 */ s32 mReturnStage;    // where to go back to after stage 10, area 2
    /* 0x124 */ s32 mReturnArea;
    /* 0x128 */ u8 pad_128[0x237 - 0x128];
    /* 0x237 */ u8 mStartMode;       // StageStartMode
};

enum StageStartMode {
    STAGE_START_NEXT = 6,
    STAGE_START_AGAIN = 7,
    STAGE_START_LEFT = 8             // the stage was left before its end
};

#endif
