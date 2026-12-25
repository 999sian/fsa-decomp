#include <dolphin/gd.h>
#include <dolphin/gx.h>
#include "JSystem/J3D/J3DGD.h"
#include "JSystem/J3D/J3DInd.h"
#include "JSystem/J3D/J3DPE.h"
#include "JSystem/J3D/J3DMaterial.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/J3D/J3DTevBlock.h"
#include "JSystem/J3D/J3DTexMtx.h"
#include "JSystem/J3D/J3DTypes.h"
#include "JSystem/JGeometry.h"
#include "JSystem/J3D/J3DTransform.h"
#include "types.h"

#define DECL_SECT(name) __declspec(section name)

#define J3DTEXCOORDTABLE_DIM_0 11
#define J3DTEXCOORDTABLE_DIM_1 21
#define J3DTEXCOORDTABLE_DIM_2 11
#define J3DTEXCOORDTABLE_DIM_3 3

u8 j3dTexCoordTable[J3DTEXCOORDTABLE_DIM_0 * J3DTEXCOORDTABLE_DIM_1 * J3DTEXCOORDTABLE_DIM_2 * J3DTEXCOORDTABLE_DIM_3];
u8 j3dTevSwapTableTable[1024];
u8 j3dAlphaCmpTable[768];
u8 j3dZModeTable[96];

const J3DTexCoordInfo j3dDefaultTexCoordInfo[8] = {
	// mTexGenType, mTexGenSrc, mTexGenMtx
	{ GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY }, // Tex0
	{ GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY }, // Tex1
	{ GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY }, // Tex2
	{ GX_TG_MTX2x4, GX_TG_TEX3, GX_IDENTITY }, // Tex3
	{ GX_TG_MTX2x4, GX_TG_TEX4, GX_IDENTITY }, // Tex4
	{ GX_TG_MTX2x4, GX_TG_TEX5, GX_IDENTITY }, // Tex5
	{ GX_TG_MTX2x4, GX_TG_TEX6, GX_IDENTITY }, // Tex6
	{ GX_TG_MTX2x4, GX_TG_TEX7, GX_IDENTITY }, // Tex7
};

const J3DTexMtxInfo j3dDefaultTexMtxInfo = {
	GX_ORTHOGRAPHIC, // Projection
	0,               // Info
	0xFFFF,          // Padding?
	{                // Center
	  0.0f, 0.0f, 0.0f },
	{
	    // SRT Info
	    1.0f, 1.0f, // Scale X, Y
	    0,          // Rotation
	    0.0f, 0.0f  // Translation X, Y
	},
	{
	    // Effect matrix (identity)
	    { 1.0f, 0.0f, 0.0f, 0.0f },
	    { 0.0f, 1.0f, 0.0f, 0.0f },
	    { 0.0f, 0.0f, 1.0f, 0.0f },
	    { 0.0f, 0.0f, 0.0f, 1.0f },
	},
};

const J3DIndTexMtxInfo j3dDefaultIndTexMtxInfo = {
	0.5f, 0.0f, 0.0f, // offset matrix (identity * 1/2)
	0.0f, 0.5f, 0.0f, //
	1,                // scale exp
};

const J3DTevStageInfo j3dDefaultTevStageInfo = {
	GX_PASSCLR,    // Tev stage mode
	GX_CC_RASC,    // Color in A
	GX_CC_ZERO,    // Color in B
	GX_CC_ZERO,    // Color in C
	GX_CC_CPREV,   // Color in D
	GX_TEV_ADD,    // Color Op
	GX_TB_ZERO,    // Color Bias
	GX_CS_SCALE_1, // Color Scale
	true,          // Clamp color?
	GX_TEVPREV,    // Color reg ID
	GX_CA_RASA,    // Alpha in A
	GX_CA_ZERO,    // Alpha in B
	GX_CA_ZERO,    // Alpha in C
	GX_CA_APREV,   // Alpha in D
	GX_TEV_ADD,    // Alpha Op
	GX_TB_ZERO,    // Alpha Bias
	GX_CS_SCALE_1, // Alpha Scale
	true,          // Clamp alpha?
	GX_TEVPREV,    // Alpha reg ID
};

