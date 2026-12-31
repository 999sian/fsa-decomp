// tu_8013AAD4: .text 0x8013AAD4-0x8013C5C8
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "Game/GraphicsMgr.h"
#include "Game/RegionalOffsets.h"
#include "Game/PalActorLayout.h"
#include "JSystem/JKernel/JKRFileLoader.h"

#include <dolphin/gx.h>
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/J3D/J3DDrawBuffer.h"
#include "JSystem/JGeometry.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "JSystem/J2D/J2DPrint.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JKernel/JKRHeap.h"


extern void* gGraphicsMgr;
extern "C" s32 Camera_LoadModelMatrix(void* subObj);
extern const f32 lbl_8053CDE0;



struct AADGameState {
    u8 pad0[0x4c];
    s32 mode;       // 0x4c
    u8 pad50[0x7f - 0x50];
    u8 b7f;         // 0x7f
};
extern AADGameState* gGameContext;

static inline bool inModeA(AADGameState* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 22 || g->mode == 10 || g->mode == 11;
}
static inline bool inModeB(AADGameState* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 22 || g->mode == 10 || g->mode == 11 || g->mode == 12;
}
static inline bool inModeAm(s32 m) {
    bool r = false;
    if (m == 7 || m == 8 || m == 9 || m == 0x16 || m == 10 || m == 11) {
        r = true;
    }
    return r;
}
static inline bool inModeBm(s32 m) {
    bool r = false;
    if (m == 7 || m == 8 || m == 9 || m == 0x16 || m == 10 || m == 11 || m == 12) {
        r = true;
    }
    return r;
}
static inline bool isM12(s32 m) { return m == 12; }
static inline bool isM12v(s32 m) { bool r = m == 12; return r; }
static inline bool isNot12m(s32 m) { return m != 12; }
static inline bool isNot12() { return gGameContext->mode != 12; }
static inline bool evModeA(s32 m) { return m == 7 || m == 8 || m == 9 || m == 0x16 || m == 10 || m == 11; }
static inline bool evModeB(s32 m) { return m == 7 || m == 8 || m == 9 || m == 0x16 || m == 10 || m == 11 || m == 12; }
static inline bool evMode(u8 b, s32 m) {
    if (b) {
        return evModeA(m) != 0;
    } else {
        return evModeB(m) != 0;
    }
}
static inline bool isMode12() {
    AADGameState* g = gGameContext;
    return g->b7f && g->mode == 12;
}
static inline bool isEventMode() {
    AADGameState* g = gGameContext;
    if (g->b7f) {
        return inModeA(g) != 0;
    } else {
        return inModeB(g) != 0;
    }
}

extern "C" void fn_802FF0EC(void* p);
extern "C" s32 fn_8013D5D4(void* subObj);


extern "C" void fn_8030E154(void* p);
extern "C" void fn_802FF568(void* p);
extern "C" void fn_8013DC44(void* p);
extern "C" void fn_80159330(void* p);
extern "C" void fn_8016005C(void* p);
extern "C" u32* fn_8013C394();
extern "C" u8 fn_80239D38();



extern "C" s32 fn_8030DFE8(void* subObj, void* matrix);
extern "C" void fn_802FF3B0(void* p);
extern "C" void fn_802FF2D8(void* p);
extern "C" void fn_8013DA10(void* p);
extern "C" void LightRenderer_DrawOverlay(void* p);
extern "C" void fn_8013D908(void* p);
extern "C" void __sinit_tu_8013C5C8_cpp_8013D6E4(void* p);
extern "C" void fn_8015F9C0(void* p);
extern "C" void GXDrawSphere1(u8 depth);

static inline bool isDrawMode(u8* this_) {
    return this_[0x39] == 0 || gGameContext->mode == 4 || gGameContext->mode == 6;
}


extern _GXRenderModeObj lbl_8049F090;
extern _GXRenderModeObj lbl_8049F0CC;

extern "C" void fn_8013AAD4() {
    JUTVideo::getManager()->setRenderMode(&lbl_8049F090);
}

extern "C" void fn_8013AB00() {
    JUTVideo::getManager()->setRenderMode(&lbl_8049F0CC);
}

