#ifndef NAVI_D_A_NPC_KG_H
#define NAVI_D_A_NPC_KG_H

#include "types.h"
#include "Navi/d_npc.h" // NaviMcaMorf, NaviJ3DModel and NaviNpcMatAnm

// What the symbols that still have placeholder names are:
//   fn_80078E98  create's last part: initializes the NPC
//   fn_800797C0  places the models
//   fn_8007A190  state (headBtkStep): plays headBtkAnm
//   fn_8007A348  plays the current animation sequence
//   fn_8007A404  setAnm: starts animation anmNo, and the animations of the items that go with it
//   fn_8007A838  plays all the animations
//   lbl_80281950  the animation sequences, by NaviNpcKg::anmSeqNo
//   lbl_802FCB30  "kg", the archive with the NPC's files

// Values of NaviNpcKg::step, headBtkStep and unk_0x444: how far the current state function is.
// Each state counts up from ENTER.
enum NaviNpcKgStep {
    NAVI_NPC_KG_STEP_LEAVE = -1, // before another state function takes over
    NAVI_NPC_KG_STEP_ENTER       // first call
};

// One step of an animation sequence.
struct NaviNpcAnmStep {
    /* 0x0 */ s32 anmNo;
    /* 0x4 */ s32 repeatNum; // times to play it again before the next step; negative: the last step
}; // size 0x8

// The NPC with the files of the archive "kg".
struct NaviNpcKg : NaviActor {
    /* 0x244 */ u8 unk_0x244[0xb2];
    /* 0x2F6 */ s8 step;               // NaviNpcKgStep of the state function at 0x458
    /* 0x2F7 */ u8 unk_0x2F7[0x61];
    /* 0x358 */ NaviMcaMorf* anm;      // the body
    /* 0x35C */ void* btp;             // the file that btpAnm plays
    /* 0x360 */ NaviNpcMatAnm btpAnm;  // mDoExt_btpAnm (texture patterns)
    /* 0x36C */ u8 unk_0x36C[0xc];
    /* 0x378 */ NaviJ3DModel* headModel; // attached to the body's joint number unk_0x440[0]
    /* 0x37C */ u8 unk_0x37C[4];
    /* 0x380 */ NaviNpcMatAnm headBtpAnm;
    /* 0x38C */ NaviNpcMatAnm headBtkAnm; // mDoExt_btkAnm (texture matrices)
    /* 0x398 */ u8 unk_0x398[0x48];
    /* 0x3E0 */ s32 anmNo;
    /* 0x3E4 */ s32 anmSeqNo;          // the animation sequence being played
    /* 0x3E8 */ s32 anmSeqStep;        // index of the sequence's current step
    /* 0x3EC */ s32 anmRepeatNum;      // times left to play the current step's animation again
    /* 0x3F0 */ u8 unk_0x3F0[0x10];
    /* 0x400 */ f32 anmFrame;          // anm's frame in the previous call
    /* 0x404 */ u8 unk_0x404[8];
    /* 0x40C */ f32 headBtkFrame;      // headBtkAnm's frame in the previous call
    /* 0x410 */ u8 unk_0x410[0x18];
    /* 0x428 */ u16 anmResNo;
    /* 0x42A */ u8 unk_0x42A[0x16];
    /* 0x440 */ s8 unk_0x440[3];       // joint numbers
    /* 0x443 */ s8 headBtkStep;        // NaviNpcKgStep of the state function at 0x464
    /* 0x444 */ s8 unk_0x444;          // NaviNpcKgStep of the state function at 0x470
    /* 0x445 */ s8 anmEnd;             // anm ended or looped in this frame
    /* 0x446 */ u8 unk_0x446;
    /* 0x447 */ s8 headBtkEnd;         // headBtkAnm ended or looped in this frame
};

#endif
