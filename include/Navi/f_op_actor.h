#ifndef NAVI_F_OP_ACTOR_H
#define NAVI_F_OP_ACTOR_H

#include "types.h"
#include "sdk/Dolphin/vec.h"

// The Wind Waker's names for the symbols that still have placeholder names:
//   fn_800175B8  fopAc_ac_c::fopAc_ac_c
//   fn_800183AC  fopAcM_entrySolidHeap
//   fn_800187B0  fopAcM_calcSpeed: sets speed from speedF, current.angleY and gravity
//   fn_80018804  fopAcM_posMove: adds speed, and a second movement if one is given, to current.pos

// NaviActor::condition: the actor's constructor has run (fopAcCnd_INIT_e).
#define NAVI_ACTOR_CND_INIT 8

// What a create function returns (cPhs_State).
enum NaviPhase {
    NAVI_PHASE_INIT = 0,
    NAVI_PHASE_LOADING = 1,
    NAVI_PHASE_NEXT = 2,
    NAVI_PHASE_UNK3 = 3,
    NAVI_PHASE_COMPLETE = 4,
    NAVI_PHASE_ERROR = 5
};

// Where an actor is (The Wind Waker's actor_place).
struct NaviActorPlace {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 angleX;
    /* 0x0E */ s16 angleY;
    /* 0x10 */ s16 angleZ;
    /* 0x12 */ s8 roomNo;
    /* 0x13 */ u8 unk_0x13;
};

// The part every actor starts with (The Wind Waker's fopAc_ac_c).
struct NaviActor {
    /* 0x000 */ u8 unk_0x0[0xb0];
    /* 0x0B0 */ u32 parameters;
    /* 0x0B4 */ u8 unk_0xb4[0x44];
    /* 0x0F8 */ u32 condition;
    /* 0x0FC */ u8 unk_0xfc[4];
    /* 0x100 */ NaviActorPlace home;    // where it was created
    /* 0x114 */ NaviActorPlace old;     // in the previous frame
    /* 0x128 */ NaviActorPlace current;
    /* 0x13C */ s16 shapeAngle[3];      // the way the model faces
    /* 0x142 */ u8 unk_0x142[2];
    /* 0x144 */ Vec scale;
    /* 0x150 */ Vec speed;
    /* 0x15C */ void* cullMtx;
    /* 0x160 */ u8 unk_0x160[0x20];
    /* 0x180 */ u8 tevStr[0xb0];        // lighting
    /* 0x230 */ f32 speedF;             // speed along current.angleY
    /* 0x234 */ f32 gravity;
    /* 0x238 */ f32 maxFallSpeed;
    /* 0x23C */ u8 unk_0x23c[4];
    /* 0x240 */ s8 argument;
    /* 0x241 */ u8 unk_0x241[3];
};

#endif
