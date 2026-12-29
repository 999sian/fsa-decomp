#ifndef NAVI_D_TEROP_H
#define NAVI_D_TEROP_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_TEROP_MESSAGE_NUM 4
#define NAVI_TEROP_NO_MESSAGE -1

// What the caption is doing, in the order of its state functions.
enum NaviTeropState {
    NAVI_TEROP_STATE_IDLE,
    NAVI_TEROP_STATE_FADE_IN,
    NAVI_TEROP_STATE_FADE_OUT
};

// Tuning values of the "terop.blo" screen, registered with the HIO debug tool.
struct NaviTeropHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ u8 fadeFrames;
    /* 0x10 */ f32 scrollSpeed; // per frame
}; // size 0x14

// The scrolling caption ("telop") laid out by "terop.blo". The comments give the names of the
// panes. Its messages scroll from right to left, one after the other.
struct NaviTeropScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* archive; // JKRArchive with the layout
    /* 0x08 */ void* drawVtable;
    /* 0x0C */ void* screen; // J2DScreen
    /* 0x10 */ void* message; // writes message texts into the text panes
    /* 0x14 */ J2DPane* backPane; // terop_un
    /* 0x18 */ J2DPane* textPane; // terop, a J2DTextBox
    /* 0x1C */ J2DPane* iconPanes[2]; // pic_txt1, pic_txt2
    /* 0x24 */ u8 backAlpha;
    /* 0x25 */ u8 textAlphas[3]; // of textPane, then iconPanes
    /* 0x28 */ char* textBuffer;
    /* 0x2C */ f32 scrollStartX; // where a message comes in: the right edge of backPane
    /* 0x30 */ f32 scrollX; // how far the text has moved left from there
    /* 0x34 */ u8 messageIndex; // next one of messageIds to show
    /* 0x38 */ f32 fontSizeX;
    /* 0x3C */ f32 fontSizeY;
    /* 0x40 */ s32 messageIds[NAVI_TEROP_MESSAGE_NUM]; // NAVI_TEROP_NO_MESSAGE for none
    /* 0x50 */ u8 fadeFrame;
    /* 0x51 */ u8 hidden;
    /* 0x52 */ u8 state; // NaviTeropState, index of the state function to run
}; // size 0x54

#endif