// for SOME reason everything wants to act like this is non-const, but it lives in rodata.
// the only workaround i've found to get it to do both is forcing the section here and leaving it
// non-const. yes it sucks.
DECL_SECT(".rodata")
J3DIndTevStageInfo j3dDefaultIndTevStageInfo = {
	0, // Ind stage
	0, // Ind format
	0, // Bias sel
	0, // Mtx sel
	0, // Wrap S
	0, // Wrap T
	0, // previous
	0, // LOD
	0, // Alpha sel
};

const J3DFogInfo j3dDefaultFogInfo = {
	0,        // Fog type
	false,    // Adj enable?
	0x140,    // Center
	0.0f,     // Start Z
	0.0f,     // End Z
	0.1f,     // Near Z
	10000.0f, // Far Z
	{
	    // Color (white with 0 alpha)
	    0xFF,
	    0xFF,
	    0xFF,
	    0,
	},
	// + Null Adj Table
};

const J3DNBTScaleInfo j3dDefaultNBTScaleInfo = {
	false,                // has scale?
	{ 1.0f, 1.0f, 1.0f }, // scale (unit scaling)
};

/**
 * @note Address: 0x80063B24
 * @note Size: 0xB4
 */
void J3DLightObj::load(u32 lightIdx) const
{
	GDOverflowCheck(0x48);
	GXLightID id = (GXLightID)(1 << lightIdx);
	J3DGDSetLightPos(id, mPosition.x, mPosition.y, mPosition.z);
	J3DGDSetLightAttn(id, _1C, _20, _24, _28, _2C, _30);
	J3DGDSetLightColor(id, mLightColor);
	J3DGDSetLightDir(id, mDirection.x, mDirection.y, mDirection.z);
}

/**
 * Writes the setup of the first `num` texture coordinates to the display list: what each is generated from, and
 * which post-transform matrix it goes through (3 rows each; identity unless J3DSysFlag_PostTexMtx is set).
 * @note Address: 0x80063BD8
 * @note Size: 0x530
 */
void loadTexCoordGens(u32 num, J3DTexCoord* coord)
{
	GDOverflowCheck(num * 8 + 10);
	J3DGDWriteXFCmdHdr(GX_XF_REG_TEX0, num);
	for (int i = 0; i < num; i++) {
		J3DGDSetTexCoordGen(GXTexGenType(coord[i].getTexGenType()), GXTexGenSrc(coord[i].getTexGenSrc()));
	}
	J3DGDWriteXFCmdHdr(GX_XF_REG_DUALTEX0, num);
	if (j3dSys.checkFlag(J3DSysFlag_PostTexMtx)) {
		for (int i = 0; i < num; i++) {
			J3DGDWrite_u32(coord[i].getTexGenMtx() == GX_IDENTITY ? GX_PTIDENTITY - GX_PTTEXMTX0 : i * 3);
		}
	} else {
		for (int i = 0; i < num; i++) {
			J3DGDWrite_u32(GX_PTIDENTITY - GX_PTTEXMTX0);
		}
	}
}

/**
 * @note Address: 0x80064108
 * @note Size: 0x3C
 */
void J3DTexMtx::load(u32 p1) const
{
	if ((j3dSys.mFlags & 0x40000000) != 0) {
		loadPostTexMtx(p1);
	} else {
		loadTexMtx(p1);
	}
}

/**
 * @note Address: 0x80064CF4
 * @note Size: 0x20
 */
void J3DTexMtx::calc(const f32 (*mtx)[4])
{
	calcTexMtx(mtx);
}

/**
 * @note Address: 0x80064D14
 * @note Size: 0x2EC
 */
