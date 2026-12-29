#ifndef NAVI_JSYSTEM_VEC_H
#define NAVI_JSYSTEM_VEC_H

#include "types.h"

// Vec (dolphin/mtx.h), for the Navi sources that can't include the SDK's header.
struct NaviVec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

#endif
