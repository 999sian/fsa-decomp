#include "Dolphin/gx.h"
#include "math.h"

/**
 * Sets the fog's curve and color. Fog begins at startz and is full at endz; nearz and farz are the projection's
 * planes. Bit 3 of type tells an orthographic projection from a perspective one, bits 0-2 are the curve.
 * The hardware turns a pixel's depth z into its place between startz and endz, and then applies the curve:
 *   orthographic: a * z - c
 *   perspective:  a / (b - z) - c, with b as a mantissa and a shift
 * a and c are sent as floats cut to 11 bits of mantissa.
 */
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color)
{
	f32 a, c;
	u32 aBits, cBits;

	u32 fogColorReg  = 0;
	u32 fogParamReg0 = 0;
	u32 fogParamReg1 = 0;
	u32 fogParamReg2 = 0;
	u32 fogParamReg3 = 0;

	u32 curve    = type & 7;
	BOOL isOrtho = (type >> 3) & 1;

	if (isOrtho) {
		if (farz == nearz || endz == startz) {
			a = 0.0f;
			c = 0.0f;
		} else {
			a = (1.0f / (endz - startz)) * (farz - nearz);
			c = (1.0f / (endz - startz)) * (startz - nearz);
		}
	} else {
		f32 perspA, bMantissa, perspC;
		u32 bExponent, bMagnitude, bShift;

		if (farz == nearz || endz == startz) {
			perspA    = 0.0f;
			bMantissa = 0.5f;
			perspC    = 0.0f;
		} else {
			perspA    = (farz * nearz) / ((farz - nearz) * (endz - startz));
			bMantissa = farz / (farz - nearz);
			perspC    = startz / (endz - startz);
		}

		// Bring b between 0.5 and 1.
		bExponent = 0;
		while (bMantissa > 1.0) {
			bMantissa /= 2.0f;
			bExponent++;
		}
		while (bMantissa > 0.0f && bMantissa < 0.5) {
			bMantissa *= 2.0f;
			bExponent--;
		}

		a          = perspA / (1 << bExponent + 1);
		bMagnitude = 8388638.0f * bMantissa; // about 2^23 (8388608)
		bShift     = bExponent + 1;
		c          = perspC;

		GX_SET_REG(fogParamReg1, bMagnitude, GX_BP_FOGPARAM1_B_MAG_ST, GX_BP_FOGPARAM1_B_MAG_END);
		GX_SET_REG(fogParamReg2, bShift, GX_BP_FOGPARAM2_B_SHIFT_ST, GX_BP_FOGPARAM2_B_SHIFT_END);

		GX_SET_REG(fogParamReg1, GX_BP_REG_FOGPARAM1, 0, 7);
		GX_SET_REG(fogParamReg2, GX_BP_REG_FOGPARAM2, 0, 7);
	}

	aBits = *(u32*)&a;
	cBits = *(u32*)&c;

	GX_SET_REG(fogParamReg0, aBits >> 12, GX_BP_FOGPARAM0_A_MANT_ST, GX_BP_FOGPARAM0_A_MANT_END);
	GX_SET_REG(fogParamReg0, aBits >> 23, GX_BP_FOGPARAM0_A_EXP_ST, GX_BP_FOGPARAM0_A_EXP_END);
	GX_SET_REG(fogParamReg0, aBits >> 31, GX_BP_FOGPARAM0_A_SIGN_ST, GX_BP_FOGPARAM0_A_SIGN_END);

	GX_SET_REG(fogParamReg0, GX_BP_REG_FOGPARAM0, 0, 7);

	GX_SET_REG(fogParamReg3, cBits >> 12, GX_BP_FOGPARAM3_C_MANT_ST, GX_BP_FOGPARAM3_C_MANT_END);
	GX_SET_REG(fogParamReg3, cBits >> 23, GX_BP_FOGPARAM3_C_EXP_ST, GX_BP_FOGPARAM3_C_EXP_END);
	GX_SET_REG(fogParamReg3, cBits >> 31, GX_BP_FOGPARAM3_C_SIGN_ST, GX_BP_FOGPARAM3_C_SIGN_END);

	GX_SET_REG(fogParamReg3, isOrtho, GX_BP_FOGPARAM3_PROJ_ST, GX_BP_FOGPARAM3_PROJ_END);
	GX_SET_REG(fogParamReg3, curve, GX_BP_FOGPARAM3_FSEL_ST, GX_BP_FOGPARAM3_FSEL_END);

	GX_SET_REG(fogParamReg3, GX_BP_REG_FOGPARAM3, 0, 7);

	GX_SET_REG(fogColorReg, color.b, GX_BP_FOGCOLOR_RGB_ST + 16, GX_BP_FOGCOLOR_RGB_END);
	GX_SET_REG(fogColorReg, color.g, (GX_BP_FOGCOLOR_RGB_ST + 8), (GX_BP_FOGCOLOR_RGB_END - 8));
	GX_SET_REG(fogColorReg, color.r, (GX_BP_FOGCOLOR_RGB_ST + 0), (GX_BP_FOGCOLOR_RGB_END - 16));
	GX_SET_REG(fogColorReg, GX_BP_REG_FOGCOLOR, 0, 7);

	GX_BP_LOAD_REG(fogParamReg0);
	GX_BP_LOAD_REG(fogParamReg1);
	GX_BP_LOAD_REG(fogParamReg2);
	GX_BP_LOAD_REG(fogParamReg3);
	GX_BP_LOAD_REG(fogColorReg);

	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E8E04
 * @note Size: 0x1B0
 */
void GXInitFogAdjTable(GXFogAdjTable* table, u16 width, const Mtx44 proj)
{
	f32 x, nearZ, scale, sideX, dist;
	u32 i;

	if (proj[3][3] == 0.0) {
		nearZ = proj[2][3] / (proj[2][2] - 1.0f);
		sideX = nearZ / proj[0][0];
	} else {
		sideX = 1.0f / proj[0][0];
		nearZ = M_SQRT3 * sideX;
	}

	scale = 2.0f / width;

	for (i = 0; i < ARRAY_SIZE(table->fogVals); i++) {
		x = (i + 1) * 32;
		x *= scale;
		x *= sideX;
		dist              = dolsqrtf(1.0f + (x * x) / (nearZ * nearZ));
		table->fogVals[i] = (u32)(dist * 256.0f) & 0xFFF;
	}
}

/**
 * Turns the fog's range adjustment on or off. Fog depends on depth alone, which makes it too thin towards the
 * sides of the screen; the adjustment scales it by the distance from the column `center` instead.
 * `table` (from GXInitFogAdjTable) holds the scale, 4.8 fixed point, every 32 pixels from the center. It's
 * only read when enabling.
 */
void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable* table)
{
	u32 rangeReg;
	u32 scaleReg;
	u32 i;

	if (enable) {
		// Each register takes two of the table's values
		for (i = 0; i < ARRAY_SIZE(table->fogVals); i += 2) {
			scaleReg = 0;
			GX_SET_REG(scaleReg, table->fogVals[i], GX_BP_FOGRANGEK_HI_ST, GX_BP_FOGRANGEK_HI_END);
			GX_SET_REG(scaleReg, table->fogVals[i + 1], GX_BP_FOGRANGEK_LO_ST, GX_BP_FOGRANGEK_LO_END);
			GX_SET_REG(scaleReg, GX_BP_REG_FOGRANGEK0 + (i / 2), 0, 7);
			GX_BP_LOAD_REG(scaleReg);
		}
	}

	rangeReg = 0;
	GX_SET_REG(rangeReg, center + 342, GX_BP_FOGRANGE_CENTER_ST, GX_BP_FOGRANGE_CENTER_END); // the hardware's x starts at 342
	GX_SET_REG(rangeReg, enable, GX_BP_FOGRANGE_ENABLED_ST, GX_BP_FOGRANGE_ENABLED_END);
	GX_SET_REG(rangeReg, GX_BP_REG_FOGRANGE, 0, 7);
	GX_BP_LOAD_REG(rangeReg);

	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E90D8
 * @note Size: 0x54
 */
void GXSetBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op)
{
	u32 blendModeReg = gx->cmode0;
	GX_SET_REG(blendModeReg, type == GX_BM_SUBTRACT, GX_BP_BLENDMODE_SUBTRACT_ST, GX_BP_BLENDMODE_SUBTRACT_END);
	GX_SET_REG(blendModeReg, type, GX_BP_BLENDMODE_ENABLE_ST, GX_BP_BLENDMODE_ENABLE_END);
	GX_SET_REG(blendModeReg, type == GX_BM_LOGIC, GX_BP_BLENDMODE_LOGIC_OP_ST, GX_BP_BLENDMODE_LOGIC_OP_END);
	GX_SET_REG(blendModeReg, op, GX_BP_BLENDMODE_LOGICMODE_ST, GX_BP_BLENDMODE_LOGICMODE_END);
	GX_SET_REG(blendModeReg, src_factor, GX_BP_BLENDMODE_SRCFACTOR_ST, GX_BP_BLENDMODE_SRCFACTOR_END);
	GX_SET_REG(blendModeReg, dst_factor, GX_BP_BLENDMODE_DSTFACTOR_ST, GX_BP_BLENDMODE_DSTFACTOR_END);

	GX_BP_LOAD_REG(blendModeReg);
	gx->cmode0 = blendModeReg;

	gx->bpSentNot = FALSE;
}