// Builds mMtx from the texture SRT (Maya or classic convention), the texgen type's
// bias matrix (qMtx/qMtx2 map -1..1 to 0..1) and the effect matrix, then the model matrix.
void J3DTexMtx::calcTexMtx(const Mtx mtx)
{
	Mtx44 result;
	Mtx44 srtMtx;

	static Mtx qMtx = {
		0.5f, 0.0f, 0.5f, 0.0f, 0.0f, -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	};
	static Mtx qMtx2 = {
		0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
	};

	u8 texMtxType = mTexMtxInfo.mInfo & 0x3f;
	u32 isMaya    = (mTexMtxInfo.mInfo >> 7) & 1;
	switch (texMtxType) {
	case 8:
	case 9:
	case 11:
		if (isMaya == 0) {
			J3DGetTextureMtx(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMaya(mTexMtxInfo.mSRT, srtMtx);
		}
		PSMTXConcat(srtMtx, qMtx, srtMtx);
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, result);
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 7:
		if (isMaya == 0) {
			J3DGetTextureMtx(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, result);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMaya(mTexMtxInfo.mSRT, result);
		}
		PSMTXConcat(result, qMtx, result);
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 10:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		PSMTXConcat(srtMtx, qMtx2, srtMtx);
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, result);
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 6:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, result);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, result);
		}
		PSMTXConcat(result, qMtx2, result);
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 1:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, result);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, result);
		}
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 2:
	case 3:
	case 5:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, result);
		PSMTXConcat(result, mtx, mMtx);
		break;
	case 4:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, mMtx);
		break;
	default:
		if (isMaya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, mMtx);
		} else if (isMaya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, mMtx);
		}
		break;
	}
}

/**
 * @note Address: 0x80065000
 * @note Size: 0x358
 */
// Builds the post-transform texture matrix for this tex-gen mode (low 6 bits of mInfo) from the
// SRT (classic or Maya-style, bit 7), the projection bias and the effect matrix, using modelView
// for the view-dependent modes.
void J3DTexMtx::calcPostTexMtx(const Mtx modelView)
{
	Mtx44 product;
	Mtx44 srtMtx;

	static Mtx qMtx = {
		0.5f, 0.0f, 0.5f, 0.0f, 0.0f, -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	};
	static Mtx qMtx2 = {
		0.5f, 0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
	};

	u8 mode  = mTexMtxInfo.mInfo & 0x3f;
	u32 maya = (mTexMtxInfo.mInfo >> 7) & 1;
	switch (mode) {
	case 8:
	case 11:
		if (maya == 0) {
			J3DGetTextureMtx(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMaya(mTexMtxInfo.mSRT, srtMtx);
		}
		PSMTXConcat(srtMtx, qMtx, srtMtx);
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, product);
		PSMTXConcat(product, modelView, mMtx);
		break;
	case 9:
		if (maya == 0) {
			J3DGetTextureMtx(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMaya(mTexMtxInfo.mSRT, srtMtx);
		}
		PSMTXConcat(srtMtx, qMtx, srtMtx);
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, mMtx);
		break;
	case 7:
		if (maya == 0) {
			J3DGetTextureMtx(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, product);
		} else if (maya == 1) {
			J3DGetTextureMtxMaya(mTexMtxInfo.mSRT, product);
		}
		PSMTXConcat(product, qMtx, mMtx);
		break;
	case 10:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		PSMTXConcat(srtMtx, qMtx2, srtMtx);
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, product);
		PSMTXConcat(product, modelView, mMtx);
		break;
	case 6:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, product);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, product);
		}
		PSMTXConcat(product, qMtx2, mMtx);
		break;
	case 1:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, mMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, mMtx);
		}
		break;
	case 2:
	case 5:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, product);
		PSMTXConcat(product, modelView, mMtx);
		break;
	case 3:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, mMtx);
		break;
	case 4:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, srtMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, srtMtx);
		}
		J3DMtxProjConcat(srtMtx, mTexMtxInfo.mEffectMtx, mMtx);
		break;
	default:
		if (maya == 0) {
			J3DGetTextureMtxOld(mTexMtxInfo.mSRT, mTexMtxInfo.mCenter, mMtx);
		} else if (maya == 1) {
			J3DGetTextureMtxMayaOld(mTexMtxInfo.mSRT, mMtx);
		}
		break;
	}
}

