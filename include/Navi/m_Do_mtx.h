#ifndef NAVI_M_DO_MTX_H
#define NAVI_M_DO_MTX_H

#include "types.h"

// Matrix helpers of m_Do_mtx.cpp. Angles are binary: 0x10000 is a full turn.

// What the symbols that still have placeholder names are (The Wind Waker's names):
//   fn_8000C8A4  mDoMtx_XYZrotM
//   fn_8000C950  mDoMtx_ZXYrotM
//   fn_8000C9FC  mDoMtx_XrotS
//   fn_8000CA54  mDoMtx_XrotM
//   fn_8000CAD0  mDoMtx_YrotS
//   fn_8000CB28  mDoMtx_YrotM
//   fn_8000CBA4  mDoMtx_ZrotS
//   fn_8000CBFC  mDoMtx_ZrotM
//   fn_801C5DA8  PSMTXConcat(a, b, ab)
//   lbl_802F0BC0 JMath's sine/cosine table: 2048 {sin, cos} pairs, indexed by angle >> 5
// The "S" functions set the matrix to the rotation, the "M" ones multiply the matrix by it.

typedef f32 NaviMtx[3][4];

#endif
