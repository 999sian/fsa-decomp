#include "Dolphin/gx.h"

// clang-format off
GXRenderModeObj GXNtsc480IntDf = {
	VI_TVMODE_NTSC_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	8, 8, 10, 12, 10, 8, 8,
};

GXRenderModeObj GXNtsc480Int = {
	VI_TVMODE_NTSC_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	0, 0, 21, 22, 21, 0, 0,
};

GXRenderModeObj GXMpal480IntDf = {
	VI_TVMODE_MPAL_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	8, 8, 10, 12, 10, 8, 8,
};

GXRenderModeObj GXPal528IntDf = {
	VI_TVMODE_PAL_INT, 640, 528, 528, 40, 23, 640, 528, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	8, 8, 10, 12, 10, 8, 8,
};

GXRenderModeObj GXEurgb60Hz480IntDf = {
	VI_TVMODE_EURGB60_INT, 640, 480, 480, 40, 0, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	8, 8, 10, 12, 10, 8, 8,
};
// clang-format on

/**
 * @note Address: N/A
 * @note Size: 0x144
 */
void GXAdjustForOverscan(GXRenderModeObj* rIn, GXRenderModeObj* rOut, u16 horiz, u16 vert)
{
	// UNUSED FUNCTION
}

/**
 * @note Address: 0x800E5C44
 * @note Size: 0x7C
 */
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height)
{
	gx->cpDispSrc = 0;
	GX_SET_REG(gx->cpDispSrc, left, 22, 31);
	GX_SET_REG(gx->cpDispSrc, top, 12, 21);
	GX_SET_REG(gx->cpDispSrc, 0x49, 0, 7);

	gx->cpDispSize = 0;
	GX_SET_REG(gx->cpDispSize, width - 1, 22, 31);
	GX_SET_REG(gx->cpDispSize, height - 1, 12, 21);
	GX_SET_REG(gx->cpDispSize, 0x4A, 0, 7);
}

/**
 * @note Address: 0x800E5CC0
 * @note Size: 0x7C
 */
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height)
{
	gx->cpTexSrc = 0;
	GX_SET_REG(gx->cpTexSrc, left, 22, 31);
	GX_SET_REG(gx->cpTexSrc, top, 12, 21);
	GX_SET_REG(gx->cpTexSrc, 0x49, 0, 7);

	gx->cpTexSize = 0;
	GX_SET_REG(gx->cpTexSize, width - 1, 22, 31);
	GX_SET_REG(gx->cpTexSize, height - 1, 12, 21);
	GX_SET_REG(gx->cpTexSize, 0x4A, 0, 7);
}

/**
 * @note Address: 0x800E5D3C
 * @note Size: 0x34
 */
void GXSetDispCopyDst(u16 width, u16 height)
{
	u16 stride       = width * 2;
	gx->cpDispStride = 0;
	GX_SET_REG(gx->cpDispStride, stride >> 5, 22, 31);
	GX_SET_REG(gx->cpDispStride, 0x4D, 0, 7);
}

/**
 * Sets the size and format of the texture that GXCopyTex makes from the EFB. With useMIPmap, the copy is
 * scaled down to half the width and height of its source. Nothing is sent to the hardware until GXCopyTex.
 */
