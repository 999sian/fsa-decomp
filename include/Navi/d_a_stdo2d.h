#ifndef NAVI_D_A_STDO2D_H
#define NAVI_D_A_STDO2D_H

#include "types.h"
#include "Navi/d_menuScene.h" // NaviMenuScene, the owner of the 2D screens (HIO class: daStdo2d_HIO_c)

// Tuning values of the 2D screens (daStdo2d_HIO_c), registered with the HIO debug tool.
struct NaviStdo2dHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // slot in mDoHIO_root, negative when not registered
    /* 0x08 */ u8 unk_0x08[0x24];
    /* 0x2C */ u8 pulseFrames; // the map's pulsing pane: frames for one way
    /* 0x30 */ f32 pulseScaleMax;
    /* 0x34 */ f32 pulseScaleMin;
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ u8 targetPulseFrames; // the same for the next target's pane
    /* 0x3C */ f32 targetPulseScaleA;
    /* 0x40 */ f32 targetPulseScaleB;
    /* 0x44 */ u8 unk_0x44[0x4C];
}; // size 0x90

#endif