/**
 * @note Address: 0x800E912C
 * @note Size: 0x2C
 */
void GXSetColorUpdate(GXBool updateEnable)
{
	u32 blendModeReg = gx->cmode0;
	GX_SET_REG(blendModeReg, updateEnable, GX_BP_BLENDMODE_COLOR_UPDATE_ST, GX_BP_BLENDMODE_COLOR_UPDATE_END);
	GX_BP_LOAD_REG(blendModeReg);
	gx->cmode0    = blendModeReg;
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E9158
 * @note Size: 0x2C
 */
void GXSetAlphaUpdate(GXBool updateEnable)
{
	u32 blendModeReg = gx->cmode0;
	GX_SET_REG(blendModeReg, updateEnable, GX_BP_BLENDMODE_ALPHA_UPDATE_ST, GX_BP_BLENDMODE_ALPHA_UPDATE_END);
	GX_BP_LOAD_REG(blendModeReg);
	gx->cmode0    = blendModeReg;
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E9184
 * @note Size: 0x34
 */
void GXSetZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable)
{
	u32 zModeReg = gx->zmode;
	GX_SET_REG(zModeReg, compareEnable, GX_BP_ZMODE_TEST_ENABLE_ST, GX_BP_ZMODE_TEST_ENABLE_END);
	GX_SET_REG(zModeReg, func, GX_BP_ZMODE_COMPARE_ST, GX_BP_ZMODE_COMPARE_END);
	GX_SET_REG(zModeReg, updateEnable, GX_BP_ZMODE_UPDATE_ENABLE_ST, GX_BP_ZMODE_UPDATE_ENABLE_END);
	GX_BP_LOAD_REG(zModeReg);
	gx->zmode     = zModeReg;
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E91B8
 * @note Size: 0x34
 */
void GXSetZCompLoc(GXBool beforeTex)
{
	GX_SET_REG(gx->peCtrl, beforeTex, GX_BP_ZCONTROL_BEFORE_TEX_ST, GX_BP_ZCONTROL_BEFORE_TEX_END);
	GX_BP_LOAD_REG(gx->peCtrl);
	gx->bpSentNot = GX_FALSE;
}

/**
 * Sets the pixel format of the embedded frame buffer (EFB), and the compression used for 16-bit Z.
 * Registers are only sent to the GPU when the format changes. GX_PF_RGB565_Z16 also turns multisampling on.
 */
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt)
{
	GXBool isMultisample;
	// Pixel format to the hardware's number: Y8, U8 and V8 share 4, told apart by cmode1's YUV format below; YUV420 is 5
	static u32 p2f[GX_MAX_PIXELFMT]
	    = { GX_PF_RGB8_Z24, GX_PF_RGBA6_Z24, GX_PF_RGB565_Z16, GX_PF_Z24, GX_PF_Y8, GX_PF_Y8, GX_PF_Y8, GX_PF_U8 };

	const u32 oldPeCtrl = gx->peCtrl;

	GX_SET_REG(gx->peCtrl, p2f[pixelFmt], GX_BP_ZCONTROL_PIXEL_FMT_ST, GX_BP_ZCONTROL_PIXEL_FMT_END);
	GX_SET_REG(gx->peCtrl, zFmt, GX_BP_ZCONTROL_Z_FMT_ST, GX_BP_ZCONTROL_Z_FMT_END);

	if (oldPeCtrl != gx->peCtrl) {
		GX_BP_LOAD_REG(gx->peCtrl);
		isMultisample = (pixelFmt == GX_PF_RGB565_Z16) ? GX_TRUE : GX_FALSE;
		GX_SET_REG(gx->genMode, isMultisample, GX_BP_GENMODE_MULTISAMPLE_ST, GX_BP_GENMODE_MULTISAMPLE_END);
		gx->dirtyState |= GX_DIRTY_GEN_MODE;
	}

	if (p2f[pixelFmt] == GX_PF_Y8) {
		GX_SET_REG(gx->cmode1, pixelFmt - GX_PF_Y8, GX_BP_DSTALPHA_YUV_FMT_ST, GX_BP_DSTALPHA_YUV_FMT_END);
		GX_SET_REG(gx->cmode1, GX_BP_REG_DSTALPHA, 0, 7);
		GX_BP_LOAD_REG(gx->cmode1);
	}

	gx->bpSentNot = FALSE;
}

/**
 * @note Address: 0x800E92C0
 * @note Size: 0x2C
 */
void GXSetDither(GXBool dither)
{
	u32 blendModeReg = gx->cmode0;
	GX_SET_REG(blendModeReg, dither, GX_BP_BLENDMODE_DITHER_ST, GX_BP_BLENDMODE_DITHER_END);
	GX_BP_LOAD_REG(blendModeReg);
	gx->cmode0    = blendModeReg;
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E92EC
 * @note Size: 0x3C
 */
void GXSetDstAlpha(GXBool enable, u8 alpha)
{
	u32 dstAlpha = gx->cmode1;
	GX_SET_REG(dstAlpha, alpha, GX_BP_DSTALPHA_ALPHA_ST, GX_BP_DSTALPHA_ALPHA_END);
	GX_SET_REG(dstAlpha, enable, GX_BP_DSTALPHA_ENABLE_ST, GX_BP_DSTALPHA_ENABLE_END);
	GX_BP_LOAD_REG(dstAlpha);
	gx->cmode1    = dstAlpha;
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E9328
 * @note Size: 0x38
 */
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd)
{
	u32 fieldMaskReg = 0;
	GX_SET_REG(fieldMaskReg, enableOdd, GX_BP_FIELDMASK_ODD_ST, GX_BP_FIELDMASK_ODD_END);
	GX_SET_REG(fieldMaskReg, enableEven, GX_BP_FIELDMASK_EVEN_ST, GX_BP_FIELDMASK_EVEN_END);
	GX_SET_REG(fieldMaskReg, GX_BP_REG_FIELDMASK, 0, 7);

	GX_BP_LOAD_REG(fieldMaskReg);
	gx->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800E9360
 * @note Size: 0x78
 */
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR)
{
	GX_SET_REG(gx->lpSize, adjustAR, GX_BP_LINEPTWIDTH_ADJUST_ST, GX_BP_LINEPTWIDTH_ADJUST_END);
	GX_BP_LOAD_REG(gx->lpSize);

	__GXFlushTextureState();
	GX_BP_LOAD_REG(GX_BP_REG_FIELDMODE << 24 | texLOD);
	__GXFlushTextureState();
}
