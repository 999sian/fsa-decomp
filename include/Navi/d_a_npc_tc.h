#ifndef NAVI_D_A_NPC_TC_H
#define NAVI_D_A_NPC_TC_H

#include "types.h"
#include "Navi/d_npc.h" // NaviMcaMorf, NaviJ3DModel and NaviNpcMatAnm

// What the symbols that still have placeholder names are:
//   fn_80073720  execute: updates Tingle, called every frame
//   fn_80073AD8  plays the animations and picks those of the body's and eyes' materials
//   fn_80073F80  runs the state function, after setting the first one if there is none
//   lbl_802FF190 1 while Tingle exists
//   lbl_802FF194 flags (NAVI_NPC_TC_FLAG_...)
//   lbl_8030054C 1.0f
//   fn_800737CC  setAnm: starts body animation anmNo, and the balloon animation that goes with it
//   fn_800738DC  setBalloonAnm
//   fn_8007395C  sets bodyMatAnm
//   fn_80073A1C  sets eyeMatAnm
//   fn_80073DDC  places the models of Tingle and of his item
//   fn_80073ECC  changes the state function
//   fn_8007425C  state: slows down and turns, then goes on to one of the next two
//   fn_8007444C  state: turns to the camera and plays animation 2
//   fn_800745A8  state: flies away and is deleted
//
// and the functions of other files that d_a_npc_tc.cpp calls (The Wind Waker's names):
//   fn_80015CA4  cLib_calcTimer<s16>: counts a timer down to 0 and returns it
//   fn_80017FCC  fopAcM_delete

// Values of NaviNpcTc::step: how far the current state function is. Each state counts up from ENTER.
enum NaviNpcTcStep {
    NAVI_NPC_TC_STEP_LEAVE = -1, // last call, before another state function takes over
    NAVI_NPC_TC_STEP_ENTER       // first call
};

// The step of the fly away state in which Tingle hasn't taken off yet. In the next one he rises.
#define NAVI_NPC_TC_FLY_AWAY_STEP_WAIT 1

// Flags in lbl_802FF194.
#define NAVI_NPC_TC_FLAG_BODY_MAT_ANM_1 2 // the body plays material animation 1 instead of 0
#define NAVI_NPC_TC_FLAG_NO_CPU_PLAYER 4  // the game plays none of the players itself

// Number of the sound effect (fn_8002F358) that goes with animation 1.
#define NAVI_NPC_TC_SE_ANM_1 0x47

// Value of NaviNpcTc::anmNo; what the animation shows isn't known. It has a sound effect at frame 1.
#define NAVI_NPC_TC_ANM_1 1

// Value of NaviNpcTc::anmNo for flying away with the balloon.
#define NAVI_NPC_TC_ANM_FLY_AWAY 3

// Where Tingle's tuning values are in lbl_802BF814.
#define NAVI_NPC_TC_HIO_OFFSET 0x950

// Tuning values of Tingle; the initial values are in the comments.
struct NaviNpcTcHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec scale;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 deceleration;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 flyAwayGravity;    // 0.2: positive, so he rises
    /* 0x2C */ f32 startDistance;     // how far behind his home position he starts
    /* 0x30 */ s16 turnSpeed;         // passed to the function that turns him, with the angle
    /* 0x32 */ s16 flyAwayTime;       // 240 frames
    /* 0x34 */ s16 targetAngleY;
    /* 0x36 */ s16 flyAwayWaitTime;   // 60 frames
    /* 0x38 */ s16 startAngleY;
    /* 0x3A */ u8 unk_0x3A[6];
};

// How to play one of the material animations of Tingle's body or eyes.
struct NaviNpcTcMatAnmData {
    /* 0x0 */ u16 resNo;    // index in the table of the archive's file numbers
    /* 0x2 */ u16 loopMode; // of J3DFrameCtrl
    /* 0x4 */ f32 speed;
    /* 0x8 */ s16 start;
    /* 0xA */ s16 end;      // -1: the animation's last frame
}; // size 0xC

struct NaviNpcTc;
typedef BOOL (NaviNpcTc::*NaviNpcTcStateFunc)(int);

// Tingle ("tc"), the NPC of d_a_npc_tc.cpp. He is a state machine run by a single state function.
// Several member names come from the file's assert messages.
struct NaviNpcTc : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ NaviJ3DModel* eye;
    /* 0x250 */ NaviJ3DModel* item;
    /* 0x254 */ NaviMcaMorf* anm;
    /* 0x258 */ NaviMcaMorf* balloonAnm;
    /* 0x25C */ NaviNpcMatAnm bodyMatAnm;
    /* 0x268 */ NaviNpcMatAnm eyeMatAnm;
    /* 0x274 */ NaviNpcMatAnm itemBtk;
    /* 0x280 */ u8 unk_0x280[0xc];
    /* 0x28C */ Vec itemPos;
    /* 0x298 */ u8 unk_0x298[0x18];
    /* 0x2B0 */ Vec itemScale;
    /* 0x2BC */ s16 itemAngle[3];
    /* 0x2C2 */ u8 unk_0x2C2[2];
    /* 0x2C4 */ s32 anmNo;
    /* 0x2C8 */ s32 balloonAnmNo;
    /* 0x2CC */ s32 bodyMatAnmNo;
    /* 0x2D0 */ s32 eyeMatAnmNo;
    /* 0x2D4 */ f32 anmFrame;
    /* 0x2D8 */ f32 startDistance;
    /* 0x2DC */ u16 anmResNo;
    /* 0x2DE */ u16 balloonAnmResNo;
    /* 0x2E0 */ s16 eyeTimer;        // frames until the eyes' animation changes
    /* 0x2E2 */ u8 unk_0x2E2[2];
    /* 0x2E4 */ s8 step;             // NaviNpcTcStep
    /* 0x2E5 */ u8 unk_0x2E5;
    /* 0x2E6 */ s8 anmEnd;           // what playing anm returned in this frame
    /* 0x2E7 */ s8 balloonAnmEnd;
    /* 0x2E8 */ s8 eyeMatAnmEnd;
    /* 0x2E9 */ s8 bodyMatAnmEnd;
    /* 0x2EA */ s8 jointBackbone;
    /* 0x2EB */ s8 jointHead;
    /* 0x2EC */ u8 unk_0x2EC[4];
    /* 0x2F0 */ NaviNpcTcStateFunc stateFunc;
    /* 0x2FC */ s16 timer;           // for the state functions
};

#endif