void GXSetTexCopyDst(u16 width, u16 height, GXTexFmt format, GXBool useMIPmap)
{
	u32 rowTiles, colTiles, planes;
	u32 formatHighBit;
	u8 copyFormat;

	gx->cpTexZ = GX_FALSE;

	// The hardware's format number is the format without its Z (0x10) and copy (0x20) flags, except for Z16
	copyFormat = format & 0xf;
	if (format == GX_TF_Z16) {
		copyFormat = 0xb;
	}

	switch (format) {
	case GX_TF_I4:
	case GX_TF_I8:
	case GX_TF_IA4:
	case GX_TF_IA8:
	case GX_CTF_YUVA8:
		GX_SET_REG(gx->cpTex, GX_BP_COPY_CONVERSION_YUV, GX_BP_COPYEXECUTE_CONVERSION_ST, GX_BP_COPYEXECUTE_CONVERSION_END);
		break;
	default:
		GX_SET_REG(gx->cpTex, GX_BP_COPY_CONVERSION_RGB, GX_BP_COPYEXECUTE_CONVERSION_ST, GX_BP_COPYEXECUTE_CONVERSION_END);
		break;
	}

	gx->cpTexZ = (format & 0x10) == 0x10;

	formatHighBit = copyFormat >> 3;

	GX_SET_REG(gx->cpTex, formatHighBit, GX_BP_COPYEXECUTE_TEX_FMT_HI_ST, GX_BP_COPYEXECUTE_TEX_FMT_HI_END);

	copyFormat &= 7;

	__GetImageTileCount(format, width, height, &rowTiles, &colTiles, &planes);

	gx->cpTexStride = 0;
	GX_SET_REG(gx->cpTexStride, rowTiles * planes, 22, 31);
	GX_SET_REG(gx->cpTexStride, GX_BP_REG_DISPCOPYSTRIDE, 0, 7);

	GX_SET_REG(gx->cpTex, useMIPmap, GX_BP_COPYEXECUTE_HALF_SCALE_ST, GX_BP_COPYEXECUTE_HALF_SCALE_END);
	GX_SET_REG(gx->cpTex, copyFormat, GX_BP_COPYEXECUTE_TEX_FMT_LO_ST, GX_BP_COPYEXECUTE_TEX_FMT_LO_END);
}

/**
 * @note Address: 0x800E5EA0
 * @note Size: 0x24
 */
void GXSetDispCopyFrame2Field(GXCopyMode mode)
{
	GX_SET_REG(gx->cpDisp, mode, 18, 19);
	GX_SET_REG(gx->cpTex, 0, 18, 19);
}

/**
 * @note Address: 0x800E5EC4
 * @note Size: 0x58
 */
void GXSetCopyClamp(GXFBClamp clamp)
{
	GXBool clamp1 = ((clamp & 1) == 1);
	GXBool clamp2 = ((clamp & 2) == 2);
	GX_SET_REG(gx->cpDisp, clamp1, 31, 31);
	GX_SET_REG(gx->cpDisp, clamp2, 30, 30);
	GX_SET_REG(gx->cpTex, clamp1, 31, 31);
	GX_SET_REG(gx->cpTex, clamp2, 30, 30);
}

// A copy's vertical scale as the hardware takes it: EFB lines per XFB line, 1.8 fixed point (0x100: no scaling).
#define GX_COPY_YSCALE(yScale) ((u32)(256.0f / (yScale)) & 0x1FF)

/**
 * How many XFB lines a copy of `height` EFB lines makes, at a GX_COPY_YSCALE scale. At most 0x400.
 */
static u32 __GXGetNumXfbLines(u32 height, u32 scale)
{
	u32 numLines;
	u32 actualHeight;
	u32 newScale;

	numLines     = (height - 1) * 0x100;
	actualHeight = (numLines / scale) + 1;

	newScale = scale;

	if (newScale > 0x80 && newScale < 0x100) {
		while (newScale % 2 == 0) {
			newScale /= 2;
		}

		if (height % newScale == 0) {
			actualHeight++;
		}
	}

	if (actualHeight > 0x400) {
		actualHeight = 0x400;
	}

	return actualHeight;
}

/**
 * @note Address: 0x800E5F1C
 * @note Size: 0x90
 */
u16 GXGetNumXfbLines(const u16 efbHeight, f32 yScale)
{
	u32 scale = (u32)(256.0f / yScale) & 0x1FF;

	return __GXGetNumXfbLines(efbHeight, scale);
}