extern "C" void fn_8013AB2C() {
    J3DDrawBuffer* opa = *(J3DDrawBuffer**)((char*)gGraphicsMgr + 0x8);
    J3DDrawBuffer* xlu = *(J3DDrawBuffer**)((char*)gGraphicsMgr + 0xc);
    j3dSys.drawInit();
    j3dSys.reinitGX();
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    j3dSys.mDrawMode = J3DSys::SYSDRAW_Unk3;
    opa->draw();
    j3dSys.mDrawMode = J3DSys::SYSDRAW_Unk4;
    xlu->draw();
    opa->frameInit();
    xlu->frameInit();
}

struct CamViewBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    f32 _pad[5];
    Vec mPos;
    Mtx mMtx;
};

extern "C" void fn_8013ABCC(CamViewBase* this_, const Vec* pos, Mtx mtx) {
 f32 x=pos->x;
 f32 y=pos->y;
 this_->mPos.x=x;
 f32 z=pos->z;
 this_->mPos.y=y;
 this_->mPos.z=z;
 PSMTXCopy(mtx,this_->mMtx);
 this_->v2();
 this_->v1();
 this_->v5();
}

#pragma opt_propagation off
extern "C" void fn_8013AC54(Mtx mtx) {
    const u8* mgr = (const u8*)gGraphicsMgr;
    J3DDrawBuffer* opa = *(J3DDrawBuffer* const*)(mgr + 8);
    J3DDrawBuffer* xlu = *(J3DDrawBuffer* const*)(mgr + 12);
    j3dSys.setDrawBuffer(opa, 0);
    j3dSys.setDrawBuffer(xlu, 1);
    j3dSys.setViewMtx(mtx);
}
#pragma opt_propagation reset
// Draws a flat-shaded debug sphere of the given colour and radius at pos. The game's layer/sublayer
// depth offset (layer * 0x400 + sublayer * 0x80) is added to y and z; a point in front (z > 0) moves up one layer.
extern "C" void fn_8013AC90(Vec* pos, GXColor* color, s32 layer, s32 sublayer, f32 (* __restrict viewMtx)[4], f32 radius) {
    Mtx model;
    Mtx view;
    Vec translation;
    f32 depthOffset;
    model[0][0] = radius;
    model[0][1] = 0.0f;
    model[0][2] = 0.0f;
    model[0][3] = 0.0f;
    model[1][0] = 0.0f;
    model[1][1] = 0.0f;
    model[1][2] = radius;
    model[1][3] = 0.0f;
    model[2][0] = 0.0f;
    model[2][1] = radius;
    model[2][2] = 0.0f;
    model[2][3] = 0.0f;
    if (viewMtx) {
        if (pos->z > 0.0f && layer < 1) { layer++; sublayer--; }
        depthOffset = (f32)(layer * 0x400 + sublayer * 0x80);
        JMath::gekko_ps_copy12(view, viewMtx);
        view[1][3] += depthOffset;
        view[2][3] += depthOffset;
        PSMTXConcat(view, model, model);
        translation.x = pos->x;
        translation.y = pos->y;
        translation.z = pos->z;
    } else {
        translation.z = pos->z;
        if (translation.z > 0.0f && layer < 1) { layer++; sublayer--; }
        depthOffset = (f32)(layer * 0x400 + sublayer * 0x80);
        translation.x = pos->x;
        translation.y = pos->y + depthOffset;
        translation.z += depthOffset;
    }
    model[1][0] *= lbl_8053CDE0;
    model[1][1] *= lbl_8053CDE0;
    model[1][2] *= lbl_8053CDE0;
    model[2][0] *= lbl_8053CDE0;
    model[2][1] *= lbl_8053CDE0;
    model[2][2] *= lbl_8053CDE0;
    model[0][3] += translation.x;
    model[1][3] += translation.y;
    model[2][3] += translation.z;
    fn_8030DFE8(*(void**)((char*)gGraphicsMgr + 0x24), 0);
    ((void (*)(void*, Mtx))Camera_LoadModelMatrix)(*(void**)((char*)gGraphicsMgr + 0x24), model);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, (GXLightID)(GX_LIGHT0 | GX_LIGHT1), GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevColor(GX_TEVREG0, *color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_BACK);
    GXDrawSphere1(2);
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
extern "C" void fn_8013B004(f32* rect, GXColor* color) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevColor(GX_TEVREG0, *color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 x1;
    f32 x0 = rect[0];
    f32 y0 = rect[1];
    f32 y1;
    GXWGFifo.f32 = x0;
    x1 = rect[2];
    GXWGFifo.f32 = y0;
    y1 = rect[3];
    GXPosition2f32(x1, y0);
    GXPosition2f32(x1, y1);
    GXPosition2f32(x0, y1);
    GXEnd();
}

extern GXColor lbl_8053CDD8;
extern GXColor lbl_80543F20;

extern "C" void Graphics_SetupTexturedDraw() {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    GXSetTevColor(GX_TEVREG0, lbl_8053CDD8);
    GXSetTevColor(GX_TEVREG1, lbl_80543F20);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, (GXTevColorArg)0xf, (GXTevColorArg)8, (GXTevColorArg)2, (GXTevColorArg)4);
    GXSetTevAlphaIn(GX_TEVSTAGE0, (GXTevAlphaArg)7, (GXTevAlphaArg)4, (GXTevAlphaArg)1, (GXTevAlphaArg)2);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetClipMode(GX_CLIP_DISABLE);
}

