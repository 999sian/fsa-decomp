#ifndef NAVI_D_INFORMATION_H
#define NAVI_D_INFORMATION_H

#include "types.h"
#include "Navi/d_pon.h" // J2DPane

// Tuning values of the information screen, registered with the HIO debug tool under
// a Japanese name that means "information screen" (lbl_8028D80C).
struct NaviInformationHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ s32 useCount; // screens alive
    /* 0x0C */ f32 windowSlideOffset; // where the windows slide in from and out to
    /* 0x10 */ u8 windowSlideFrames;
    /* 0x11 */ u8 unk_0x11[0x5B];
}; // size 0x6C

// The information screen, as far as it is known. It is a state machine: state picks a function,
// and one of those runs a second one that steps through stepState.
struct NaviInformation {
    /* 0x000 */ u8 unk_0x000[0xEC];
    /* 0x0EC */ s16 slideFrame; // of the panes sliding in or out
    /* 0x0EE */ u8 state; // index of the state function to run
    /* 0x0EF */ u8 unk_0x0EF[2];
    /* 0x0F1 */ u8 finished; // tells the owner to move on
    /* 0x0F2 */ u8 buttonIconState; // state the owner hands to the button icon, 0 for no change
    /* 0x0F4 */ J2DPane* windowPane;
    /* 0x0F8 */ f32 windowX;
    /* 0x0FC */ f32 windowY;
    /* 0x100 */ u8 windowAlpha;
    /* 0x104 */ u8 unk_0x104[0x28];
    /* 0x12C */ J2DPane* unk_0x12C;
    /* 0x130 */ u8 unk_0x130[0x20];
    /* 0x150 */ J2DPane* unk_0x150; // shown instead of unk_0x12C from step 0x2D on
    /* 0x154 */ u8 unk_0x154[0x35];
    /* 0x189 */ u8 stepState; // index of the step function to run
    /* 0x18A */ u8 unk_0x18A[0x39E];
    /* 0x528 */ u16 waitTimer; // frames until the step may go on
    /* 0x52A */ u8 unk_0x52A;
};

#endif
