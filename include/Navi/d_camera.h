#ifndef NAVI_D_CAMERA_H
#define NAVI_D_CAMERA_H

#include "types.h"
#include <dolphin/mtx.h>

// Values of NaviCamera::step: how far the current state function is. Any other value means it is running.
enum NaviCameraStep {
    NAVI_CAMERA_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_CAMERA_STEP_ENTER       // first call
};

// Bits of g_NaviCameraOrder: what the rest of the game asks of the camera.
#define NAVI_CAMERA_ORDER_VIEW_4 0x01 // use the views from index 4 on
#define NAVI_CAMERA_ORDER_VIEW_8 0x02 // use the views from index 8 on
#define NAVI_CAMERA_ORDER_MOVE 0x04   // move to a given view in a given time
#define NAVI_CAMERA_ORDER_HOLD 0x10   // stay in NaviCamera_stateHold

// Values of g_NaviCameraStatus: what the camera is doing.
#define NAVI_CAMERA_STATUS_REST 0   // it has reached the view it was heading for
#define NAVI_CAMERA_STATUS_ORDER 1  // it is carrying out an order (move or hold)
#define NAVI_CAMERA_STATUS_EASING 2 // it is easing towards a view
#define NAVI_CAMERA_STATUS_MOVED 4  // the ordered move is over

struct NaviCamera;
typedef BOOL (NaviCamera::*NaviCameraStateFunc)(int);

// The game's camera. It is a state machine run by a single state function.
struct NaviCamera {
    /* 0x000 */ u8 unk_0x000[0xC8];
    /* 0x0C8 */ f32 near;
    /* 0x0CC */ f32 far;
    /* 0x0D0 */ f32 fovy;
    /* 0x0D4 */ f32 aspect;
    /* 0x0D8 */ Vec eye;
    /* 0x0E4 */ Vec center;
    /* 0x0F0 */ Vec up;
    /* 0x0FC */ s16 bank;
    /* 0x0FE */ u8 unk_0x0FE[2];
    /* 0x100 */ Mtx44 projMtx;
    /* 0x140 */ Mtx viewMtx;
    /* 0x170 */ Mtx invViewMtx;
    /* 0x1A0 */ Mtx44 projViewMtx;
    /* 0x1E0 */ Mtx viewMtxNoTrans; // viewMtx without its translation
    /* 0x210 */ u8 unk_0x210[0x28];
    /* 0x238 */ u8 phase[8];        // how far the loading of its files is (request_of_phase_process_class)
    /* 0x240 */ u8 unk_0x240[0x24];
    /* 0x264 */ NaviCameraStateFunc stateFunc;
    /* 0x270 */ u8 unk_0x270[0x24];
    /* 0x294 */ Vec eyeStep;    // added to eye each frame of an ordered move
    /* 0x2A0 */ Vec centerStep; // added to center each frame of an ordered move
    /* 0x2AC */ u8 unk_0x2AC[0x54];
    /* 0x300 */ s8 step;        // NaviCameraStep
    /* 0x301 */ u8 view;        // index of the current view
    /* 0x302 */ u8 prevView;    // view of the frame before
    /* 0x303 */ u8 unk_0x303;
    /* 0x304 */ s16 timers[4];  // for the state function; cleared when it changes
    /* 0x30C */ f32 values[2];  // for the state function; cleared when it changes
};

#endif