// ---- from Game/GraphicsMgr_LoadModelMatrix.cpp

// Family of thin forwarding methods on the camera/cutscene-cue-manager
// class (gGraphicsMgr's class): each reads a sub-object pointer off
// `this` and forwards to a method on it, discarding/passing through the
// result untouched.
extern "C" s32 Camera_LoadModelMatrix(void* subObj);
extern "C" s32 fn_8030DD68(void* subObj);
extern "C" s32 Camera_SetOrthoView(void* subObj);

// GraphicsMgr_LoadModelMatrix(this) - forwards to Camera_LoadModelMatrix(this->0x24), the same 3rd
// sub-object fn_8013AC90 reads off the singleton.
extern "C" s32 GraphicsMgr_LoadModelMatrix(void* this_) {
    return Camera_LoadModelMatrix(*(void**)((char*)this_ + 0x24));
}

// GraphicsMgr_SelectPNMTX8(this) - sibling of GraphicsMgr_LoadModelMatrix: forwards to fn_8030DD68
// instead of Camera_LoadModelMatrix, same this->0x24 sub-object.
extern "C" s32 GraphicsMgr_SelectPNMTX8(void* this_) {
    return fn_8030DD68(*(void**)((char*)this_ + 0x24));
}

// fn_8013B414(this) - sibling of GraphicsMgr_LoadModelMatrix/3F0: forwards to
// Camera_SetOrthoView, same this->0x24 sub-object.
extern "C" s32 fn_8013B414(void* this_) {
    return Camera_SetOrthoView(*(void**)((char*)this_ + 0x24));
}

// ---- from Game/fn_8013B438.cpp

extern "C" s32 fn_8030DFE8(void* subObj, void* matrix);

// fn_8013B438(this) - forwards to fn_8030DFE8(this->0x24, NULL) - same
// callee fn_8013AC90 uses with a live matrix pointer; NULL here likely
// means "reset to identity/no override".
extern "C" s32 fn_8013B438(void* this_) {
    return fn_8030DFE8(*(void**)((char*)this_ + 0x24), 0);
}

// ---- from Game/SubObjectForward_8013B460.cpp

// See [[reference_fsa_virtual_dispatch_codegen_trick]] for why these call
// through a real `virtual` member rather than a manual cast.
struct ActorSlot5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void slot5();
};

// Graphics_SetViewportOrthoPort(this) - forwards to this->0x14's OWN vtable slot 0x14 (a 4th
// polymorphic sub-object, distinct from the 0x8/0xc/0x24 ones seen so far).
extern "C" void Graphics_SetViewportOrthoPort(void* this_) {
    ActorSlot5* sub = *(ActorSlot5**)((char*)this_ + 0x14);
    sub->slot5();
}

// Graphics_SetOrthoPort(this) - sibling of Graphics_SetViewportOrthoPort: same vtable-slot-0x14 forward,
// but on this->0x10 (a 5th polymorphic sub-object).
extern "C" void Graphics_SetOrthoPort(void* this_) {
    ActorSlot5* sub = *(ActorSlot5**)((char*)this_ + 0x10);
    sub->slot5();
}

// ---- from Game/fn_8013B4C0.cpp

