#include "Game/RegionalOffsets.h"
#include "types.h"

extern "C" const f32 lbl_8053D43C;
extern "C" f32 lbl_8053D450;

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    *(volatile f32*)0xCC008000 = x;
    *(volatile f32*)0xCC008000 = y;
    *(volatile f32*)0xCC008000 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    *(volatile f32*)0xCC008000 = s;
    *(volatile f32*)0xCC008000 = t;
}

extern "C" char* gGameContext;
extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void* room);

extern "C" char* gGraphicsMgr;
extern "C" void fn_8013B438(char* p);
extern "C" const f32 lbl_8053D430;
extern "C" const f32 lbl_8053D434;
extern "C" const f32 lbl_8053D438;
extern "C" const f32 lbl_8053D440;
extern "C" const f32 lbl_8053D444;
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(s32 attr, s32 type);
extern "C" void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 fmt, s32 frac);
extern "C" void GXSetChanCtrl(s32 chan, s32 enable, s32 amb, s32 mat, s32 mask, s32 diff, s32 attn);
extern "C" void GXSetNumChans(s32 n);
extern "C" void GXSetNumTexGens(s32 n);
extern "C" void GXSetTevColor(s32 id, u32* color);
extern "C" void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern "C" void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern "C" void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern "C" void GXSetNumTevStages(s32 n);
extern "C" void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern "C" void GXSetZMode(s32 enable, s32 func, s32 update);
extern "C" void GXSetZCompLoc(s32 before);
extern "C" void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1);
extern "C" void GXSetColorUpdate(u8 enable);
extern "C" void GXSetAlphaUpdate(s32 enable);
extern "C" void GXSetCullMode(s32 mode);
extern "C" void GXBegin(s32 prim, s32 fmt, s32 nverts);
struct FscVec3 {
    f32 x;
    f32 y;
    f32 z;
};

