#ifndef NAVI_D_A_MONITOR_H
#define NAVI_D_A_MONITOR_H

#include "types.h"
#include "Navi/d_npc.h" // NaviMcaMorf, NaviNpcMatAnm and the resource manager's constants

// The monitor actor of d_a_monitor.cpp: Gonzo's animated model (archive "gonzo") and a countdown model.
//
// What the symbols that still have placeholder names are:
//   fn_80069DC0  the solid heap callback, only calls fn_80069EA4
//   fn_80069DE0  create
//   fn_80069EA4  createHeap: builds the two models and their texture animations
//   fn_8006A1D0  createInit: second half of create, once the heap exists
//   fn_8006A490  setMtx
//   fn_8006A5D0  setAnm: starts an animation of the table lbl_80280080
//   fn_8006AF00  create, as called by the actor's method table
//   lbl_802FC930  "gonzo", the archive with the monitor's files
//   lbl_8027F6DC  mDoExt_baseAnm's vtable
//   lbl_8027FB48  mDoExt_btpAnm's vtable
//   lbl_80280014  "d_a_monitor.cpp"
//
// and the functions of other files that it calls (The Wind Waker's names):
//   fn_80020EA4  dComIfG_resLoad(phase, arcName)

// Size of the solid heap that holds the monitor's models.
#define NAVI_MONITOR_HEAP_SIZE 0x4200

struct NaviMonitor : NaviActor {
    /* 0x244 */ u8 resPhase[8];          // request_of_phase_process_class: loading of the archive
    /* 0x24C */ NaviMcaMorf* anm;
    /* 0x250 */ NaviNpcMatAnm btpAnm;    // mDoExt_btpAnm (texture pattern) of anm's model
    /* 0x25C */ NaviJ3DModel* countDownModel;
    /* 0x260 */ NaviNpcMatAnm countDownBtpAnm; // mDoExt_btpAnm; its frame picks the number shown
    /* 0x26C */ s32 anmNo;               // index in the animation table lbl_80280080
    /* 0x270 */ u8 unk_0x270[4];
    /* 0x274 */ f32 prevFrame;           // anm's frame in the previous call
    /* 0x278 */ u16 unk_0x278;
    /* 0x27A */ u8 unk_0x27a[2];
    /* 0x27C */ s8 step;                 // -1: last call of the state function, 0: first call
    /* 0x27D */ u8 anmEnd;               // anm ended or looped in this frame
    /* 0x27E */ u8 countDownVisible;
    /* 0x27F */ u8 countDownFrame;       // frame of countDownBtpAnm
    /* 0x280 */ u32 stateFunc[3];        // pointer to member function
};

#endif
