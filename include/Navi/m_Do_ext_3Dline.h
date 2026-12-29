#ifndef NAVI_M_DO_EXT_3DLINE_H
#define NAVI_M_DO_EXT_3DLINE_H

#include "types.h"

// The materials m_Do_ext draws 3D lines (ropes, chains) with, named after The Wind
// Waker's mDoExt_3DlineMat classes.

// The Wind Waker's, JSystem's and the SDK's names for the symbols that still have
// placeholder names:
//   fn_8001168C   mDoExt_3DlineMat0_c::setMaterial
//   fn_80192688   J3DSys::reinitGX
//   fn_801D9F18   GXSetVtxDesc
//   fn_801DA364   GXClearVtxDesc
//   fn_801DA39C   GXSetVtxAttrFmt
//   fn_801DAC08   GXSetArray
//   fn_801DE24C   GXSetNumIndStages
//   fn_801DF0BC   GXCallDisplayList
//   fn_801DF2A4   GXLoadPosMtxImm
//   fn_801DF2F4   GXLoadNrmMtxImm
//   g_j3dSys  j3dSys (starts with the view matrix)
//   lbl_80203B38  g_mDoMtx_identity
//   lbl_802FB81C  normals of a line's two sides, s8[2][3]
//   lbl_80204000  material display list of a line without a tevStr
//   lbl_802040A0  material display list of a line with a tevStr

// GXVtxFmt
#define NAVI_GX_VTXFMT0 0

// GXAttr
#define NAVI_GX_VA_POS 9
#define NAVI_GX_VA_NRM 10

// GXAttrType
#define NAVI_GX_INDEX8 2
#define NAVI_GX_INDEX16 3

// GXCompCnt
#define NAVI_GX_POS_XYZ 1
#define NAVI_GX_NRM_XYZ 0

// GXCompType
#define NAVI_GX_S8 1
#define NAVI_GX_F32 4

// GXPosNrmMtx
#define NAVI_GX_PNMTX0 0

#define NAVI_3DLINE_MAT_DL_SIZE 0x80

// mDoExt_3DlineMat0_c: untextured lines in a single color.
struct Navi3DlineMat0 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Navi3DlineMat0* next; // next material to draw
    /* 0x08 */ u8 unk_0x08[4];
    /* 0x0C */ void* tevStr; // dKy_tevstr_c, the lighting; may be null
};

#endif
