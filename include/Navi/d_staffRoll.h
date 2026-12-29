#ifndef NAVI_D_STAFFROLL_H
#define NAVI_D_STAFFROLL_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane, NaviPonFade, NaviPonCurve

// What the symbols that still have placeholder names are:
//   fn_8011093C    creates the screen
//   fn_80110A54    finds the panes
//   StaffRollScreen_reset    puts the panes and the first messages in place
//   fn_80111170    runs the current state's function for one frame
//   lbl_8028F100   the state functions, by StaffRollState:
//     fn_801111A8    STAFF_ROLL_STATE_FADE_IN
//     fn_80111248    STAFF_ROLL_STATE_WAIT_SCROLL
//     fn_8011126C    STAFF_ROLL_STATE_SCROLL
//     fn_801115C4    STAFF_ROLL_STATE_WAIT_STREAM
//     fn_80111648    STAFF_ROLL_STATE_FADE_OUT
//     fn_801116EC    STAFF_ROLL_STATE_WAIT_END
//     fn_80111718    STAFF_ROLL_STATE_END
//   StaffRollScreen_fadeFilter    fades the filter pane for one frame (frame, frames, NaviPonCurve, NaviPonFade);
//                  returns 1 once the frame is past the last one
//   fn_801118D8    the rate, 0-1, of a fade (frames, frame, NaviPonCurve)
//   fn_801117DC    puts the screen into a draw list
//   StaffRollScreen_delete    deletes the screen's contents
//   fn_80111B00    draws the screen
//   g_staffRollHIO   the StaffRollHIO
//
// and those it uses of other files:
//   fn_8002F228    starts a stream on channel 0 (stream ID)
//   fn_8002F2E0    whether that stream is playing on channel 0
//   fn_8002F308    fades out the streams (frames)
//   fn_80060820    dDlst_list_c::wipeIn (speed)
//   fn_80060794    dDlst_list_c::set, adds a drawable to a 2D list
//   lbl_802FF140   dDlst_list_c::mWipe, a wipe is under way
//   JFWDisplay_sManager   JFWDisplay::sManager

#define STAFF_ROLL_PAGE_NUM 2
#define STAFF_ROLL_LINE_NUM 13 // text lines on each page

// The messages that hold the credits' lines.
#define STAFF_ROLL_FIRST_MESSAGE 0x33E
#define STAFF_ROLL_LAST_MESSAGE 0x3CC

// The stream that plays during the credits.
#define STAFF_ROLL_STREAM_ID 0x27

// StaffRollScreen::state: index into the state functions.
enum StaffRollState {
    STAFF_ROLL_STATE_FADE_IN,
    STAFF_ROLL_STATE_WAIT_SCROLL,
    STAFF_ROLL_STATE_SCROLL,
    STAFF_ROLL_STATE_WAIT_STREAM, // until the stream has ended
    STAFF_ROLL_STATE_FADE_OUT,
    STAFF_ROLL_STATE_WAIT_END,
    STAFF_ROLL_STATE_END
};

// Tuning values of the staff roll, registered with the HIO debug tool.
struct StaffRollHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ u32 useCount; // screens alive
    /* 0x0C */ u8 fadeInFrames;
    /* 0x0D */ u8 scrollDelay; // frames between the fade-in and the start of the scroll
    /* 0x0E */ u8 endDelay; // frames to wait once the last line is in place
    /* 0x10 */ f32 scrollSpeed; // per frame
}; // size 0x14

// JKRArchive: the virtual functions, in vtable order (JSystem/JKernel/JKRFileLoader.h).
struct StaffRollArchive {
    /* 0x08 */ virtual void destroy(); // ~JKRArchive
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual void becomeCurrent();
    /* 0x14 */ virtual void getResource(); // by path
    /* 0x18 */ virtual void getTypedResource(); // by type and name
    /* 0x1C */ virtual void readResource(); // by path
    /* 0x20 */ virtual void readTypedResource(); // by type and name
    /* 0x24 */ virtual void removeResourceAll();
};

// J2DScreen, which is only deleted here.
struct StaffRollJ2DScreen {
    /* 0x08 */ virtual void destroy(s32 freeMemory); // ~J2DScreen
};

// The credits, laid out by "staff_roll.blo": two pages of text lines scroll up in turns, and a page that has left
// the screen is filled with the next lines. The comments give the names of the panes.
struct StaffRollScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ StaffRollArchive* archive; // JKRArchive with the layout
    /* 0x008 */ void* drawVtable; // the part of the screen that goes into the draw lists
    /* 0x00C */ StaffRollJ2DScreen* screen;
    /* 0x010 */ void* message; // writes message texts into the text panes
    /* 0x014 */ J2DPane* staffPane; // p_staff
    /* 0x018 */ f32 staffY;
    /* 0x01C */ J2DPane* pagePanes[STAFF_ROLL_PAGE_NUM]; // p_page01, p_page02
    /* 0x024 */ f32 pageX[STAFF_ROLL_PAGE_NUM];
    /* 0x02C */ f32 pageY[STAFF_ROLL_PAGE_NUM];
    /* 0x034 */ J2DPane* linePanes[STAFF_ROLL_PAGE_NUM][STAFF_ROLL_LINE_NUM]; // TEXT_001..TEXT_026
    /* 0x09C */ char* lineBuffers[STAFF_ROLL_PAGE_NUM][STAFF_ROLL_LINE_NUM];
    /* 0x104 */ u8 page; // the page that leaves the screen next
    /* 0x108 */ u32 messageNo; // the next line's message
    /* 0x10C */ u32 lastMessageNo;
    /* 0x110 */ J2DPane* filterPane; // filter
    /* 0x114 */ u8 filterAlpha; // the filter pane's alpha in the layout
    /* 0x116 */ s16 fadeFrame;
    /* 0x118 */ u8 state; // StaffRollState
    /* 0x119 */ u8 lastLineSet; // the last message is in a line
    /* 0x11A */ u8 lastLinePage; // where it is
    /* 0x11B */ u8 lastLine;
    /* 0x11C */ u8 waitTimer;
    /* 0x11D */ u8 drawOnTop; // go into a later draw list, once the credits have ended
    /* 0x11E */ u8 finished; // tells the owner to move on
}; // size 0x120

// JUTFader: covers the whole screen.
struct StaffRollFader {
    /* 0x08 */ virtual void destroy(); // ~JUTFader
    /* 0x0C */ virtual void startFadeIn(s32 frames);
    /* 0x10 */ virtual void startFadeOut(s32 frames);
};

// JFWDisplay, as far as the staff roll uses it.
struct StaffRollDisplay {
    /* 0x0 */ void* vtable;
    /* 0x4 */ StaffRollFader* fader;
};

#endif
