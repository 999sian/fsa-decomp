#ifndef NAVI_D_NPC_H
#define NAVI_D_NPC_H

#include "types.h"
#include "Navi/J3DFrameCtrl.h"
#include "Navi/f_op_actor.h"

// The stone ("ishi") NPC of d_npc.cpp. It is drawn with three animated models: the stone itself,
// its light and its shadow ("kage"). The member names come from the file's assert messages.

// What the symbols that still have placeholder names are:
//   fn_8006F204  createHeap: builds the three models and their animations
//   fn_8006FA3C  initializes ishiBrk
//   fn_8006FB14  initializes ishiBpk
//   fn_8006FBEC  initializes ishiLightBtk
//   fn_8006FCC4  initializes ishiLightBrk
//   fn_8006FD9C  initializes ishiLightBpk
//   fn_8006FE74  initializes ishiKageBrk
//   fn_8006FF4C  plays all the animations, called every frame
//   lbl_80280920  "d_npc.cpp"
//   lbl_802FC9E0  "%s"
//   lbl_802FC9E4  "Halt"
//   lbl_80280AC0  "a_brk != 0"
//   lbl_80280ACC  "a_bpk != 0"
//   lbl_80280AD8  "a_btk != 0"
//   lbl_803004C8  0.0f
//   lbl_803004D8  1.0f
//
// and the functions of other files that d_npc.cpp calls (The Wind Waker's names):
//   fn_800638A4  dRes_control_c::getRes(arcName, resIndex, resInfo, resInfoNum)
//   fn_8000D6F4  mDoExt_baseAnm::play
//   fn_8000D798  mDoExt_bpkAnm::init(matTable, bpk, anmPlay, loopMode, start, end, speed)
//   fn_8000DE00  mDoExt_btkAnm::init
//   fn_8000E124  mDoExt_brkAnm::init
//   fn_80010334  mDoExt_McaMorf::mDoExt_McaMorf
//   fn_80010C6C  mDoExt_McaMorf::play
//   JUTAssertion_getSDevice  JUTAssertion::getSDevice
//   JUTAssertion_showAssert_f  JUTAssertion::showAssert_f
//   fn_80007AB8  OSPanic
//   lbl_802B7CA0  g_dComIfG_gameInfo

// The resource manager's archives in the game info (lbl_802B7CA0)
#define NAVI_GAME_INFO_RES_INFO 0x2200 // offset of the dRes_info_c array
#define NAVI_RES_INFO_NUM 0x40

// J3DFrameCtrl's loop mode: start over at the end
#define NAVI_J3D_LOOP_REPEAT 2

// J3DModelData
struct NaviJ3DModelData {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u8 materialTable[4]; // J3DMaterialTable, size unknown
};

// J3DMtxBuffer
struct NaviJ3DMtxBuffer {
    /* 0x0 */ u8 unk_0x00[0xC];
    /* 0xC */ f32 (*anmMtx)[3][4]; // the joints' world matrices
};

// J3DModel
struct NaviJ3DModel {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJ3DModelData* modelData;
    /* 0x08 */ u8 unk_0x08[0xC];
    /* 0x14 */ void* userArea; // the actor, for the joint callbacks
    /* 0x18 */ Vec baseScale;
    /* 0x24 */ f32 baseTRMtx[3][4];
    /* 0x54 */ u8 unk_0x54[0x30];
    /* 0x84 */ NaviJ3DMtxBuffer* mtxBuffer;
};

// mDoExt_McaMorf: a model with a joint animation.
struct NaviMcaMorf {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviJ3DModel* model;
    /* 0x08 */ u8 unk_0x08[0x10];
    /* 0x18 */ f32 playSpeed; // negative: plays backwards
    /* 0x1C */ f32 frame;
    /* 0x20 */ u8 unk_0x20[0x20];
}; // size 0x40

// mDoExt_brkAnm and mDoExt_bpkAnm (register and color animations of a model's materials).
struct NaviNpcMatAnm {
    /* 0x0 */ void* vtable;
    /* 0x4 */ NaviJ3DFrameCtrl* frameCtrl;
    /* 0x8 */ void* anm;
}; // size 0xC

// How to play one of the stone's animations (l_ishiAnmPrm, l_ishiLightAnmPrm).
struct NaviNpcAnmPrm {
    /* 0x00 */ u16 bckNo;      // index into l_ishiBckResIdx, unused for the light and the shadow
    /* 0x02 */ u16 loopMode;   // J3DFrameCtrl's loop mode
    /* 0x04 */ f32 morfFrames; // length of the blend from the previous animation
    /* 0x08 */ f32 speed;      // negative: plays backwards
    /* 0x0C */ f32 startFrame;
    /* 0x10 */ f32 endFrame;   // negative: the animation's own
}; // size 0x14

// Resources of the "Always" archive: joint animations of the stone's light and shadow
#define NAVI_ALWAYS_BCK_ISHI_KAGE 0x16
#define NAVI_ALWAYS_BCK_ISHI_LIGHT 0x17

struct NaviNpc : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ NaviMcaMorf* ishiAnm;
    /* 0x250 */ NaviNpcMatAnm ishiBrk;
    /* 0x25C */ NaviNpcMatAnm ishiBpk;
    /* 0x268 */ NaviMcaMorf* ishiLightAnm;
    /* 0x26C */ NaviNpcMatAnm ishiLightBtk; // mDoExt_btkAnm (texture matrices)
    /* 0x278 */ NaviNpcMatAnm ishiLightBrk;
    /* 0x284 */ NaviNpcMatAnm ishiLightBpk;
    /* 0x290 */ NaviMcaMorf* ishiKageAnm;
    /* 0x294 */ NaviNpcMatAnm ishiKageBrk;
    /* 0x2A0 */ u8 unk_0x2A0[0x3C];
    /* 0x2DC */ s32 ishiAnmNo;     // index into the NaviNpcAnmPrm tables; 0: the stone isn't drawn
    /* 0x2E0 */ f32 ishiPrevFrame; // ishiAnm's frame in the previous call of fn_8006FF4C
    /* 0x2E4 */ u8 unk_0x2E4[8];
    /* 0x2EC */ u16 ishiBckNo;     // index into l_ishiBckResIdx
    /* 0x2EE */ u8 unk_0x2EE[6];
    /* 0x2F4 */ u8 ishiAnmEnd; // ishiAnm ended or looped in this frame
    /* 0x2F5 */ u8 unk_0x2F5[5];
    /* 0x2FA */ u8 unk_0x2FA;
    /* 0x2FB */ u8 unk_0x2FB;
};

#endif