/**
 * @note Address: 0x80065358
 * @note Size: 0x24
 */
bool isTexNoReg(void* ptr)
{
	if ((0x80 <= *(u8*)((u32)ptr + 1)) && (*(u8*)((u32)ptr + 1) <= 0xbb)) {
		return true;
	}
	return false;
}

/**
 * @note Address: 0x8006537C
 * @note Size: 0xC
 */
u16 getTexNoReg(void* p1)
{
	return *(u32*)(static_cast<u8*>(p1) + 1);
}

/**
 * @note Address: 0x80065388
 * @note Size: 0x1B8
 */
void loadTexNo(u32 id, const u16& data)
{
	ResTIMG* resTIMG                        = j3dSys.getTexture()->getResTIMG(data);
	J3DSys::sTexCoordScaleTable[id].mScaleS = resTIMG->getWidth();
	J3DSys::sTexCoordScaleTable[id].mScaleT = resTIMG->getHeight();
	GDOverflowCheck(0x14);
	J3DGDSetTexImgPtr(GXTexMapID(id), (u8*)resTIMG + resTIMG->mImageDataOffset);
	J3DGDSetTexImgAttr(GXTexMapID(id), resTIMG->getWidth(), resTIMG->getHeight(), GXTexFmt(resTIMG->mTextureFormat & 0x0f));
	J3DGDSetTexLookupMode(GXTexMapID(id), GXTexWrapMode(resTIMG->mWrapS), GXTexWrapMode(resTIMG->mWrapT),
	                      GXTexFilter(resTIMG->mMinFilterType), GXTexFilter(resTIMG->mMagFilterType), resTIMG->mMinLOD * 0.125f,
	                      resTIMG->mMaxLOD * 0.125f, resTIMG->mLODBias * 0.01f, resTIMG->mIsBiasClamp, resTIMG->mDoEdgeLOD,
	                      GXAnisotropy(resTIMG->mIsMaxAnisotropy));

	if (resTIMG->mPaletteFormat == 1) {
		GXTlutSize tlutSize = resTIMG->mPaletteEntryCount > 16 ? GX_TLUT_256 : GX_TLUT_16;
		GDOverflowCheck(0x14);
		J3DGDLoadTlut((u8*)resTIMG + resTIMG->mPaletteOffset, (id << 13) + 0xf0000, tlutSize);
		J3DGDSetTexTlut(GXTexMapID(id), (id << 13) + 0xf0000, GXTlutFmt(resTIMG->mLutFormat));
	}
}

/**
 * @note Address: 0x80065540
 * @note Size: 0x24
 */
void patchTexNo_PtrToIdx(u32 texID, const u16& idx)
{
	J3DGDSetTexImgPtrRaw((GXTexMapID)texID, idx);
}

/**
 * @note Address: 0x80065564
 * @note Size: 0x34
 */
void loadNBTScale(J3DNBTScale& scale)
{
	if (scale.mHasScale == true) {
		j3dSys.mNBTScale = &scale.mScale;
		return;
	}

	j3dSys.mNBTScale = nullptr;
}

/**
 * @note Address: 0x80065598
 * @note Size: 0x160
 */
static inline void setTexCoordEntry(u8* entry, u32 texCoord, u32 texGenSrc, u8 texMtx)
{
    entry[0] = texCoord;
    entry[1] = texGenSrc;
    entry[2] = texMtx;
}

void makeTexCoordTable()
{
    u32 i = 0;
    u8* table = j3dTexCoordTable;
    const u8 texMtx[] = {
        GX_TEXMTX0, GX_TEXMTX1, GX_TEXMTX2, GX_TEXMTX3, GX_TEXMTX4, GX_TEXMTX5, GX_TEXMTX6, GX_TEXMTX7, GX_TEXMTX8, GX_TEXMTX9, GX_IDENTITY,
    };
    u32 idx;
    int j;
    int k;
    u32 iOffset = 0;
    for (; i < 11; i++, iOffset += 231) {
        for (j = 0; j < 21u; j++) {
            for (k = 0; k < 11; k++) {
                idx = iOffset + j * 11 + k;
                table[idx * 3 + 0] = i;
                table[idx * 3 + 1] = j;
                table[idx * 3 + 2] = texMtx[k];
            }
        }
    }
}

