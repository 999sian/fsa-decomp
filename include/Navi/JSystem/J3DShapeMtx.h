#ifndef NAVI_JSYSTEM_J3DSHAPEMTX_H
#define NAVI_JSYSTEM_J3DSHAPEMTX_H

#include "types.h"
#include "Navi/JSystem/J3DGD.h"
#include "Navi/JSystem/J3DModel.h"
#include "Navi/m_Do_mtx.h"

// Loading of a shape's matrices into the GPU (JSystem/J3D/J3DShape.h).
//
// JSystem's names for the symbols that still have placeholder names:
//   fn_80194A2C   J3DShapeMtx::resetMtxLoadCache
//   fn_80194A68   J3DShapeMtx::loadMtxIndx_PNGP
//   fn_80194AAC   J3DShapeMtx::loadMtxIndx_PCPU
//   fn_80194B0C   J3DShapeMtx::loadMtxIndx_NCPU
//   fn_80194B58   J3DShapeMtx::loadMtxIndx_PNCPU
//   fn_801951A0   J3DShapeMtxConcatView::loadMtxConcatView_PNGP
//   fn_80195248   J3DShapeMtxConcatView::loadMtxConcatView_PCPU
//   fn_801952FC   J3DShapeMtxConcatView::loadMtxConcatView_NCPU
//   fn_801953A4   J3DShapeMtxConcatView::loadMtxConcatView_PNCPU
//   fn_80195458   J3DShapeMtxConcatView::loadMtxConcatView_PNGP_LOD
// The suffix says who transforms the vertices: PNGP is the GPU for positions and normals,
// PCPU the CPU for positions, NCPU the CPU for normals, PNCPU the CPU for both.

// J3DShapeMtxConcatView: a shape matrix that is multiplied by the base matrix when it's drawn.
struct NaviJ3DShapeMtxConcatView {
    virtual ~NaviJ3DShapeMtxConcatView();                                 // 0x08
    virtual u32 getType();                                                // 0x0C
    virtual u32 getUseMtxNum();                                           // 0x10
    virtual u16 getUseMtxIndex(u16 index);                                // 0x14
    virtual void load();                                                  // 0x18
    virtual void calcNBTScale(void* scale, void* src, void* dst);         // 0x1C
    virtual void loadNrmMtxIndx(u32 slot, u32 drawMtxIndex);              // 0x20, loadNrmMtx(int, u16)
    virtual void loadNrmMtx(u32 slot, u32 drawMtxIndex, NaviMtx mtx);     // 0x24

    /* 0x4 */ u16 useMtxIndex;
};

// Rows of matrix memory one position or normal matrix takes: slot n starts at row n * 3.
#define NAVI_J3D_MTX_ROWS 3

// First row of the texture matrices in matrix memory (GX_TEXMTX0).
#define NAVI_GX_TEXMTX0 0x1E

// Value of lbl_802FF6C4: normal matrices are loaded as texture matrices too.
#define NAVI_J3D_TEXMTX_LOAD_NRM 0x2000

extern u32 lbl_802FF6C4;   // J3DShapeMtx::sTexMtxLoadType
extern void* lbl_802FF6D0; // J3DDifferedTexMtx::sTexGenBlock, NULL: no texture matrices left to compute

extern "C" void fn_80194BB0(NaviMtx mtx);                        // J3DDifferedTexMtx::loadExecute
extern "C" void fn_80191A60(NaviMtx mtx, u32 row);               // J3DFifoLoadPosMtxImm
extern "C" void fn_80191AE0(NaviMtx mtx, u32 row);               // J3DFifoLoadNrmMtxImm
extern "C" void fn_80191BB8(NaviMtx mtx, u32 row);               // J3DFifoLoadNrmMtxToTexMtx
extern "C" void fn_801C5DA8(NaviMtx a, NaviMtx b, NaviMtx ab);   // PSMTXConcat

#endif
