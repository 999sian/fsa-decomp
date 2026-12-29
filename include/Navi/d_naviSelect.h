#ifndef NAVI_D_NAVISELECT_H
#define NAVI_D_NAVISELECT_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

#define NAVI_SELECT_CHOICE_NUM 3

// What to do with a pane's alpha while it slides.
enum NaviSelectFade {
    NAVI_SELECT_FADE_IN,
    NAVI_SELECT_FADE_OUT,
    NAVI_SELECT_FADE_NONE
};

// NaviSelectScreen::state: index into the state functions.
enum NaviSelectState {
    NAVI_SELECT_STATE_WAIT_PLAYERS, // until somebody takes part
    NAVI_SELECT_STATE_SELECT, // the players move the cursor
    NAVI_SELECT_STATE_DONE, // does nothing
    NAVI_SELECT_STATE_MOVED, // for decideWaitFrames after the cursor has moved
    NAVI_SELECT_STATE_WAIT_VOICE, // until the voice has finished, then DONE
    NAVI_SELECT_STATE_CANCEL_VOICE, // the same for the voice of the cancel button, then CANCEL_WAIT
    NAVI_SELECT_STATE_CANCEL_WAIT, // until waitTimer has run out, then DONE
    NAVI_SELECT_STATE_RESTART // shows the cursor again and goes back to SELECT
};

#define NAVI_SELECT_J2D_SCREEN_SIZE 0x118 // sizeof(J2DScreen)
#define NAVI_SELECT_SCREEN_FLAGS 0x100000 // J2DScreen::setPriority's flags for navi_select.blo

// Tuning values of the "navi_select.blo" screen, registered with the HIO debug tool.
struct NaviSelectHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 backOffsetX; // where the back pane slides out to
    /* 0x10 */ u8 backSlideFrames;
    /* 0x11 */ u8 backDelay; // frames between the title pane and the back pane
    /* 0x14 */ f32 titleOffsetY; // where the title pane slides in from and out to
    /* 0x18 */ u8 titleSlideFrames;
    /* 0x19 */ u8 textFadeFrames;
    /* 0x1A */ u8 unk_0x1A;
    /* 0x1B */ u8 decideWaitFrames;
};

// J2DAnmBase, with the destructor that deletes it.
struct NaviSelectAnm {
    /* 0x08 */ virtual ~NaviSelectAnm();
    /* 0x0C */ virtual void searchUpdateMaterialID(void* screen);

    /* 0x04 */ u8 attribute;
    /* 0x06 */ s16 totalFrameCount;
    /* 0x08 */ f32 currentFrame;
    /* 0x0C */ s32 kind; // J2DAnmKind
};

// JKRArchive's virtual functions, as far as the screen uses them.
struct NaviSelectArchive {
    /* 0x08 */ virtual ~NaviSelectArchive();
    /* 0x0C */ virtual void vfunc_0C();
    /* 0x10 */ virtual void vfunc_10();
    /* 0x14 */ virtual void vfunc_14();
    /* 0x18 */ virtual void vfunc_18();
    /* 0x1C */ virtual void vfunc_1C();
    /* 0x20 */ virtual void vfunc_20();
    /* 0x24 */ virtual void removeResourceAll();
};

// The screen laid out by "navi_select.blo". The comments give the names of the panes.
struct NaviSelectScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* drawVtable;
    /* 0x08 */ void* screen; // J2DScreen
    /* 0x0C */ void* message; // writes message texts into the text panes
    /* 0x10 */ void* archive; // JKRArchive with the layout and its animations
    /* 0x14 */ J2DPane* backPane; // p_bw
    /* 0x18 */ f32 backX;
    /* 0x1C */ f32 backY;
    /* 0x20 */ u8 backAlpha;
    /* 0x24 */ J2DPane* titlePane; // p_titw
    /* 0x28 */ f32 titleX;
    /* 0x2C */ f32 titleY;
    /* 0x30 */ u8 titleAlpha;
    /* 0x34 */ J2DPane* cursorPane; // p_curw
    /* 0x38 */ f32 cursorX;
    /* 0x3C */ f32 cursorY;
    /* 0x40 */ u8 choice; // which of the three frames is selected
    /* 0x41 */ u8 unk_0x41;
    /* 0x44 */ void* cursorAnm; // J2DAnmBase, "cursol.bva"
    /* 0x48 */ s32 cursorAnmFrame;
    /* 0x4C */ J2DPane* textBasePane; // p_txtw
    /* 0x50 */ J2DPane* textPane; // txt01
    /* 0x54 */ char* textBuffer;
    /* 0x58 */ J2DPane* wakuPanes[NAVI_SELECT_CHOICE_NUM]; // p_waku1w..p_waku3w
    /* 0x64 */ J2DPane* waku03Pane; // waku03
    /* 0x68 */ J2DPane* face03Pane; // face03
    /* 0x6C */ J2DPane* hatenaPane; // hatena, shown instead of face03
    /* 0x70 */ void* zoomAnms[NAVI_SELECT_CHOICE_NUM]; // J2DAnmBase, "zoom.bck"
    /* 0x7C */ s32 zoomAnmFrames[NAVI_SELECT_CHOICE_NUM];
    /* 0x88 */ u8 zoomModes[NAVI_SELECT_CHOICE_NUM]; // 0: still, 1: forwards, else backwards
    /* 0x8C */ J2DPane* proPane; // p_prow
    /* 0x90 */ J2DPane* namePanes[2]; // name1_1, name1_2
    /* 0x98 */ u8 nameAlphas[2];
    /* 0x9C */ char* nameBuffers[2];
    /* 0xA4 */ J2DPane* infoPanes[2]; // txt03, txt04
    /* 0xAC */ u8 infoAlphas[2];
    /* 0xB0 */ char* infoBuffers[2];
    /* 0xB8 */ u8 textSide; // which name and info pane of the two is shown
    /* 0xB9 */ u8 textFading; // cross-fading to the other side
    /* 0xBA */ u8 textFadeFrame;
    /* 0xBC */ J2DPane* newPane; // p_neww
    /* 0xC0 */ f32 newX;
    /* 0xC4 */ f32 newY;
    /* 0xC8 */ u8 newAlpha;
    /* 0xCC */ J2DPane* new0Pane; // new0
    /* 0xD0 */ J2DPane* new1Pane; // new1
    /* 0xD4 */ u8 state; // index of the state function to run
    /* 0xD8 */ void* newAnm; // J2DAnmBase, a .bpk
    /* 0xDC */ s32 newAnmFrame;
    /* 0xE0 */ u8 unk_0xE0;
    /* 0xE1 */ u8 unk_0xE1;
    /* 0xE2 */ s16 slideFrame; // frame of the slide in or out, shared by back and title
    /* 0xE4 */ u8 unk_0xE4;
    /* 0xE5 */ u8 waitTimer;
    /* 0xE6 */ u8 unk_0xE6;
};

#endif
