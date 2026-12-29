#ifndef NAVI_JSYSTEM_J3DSYS_H
#define NAVI_JSYSTEM_J3DSYS_H

#include "types.h"

// What J3DSys::reinitGX (JSystem/J3D/J3DSys.h) uses to put GX back in J3D's default
// state, for the Navi sources that can't include the JSystem headers yet.

// JSystem's and the SDK's names for the symbols that still have placeholder names:
//   fn_80192688   J3DSys::reinitGX
//   fn_801926E4   J3DSys::reinitGenMode
//   fn_80192730   J3DSys::reinitLighting
//   fn_801927DC   J3DSys::reinitTransform
//   fn_801928E0   J3DSys::reinitTexture
//   fn_80192984   J3DSys::reinitTevStages
//   fn_80192C8C   J3DSys::reinitIndStages
//   fn_80192D84   J3DSys::reinitPixelProc
//   fn_801DCFB8   GXInitTexObj
//   fn_801DD58C   GXLoadTexObj
//   lbl_80299860  NullTexData, a blank 4x4 IA8 texture

#define NAVI_GX_TEX_OBJ_SIZE 0x20 // sizeof(GXTexObj)

// J3DSys's NullTexData
#define NAVI_J3D_NULL_TEX_WIDTH 4
#define NAVI_J3D_NULL_TEX_HEIGHT 4

// GXTexFmt
#define NAVI_GX_TF_IA8 3

// GXTexWrapMode
#define NAVI_GX_CLAMP 0

// GXTexMapID
#define NAVI_GX_TEXMAP0 0
#define NAVI_GX_TEXMAP1 1
#define NAVI_GX_TEXMAP2 2
#define NAVI_GX_TEXMAP3 3
#define NAVI_GX_TEXMAP4 4
#define NAVI_GX_TEXMAP5 5
#define NAVI_GX_TEXMAP6 6
#define NAVI_GX_TEXMAP7 7

#endif