/**
 * Finds the vertical scale (for GXSetDispCopyYScale) that copies efbHeight lines to about xfbHeight lines.
 * The hardware rounds the scale, so the plain ratio can miss: the height it's computed from is lowered while the
 * copy has too many lines, then raised while it has too few. When raised, the last scale that was still short of
 * xfbHeight is returned, so the copy never has more lines than asked for.
 */
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight)
{
	u32 scale;
	u32 targetHeight;
	u32 numLines;
	f32 result;
	f32 yScale;

	targetHeight = xfbHeight;
	yScale       = (f32)xfbHeight / (f32)efbHeight;
	scale        = GX_COPY_YSCALE(yScale);
	numLines     = __GXGetNumXfbLines(efbHeight, scale);

	while (numLines > xfbHeight) {
		targetHeight--;
		yScale   = (f32)targetHeight / (f32)efbHeight;
		scale    = GX_COPY_YSCALE(yScale);
		numLines = __GXGetNumXfbLines(efbHeight, scale);
	}

	result = yScale;
	while (numLines < xfbHeight) {
		result = yScale;
		targetHeight++;
		yScale   = (f32)targetHeight / (f32)efbHeight;
		scale    = GX_COPY_YSCALE(yScale);
		numLines = __GXGetNumXfbLines(efbHeight, scale);
	}

	return result;
}

/**
 * Sets how much a copy from the EFB to the XFB is stretched vertically (1.0: not at all).
 * Returns how many XFB lines the current display copy source makes at that scale.
 */
u32 GXSetDispCopyYScale(f32 yScale)
{
	u32 scale;
	GXBool doScale;
	u32 efbHeight;
	u32 reg;

	scale   = GX_COPY_YSCALE(yScale);
	doScale = (scale != 0x100);

	reg = 0;
	GX_SET_REG(reg, scale, 23, 31);
	GX_SET_REG(reg, GX_BP_REG_DISPCOPYSCALEY, 0, 7);
	GX_BP_LOAD_REG(reg);
	gx->bpSentNot = GX_FALSE;

	GX_SET_REG(gx->cpDisp, doScale, GX_BP_COPYEXECUTE_SCALE_Y_ST, GX_BP_COPYEXECUTE_SCALE_Y_END);

	// The register holds the height minus 1.
	efbHeight = (gx->cpDispSize >> 10 & 0x3FF) + 1;

	return __GXGetNumXfbLines(efbHeight, scale);
}

/**
 * @note Address: 0x800E62B0
 * @note Size: 0x78
 */
void GXSetCopyClear(GXColor clearColor, u32 clearZ)
{
	u32 reg = 0;
	GX_SET_REG(reg, clearColor.r, 24, 31);
	GX_SET_REG(reg, clearColor.a, 16, 23);
	GX_SET_REG(reg, 0x4F, 0, 7);
	GX_BP_LOAD_REG(reg);

	reg = 0;
	GX_SET_REG(reg, clearColor.b, 24, 31);
	GX_SET_REG(reg, clearColor.g, 16, 23);
	GX_SET_REG(reg, 0x50, 0, 7);
	GX_BP_LOAD_REG(reg);

	reg = 0;
	GX_SET_REG(reg, clearZ, 8, 31);
	GX_SET_REG(reg, 0x51, 0, 7);
	GX_BP_LOAD_REG(reg);

	gx->bpSentNot = GX_FALSE;
}

/**
 * Sets how EFB pixels are filtered when they're copied to the XFB or a texture.
 * useAA: samplePattern gives the x and y of the 3 samples of 4 pixels (0-11, in 1/12 of a pixel) for
 * antialiasing; otherwise all are at the pixel's center.
 * doVertFilt: vFilt gives the weights (64 is 1.0) that blend a line with its neighbours to reduce flicker: 2 for
 * the line above, 3 for the line itself, 2 for the line below. Otherwise only the line itself counts.
 */