#include "JSystem/JMath/Inline.h"
#include "JSystem/JGeometry/Util.h"
#include "dolphin/gx/GXStruct.h"
#include "Game/LightRenderer.h"
extern "C" double sin(double x);
extern "C" double cos(double x);
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
*(volatile u8*)0xCC008000 = r;
*(volatile u8*)0xCC008000 = g;
*(volatile u8*)0xCC008000 = b;
*(volatile u8*)0xCC008000 = a;
}
#pragma opt_propagation off
// Draw an additive light volume with an elliptical rim and cap.
extern "C" void fn_80158624(LightRenderer* renderer, const f32* apex, f32 radius, const f32* center, GXColor color) {
    f32 sideVertex[3], capVertex[3], sideRadius[3], capRadius[3];
    Mtx sideRotation, capRotation;
    if (renderer->mAmbientAlpha < 0xff) {
        u32 tevColor;

        fn_8013B438(gGraphicsMgr);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        tevColor = *(u32*)&color;
        GXSetTevColor(GX_TEVREG0, &tevColor);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_RASC, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_SET);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetCullMode(GX_CULL_BACK);

        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, LIGHT_RING_SEGMENTS + 2);
        GXPosition3f32(apex[0], apex[1], apex[2]);
        GXColor4u8(0, 0, 0, 0);
        for (s32 segment = 0; segment < LIGHT_RING_SEGMENTS + 1; segment++) {
            f32 angle = 2.0f * (segment * JGeometry::TUtil<f32>::PI()) / (f32)LIGHT_RING_SEGMENTS;
            f32 sinAngle = sin(angle);
            f32 cosAngle = cos(angle);
            sideRotation[1][0] = sinAngle;
            sideRotation[2][2] = 1.0f;
            sideRotation[0][0] = cosAngle;
            sideRotation[0][1] = -sinAngle;
            sideRotation[1][1] = cosAngle;
            sideRotation[2][1] = 0.0f;
            sideRotation[1][2] = 0.0f;
            sideRotation[2][0] = 0.0f;
            sideRotation[0][2] = 0.0f;
            sideRotation[0][3] = 0.0f;
            sideRotation[1][3] = 0.0f;
            sideRotation[2][3] = 0.0f;
            sideRadius[0] = 0.0f;
            sideRadius[1] = radius;
            sideRadius[2] = 0.0f;
            PSMTXMultVec(sideRotation, (Vec*)sideRadius, (Vec*)sideVertex);
            sideVertex[1] *= 0.5f;
            JMathInlineVEC::PSVECAdd((Vec*)sideVertex, (Vec*)center, (Vec*)sideVertex);
            *(volatile f32*)0xCC008000 = sideVertex[0];
            *(volatile f32*)0xCC008000 = sideVertex[1];
            *(volatile f32*)0xCC008000 = sideVertex[2];
            GXColor4u8(color.a, color.a, color.a, color.a);
        }

        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, LIGHT_RING_SEGMENTS + 2);
        GXPosition3f32(center[0], center[1], center[2]);
        GXColor4u8(color.a, color.a, color.a, color.a);
        for (s32 segment = 0; segment < LIGHT_RING_SEGMENTS + 1; segment++) {
            f32 sinAngle, cosAngle;
            f32 angle = 2.0f * (segment * JGeometry::TUtil<f32>::PI()) / (f32)LIGHT_RING_SEGMENTS;
            sinAngle = sin(angle);
            cosAngle = cos(angle);
            capRotation[1][0] = sinAngle;
            capRotation[2][2] = 1.0f;
            capRotation[0][0] = cosAngle;
            capRotation[0][1] = -sinAngle;
            capRotation[1][1] = cosAngle;
            capRotation[2][1] = 0.0f;
            capRotation[1][2] = 0.0f;
            capRotation[2][0] = 0.0f;
            capRotation[0][2] = 0.0f;
            capRotation[0][3] = 0.0f;
            capRotation[1][3] = 0.0f;
            capRotation[2][3] = 0.0f;
            capRadius[0] = 0.0f;
            capRadius[1] = radius;
            capRadius[2] = 0.0f;
            PSMTXMultVec(capRotation, (Vec*)capRadius, (Vec*)capVertex);
            capVertex[1] *= 0.5f;
            JMathInlineVEC::PSVECAdd((Vec*)capVertex, (Vec*)center, (Vec*)capVertex);
            *(volatile f32*)0xCC008000 = capVertex[0];
            *(volatile f32*)0xCC008000 = capVertex[1];
            *(volatile f32*)0xCC008000 = capVertex[2];
            GXColor4u8(color.a, color.a, color.a, color.a);
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_80158B3C(char* p) {
    *(u8*)(p + 0x4) = 0xff;
    *(u8*)(p + 0x5) = 0xff;
    *(u8*)(p + 0x6) = 0xff;
    *(u8*)(p + 0x7) = 0;
    *(u8*)(p + 0xc) = 0xff;
}


extern "C" char* gGraphicsMgr;
extern "C" void fn_8013B438(char* p);
extern "C" void load__10JUTTextureF11_GXTexMapID(char* self, s32 id);
extern "C" void GXClearVtxDesc(void);
extern "C" void GXSetVtxDesc(s32 attr, s32 type);
extern "C" void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 fmt, s32 frac);
extern "C" void GXSetChanCtrl(s32 chan, s32 enable, s32 amb, s32 mat, s32 mask, s32 diff, s32 attn);
extern "C" void GXSetNumChans(s32 n);
extern "C" void GXSetTexCoordGen2(s32 coord, s32 type, s32 src, s32 mtx, s32 normalize, s32 post);
extern "C" void GXSetNumTexGens(s32 n);
extern "C" void GXSetTevColor(s32 id, u32* color);
extern "C" void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern "C" void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern "C" void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern "C" void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern "C" void GXSetTevSwapMode(s32 stage, s32 ras, s32 tex);
extern "C" void GXSetTevSwapModeTable(s32 id, s32 r, s32 g, s32 b, s32 a);
extern "C" void GXSetNumTevStages(s32 n);
extern "C" void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern "C" void GXSetZMode(s32 enable, s32 func, s32 update);
extern "C" void GXSetZCompLoc(s32 before);
extern "C" void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1);
extern "C" void GXSetColorUpdate(u8 enable);
extern "C" void GXSetAlphaUpdate(s32 enable);
extern "C" void GXSetCullMode(s32 mode);
extern "C" void GXBegin(s32 prim, s32 fmt, s32 nverts);
#pragma opt_propagation off
// Draws the shadow texture as a flat square of half-width `size` on the ground at `pos`,
// tinted with `color` (faded by mShadowAlpha). Only for TV rooms (room < 8).
extern "C" void LightRenderer_DrawShadow(LightRenderer* renderer, s32 room, f32 size, f32* pos, u8* color) {
    if (room >= 8) {
        return;
    }
    if (renderer->mAmbientAlpha >= 0xff) {
        if (*(u32*)&renderer->mOverlayColor == 0xFFFFFF00) {
            return;
        }
    }
    fn_8013B438(gGraphicsMgr);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    if (renderer->mShadowAlpha < 0xff) {
        u32 tevColor;
        u8 faded[4];
        faded[0] = color[0];
        faded[1] = color[1];
        faded[2] = color[2];
        faded[3] = color[3] * renderer->mShadowAlpha / 255;
        tevColor = *(u32*)faded;
        GXSetTevColor(GX_TEVREG0, &tevColor);
    } else {
        u32 tevColor = *(u32*)color;
        GXSetTevColor(GX_TEVREG0, &tevColor);
    }
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_RED);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_SET);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetColorUpdate(GX_FALSE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    load__10JUTTextureF11_GXTexMapID((char*)renderer->mShadowTexture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    volatile f32* fifo = (volatile f32*)0xCC008000;
    f32 one;
    f32 right;
    f32 minusOne;
    f32 left;
    f32 back;
    f32 y;
    f32 front;
    f32 x;
    one = 1.0f;
    minusOne = -1.0f;
    x = pos[0];
    back = pos[2];
    left = x - size;
    y = pos[1];
    front = back + size;
    right = x + size;
    *fifo = left;
    *fifo = y;
    *fifo = front;
    *fifo = minusOne;
    *fifo = minusOne;
    back -= size;
    *fifo = right;
    *fifo = y;
    *fifo = front;
    *fifo = one;
    *fifo = minusOne;
    *fifo = right;
    *fifo = y;
    *fifo = back;
    *fifo = one;
    *fifo = one;
    *fifo = left;
    *fifo = y;
    *fifo = back;
    *fifo = minusOne;
    *fifo = one;
}
#pragma opt_propagation reset
static char lbl_804BFB60[0x40]; // GXLightObj
extern "C" const f32 lbl_8053D440;
extern "C" const f32 lbl_8053D43C;
extern "C" const f32 lbl_8053D454;
extern "C" const f32 lbl_8053D458;
extern "C" u32 lbl_8053D420;
extern "C" u32 lbl_8053D424;
extern "C" u32 lbl_8053D428;
extern "C" u32 lbl_8053D42C;
extern "C" void GXInitLightPos(char* light, f32 x, f32 y, f32 z);
extern "C" void GXInitLightAttn(char* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
extern "C" void GXInitLightColor(char* light, u32* color);
extern "C" void GXLoadLightObjImm(char* light, s32 chan);
extern "C" void GXSetChanAmbColor(s32 chan, u32* color);
extern "C" void GXSetChanMatColor(s32 chan, u32* color);
extern "C" void fn_80158E88(void) {
    u32 c1;
    u32 c2;
    u32 c3;
    u32 c4;
    GXInitLightPos(lbl_804BFB60, lbl_8053D454, lbl_8053D454, lbl_8053D458);
    GXInitLightAttn(lbl_804BFB60, lbl_8053D43C, lbl_8053D440, lbl_8053D440, lbl_8053D43C, lbl_8053D440, lbl_8053D440);
    c1 = lbl_8053D420;
    GXInitLightColor(lbl_804BFB60, &c1);
    GXLoadLightObjImm(lbl_804BFB60, 1);
    GXInitLightPos(lbl_804BFB60, lbl_8053D458, lbl_8053D454, lbl_8053D458);
    c2 = lbl_8053D424;
    GXInitLightColor(lbl_804BFB60, &c2);
    GXLoadLightObjImm(lbl_804BFB60, 2);
    c3 = lbl_8053D428;
    GXSetChanAmbColor(4, &c3);
    c4 = lbl_8053D42C;
    GXSetChanMatColor(4, &c4);
}

extern "C" u8* sManager__8JUTVideo;
extern "C" u32 lbl_80543F28;
extern "C" void Graphics_SetViewportOrthoPort(void* this_);
#pragma push
#pragma opt_propagation off
// Draws the full-screen lighting overlay: writes the ambient alpha into the framebuffer's alpha,
// blends the overlay colour over the screen (mode +0xd picks the blend), then darkens the screen
// by the framebuffer alpha. Nothing to do with no overlay colour and full ambient light.
extern "C" void LightRenderer_DrawOverlay(LightRenderer* renderer) {
    f32 width;
    f32 height;

    if (*(u32*)&renderer->mOverlayColor == 0xFFFFFF00) {
        if (renderer->mAmbientAlpha >= 0xff) return;
    }
    width = (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 0x4) + 0x4);
    height = (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 0x4) + 0x6);
    Graphics_SetViewportOrthoPort(gGraphicsMgr);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTevStages(1);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_NONE);
    u8 ambientAlpha = renderer->mAmbientAlpha;
    if (ambientAlpha < 0xff) {
        // pass 1: framebuffer alpha = ambient alpha
        u32 color;
        u8 rgba[4];
        *(u32*)rgba = lbl_80543F28;
        rgba[3] = ambientAlpha;
        color = *(u32*)rgba;
        GXSetTevColor(GX_TEVREG0, &color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_SET);
        GXSetColorUpdate(GX_FALSE);
        GXSetAlphaUpdate(GX_TRUE);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        f32 zero = lbl_8053D440;
        GXPosition3f32(zero, zero, zero);
        GXPosition3f32(width, zero, zero);
        GXPosition3f32(width, height, zero);
        GXPosition3f32(zero, height, zero);
    }
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    if (*(u32*)&renderer->mOverlayColor != 0xFFFFFF00) {
        // pass 2: the overlay colour
        u32 color = *(u32*)&renderer->mOverlayColor;
        GXSetTevColor(GX_TEVREG0, &color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        if (renderer->mOverlayBlendMode != 0) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_DSTALPHA, GX_LO_SET);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_SRCCLR, GX_LO_SET);
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        f32 zero2 = lbl_8053D440;
        GXPosition3f32(zero2, zero2, zero2);
        GXPosition3f32(width, zero2, zero2);
        GXPosition3f32(width, height, zero2);
        GXPosition3f32(zero2, height, zero2);
    }
    if (renderer->mAmbientAlpha >= 0xff) {
        return;
    }
    // pass 3: screen *= framebuffer alpha
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_DSTALPHA, GX_LO_SET);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 zero3 = lbl_8053D440;
    GXPosition3f32(zero3, zero3, zero3);
    GXPosition3f32(width, zero3, zero3);
    GXPosition3f32(width, height, zero3);
    GXPosition3f32(zero3, height, zero3);
}
#pragma pop
extern "C" void fn_80159330(char* p) {
    struct Local {
        static inline bool isMode(s32 m) {
            return *(s32*)(gGameContext + 0x4c) == m;
        }
        static inline u8 isEnd() {
            u8 r = isMode(0xc);
            return r;
        }
    };
    bool flag;
    u8 end = Local::isEnd();
    if (end) {
        return;
    }
    s32 kind = *(s32*)(gGameContext + 0x4c);
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        u8 selected = 0;
        if (kind == 7) goto set;
        if (kind == 8) goto set;
        if (kind == 9) goto set;
        if (kind == 0x16) goto set;
        if (kind == 0xa) goto set;
        if (kind == 0xb) goto set;
        goto done;
    set:
        selected = 1;
    done:
        flag = selected;
    } else {
        u8 selected = 0;
        if (kind == 7) goto set2;
        if (kind == 8) goto set2;
        if (kind == 9) goto set2;
        if (kind == 0x16) goto set2;
        if (kind == 0xa) goto set2;
        if (kind == 0xb) goto set2;
        if (kind == 0xc) goto set2;
        goto done2;
    set2:
        selected = 1;
    done2:
        flag = selected;
    }
    if (flag) {
        if (fn_802DCD0C(GetAreaManager())) {
            goto fin;
        }
    }
    if (*(u8*)(gGameContext + 0x94) == 0 && *(u8*)(gGameContext + 0x96) == 0) {
        *(u8*)(p + 0xd) = 0;
    }