extern "C" void fn_8013D5B0(void* subObj);
extern "C" void fn_802FF548(void* subObj);

// fn_8013B4C0(this) - calls fn_8013D5B0(this->0x28) (a 6th sub-object,
// forward-referenced) then fn_802FF548(this->0x20) (a 7th sub-object,
// external).
extern "C" void fn_8013B4C0(void* this_) {
    fn_8013D5B0(*(void**)((char*)this_ + 0x28));
    fn_802FF548(*(void**)((char*)this_ + 0x20));
}

// ---- from Game/fn_8013B4F8.cpp

extern "C" s32 fn_8013D5D4(void* subObj);
extern "C" void frameInit__13J3DDrawBufferFv(void* subObj);

// fn_8013B4F8(this) - an "update all tracked sub-objects" style method:
// calls fn_8013D5D4(this->0x28) (sibling of fn_8013B4C0's fn_8013D5B0
// call) then frameInit__13J3DDrawBufferFv on BOTH this->0x8 AND this->0xc - the same
// camera-pair fn_8013AB2C registers. Confirms this->0x8/0xc get
// touched by more than one method here, consistent with a per-frame
// refresh/update.
extern "C" void fn_8013B4F8(void* this_) {
    fn_8013D5D4(*(void**)((char*)this_ + 0x28));
    frameInit__13J3DDrawBufferFv(*(void**)((char*)this_ + 0x8));
    frameInit__13J3DDrawBufferFv(*(void**)((char*)this_ + 0xc));
}

extern "C" void fn_8013B538(void* this_) {
    if (isEventMode()) {
        fn_802FF0EC(*(void**)((char*)this_ + 0x20));
    }
}

extern "C" void fn_8013B618(void* this_) {
    if (isEventMode() != 0) {
        fn_802FF0EC(*(void**)((char*)this_ + 0x20));
    }
    fn_8013D5D4(*(void**)((char*)this_ + 0x28));
    (*(J3DDrawBuffer**)((char*)this_ + 0x8))->frameInit();
    (*(J3DDrawBuffer**)((char*)this_ + 0xc))->frameInit();
}
// Draw the scene buffers, particles, and screen effects for the current game mode.
extern "C" void fn_8013B71C(GraphicsMgr* graphics) {
    if (graphics->unk_0x39 == 0 || gGameContext->mode == 4 || gGameContext->mode == 6) {
        fn_8030DFE8(*(void**)((char*)gGraphicsMgr + 0x24), 0);
        j3dSys.drawInit();
        j3dSys.reinitGX();
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        j3dSys.mDrawMode = J3DSys::SYSDRAW_Unk3;
        graphics->opaqueBuffer->draw();
        j3dSys.reinitGX();
        if (isEventMode() && gGameContext->mode != 12) {
            fn_802FF3B0(graphics->unk_0x20);
        }
        fn_8030DFE8(*(void**)((char*)gGraphicsMgr + 0x24), 0);
        j3dSys.drawInit();
        j3dSys.reinitGX();
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        j3dSys.mDrawMode = J3DSys::SYSDRAW_Unk4;
        graphics->translucentBuffer->draw();
        j3dSys.reinitGX();
        if (isEventMode() && gGameContext->mode != 12) {
            fn_802FF2D8(graphics->unk_0x20);
        }
        fn_8013DA10(graphics->particleRenderer);
        j3dSys.drawInit();
        LightRenderer_DrawOverlay(graphics->unk_0x2C);
    }
    fn_8013D908(graphics->particleRenderer);
    if (graphics->unk_0x39 == 0 || gGameContext->mode == 4 || gGameContext->mode == 6) {
        __sinit_tu_8013C5C8_cpp_8013D6E4(graphics->particleRenderer);
        if (isEventMode() || gGameContext->mode == 12) {
            fn_8015F9C0(graphics->screenEffects);
        }
    }
}
// ---- from Game/fn_8013BAF4.cpp

extern "C" s32 fn_8013DB2C(void* subObj);

// fn_8013BAF4(this) - another thin forwarder to the this->0x28
// sub-object family: fn_8013DB2C(this->0x28).
extern "C" s32 fn_8013BAF4(void* this_) {
    return fn_8013DB2C(*(void**)((char*)this_ + 0x28));
}

// ---- from Game/fn_8013BB18.cpp

