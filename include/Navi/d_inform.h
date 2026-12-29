#ifndef NAVI_D_INFORM_H
#define NAVI_D_INFORM_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane
#include "Navi/JSystem/J2DScreen.h" // NaviJ2DAnmBase

// What the symbols that still have placeholder names are:
//   fn_800FFBCC  d_Inform_c move: runs the state function
//   fn_800FFD58  state function of the guide: reads the controllers and runs the step function
//   fn_800FFEF0  guide step NAVI_INFORM_GUIDE_STEP_SKIP
//   fn_80100524  guide step NAVI_INFORM_GUIDE_STEP_CLOSE_FIRST
//   fn_801038C8  state NAVI_INFORM_STATE_PAGE
//   fn_80104198  asks for the button icon (buttonIconState) that goes with the new pageNo
//   fn_80104584  state NAVI_INFORM_STATE_NEXT_PAGE_OUT
//   fn_80104638  state NAVI_INFORM_STATE_NEXT_PAGE_IN
//   fn_801046F0  state NAVI_INFORM_STATE_PREV_PAGE_OUT
//   fn_801047A4  state NAVI_INFORM_STATE_PREV_PAGE_IN
//   fn_80104858  state NAVI_INFORM_STATE_TURN_OUT
//   fn_80104914  state NAVI_INFORM_STATE_TURN_IN
//   fn_80106CBC  frees the old page's screens and creates those of pageNo and pageSide
//   fn_80107F20  shows the panes that are hidden while a page slides
//   fn_80108928  slides and fades the page to a frame between two offsets; 1 past the last frame
//   lbl_8028D704  the voice line of each page and side: s32 [5][2]
//   fn_801086F8  slides the first window to a frame between two offsets; 1 past the last frame
//   fn_80108810  the same for the second window
//   lbl_8028DD1C  the state functions
//   lbl_8028E250  the guide's step functions
//   lbl_802C5A84  the tuning values: NaviInformHIO

#define NAVI_INFORM_DRAW_NUM 11

#define NAVI_INFORM_PAGE_NUM 5
#define NAVI_INFORM_PAGE_SIDE_NUM 2

// Some of the states (NaviInform::state).
enum NaviInformState {
    NAVI_INFORM_STATE_PAGE = 0x8,          // a page is shown and reads the buttons
    NAVI_INFORM_STATE_NEXT_PAGE_OUT = 0x9, // the page slides out to the right
    NAVI_INFORM_STATE_NEXT_PAGE_IN = 0xA,  // the next one slides in from the left
    NAVI_INFORM_STATE_PREV_PAGE_OUT = 0xB, // the page slides out to the left
    NAVI_INFORM_STATE_PREV_PAGE_IN = 0xC,  // the previous one slides in from the right
    NAVI_INFORM_STATE_TURN_OUT = 0xD,      // the page slides out vertically
    NAVI_INFORM_STATE_TURN_IN = 0xE        // and its other side slides in
};

// Some of the guide's steps (NaviInform::guideStep).
enum NaviInformGuideStep {
    NAVI_INFORM_GUIDE_STEP_WAIT_OPEN = 0x1,   // before the first window slides in
    NAVI_INFORM_GUIDE_STEP_CLOSE_FIRST = 0xC, // the first window slides out
    NAVI_INFORM_GUIDE_STEP_SECOND = 0xD,      // from here on the second window is used
    NAVI_INFORM_GUIDE_STEP_REOPEN_SECOND = 0x2D, // the second window slides back in after the voice line
    NAVI_INFORM_GUIDE_STEP_REOPEN_WAIT = 0x2E,   // and waits there for waitTimer
    NAVI_INFORM_GUIDE_STEP_LAST_PAGE_END = 0x43,
    NAVI_INFORM_GUIDE_STEP_CLOSE_SECOND = 0x44, // the second window slides out
    NAVI_INFORM_GUIDE_STEP_SKIP = 0x4A
};

// Tuning values of the information screen, as far as they are known.
struct NaviInformHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ f32 windowOffset; // where the guide's windows slide out to and in from
    /* 0x10 */ u8 windowFrames;  // length of that slide
    /* 0x11 */ u8 unk_0x11[0x23];
    /* 0x34 */ f32 pageOffsetX; // where a page slides out to and in from, sideways
    /* 0x38 */ f32 pageOffsetY; // and when it is turned over
    /* 0x3C */ u8 pageFrames;   // length of those slides
    /* 0x3D */ u8 unk_0x3D[0x2F];
}; // size 0x6C

// dDlst_INFORM_c: a display list entry that draws one 2D screen.
struct NaviInformDraw {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* screen; // J2DScreen
};

