#ifndef NAVI_D_MENUSTART_H
#define NAVI_D_MENUSTART_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_MENU_START_ANSWER_NUM 2

// What the player has decided.
enum NaviMenuStartResult {
    NAVI_MENU_START_RESULT_NONE = 0,
    NAVI_MENU_START_RESULT_ANSWERED = 1, // the answer is in NaviMenuStart::answer
    NAVI_MENU_START_RESULT_BACK = 2 // left with the cancel button
};

// Which question the screen asks (NaviMenuStart::mode).
enum NaviMenuStartMode {
    NAVI_MENU_START_MODE_INFORM = 0, // before the course select; "yes" opens the information screen
    NAVI_MENU_START_MODE_PLAY = 1    // after the course select; any answer goes on to the game
};

// NaviMenuStart::state: index into the state functions.
enum NaviMenuStartState {
    NAVI_MENU_START_STATE_SLIDE_IN,
    NAVI_MENU_START_STATE_SELECT, // the player moves the cursor
    NAVI_MENU_START_STATE_WAIT,   // until waitTimer has run out, then nextResult becomes the result
    NAVI_MENU_START_STATE_DONE
};

// The voices (dNavi_startStreamVoice) that ask the question in each NaviMenuStartMode.
#define NAVI_MENU_START_VOICE_PLAY 0x42
#define NAVI_MENU_START_VOICE_INFORM 0x46

// Numbers of the sound effects (fn_8002F358) played when the window slides in and out.
#define NAVI_MENU_START_SE_SLIDE_IN 0x9A
#define NAVI_MENU_START_SE_SLIDE_OUT 0x9C

// Message number of each mode's question.
#define NAVI_MENU_START_MESSAGE_INFORM 0x3CD
#define NAVI_MENU_START_MESSAGE_PLAY 0x289

#define NAVI_MENU_START_WAIT_FRAMES 8 // what waitTimer starts from

#define NAVI_MENU_START_J2D_SCREEN_SIZE 0x118 // sizeof(J2DScreen)
#define NAVI_MENU_START_SCREEN_FLAGS 0x100000 // J2DScreen::setPriority's flags for start.blo

// Tuning values of the start screen, registered with the HIO debug tool.
struct NaviMenuStartHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 unk_0x0C[4];
    /* 0x10 */ f32 windowStartOffsetY; // where the window slides in from
    /* 0x14 */ u8 windowSlideFrames;
    /* 0x18 */ f32 answerStartOffset; // where the answers slide in from, vertically
    /* 0x1C */ u8 answerSlideFrames;
    /* 0x1D */ u8 answerDelay; // frames between one answer and the next
    /* 0x1E */ u8 cursorBlinkFrames; // from one end of the cursor's blinking to the other
    /* 0x1F */ u8 cursorMaxAlpha;
    /* 0x20 */ u8 cursorMinAlpha;
}; // size 0x24

// The start screen, which asks a yes or no question ("start.blo", d_menuStart.cpp). The comments give the names
// of the panes.
struct NaviMenuStart {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* drawVtable;
    /* 0x08 */ void* screen; // J2DScreen
    /* 0x0C */ void* message; // writes message texts into the text panes
    /* 0x10 */ void* archive; // JKRArchive with the layout
    /* 0x14 */ J2DPane* windowPane; // p_kamiw
    /* 0x18 */ f32 windowX;
    /* 0x1C */ f32 windowY;
    /* 0x20 */ u8 windowAlpha;
    /* 0x24 */ J2DPane* textPane; // txt_01
    /* 0x28 */ J2DPane* textPicturePanes[2]; // pic_txt1, pic_txt2
    /* 0x30 */ J2DPane* answerPanes[NAVI_MENU_START_ANSWER_NUM]; // p_yw (yes), p_nw (no)
    /* 0x38 */ f32 answerX[NAVI_MENU_START_ANSWER_NUM];
    /* 0x40 */ f32 answerY[NAVI_MENU_START_ANSWER_NUM];
    /* 0x48 */ u8 answerAlphas[NAVI_MENU_START_ANSWER_NUM];
    /* 0x4C */ J2DPane* cursorPane; // p_curw
    /* 0x50 */ f32 cursorX;
    /* 0x54 */ f32 cursorY;
    /* 0x58 */ u8 answer; // under the cursor: 0 yes, 1 no
    /* 0x59 */ u8 cursorFrame; // of its blinking
    /* 0x5A */ u8 cursorFadingIn;
    /* 0x5C */ s16 frame; // of the opening or closing animation
    /* 0x5E */ u8 state; // index of the state function to run
    /* 0x5F */ u8 waitTimer; // frames until the state may go on
    /* 0x60 */ u8 nextResult; // becomes the result when the wait is over
    /* 0x61 */ u8 result; // NaviMenuStartResult
    /* 0x62 */ u8 buttonIconState; // state the owner hands to the button icon, 0 for no change
    /* 0x63 */ u8 mode; // NaviMenuStartMode, chosen by the owner: selects the message and the opening animation
}; // size 0x64

#endif