extern "C" void fn_802FF3F0(void* subObj);
extern "C" void fn_8030E150(void* subObj);
extern "C" void fn_80158E88(void* subObj);

// fn_8013BB18(this) - gated on the SAME this->0x39 instance flag
// fn_8013B71C uses: if 0 (cutscene/transition NOT active), calls
// fn_802FF3F0(this->0x20) (sibling of fn_802FF0EC/802FF3B0/802FF2D8)
// and fn_8030E150(this->0x24) (sibling of the fog/color object's
// fn_8030DFE8/DD20/DD68/DD8C/DFE8 family). Always calls
// fn_80158E88(this->0x2c).
extern "C" void fn_8013BB18(void* this_) {
    u8 flag = *(u8*)((char*)this_ + 0x39);
    if (flag == 0) {
        fn_802FF3F0(*(void**)((char*)this_ + 0x20));
        fn_8030E150(*(void**)((char*)this_ + 0x24));
    }
    fn_80158E88(*(void**)((char*)this_ + 0x2c));
}

// ---- from Game/fn_8013BB64.cpp

extern char lbl_80536C50[];

extern "C" s32 fn_8030DFE8(void* subObj, void* matrix);
// PSMTXCopy from dolphin/mtx.h

// fn_8013BB64(this) - resets the fog/color object (this->0x24) via
// fn_8030DFE8(obj,NULL), refreshes lbl_80536C50->0x48/0x4c from this
// instance's own camera pair (this->0x8/0xc - the same fields
// fn_8013AC54 mirrors from the singleton itself, confirming
// lbl_80536C50 tracks WHICHEVER instance last ran this refresh), then
// copies a Mtx from this->0x24+4 (skipping a leading 4-byte field,
// likely a vtable ptr) into lbl_80536C50 via PSMTXCopy.
extern "C" void fn_8013BB64(void* this_) {
    fn_8030DFE8(*(void**)((char*)this_ + 0x24), 0);
    j3dSys.setDrawBuffer(*(J3DDrawBuffer**)((char*)this_ + 0x8), 0);
    j3dSys.setDrawBuffer(*(J3DDrawBuffer**)((char*)this_ + 0xc), 1);
    j3dSys.setViewMtx(*(Mtx*)(*(char**)((char*)this_ + 0x24) + 0x4));
}

// ---- from Game/fn_8013BBBC.cpp

extern "C" void fn_8013DC1C(void* subObj);

extern "C" void fn_8013BBBC(void* this_) {
    fn_8013DC1C(*(void**)((char*)this_ + 0x28));
#if defined(VERSION_G4SP01)
    if (PAL_ACTOR_50HZ() && ((u8*)gGraphicsMgr)[GRAPHICS_EXTRA_PARTICLE_TICK] &&
        ((u8*)this_)[GRAPHICS_FRAME_COUNTER] % 5 == 0) {
        fn_8013DC44(*(void**)((char*)this_ + 0x28));
        fn_8013DC1C(*(void**)((char*)this_ + 0x28));
    }
#endif
}

#pragma opt_propagation off
extern "C" void fn_8013BBE0(u8* this_) {
    if (gGameContext->mode == 9) {
        return;
    }
    fn_8030E154(*(void**)(this_ + 0x24));
    fn_802FF568(*(void**)(this_ + 0x20));
    fn_8013DC44(*(void**)(this_ + 0x28));
    fn_80159330(*(void**)(this_ + 0x2c));
    fn_8016005C(*(void**)(this_ + 0x30));
    u32* vp = fn_8013C394();
    JGeometry::TBox2f box((f32)vp[0], (f32)vp[1], (f32)vp[2], (f32)vp[3]);
    (*(J2DGrafContext**)(this_ + 0x14))->place(box);
    (*(J2DGrafContext**)(this_ + 0x14))->scissor(box);
    u8 b7f;
    s32 mode;
    b7f = gGameContext->b7f;
    if (!b7f || (((u32)__cntlzw(12 - (u32)(mode = gGameContext->mode)) << 19) >> 24)) {
        this_[0x39] = 0;
    } else {
        bool ev;
        if (b7f) {
            ev = evModeA(mode) != 0;
        } else {
            ev = evModeB(mode) != 0;
        }
        if (!ev) {
            this_[0x39] = 1;
        } else {
            u8 r = 0;
            if (this_[0x38] >= 0xff) {
                bool ok = true;
                if (mode != 11 && !fn_80239D38()) {
                    ok = false;
                }
                if (ok) {
                    r = 1;
                }
            }
            this_[0x39] = r;
        }
    }
#if defined(VERSION_G4SP01)
    ++this_[GRAPHICS_FRAME_COUNTER];
#endif
}
#pragma opt_propagation reset
// ---- from Game/fn_8013BE04.cpp

