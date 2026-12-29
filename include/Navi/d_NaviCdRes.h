#ifndef NAVI_D_NAVICDRES_H
#define NAVI_D_NAVICDRES_H

#include "types.h"

// Plain-struct views of the classes. Their real names come from the game's RTTI:
// d_NaviCdRes_c and dDlst_NAVICDRES_c (a dDlst_base_c).

#define NAVI_CD_RES_DRAW_NUM 4

// Draw list entry that draws one 2D screen.
struct NaviCdResDraw {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* screen; // J2DScreen
}; // size 0x8

struct NaviCdRes {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ NaviCdResDraw draws[NAVI_CD_RES_DRAW_NUM];
    // more members follow
};

#endif