// d_Inform_c: the information screen, as far as it is known.
struct NaviInform {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u32 unk_0x004;
    /* 0x008 */ NaviInformDraw draws[NAVI_INFORM_DRAW_NUM];
    /* 0x060 */ void* message; // writes message texts into the text panes; set by the owner
    /* 0x064 */ u8 unk_0x064[0x70];
    /* 0x0D4 */ J2DPane* firstWindow; // p_bw, the guide's first window
    /* 0x0D8 */ f32 firstWindowX;     // where it rests
    /* 0x0DC */ f32 firstWindowY;
    /* 0x0E0 */ u8 firstWindowAlpha;
    /* 0x0E4 */ J2DPane* unk_0x0E4; // in the first window until it slides back in
    /* 0x0E8 */ J2DPane* unk_0x0E8; // and from then on
    /* 0x0EC */ s16 slideFrame; // frame of the slide or fade being played
    /* 0x0EE */ u8 state; // index of the state function to run
    /* 0x0EF */ u8 stepTimer; // frames left in the guide step
    /* 0x0F0 */ u8 unk_0x0F0;
    /* 0x0F1 */ u8 finished; // 1 tells the owner to move on
    /* 0x0F2 */ u8 buttonIconState; // state the owner puts the button icon in (NaviButtonIcon::state), 0 to leave it
    /* 0x0F3 */ u8 unk_0x0F3;
    /* 0x0F4 */ J2DPane* secondWindow;
    /* 0x0F8 */ f32 secondWindowX; // where it rests
    /* 0x0FC */ f32 secondWindowY;
    /* 0x100 */ u8 secondWindowAlpha;
    /* 0x104 */ J2DPane* unk_0x104;
    /* 0x108 */ u8 unk_0x108[8];
    /* 0x110 */ J2DPane* unk_0x110;
    /* 0x114 */ J2DPane* unk_0x114;
    /* 0x118 */ u8 unk_0x118[4];
    /* 0x11C */ J2DPane* unk_0x11C;
    /* 0x120 */ NaviJ2DAnmBase* guideAnm; // animates draws[2].screen
    /* 0x124 */ s32 guideAnmFrame;
    /* 0x128 */ J2DPane* unk_0x128;
    /* 0x12C */ u8 unk_0x12C[0x5C];
    /* 0x188 */ u8 unk_0x188; // 1 from the end of a page until the next one starts
    /* 0x189 */ u8 guideStep; // index of the guide's step function to run
    /* 0x18A */ u8 skippedStep; // the step that was running when the guide was skipped
    /* 0x18B */ u8 unk_0x18B;
    /* 0x18C */ u16 guideInput; // not 0: go on to the next page now
    /* 0x18E */ u16 skipInput; // not 0: skip the guide
    /* 0x190 */ u8 stampsFlying; // stamps have to be deleted when the page is left
    /* 0x191 */ u8 unk_0x191[7];
    /* 0x198 */ J2DPane* pagePane; // holds the page, slides in and out
    /* 0x19C */ f32 pageX;         // where it rests
    /* 0x1A0 */ f32 pageY;
    /* 0x1A4 */ u8 pageAlpha;
    /* 0x1A5 */ u8 unk_0x1A5[0x7B];
    /* 0x220 */ J2DPane* prevMessagePane; // last page: shown when there is a message before this one
    /* 0x224 */ J2DPane* nextMessagePane; // and when there is one after it
    /* 0x228 */ J2DPane* unk_0x228;
    /* 0x22C */ u8 unk_0x22C[0xC];
    /* 0x238 */ J2DPane* messagePanes[2]; // cross-faded
    /* 0x240 */ char* messageBuffers[2];
    /* 0x248 */ u8 messageAlphas[2];
    /* 0x24A */ u8 unk_0x24A[2];
    /* 0x24C */ J2DPane* messageIconPanes[2]; // given to the message writer with messagePanes, cross-faded with them
    /* 0x254 */ u8 messageIconAlphas[2];
    /* 0x256 */ u8 messageIndex; // which of the two panes is shown
    /* 0x257 */ u8 messageNo; // which text to write
    /* 0x258 */ u8 messageNum; // how many texts there are
    /* 0x259 */ u8 messageFading;
    /* 0x25A */ u8 messageFadeFrame;
    /* 0x25B */ u8 unk_0x25B;
    /* 0x25C */ J2DPane* prevPagePane; // hidden while a page slides
    /* 0x260 */ u8 unk_0x260[8];
    /* 0x268 */ J2DPane* nextPagePane; // the same
    /* 0x26C */ u8 unk_0x26C[0x1ED];
    /* 0x459 */ s8 oldPageNo; // the page that was left
    /* 0x45A */ s8 pageNo;   // the page that is shown, 0 to 4
    /* 0x45B */ u8 pageSide; // which side of the page is shown, 0 or 1
    /* 0x45C */ u8 unk_0x45C[0x3C];
    /* 0x498 */ J2DPane* helpPanes[2]; // a second cross-faded message
    /* 0x4A0 */ u8 helpAlphas[2];
    /* 0x4A2 */ u8 unk_0x4A2[2];
    /* 0x4A4 */ char* helpBuffers[2];
    /* 0x4AC */ J2DPane* helpIconPanes[2][4]; // given to the message writer with helpPanes
    /* 0x4CC */ s8 helpColumn; // helpColumn and helpRow choose the text to write
    /* 0x4CD */ s8 helpRow;
    /* 0x4CE */ u8 unk_0x4CE[0x56];
    /* 0x524 */ u8 helpIndex; // which of the two panes is shown
    /* 0x525 */ u8 helpFading;
    /* 0x526 */ u8 helpFadeFrame;
    /* 0x527 */ u8 unk_0x527;
    /* 0x528 */ u16 waitTimer; // frames until the step may go on
    /* 0x52A */ u8 unk_0x52A; // set by the owner
    /* 0x52B */ u8 unk_0x52B;
}; // size 0x52C

#endif