void GXSetCopyFilter(GXBool useAA, u8 samplePattern[12][2], GXBool doVertFilt, u8 vFilt[7])
{
	u32 sampleRegs[4];
	u32 vertFiltReg0;
	u32 vertFiltReg1;

	if (useAA) {
		sampleRegs[0] = 0;
		GX_SET_REG(sampleRegs[0], samplePattern[0][0], 28, 31);
		GX_SET_REG(sampleRegs[0], samplePattern[0][1], 24, 27);
		GX_SET_REG(sampleRegs[0], samplePattern[1][0], 20, 23);
		GX_SET_REG(sampleRegs[0], samplePattern[1][1], 16, 19);
		GX_SET_REG(sampleRegs[0], samplePattern[2][0], 12, 15);
		GX_SET_REG(sampleRegs[0], samplePattern[2][1], 8, 11);
		GX_SET_REG(sampleRegs[0], GX_BP_REG_DISPCOPYFILTER0, 0, 7);

		sampleRegs[1] = 0;
		GX_SET_REG(sampleRegs[1], samplePattern[3][0], 28, 31);
		GX_SET_REG(sampleRegs[1], samplePattern[3][1], 24, 27);
		GX_SET_REG(sampleRegs[1], samplePattern[4][0], 20, 23);
		GX_SET_REG(sampleRegs[1], samplePattern[4][1], 16, 19);
		GX_SET_REG(sampleRegs[1], samplePattern[5][0], 12, 15);
		GX_SET_REG(sampleRegs[1], samplePattern[5][1], 8, 11);
		GX_SET_REG(sampleRegs[1], GX_BP_REG_DISPCOPYFILTER1, 0, 7);

		sampleRegs[2] = 0;
		GX_SET_REG(sampleRegs[2], samplePattern[6][0], 28, 31);
		GX_SET_REG(sampleRegs[2], samplePattern[6][1], 24, 27);
		GX_SET_REG(sampleRegs[2], samplePattern[7][0], 20, 23);
		GX_SET_REG(sampleRegs[2], samplePattern[7][1], 16, 19);
		GX_SET_REG(sampleRegs[2], samplePattern[8][0], 12, 15);
		GX_SET_REG(sampleRegs[2], samplePattern[8][1], 8, 11);
		GX_SET_REG(sampleRegs[2], GX_BP_REG_DISPCOPYFILTER2, 0, 7);

		sampleRegs[3] = 0;
		GX_SET_REG(sampleRegs[3], samplePattern[9][0], 28, 31);
		GX_SET_REG(sampleRegs[3], samplePattern[9][1], 24, 27);
		GX_SET_REG(sampleRegs[3], samplePattern[10][0], 20, 23);
		GX_SET_REG(sampleRegs[3], samplePattern[10][1], 16, 19);
		GX_SET_REG(sampleRegs[3], samplePattern[11][0], 12, 15);
		GX_SET_REG(sampleRegs[3], samplePattern[11][1], 8, 11);
		GX_SET_REG(sampleRegs[3], GX_BP_REG_DISPCOPYFILTER3, 0, 7);
	} else {
		// Every x and y is 6, the center.
		sampleRegs[0] = GX_BP_REG_DISPCOPYFILTER0 << 24 | 0x666666;
		sampleRegs[1] = GX_BP_REG_DISPCOPYFILTER1 << 24 | 0x666666;
		sampleRegs[2] = GX_BP_REG_DISPCOPYFILTER2 << 24 | 0x666666;
		sampleRegs[3] = GX_BP_REG_DISPCOPYFILTER3 << 24 | 0x666666;
	}

	GX_BP_LOAD_REG(sampleRegs[0]);
	GX_BP_LOAD_REG(sampleRegs[1]);
	GX_BP_LOAD_REG(sampleRegs[2]);
	GX_BP_LOAD_REG(sampleRegs[3]);

	vertFiltReg0 = 0;
	GX_SET_REG(vertFiltReg0, GX_BP_REG_COPYFILTER0, 0, 7);
	vertFiltReg1 = 0;
	GX_SET_REG(vertFiltReg1, GX_BP_REG_COPYFILTER1, 0, 7);

	if (doVertFilt) {
		GX_SET_REG(vertFiltReg0, vFilt[0], 26, 31);
		GX_SET_REG(vertFiltReg0, vFilt[1], 20, 25);
		GX_SET_REG(vertFiltReg0, vFilt[2], 14, 19);
		GX_SET_REG(vertFiltReg0, vFilt[3], 8, 13);
		GX_SET_REG(vertFiltReg1, vFilt[4], 26, 31);
		GX_SET_REG(vertFiltReg1, vFilt[5], 20, 25);
		GX_SET_REG(vertFiltReg1, vFilt[6], 14, 19);

	} else {
		GX_SET_REG(vertFiltReg0, 0, 26, 31);
		GX_SET_REG(vertFiltReg0, 0, 20, 25);
		GX_SET_REG(vertFiltReg0, 21, 14, 19);
		GX_SET_REG(vertFiltReg0, 22, 8, 13);
		GX_SET_REG(vertFiltReg1, 21, 26, 31);
		GX_SET_REG(vertFiltReg1, 0, 20, 25);
		GX_SET_REG(vertFiltReg1, 0, 14, 19);
	}

	GX_BP_LOAD_REG(vertFiltReg0);
	GX_BP_LOAD_REG(vertFiltReg1);

	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E6530
 * @note Size: 0x14
 */
void GXSetDispCopyGamma(GXGamma gamma)
{
	GX_SET_REG(gx->cpDisp, gamma, 23, 24);
}

/**
 * @brief Copies the embedded frame buffer to the external frame buffer at dest, using the source area, size,
 * stride and filters set beforehand. With doClear, also clears the EFB to the copy clear color and Z.
 *
 * The pixel engine registers that would get in the way of the copy are overridden for its duration, then
 * reloaded from their shadow copies in gx.
 */
void GXCopyDisp(void* dest, GXBool doClear)
{
	u32 reg;
	u32 physAddr;
	GXBool changedZControl;

	if (doClear) {
		// The clear has to reach every pixel: Z test always passes, no blending or logic op.
		reg = gx->zmode;
		GX_SET_REG(reg, GX_TRUE, GX_BP_ZMODE_TEST_ENABLE_ST, GX_BP_ZMODE_TEST_ENABLE_END);
		GX_SET_REG(reg, GX_ALWAYS, GX_BP_ZMODE_COMPARE_ST, GX_BP_ZMODE_COMPARE_END);
		GX_BP_LOAD_REG(reg);

		reg = gx->cmode0;
		GX_SET_REG(reg, GX_FALSE, GX_BP_BLENDMODE_ENABLE_ST, GX_BP_BLENDMODE_ENABLE_END);
		GX_SET_REG(reg, GX_FALSE, GX_BP_BLENDMODE_LOGIC_OP_ST, GX_BP_BLENDMODE_LOGIC_OP_END);
		GX_BP_LOAD_REG(reg);
	}

	// Turn off "Z compare before texturing" if it is on.
	changedZControl = GX_FALSE;
	if ((doClear || (gx->peCtrl & 0x7) == GX_PF_Z24) && (gx->peCtrl >> 6 & 0x1) == GX_TRUE) {
		changedZControl = GX_TRUE;
		reg             = gx->peCtrl;
		GX_SET_REG(reg, GX_FALSE, GX_BP_ZCONTROL_BEFORE_TEX_ST, GX_BP_ZCONTROL_BEFORE_TEX_END);
		GX_BP_LOAD_REG(reg);
	}

	GX_BP_LOAD_REG(gx->cpDispSrc);
	GX_BP_LOAD_REG(gx->cpDispSize);
	GX_BP_LOAD_REG(gx->cpDispStride);

	// The destination is a physical address in units of 32 bytes.
	physAddr = (u32)dest & 0x3FFFFFFF;
	reg      = 0;
	GX_SET_REG(reg, physAddr >> 5, 11, 31);
	GX_SET_REG(reg, GX_BP_REG_TEXCOPYDST, 0, 7);
	GX_BP_LOAD_REG(reg);

	// Bit 20: clear after copying. Bit 17: display copy rather than texture copy.
	GX_SET_REG(gx->cpDisp, doClear, 20, 20);
	GX_SET_REG(gx->cpDisp, GX_TRUE, 17, 17);
	GX_SET_REG(gx->cpDisp, GX_BP_REG_COPYEXECUTE, 0, 7);
	GX_BP_LOAD_REG(gx->cpDisp);

	if (doClear) {
		GX_BP_LOAD_REG(gx->zmode);
		GX_BP_LOAD_REG(gx->cmode0);
	}

	if (changedZControl) {
		GX_BP_LOAD_REG(gx->peCtrl);
	}

	gx->bpSentNot = GX_FALSE;
}

/**
 * Copies the part of the EFB set by GXSetTexCopySrc to a texture at dest, in the format set by GXSetTexCopyDst.
 * doClear: also clears that part of the EFB to the GXSetCopyClear color and Z. Clearing needs the Z test on and
 * always passing, and no blending, so those are set for the copy and put back after it.
 * A Z texture is copied with the pixel format set to Z24, also just for the copy.
 */
void GXCopyTex(void* dest, GXBool doClear)
{
	u32 reg;
	u32 zControl;
	u32 physAddr;
	GXBool zControlChanged;

	if (doClear) {
		reg = gx->zmode;
		GX_SET_REG(reg, GX_TRUE, GX_BP_ZMODE_TEST_ENABLE_ST, GX_BP_ZMODE_TEST_ENABLE_END);
		GX_SET_REG(reg, GX_ALWAYS, GX_BP_ZMODE_COMPARE_ST, GX_BP_ZMODE_COMPARE_END);
		GX_BP_LOAD_REG(reg);

		reg = gx->cmode0;
		GX_SET_REG(reg, GX_FALSE, GX_BP_BLENDMODE_ENABLE_ST, GX_BP_BLENDMODE_ENABLE_END);
		GX_SET_REG(reg, GX_FALSE, GX_BP_BLENDMODE_LOGIC_OP_ST, GX_BP_BLENDMODE_LOGIC_OP_END);
		GX_BP_LOAD_REG(reg);
	}

	zControlChanged = GX_FALSE;
	zControl        = gx->peCtrl;
	if (gx->cpTexZ && (zControl & 0x7) != GX_PF_Z24) {
		zControlChanged = GX_TRUE;
		GX_SET_REG(zControl, GX_PF_Z24, GX_BP_ZCONTROL_PIXEL_FMT_ST, GX_BP_ZCONTROL_PIXEL_FMT_END);
	}

	// Z before texturing has to be off to clear, or to copy Z.
	if ((doClear || (zControl & 0x7) == GX_PF_Z24) && (zControl >> 6 & 0x1) == GX_TRUE) {
		zControlChanged = GX_TRUE;
		GX_SET_REG(zControl, GX_FALSE, GX_BP_ZCONTROL_BEFORE_TEX_ST, GX_BP_ZCONTROL_BEFORE_TEX_END);
	}

	if (zControlChanged) {
		GX_BP_LOAD_REG(zControl);
	}

	GX_BP_LOAD_REG(gx->cpTexSrc);
	GX_BP_LOAD_REG(gx->cpTexSize);
	GX_BP_LOAD_REG(gx->cpTexStride);

	// The hardware takes the physical address, in 32-byte blocks.
	physAddr = (u32)dest & 0x3FFFFFFF;
	reg      = 0;
	GX_SET_REG(reg, physAddr >> 5, 11, 31);
	GX_SET_REG(reg, GX_BP_REG_TEXCOPYDST, 0, 7);
	GX_BP_LOAD_REG(reg);

	GX_SET_REG(gx->cpTex, doClear, GX_BP_COPYEXECUTE_CLEAR_ST, GX_BP_COPYEXECUTE_CLEAR_END);
	GX_SET_REG(gx->cpTex, GX_FALSE, GX_BP_COPYEXECUTE_TO_XFB_ST, GX_BP_COPYEXECUTE_TO_XFB_END);
	GX_SET_REG(gx->cpTex, GX_BP_REG_COPYEXECUTE, 0, 7);
	GX_BP_LOAD_REG(gx->cpTex);

	if (doClear) {
		GX_BP_LOAD_REG(gx->zmode);
		GX_BP_LOAD_REG(gx->cmode0);
	}

	if (zControlChanged) {
		GX_BP_LOAD_REG(gx->peCtrl);
	}

	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E6838
 * @note Size: 0x38
 */
void GXClearBoundingBox(void)
{
	GX_BP_LOAD_REG(0x550003FF);
	GX_BP_LOAD_REG(0x560003FF);
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: N/A
 * @note Size: 0x34
 */
void GXReadBoundingBox(u16* left, u16* top, u16* right, u16* bottom)
{
	// UNUSED FUNCTION
}