fin:
    *(u8*)(p + 0xe) = 0xff;
}

extern "C" void fn_8015945C(char* p) {
    *(u8*)(p + 0x4) = 0xff;
    *(u8*)(p + 0x5) = 0xff;
    *(u8*)(p + 0x6) = 0xff;
    *(u8*)(p + 0x7) = 0;
    *(u8*)(p + 0xc) = 0xff;
    *(u8*)(p + 0xd) = 0;
    *(u8*)(p + 0xe) = 0xff;
}

extern "C" char lbl_804A0160[];
extern "C" char lbl_80465E28[];
extern "C" char* gGameContext;
extern "C" void __dt__10JUTTextureFv(char* p, s32 flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* __nw__FUlP7JKRHeapi(u32 size, void* heap, s32 align);
extern "C" void storeTIMG__10JUTTextureFPC7ResTIMGUc(char* self, const void* timg, u8 palette);
extern "C" char* fn_80159484(char* p, s16 param_2) {
    if (p != 0) {
        *(char**)p = lbl_804A0160;
        __dt__10JUTTextureFv(*(char**)(p + 0x8), 1);
        if (param_2 > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" char* fn_801594E8(char* p, void* heap) {
    struct VObj {
        virtual void v00();
        virtual void v01();
        virtual void v02();
        virtual void v03();
        virtual void* v04(u32, void*);
    };
    char* tex;
    VObj* sub;
    void* uVar2;

    *(char**)p = lbl_804A0160;
    *(s32*)(p + 0x4) = -1;
    tex = (char*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
    if (tex != 0) {
        sub = *(VObj**)(gGameContext + GAME_UI_ARCHIVE);
        uVar2 = sub->v04(0x3f3f3f3f, lbl_80465E28);
        *(s32*)(tex + 0x28) = 0;
        storeTIMG__10JUTTextureFPC7ResTIMGUc(tex, uVar2, 0);
        *(u8*)(tex + 0x3b) = *(u8*)(tex + 0x3b) & 2;
    }
    *(char**)(p + 0x8) = tex;
    return p;
}

static void __sinit_tu_80158624_cpp(void) {
}

struct JASGenericMemPool {
    JASGenericMemPool();
    ~JASGenericMemPool();

    void* mRunner;
    int mFreeMemCount;
    int mTotalMemCount;
    u32 mUsedMemCount;
};

template <typename T>
struct JASMemPool : public JASGenericMemPool {
    JASMemPool<T>() : JASGenericMemPool() {}
    ~JASMemPool<T>() {}
};

template <typename T>
struct JASMemPool_MultiThreaded : public JASGenericMemPool {};

class JASTrack {
public:
    class TChannelMgr;
};
class JASChannel;
class JAIStream;
class JAISoundChild;
class JAISeq;
class JAISe;
class JASPoolObj3_FSA;
class JASPoolObj4_FSA;

template <typename T>
struct JASPoolAllocObject {
    static JASMemPool<T> memPool_;
};

template <typename T>
struct JASPoolAllocObject_MultiThreaded {
    static JASMemPool_MultiThreaded<T> memPool_;
};

template <>
JASMemPool_MultiThreaded<JASTrack::TChannelMgr> JASPoolAllocObject_MultiThreaded<JASTrack::TChannelMgr>::memPool_;
template <>
JASMemPool_MultiThreaded<JASTrack> JASPoolAllocObject_MultiThreaded<JASTrack>::memPool_;
template <>
JASMemPool_MultiThreaded<JASChannel> JASPoolAllocObject_MultiThreaded<JASChannel>::memPool_;
template <>
JASMemPool<JASPoolObj3_FSA> JASPoolAllocObject<JASPoolObj3_FSA>::memPool_;
template <>
JASMemPool<JASPoolObj4_FSA> JASPoolAllocObject<JASPoolObj4_FSA>::memPool_;
template <>
JASMemPool<JAIStream> JASPoolAllocObject<JAIStream>::memPool_;
template <>
JASMemPool<JAISoundChild> JASPoolAllocObject<JAISoundChild>::memPool_;
template <>
JASMemPool<JAISeq> JASPoolAllocObject<JAISeq>::memPool_;
template <>
JASMemPool<JAISe> JASPoolAllocObject<JAISe>::memPool_;