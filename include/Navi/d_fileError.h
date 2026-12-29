#ifndef NAVI_D_FILEERROR_H
#define NAVI_D_FILEERROR_H

#include "types.h"

// The window that shows the memory card messages (d_fileError.cpp).

enum NaviMessageState {
    NAVI_MESSAGE_STATE_OPENED = 1, // set when a message is put up
    NAVI_MESSAGE_STATE_DONE = 2 // the player has answered or dismissed it
};

// Index of the window's state function (lbl_802887D8).
enum NaviMessageWindowProc {
    NAVI_MESSAGE_WINDOW_PROC_IDLE = 0,
    NAVI_MESSAGE_WINDOW_PROC_OPEN = 1,
    NAVI_MESSAGE_WINDOW_PROC_CLOSE = 2,
    NAVI_MESSAGE_WINDOW_PROC_INPUT_WAIT = 3, // until a button dismisses the message
    NAVI_MESSAGE_WINDOW_PROC_CHOICE = 4 // until the player has picked an answer
};

struct J2DPane;

#define NAVI_MESSAGE_WINDOW_SCREEN_SIZE 0x118 // sizeof(J2DScreen)
#define NAVI_MESSAGE_WINDOW_SCREEN_FLAGS 0x100000 // J2DScreen::setPriority's flags for error.blo
#define NAVI_MESSAGE_WINDOW_FRAME_PANES 5

// Tuning values of the message window, registered with the HIO debug tool.
struct NaviMessageWindowHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ u32 useCount; // windows alive
    /* 0x0C */ f32 offsetY; // where the window slides in from; it leaves the other way
    /* 0x10 */ u8 slideFrames;
    /* 0x11 */ u8 unk_0x11[0x13];
    /* 0x24 */ u8 autoCloseFrames; // how long a message that closes by itself stays
    /* 0x25 */ u8 unk_0x25[7];
}; // size 0x2C

// One of the two frames around the text. It is put together from five panes, which are stretched to fit it.
struct NaviMessageWindowFrame {
    /* 0x00 */ J2DPane* panes[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x14 */ u8 alpha[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x1C */ f32 width[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x30 */ f32 height[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x44 */ f32 x[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x58 */ f32 y[NAVI_MESSAGE_WINDOW_FRAME_PANES];
    /* 0x6C */ f32 centerX; // of the first pane
    /* 0x70 */ f32 centerY;
}; // size 0x74

// The window laid out by "error.blo". The comments give the names of the panes. Positions, sizes and alphas are
// the layout's own, kept to put the panes back.
struct NaviMessageWindow {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* archive; // JKRArchive with the layout
    /* 0x008 */ void* drawVtable;
    /* 0x00C */ void* screen; // J2DScreen
    /* 0x010 */ void* message; // writes the message into the text pane
    /* 0x014 */ J2DPane* windowPane; // p_kw, everything in the window
    /* 0x018 */ u8 windowAlpha;
    /* 0x01C */ f32 windowX;
    /* 0x020 */ f32 windowY;
    /* 0x024 */ NaviMessageWindowFrame outerFrame; // kami05, 08, 06, 09, 07
    /* 0x098 */ NaviMessageWindowFrame innerFrame; // kami00, 03, 01, 04, 02
    /* 0x10C */ J2DPane* textPane; // txt_00
    /* 0x110 */ u8 textAlpha;
    /* 0x114 */ f32 textWidth;
    /* 0x118 */ f32 textHeight; // of one line
    /* 0x11C */ f32 textX;
    /* 0x120 */ f32 textY;
    /* 0x124 */ f32 textCenterX;
    /* 0x128 */ f32 textCenterY;
    /* 0x12C */ char* text; // the text pane's string buffer
    /* 0x130 */ J2DPane* dummyPane; // p_dummyw, kept as large as the text pane
    /* 0x134 */ J2DPane* cursorPane; // p_curw
    /* 0x138 */ J2DPane* cursorParts[2]; // cursol02, cursol01
    /* 0x140 */ u8 cursorAlpha[2];
    /* 0x144 */ f32 unk_0x144[2]; // read from the cursor parts
    /* 0x14C */ f32 choiceX[2]; // where the cursor goes for each answer
    /* 0x154 */ u8 unk_0x154[4];
    /* 0x158 */ u8 choice; // 0 for the first answer, 1 for the second
    /* 0x159 */ u8 state; // NaviMessageState
    /* 0x15A */ s16 frame; // of the opening or closing animation
    /* 0x15C */ u8 noInput; // 1: stays up until it is closed from outside
    /* 0x15D */ u8 hasChoice; // the message asks for one of two answers
    /* 0x15E */ u8 autoCloseTimer; // frames left
    /* 0x15F */ u8 autoClose; // 1: closes by itself. Set for the "format done" message, cleared when a message has closed
    /* 0x160 */ u8 proc; // NaviMessageWindowProc
    /* 0x161 */ u8 unk_0x161[3];
    /* 0x164 */ s32 voice; // voice line that goes with the message, -1 for none
};

#endif