extern "C" void SpriteMgr_Reset(void* subObj);
extern "C" void fn_8030E5BC(void* subObj);
extern "C" void fn_8013DDEC(void* subObj);
extern "C" void fn_8015945C(void* subObj);
extern "C" void fn_801601E0(void* subObj);

// fn_8013BE04(this) - a reset() method: calls a "reset" sibling on 5
// sub-objects (this->0x20 -> SpriteMgr_Reset, ->0x24 -> fn_8030E5BC, ->0x28
// -> fn_8013DDEC, ->0x2c -> fn_8015945C, ->0x30 -> fn_801601E0 - each a
// further sibling of that sub-object's already-seen method family),
// then clears both this->0x39 (the transition-active flag) and
// this->0x38 (the frame-counter fn_8013BBE0 checks against 0xff).
extern "C" void fn_8013BE04(void* this_) {
    SpriteMgr_Reset(*(void**)((char*)this_ + 0x20));
    fn_8030E5BC(*(void**)((char*)this_ + 0x24));
    fn_8013DDEC(*(void**)((char*)this_ + 0x28));
    fn_8015945C(*(void**)((char*)this_ + 0x2c));
    fn_801601E0(*(void**)((char*)this_ + 0x30));
#if defined(VERSION_G4SP01)
    *(u8*)((char*)this_ + 0x38) = 0;
    *(u8*)((char*)this_ + 0x39) = 0;
    ((u8*)this_)[GRAPHICS_EXTRA_PARTICLE_TICK] = 0;
    ((u8*)this_)[GRAPHICS_FRAME_COUNTER] = 0;
#else
    *(u8*)((char*)this_ + 0x39) = 0;
    *(u8*)((char*)this_ + 0x38) = 0;
#endif
}

// ---- from Game/CutsceneManagerCue_dtor_8013BE60.cpp

// fn_8013BE60(this, freeFlag) - the camera/cutscene-cue-manager
// class's real destructor. Rebinds the vtable to lbl_8049F108, then
// destructs 9 embedded polymorphic sub-objects in reverse-of-
// construction order via own vtable slot 0 (byte offset 0x8) with a
// "free=1" flag: this->0x1c/0x30/0x2c/0x28/0x24/0x20, then this->0x34
// via a direct (non-virtual) call to __dt__10JUTTextureFv, then
// this->0x18/0x14/0x10. Reads this->0x4 and calls destroy__7JKRHeapFv on it.
// Finally, if freeFlag > 0, calls the base class destructor
// dtor_80084580. See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why the sub-
// object releases go through a real `virtual` member rather than a
// manual cast.
extern "C" void __dt__10JUTTextureFv(void* p, s32 flag);
extern "C" void destroy__7JKRHeapFv(void* p);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049F108[];

struct Slot0 {
    virtual void slot0(s32 arg);
};

