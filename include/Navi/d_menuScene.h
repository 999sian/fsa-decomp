#ifndef NAVI_D_MENUSCENE_H
#define NAVI_D_MENUSCENE_H

#include "types.h"
#include "Navi/d_backMode.h"
#include "Navi/d_buttonIcon.h"
#include "Navi/d_courseSelect.h"
#include "Navi/d_fileError.h"
#include "Navi/d_inform.h"
#include "Navi/d_menuStart.h"

struct NaviFileSelect;

#define NAVI_SAVE_FILE_NUM 3
#define NAVI_SAVE_HEADER_SIZE 0x258
#define NAVI_SAVE_FILE_SIZE 0x9C4

// The save as it is on the memory card. Each file ends with its two checksums.
struct NaviCardData {
    /* 0x000 */ u8 header[NAVI_SAVE_HEADER_SIZE];
    /* 0x258 */ u8 files[NAVI_SAVE_FILE_NUM][NAVI_SAVE_FILE_SIZE];
}; // size 0x1FA4

// Numbers of the memory card messages, as far as they are known.
enum NaviCardMessageId {
    NAVI_CARD_MESSAGE_FORMAT_DECLINED = 0x241, // the player chose not to format the card
    NAVI_CARD_MESSAGE_FORMAT_CONFIRM_AGAIN = 0x242,
    NAVI_CARD_MESSAGE_FORMATTING = 0x243,
    NAVI_CARD_MESSAGE_FORMAT_DONE = 0x244,
    NAVI_CARD_MESSAGE_FORMAT_FAILED = 0x245,
    NAVI_CARD_MESSAGE_NO_CARD_CONFIRM = 0x24B, // asks whether to play without saving
    NAVI_CARD_MESSAGE_FORMAT_DECLINED_LEAVE = 0x252, // the same as 0x241 when the scene is left afterwards
    NAVI_CARD_MESSAGE_NONE = 0xFFFF
};

// What the scene is showing, as far as the phases are known.
enum NaviMenuPhase {
    NAVI_MENU_PHASE_CARD_CHECK = 0,
    NAVI_MENU_PHASE_FILE_SELECT = 1,
    NAVI_MENU_PHASE_COURSE_SELECT = 2,
    NAVI_MENU_PHASE_START = 4, // the start screen
    NAVI_MENU_PHASE_7 = 7 // entered when a screen is left for something other than the next menu
};

// Index of the state function to run in the start screen's phase.
enum NaviMenuStartSceneState {
    NAVI_MENU_START_SCENE_STATE_CREATE = 0,
    NAVI_MENU_START_SCENE_STATE_OPEN = 1,
    NAVI_MENU_START_SCENE_STATE_SELECT = 2,
    NAVI_MENU_START_SCENE_STATE_CLOSE = 3
};

// Index of the state function to run in the card check and file select phases.
enum NaviFileSelectSceneState {
    NAVI_FILE_SELECT_SCENE_STATE_CREATE = 0,
    NAVI_FILE_SELECT_SCENE_STATE_CARD_CHECK = 1, // runs the NaviCardState functions
    NAVI_FILE_SELECT_SCENE_STATE_OPEN = 2,
    NAVI_FILE_SELECT_SCENE_STATE_SELECT = 3,
    NAVI_FILE_SELECT_SCENE_STATE_CLOSE = 4,
    NAVI_FILE_SELECT_SCENE_STATE_BACK_MODE_OPEN = 5,
    NAVI_FILE_SELECT_SCENE_STATE_BACK_MODE = 6, // asks whether to return to the mode select
    NAVI_FILE_SELECT_SCENE_STATE_BACK_MODE_CLOSE = 7
};

// Index of the state function to run while the memory card is checked, as far as the states are known.
enum NaviCardState {
    NAVI_CARD_STATE_CHECK = 0,
    NAVI_CARD_STATE_LOAD = 1,
    NAVI_CARD_STATE_MESSAGE_WAIT = 2, // then goes to nextCardState
    NAVI_CARD_STATE_LEAVE_MESSAGE_WAIT = 4, // then leaves for phase 5
    NAVI_CARD_STATE_NO_CARD_CONFIRM = 5, // asks whether to play without saving
    NAVI_CARD_STATE_FORMAT_CONFIRM = 6, // asks whether to format the card
    NAVI_CARD_STATE_FORMAT_CONFIRM_AGAIN = 7, // asks a second time, then starts formatting
    NAVI_CARD_STATE_FORMAT_WAIT = 8, // until the memory card thread is done
    NAVI_CARD_STATE_FORMAT_RESULT = 9, // tells whether it worked
    NAVI_CARD_STATE_RESET = 0x10 // resets the console
};

// The scene with the menus before a game: memory card check, file select and so on.
struct NaviMenuScene {
    /* 0x0000 */ u8 unk_0x0000[0x260];
    /* 0x0260 */ void* message; // writes message texts into the text panes; shared by the screens
    /* 0x0264 */ u8 unk_0x0264[4];
    /* 0x0268 */ NaviFileSelect* fileSelect;
    /* 0x026C */ u8 unk_0x026C[4];
    /* 0x0270 */ NaviCourseSelect* courseSelect;
    /* 0x0274 */ NaviInform* inform; // NULL while the information screen is closed
    /* 0x0278 */ NaviMenuStart* menuStart;
    /* 0x027C */ u8 unk_0x027C[4];
    /* 0x0280 */ NaviMessageWindow* messageWindow;
    /* 0x0284 */ NaviButtonIcon* buttonIcon;
    /* 0x0288 */ u8 unk_0x0288[0x14];
    /* 0x029C */ NaviBackMode* backMode;
    /* 0x02A0 */ u8 unk_0x02A0[0x548];
    /* 0x07E8 */ u8 state; // index of the current phase's state function
    /* 0x07E9 */ u8 unk_0x07E9[0x73];
    /* 0x085C */ u8 phase; // NaviMenuPhase
    /* 0x085D */ u8 unk_0x085D[0x26];
    /* 0x0883 */ NaviCardData cardData;
    /* 0x2827 */ u8 unk_0x2827;
    /* 0x2828 */ s32 cardSync; // NaviMemCardSync of the last store or format
    /* 0x282C */ u8 cardState; // NaviCardState
    /* 0x282D */ u8 nextCardState; // after the message
    /* 0x282E */ u8 ignoreCardProbe; // 1: inserting or removing the card doesn't start the check again
    /* 0x282F */ u8 unk_0x282F;
    /* 0x2830 */ u16 nextMessage; // shown after the current one, 0xFFFF for none
    /* 0x2832 */ u8 unk_0x2832[3];
    /* 0x2835 */ u8 unk_0x2835; // handed to the information screen
    /* 0x2836 */ u8 unk_0x2836; // handed to the course select; 1 when coming from the start screen
    /* 0x2837 */ u8 unk_0x2837; // handed to the course select; 1 when the start screen's answer was yes
};

#endif
