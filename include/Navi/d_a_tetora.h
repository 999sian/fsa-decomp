#ifndef NAVI_D_A_TETORA_H
#define NAVI_D_A_TETORA_H

#include "types.h"
#include "Navi/d_kankyo_wether.h" // NaviJPABaseEmitter
#include "Navi/d_npc.h" // NaviMcaMorf and NaviNpcMatAnm

// Tetra ("tetora"), the actor of d_a_tetora.cpp.

// What the symbols that still have placeholder names are:
//   fn_80083C34   setAnmSeq: starts animation sequence seqNo
//   fn_80083C94   playAnmSeq: steps the current animation sequence
//   fn_80083D50   setAnm: starts animation anmNo, unless it's the current one already
//   lbl_80283038  the animation sequences (NaviTetoraAnmStep*[])

// NaviTetoraAnmStep::loops of a sequence's last step: its animation plays until something else is set.
#define NAVI_TETORA_ANM_LOOP_FOREVER (-1)

// One step of an animation sequence.
struct NaviTetoraAnmStep {
    /* 0x0 */ s32 anmNo;
    /* 0x4 */ s32 loops; // how many more times the animation plays after the first
}; // size 0x8

// Also still under placeholder names:
//   fn_80083584   plays eyeBtp, called every frame
//   fn_80083B80   plays eyeBtk, called every frame
//   lbl_802830C8  "d_a_tetora.cpp"
// Navi/d_npc.h lists the functions of other files.

// NaviTetora::eyeBtkStep and eyeBtpStep, the steps of the functions that play the eyes' animations.
#define NAVI_TETORA_ANM_STEP_LEAVE (-1) // called a last time, before another function takes over
#define NAVI_TETORA_ANM_STEP_INIT 0     // called for the first time; later steps play the animation

// The eyes and eyebrows ("mayu") are models of their own, drawn on the head joint of the body.
// The model names come from the file's assert messages.
struct NaviTetora : NaviActor {
    /* 0x244 */ u8 unk_0x244[0x114];
    /* 0x358 */ NaviMcaMorf* anm; // the body
    /* 0x35C */ u8 unk_0x35C[0x30];
    /* 0x38C */ NaviJ3DModel* modelEye;
    /* 0x390 */ u8 unk_0x390[4];
    /* 0x394 */ NaviNpcMatAnm eyeBtp; // mDoExt_btpAnm (texture patterns)
    /* 0x3A0 */ NaviNpcMatAnm eyeBtk; // mDoExt_btkAnm (texture matrices)
    /* 0x3AC */ NaviJ3DModel* modelMayu;
    /* 0x3B0 */ u8 unk_0x3B0[0x10];
    /* 0x3C0 */ NaviJPABaseEmitter* handREmitter; // particles that follow the right hand
    /* 0x3C4 */ NaviJPABaseEmitter* footEmitters[8]; // even ones follow the left foot, odd ones the right
    /* 0x3E4 */ u8 unk_0x3E4[4];
    /* 0x3E8 */ s32 anmNo;
    /* 0x3EC */ s32 anmSeqNo;
    /* 0x3F0 */ s32 anmSeqStep;
    /* 0x3F4 */ s32 anmSeqLoops; // left in the current step
    /* 0x3F8 */ u8 unk_0x3F8[0x20];
    /* 0x418 */ f32 eyeBtkPrevFrame; // eyeBtk's frame in the previous update
    /* 0x41C */ u8 unk_0x41C[0x3C];
    // Joint numbers, named after the asserts
    /* 0x458 */ s8 jointNoEye;
    /* 0x459 */ s8 jointNoHandR;
    /* 0x45A */ s8 jointNoHandL;
    /* 0x45B */ s8 headJoint;
    /* 0x45C */ s8 jointNoFootR;
    /* 0x45D */ s8 jointNoFootL;
    /* 0x45E */ u8 unk_0x45E[3];
    /* 0x461 */ s8 eyeBtkStep;
    /* 0x462 */ s8 eyeBtpStep;
    /* 0x463 */ s8 anmEnd; // anm ended or looped in this frame
    /* 0x464 */ u8 unk_0x464;
    /* 0x465 */ s8 eyeBtkEnd; // eyeBtk ended or looped in this frame
};

#endif
