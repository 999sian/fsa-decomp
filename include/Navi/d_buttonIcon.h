#ifndef NAVI_D_BUTTONICON_H
#define NAVI_D_BUTTONICON_H

#include "types.h"

// The button icon of "botan.blo" (d_buttonIcon.cpp), as far as it is known.
struct NaviButtonIcon {
    /* 0x00 */ u8 unk_0x00[8];
    /* 0x08 */ void* screen;   // J2DScreen of botan.blo
    /* 0x0C */ void* archive;  // JKRArchive the screen and its animation come from
    /* 0x10 */ void* basePane; // "p_basew", the pane that slides
    /* 0x14 */ f32 baseY;      // where basePane is in the layout
    /* 0x18 */ void* aPane;    // "p_aw"
    /* 0x1C */ void* bPane;    // "p_bw"
    /* 0x20 */ void* wordPane; // "word_a"
    /* 0x24 */ void* ketteiPane; // "kettei" (confirm)
    /* 0x28 */ void* modoruPane; // "modoru" (go back)
    /* 0x2C */ void* lightAnm;   // botanLight.bpk
    /* 0x30 */ s32 lightAnmFrame; // of botanLight.bpk
    /* 0x34 */ u8 playLightAnm;
    /* 0x35 */ u8 lightRequested; // start the light animation once the icon has slid in
    /* 0x36 */ u8 hasLight; // the button shown now is one that lights up
    /* 0x37 */ u8 state; // index of the state function to run, 0 when idle
    /* 0x38 */ u8 slideFrame;
};

// Some of the icon's states (NaviButtonIcon::state), named after who asks for them.
enum NaviButtonIconState {
    NAVI_BUTTON_ICON_STATE_INFORM_FRONT_PAGE = 8, // leaving for page 0 or 1 of the information screen
    NAVI_BUTTON_ICON_STATE_INFORM_BACK_PAGE = 9   // for page 2 or 3, or when the screen is left
};

// The icon's settings object (g_buttonIconHIO), as far as it is known.
struct NaviButtonIconHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childID;     // its number in the debug menu, negative while it isn't there
    /* 0x08 */ s32 userCount;  // button icons using it
    /* 0x0C */ u8 slideFrames; // how long a slide takes
    /* 0x10 */ f32 slideOffset; // from the icon's place to where it is hidden
};

// Number of the sound effect (fn_8002F358) played when a button that lights up slides in.
#define NAVI_BUTTON_ICON_SE_SLIDE_IN 0x2E


#endif
