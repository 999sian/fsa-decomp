#ifndef NAVI_M_DO_EXT_INVISIBLE_H
#define NAVI_M_DO_EXT_INVISIBLE_H

#include "types.h"
#include "Navi/JSystem/J3DModel.h"

// The packets m_Do_ext draws invisible models with: they only write depth, to hide what is
// behind them. Named after The Wind Waker's mDoExt_invisibleModel and mDoExt_invJntPacket.

// The Wind Waker's and the SDK's names for the symbols that still have placeholder names:
//   fn_800115C4   mDoExt_invJntPacket::draw
//   fn_80159528   GFSetBlendModeEtc
//   fn_801DF0BC   GXCallDisplayList
//   lbl_80203F60  l_invisibleMat, material display list with color and alpha writes off

#define NAVI_INVISIBLE_MAT_DL_SIZE 0x80

// mDoExt_invJntPacket: a J3DPacket that draws one joint of a model.
struct NaviInvJntPacket {
    /* 0x00 */ u8 unk_0x00[0x10]; // J3DPacket
    /* 0x10 */ NaviJ3DModel* model;
    /* 0x14 */ u16 jointNo;
};

#endif
