#ifndef NAVI_D_A_NPC_SHIP_H
#define NAVI_D_A_NPC_SHIP_H

#include "types.h"
#include "Navi/d_npc.h" // NaviNpc, NaviMcaMorf and NaviJ3DModel

// What the symbols that still have placeholder names are:
//   fn_800758D8  joint callback of jointKubi1: turns the neck and the head
//   fn_800759F0  joint callback of jointAgo1: turns the jaw
//   fn_80075AA4  joint callback of jointKubi6: turns the end of the neck
//   fn_80075CB8  createHeap: builds the models and sets the joint callbacks
//   lbl_802C4E74  the ship's tuning values (NaviNpcShipHIO)
//
// and the symbols of other files that d_a_npc_ship.cpp uses (The Wind Waker's names):
//   fn_8000CA54  mDoMtx_XrotM
//   fn_8000CB28  mDoMtx_YrotM
//   fn_8000CBFC  mDoMtx_ZrotM
//   fn_801C5D74  PSMTXCopy
//   g_j3dSys  j3dSys
//   lbl_802EE58C  J3DSys::mCurrentMtx, the parent matrix of the joints calculated next
//   lbl_802FDC98  calc_mtx, points to the matrix used for calculations

// When a joint callback is called (J3DNodeCBCalcTiming).
#define NAVI_J3D_NODE_CB_CALC_IN 0 // the joint's matrix is ready, its children's aren't

// Part of J3DSys (JSystem/J3D/J3DSys.h)
struct NaviNpcShipJ3DSys {
    /* 0x00 */ u8 unk_0x0[0x38];
    /* 0x38 */ NaviJ3DModel* model; // being calculated
};

// J3DJoint (JSystem/J3D/J3DJoint.h), as the joint callbacks use it
struct NaviNpcShipJoint {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ u16 jointNo;
};

// Tuning values of the ship.
struct NaviNpcShipHIO {
    /* 0x00 */ u8 unk_0x0[0x94];
    /* 0x94 */ s16 jawAngle; // replaces NaviNpcShip::jawAngle when useJawAngle is set
    /* 0x96 */ u8 unk_0x96[0x18];
    /* 0xAE */ u8 useJawAngle;
    /* 0xAF */ u8 unk_0xAF[8];
    /* 0xB7 */ u8 moveJaw; // 0: the jaw stays as it is in the animation
    /* 0xB8 */ u8 unk_0xB8[4];
}; // size 0xBC

// The talking boat (the King of Red Lions), the NPC of d_a_npc_ship.cpp. The joints are named
// after the model's: "kubi" is the neck and "ago" the jaw.
struct NaviNpcShip : NaviNpc {
    /* 0x2FC */ u8 unk_0x2FC[0x14];
    /* 0x310 */ s8 jointKubi1;
    /* 0x311 */ u8 unk_0x311[0x47];
    /* 0x358 */ NaviMcaMorf* anm;
    /* 0x35C */ NaviJ3DModel* model;
    /* 0x360 */ u8 unk_0x360[0x68];
    /* 0x3C8 */ s32 jawAngle;
    /* 0x3CC */ u8 unk_0x3CC[0x2C];
    /* 0x3F8 */ s16 neckEndAngle;
    /* 0x3FA */ s16 neckEndTargetAngle;
    /* 0x3FC */ u8 unk_0x3FC[0xB];
    /* 0x407 */ s8 jointKubi6;
    /* 0x408 */ s8 jointAgo1;
};

#endif