extern "C" void* fn_8013BE60(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049F108;
        void* p;
        p = *(void**)((char*)this_ + 0x1c);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x30);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x2c);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x28);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x24);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x20);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        __dt__10JUTTextureFv(*(void**)((char*)this_ + 0x34), 1);
        p = *(void**)((char*)this_ + 0x18);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x14);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        p = *(void**)((char*)this_ + 0x10);
        if (p != 0) { ((Slot0*)p)->slot0(1); }
        destroy__7JKRHeapFv(*(void**)((char*)this_ + 0x4));
        if (flag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern void* gMsgMgr;
extern "C" void* fn_802FFDEC(void* p, JKRHeap* heap);
extern "C" void* fn_8030E718(void* p);
extern "C" void* fn_8013F3E4(void* p, JKRHeap* heap);
extern "C" void* fn_801594E8(void* p, JKRHeap* heap);
extern "C" void* fn_801602E8(void* p, JKRHeap* heap);
extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern char lbl_80465970[];

// Creates the graphics context, including its draw buffers, render subsystems, and black overlay.
extern "C" void* fn_8013BFEC(u8* graphics, JKRHeap* heap) {
    *(void**)graphics = lbl_8049F108;
    heap->getTotalFreeSize();
    gGraphicsMgr = graphics;
    *(JKRSolidHeap**)(graphics + 0x4) = JKRSolidHeap::create(0xffffffff, heap, false);
    (*(JKRSolidHeap**)(graphics + 0x4))->becomeCurrentHeap();
    *(J3DDrawBuffer**)(graphics + 0x8) = new (*(JKRSolidHeap**)(graphics + 0x4), 0) J3DDrawBuffer(0x80);
    *(J3DDrawBuffer**)(graphics + 0xc) = new (*(JKRSolidHeap**)(graphics + 0x4), 0) J3DDrawBuffer(0x80);
    (*(JKRSolidHeap**)(graphics + 0x4))->adjustSize();
    heap->becomeCurrentHeap();
    *(J2DOrthoGraph**)(graphics + 0x10) = new (heap, 0) J2DOrthoGraph(0.0f, 0.0f, (f32)(s32)JUTVideo::getManager()->getFbWidth(), (f32)(s32)JUTVideo::getManager()->getEfbHeight(), -10000.0f, 10000.0f);
    *(J2DOrthoGraph**)(graphics + 0x14) = new (heap, 0) J2DOrthoGraph(0.0f, 0.0f, (f32)(s32)JUTVideo::getManager()->getFbWidth(), (f32)(s32)JUTVideo::getManager()->getEfbHeight(), -10000.0f, 10000.0f);
#if defined(VERSION_G4SP01)
    JUTFont* font = *(JUTFont**)((char*)gMsgMgr + 0x160);
#else
    JUTFont* font = *(JUTFont**)((char*)gMsgMgr + 0x154);
#endif
    *(J2DPrint**)(graphics + 0x18) = new (heap, 0) J2DPrint(font, 0.0f, (f32)(s32)font->getHeight());
    *(JUTTexture**)(graphics + 0x34) = new (heap, 0) JUTTexture((int)JUTVideo::getManager()->getFbWidth(), (int)JUTVideo::getManager()->getEfbHeight(), GX_TF_RGB565);
    void* subsystem = operator new(0xe464, heap, 0);
    if (subsystem != 0) {
        subsystem = fn_802FFDEC(subsystem, heap);
    }
    *(void**)(graphics + 0x20) = subsystem;
    subsystem = operator new(0x85c, heap, 0);
    if (subsystem != 0) {
        subsystem = fn_8030E718(subsystem);
    }
    *(void**)(graphics + 0x24) = subsystem;
    subsystem = operator new(0x411c, heap, 0);
    if (subsystem != 0) {
        subsystem = fn_8013F3E4(subsystem, heap);
    }
    *(void**)(graphics + 0x28) = subsystem;
    subsystem = operator new(0x10, heap, 0);
    if (subsystem != 0) {
        subsystem = fn_801594E8(subsystem, heap);
    }
    *(void**)(graphics + 0x2c) = subsystem;
    subsystem = operator new(0x298, heap, 0);
    if (subsystem != 0) {
        subsystem = fn_801602E8(subsystem, heap);
    }
    *(void**)(graphics + 0x30) = subsystem;
#if defined(VERSION_G4SP01)
    const ResTIMG* blackTexture = (const ResTIMG*)(*(JKRFileLoader**)((char*)gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', lbl_80465970);
#else
    void* blackTexture = GetSharedArchiveResource('TIMG', lbl_80465970);
#endif
    *(J2DPicture**)(graphics + 0x1c) = new (heap, 0) J2DPicture((const ResTIMG*)blackTexture);
    (*(J2DPicture**)(graphics + 0x1c))->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));
#if defined(VERSION_G4SP01)
    graphics[GRAPHICS_EXTRA_PARTICLE_TICK] = 0;
    graphics[GRAPHICS_FRAME_COUNTER] = 0;
#endif
    return graphics;
}

extern "C" u32* fn_8013C394() {
    return (u32*)(*(char**)((char*)gGraphicsMgr + 0x24) + 0x144);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
