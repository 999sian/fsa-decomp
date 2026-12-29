#ifndef NAVI_D_A_ROULETTE_H
#define NAVI_D_A_ROULETTE_H

#include "types.h"
#include "sdk/Dolphin/vec.h"
#include "Navi/d_npc.h" // NaviMcaMorf and NaviNpcMatAnm

// What the symbols that still have placeholder names are:
//   fn_8006B240  createHeap: builds the models and their animations
//   fn_8006C404  the part of execute that all the states share
//   fn_8006C5B0  setState
//   fn_8006C5FC  runs the state's functions
//   fn_8006C664  setMtx
//   fn_8006C950  starts the models' first animations
//   fn_8006C9F4  startResultAnm: starts the animations that show a result
//   fn_8006CA98  endResultAnm: starts the animations that put the result away
//   dNpc_setAnm  starts an animation of an archive on a mDoExt_McaMorf:
//                (morf, arcName, resIndex, loopMode, morfFrames, speed, startFrame, endFrame)
//   lbl_80280248  "roulette2", the archive with the wheel's files
//   lbl_802802A8  startResultAnm's animation of each model (resource index, -1: none)
//   lbl_802802C8  the same for endResultAnm
//   lbl_80300460  0.0f
//   lbl_80300448  1.0f
//   lbl_80300464  -1.0f

#define NAVI_ROULETTE_MODEL_NUM 9
// The first models are animated together when the wheel shows a result.
#define NAVI_ROULETTE_RESULT_MODEL_NUM 8

// The wheel turns through a full s16/u16 circle and clicks once per 1/16 turn,
// in the middle of each segment.
#define NAVI_ROULETTE_CLICK_ANGLE 0x1000
#define NAVI_ROULETTE_CLICK_OFFSET (NAVI_ROULETTE_CLICK_ANGLE / 2)
#define NAVI_ROULETTE_CLICK_MASK 0xf000

// Where the wheel's tuning values are in lbl_802BF814.
#define NAVI_ROULETTE_HIO_OFFSET 0x1bc

// Values of NaviRoulette::state.
enum NaviRouletteState {
    NAVI_ROULETTE_STATE_INIT,
    NAVI_ROULETTE_STATE_WAIT,       // until it is time to spin
    NAVI_ROULETTE_STATE_SPEED_UP,
    NAVI_ROULETTE_STATE_SPIN,       // at full speed
    NAVI_ROULETTE_STATE_SLOW_DOWN,
    NAVI_ROULETTE_STATE_STOPPED,
    NAVI_ROULETTE_STATE_END         // shrinks away
};

// Tuning values of the wheel, registered with the HIO debug tool.
struct NaviRouletteHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 offset[3]; // from the camera's target
    /* 0x10 */ f32 scale[3];
    /* 0x1C */ s16 angle[3];
    /* 0x24 */ f32 slowDownRate;    // fraction of the speed lost per frame
    /* 0x28 */ f32 slowDownMaxStep;
    /* 0x2C */ f32 slowDownMinStep;
    /* 0x30 */ f32 unk_0x30;
    /* 0x34 */ s16 unk_0x34[4];
    /* 0x3C */ s16 unk_0x3c;        // grows by 10 up to 0xff each time the wheel slows down
    /* 0x3E */ s16 maxSpeed;
    /* 0x40 */ s16 acceleration;
    /* 0x42 */ s16 unk_0x42;
    /* 0x44 */ s16 unk_0x44;
    /* 0x46 */ s16 unk_0x46;
    /* 0x48 */ s16 clickMaxSpeed;   // the wheel clicks only when slower than this
    /* 0x4A */ u8 unk_0x4a[6];
};

// The wheel of "roulette2". It is a state machine: each state has a function called once
// when it is entered and one called every frame.
struct NaviRoulette {
    /* 0x000 */ u8 unk_0x0[0x270];
    /* 0x270 */ NaviMcaMorf* models[NAVI_ROULETTE_MODEL_NUM];
    /* 0x294 */ NaviNpcMatAnm brkAnm5; // mDoExt_brkAnm of models[5]
    /* 0x2A0 */ NaviNpcMatAnm brkAnm1; // mDoExt_brkAnm of models[1]
    /* 0x2AC */ void* btpRes;
    /* 0x2B0 */ NaviNpcMatAnm btpAnm6; // mDoExt_btpAnm of models[6]
    /* 0x2BC */ u32 stateExecute[3]; // pointer to member function
    /* 0x2C8 */ s32 state;           // NaviRouletteState
    /* 0x2CC */ s32 stateWork[4];    // cleared when the state changes; [0] counts clicks or frames
    /* 0x2DC */ f32 slowDownSpeed;   // rotationSpeed while slowing down
    /* 0x2E0 */ u8 unk_0x2e0[8];
    /* 0x2E8 */ s32 stateChanged;    // the state's enter function hasn't been called yet
    /* 0x2EC */ u8 soundRequest[0xc];
    /* 0x2F8 */ u8 unk_0x2f8[4];
    /* 0x2FC */ s32 unk_0x2fc;       // time left, compared with the game's timer
    /* 0x300 */ s32 quadrant;        // negative until it is first asked for
    /* 0x304 */ u8 unk_0x304[4];
    /* 0x308 */ u32 playingModels;   // bit i: models[i] is still playing its result animation
    /* 0x30C */ u8 unk_0x30c[2];
    /* 0x30E */ u16 rotation;
    /* 0x310 */ u16 rotationSpeed;   // per frame
    /* 0x312 */ u16 nextClickRotation;
    /* 0x314 */ u8 results[4];       // of each quadrant; 0xff: none
    /* 0x318 */ u8 startingModels;   // bit i: models[i] is still playing its first animation
    /* 0x319 */ u8 unk_0x319;        // which of models[6] to models[8] are placed: 1: 6 and 7, 2: 8
    /* 0x31A */ u8 unk_0x31a;        // a bit for each quadrant
    /* 0x31B */ u8 unk_0x31b;
};

#endif