/**
 * @note Address: 0x800656F8
 * @note Size: 0x130
 */
void makeAlphaCmpTable()
{
	u32 i = 0;
	u32 j;
	u32 iOffset = 0;
	u8* table   = j3dAlphaCmpTable;
	for (; i < 8; i++, iOffset += 32) {
		j           = 0;
		u32 jOffset = 0;
		for (; j < 4; j++, jOffset += 8) {
			for (u32 k = 0; k < 8; k++) {
				u32 idx            = iOffset + jOffset + k;
				table[idx * 3]     = i;
				table[idx * 3 + 1] = j;
				table[idx * 3 + 2] = k;
			}
		}
	}
}

/**
 * @note Address: 0x80065828
 * @note Size: 0x138
 */
static inline u32 calcZModeIdx(u32 compare, u32 func, u32 update) { return func * 2 + compare * 16 + update; }

void makeZModeTable()
{
	int i = 0;
	u32 j;
	u32 iOffset;
	for (; i < 2; i++) {
		iOffset = i * 16;
		for (j = 0; j < 8; j++) {
			u32 jOffset = j << 1;
			for (u32 k = 0; k < 2; k++) {
				((u8 (*)[3])j3dZModeTable)[iOffset + jOffset + k][0] = i;
				((u8 (*)[3])j3dZModeTable)[iOffset + jOffset + k][1] = j;
				((u8 (*)[3])j3dZModeTable)[iOffset + jOffset + k][2] = k;
			}
		}
	}
}

/**
 * @note Address: 0x80065960
 * @note Size: 0x44
 */
void makeTevSwapTable()
{
	u8* table = j3dTevSwapTableTable;
	int i     = 0;
	do {
		table[0] = i >> 6;
		table[1] = (i >> 4) & 3;
		table[2] = (i >> 2) & 3;
		table[3] = i & 3;
		i++;
		table += 4;
	} while (i < 256);
}

const GXColor j3dDefaultColInfo = { 0xFF, 0xFF, 0xFF, 0xFF }; // White
const GXColor j3dDefaultAmbInfo = { 0x32, 0x32, 0x32, 0x32 }; // Gray

const u8 j3dDefaultColorChanNum = 1;

const J3DTevOrderInfo j3dDefaultTevOrderInfoNull   = { GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0xFF };
const J3DIndTexOrderInfo j3dDefaultIndTexOrderNull = { GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0, 0 };

const GXColorS10 j3dDefaultTevColor = { 0xFF, 0xFF, 0xFF, 0xFF }; // White

const J3DIndTexCoordScaleInfo j3dDefaultIndTexCoordScaleInfo = {
	0, // Scale S
	0, // Scale T
};

const GXColor j3dDefaultTevKColor = { 0xFF, 0xFF, 0xFF, 0xFF }; // White

// the codebase treats this as non-const, despite it being in sdata2 and therefore const
// forcing it is the only solution i've found -HP
DECL_SECT(".sdata2")
J3DTevSwapModeInfo j3dDefaultTevSwapMode = { 0, 0 };

const J3DTevSwapModeTableInfo j3dDefaultTevSwapModeTable = { GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA };
const J3DBlendInfo j3dDefaultBlendInfo                   = { 1, 4, 5, 5 };
const J3DColorChanInfo j3dDefaultColorChanInfo = { false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT1, GX_DF_CLAMP, GX_AF_SPEC, 0xFF, 0xFF };
const u8 j3dDefaultTevSwapTableID              = 0x1B;
const u16 j3dDefaultAlphaCmpID                 = 0xE7;
const u16 j3dDefaultZModeID                    = 0x17;
