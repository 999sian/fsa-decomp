#ifndef NAVI_F_OP_VIEW_H
#define NAVI_F_OP_VIEW_H

#include "types.h"
#include "dolphin/mtx.h"

// The SDK's names for the symbols that still have placeholder names:
//   fn_801C5D74   PSMTXCopy
//   fn_801C5E74   PSMTXInverse
//   fn_801C6760   C_MTXPerspective

// view_class (The Wind Waker's f_op/f_op_view.h): how the scene is seen, the base of camera_class.
struct NaviView {
    /* 0x000 */ u8 unk_0x000[0xC8]; // leafdraw_class
    /* 0x0C8 */ f32 near;
    /* 0x0CC */ f32 far;
    /* 0x0D0 */ f32 fovy; // in degrees
    /* 0x0D4 */ f32 aspect;
    /* 0x0D8 */ Vec eye;
    /* 0x0E4 */ Vec center; // the point looked at
    /* 0x0F0 */ Vec up;
    /* 0x0FC */ s16 bank; // roll, 0x10000 for a full turn
    /* 0x0FE */ u8 unk_0x0FE[2];
    /* 0x100 */ Mtx44 projMtx;
    /* 0x140 */ Mtx viewMtx;
    /* 0x170 */ Mtx invViewMtx;
    /* 0x1A0 */ Mtx44 projViewMtx;
    /* 0x1E0 */ Mtx viewMtxNoTrans; // the view's rotation only
}; // size 0x210

#endif
