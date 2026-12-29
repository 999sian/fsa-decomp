#ifndef NAVI_D_DRAWLIST_H
#define NAVI_D_DRAWLIST_H

#include "types.h"

// The draw lists of d_drawlist, named after The Wind Waker's dDlst classes.

// The Wind Waker's and the SDK's names for the symbols that still have placeholder names:
//   fn_8005F258   dDlst_alphaModelData_c::draw
//   fn_8005F8A4   dDlst_alphaModel_c::draw
//   fn_80158E18   GFSetVtxDescv
//   fn_80159138   GFSetVtxAttrFmtv
//   fn_80159528   GFSetBlendModeEtc
//   fn_801DF0BC   GXCallDisplayList
//   fn_801DF628   GXSetClipMode
//   lbl_8027D7C0  start of d_drawlist's display lists and vertex data

// Offsets in d_drawlist's data (lbl_8027D7C0)
#define NAVI_DLST_ALPHA_MODEL_MAT_DL 0xE00       // material display list
#define NAVI_DLST_ALPHA_MODEL_VTX_DESC 0xE64     // GXVtxDescList
#define NAVI_DLST_ALPHA_MODEL_VTX_ATTR_FMT 0xE74 // GXVtxAttrFmtList

#define NAVI_DLST_ALPHA_MODEL_MAT_DL_SIZE 0x60

// GXVtxFmt
#define NAVI_DLST_GX_VTXFMT0 0

// GXClipMode
#define NAVI_GX_CLIP_ENABLE 0

// GXBlendMode, GXBlendFactor and GXLogicOp
#define NAVI_GX_BM_NONE 0
#define NAVI_GX_BL_ZERO 0
#define NAVI_GX_LO_CLEAR 0

// dDlst_alphaModelData_c: one simple shape to draw into the frame buffer's alpha.
struct NaviDlstAlphaModelData {
    /* 0x0 */ u8 type; // which shape
    /* 0x1 */ u8 alpha;
    /* 0x2 */ u8 unk_0x2[2];
    /* 0x4 */ void* mtx; // model matrix
}; // size 0x8

// dDlst_alphaModel_c
struct NaviDlstAlphaModel {
    /* 0x0 */ u8 unk_0x0[6];
    /* 0x6 */ s16 num; // shapes to draw this frame
    /* 0x8 */ NaviDlstAlphaModelData* data;
};

// The lists of everything to draw in a frame, named after The Wind Waker's d_drawlist
// (dDlst_list_c). The game info (lbl_802B7CA0) holds the only one, at 0x1424.

#define NAVI_SHADOW_REAL_NUM 8
#define NAVI_SHADOW_TEX_NUM 2
#define NAVI_3DLINE_SORT_NUM 2
#define NAVI_PEEK_Z_NUM 64

#define NAVI_GAME_INFO_DRAW_LIST 0x1424 // offset of the NaviDrawList in the game info

// 2D drawables (dDlst_base_c*) waiting to be drawn; `next` is the first free entry.
template <int N>
struct NaviDraw2DList {
    void* entries[N];
    void** next;
    void** end;
};

// dDlst_shadowReal_c: a shadow drawn from the models that cast it.
struct NaviShadowReal {
    /* 0x000 */ u8 state;
    /* 0x001 */ s8 unk_0x001;
    /* 0x002 */ u8 unk_0x002;
    /* 0x003 */ u8 modelNum;
    /* 0x004 */ u8 unk_0x004[0xA4];
    /* 0x0A8 */ void* models[26];
};

// dDlst_shadowControl_c
struct NaviShadowControl {
    /* 0x000 */ u8 simpleNum;
    /* 0x001 */ u8 unk_0x001[7];
    /* 0x008 */ NaviShadowReal reals[NAVI_SHADOW_REAL_NUM];
    /* 0x888 */ u8 texObjs[NAVI_SHADOW_TEX_NUM][0x20]; // GXTexObj
    /* 0x8C8 */ void* texBuffers[NAVI_SHADOW_TEX_NUM];
};

// mDoExt_3DlineMatSortPacket: a J3DPacket that draws a list of 3D line materials.
struct Navi3DlineMatSortPacket {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* nextPacket;
    /* 0x08 */ void* firstChild;
    /* 0x0C */ void* userArea;
    /* 0x10 */ void* firstMat; // Navi3DlineMat0 and its relatives
};

// dDlst_peekZ_c: screen positions whose depth is to be read back.
struct NaviPeekZ {
    /* 0x000 */ u8 count;
    /* 0x001 */ u8 unk_0x001[3];
    /* 0x004 */ u8 entries[NAVI_PEEK_Z_NUM][8];
};

// dDlst_list_c. The buffers are J3DDrawBuffer*: opaque and translucent (xlu) models.
struct NaviDrawList {
    /* 0x000 */ void* opaListSky;
    /* 0x004 */ void* xluListSky;
    /* 0x008 */ void* opaListBG;
    /* 0x00C */ void* xluListBG;
    /* 0x010 */ void* opaList; // what j3dSys draws to by default
    /* 0x014 */ void* xluList;
    /* 0x018 */ void* drawBuffer_0x018;
    /* 0x01C */ void* drawBuffer_0x01C;
    /* 0x020 */ void* drawBuffer_0x020;
    /* 0x024 */ void* drawBuffer_0x024;
    /* 0x028 */ void* drawBuffer_0x028;
    /* 0x02C */ NaviDraw2DList<16> draw2D_0x02C;
    /* 0x074 */ NaviDraw2DList<16> draw2D_0x074;
    /* 0x0BC */ NaviDraw2DList<16> draw2D_0x0BC;
    /* 0x104 */ NaviDraw2DList<64> draw2D_0x104; // most 2D screens
    /* 0x20C */ NaviDraw2DList<32> draw2D_0x20C;
    /* 0x294 */ u8 unk_0x294[0x18];
    /* 0x2AC */ void* alphaModels[3]; // dDlst_alphaModel_c*
    /* 0x2B8 */ NaviShadowControl shadowControl;
    /* 0xB88 */ Navi3DlineMatSortPacket lineSortPackets[NAVI_3DLINE_SORT_NUM];
    /* 0xBB0 */ NaviPeekZ peekZ;
    /* 0xDB4 */ void* copyTexBuffer; // the frame buffer is copied here
};

#endif
