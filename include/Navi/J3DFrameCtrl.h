#ifndef NAVI_J3DFRAMECTRL_H
#define NAVI_J3DFRAMECTRL_H

#include "types.h"

// J3DFrameCtrl (JSystem/J3D/J3DAnimation.h): plays an animation back.
struct NaviJ3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 attribute; // loop mode
    /* 0x05 */ u8 state;     // bit 0: the animation stopped at its end
    /* 0x06 */ s16 start;
    /* 0x08 */ s16 end;
    /* 0x0A */ s16 loop;     // the frame a loop starts over from
    /* 0x0C */ f32 rate;     // frames per update; negative: plays backwards
    /* 0x10 */ f32 frame;
}; // size 0x14

#endif
