#pragma exceptions off

extern "C" unsigned long lbl_80539E10;
struct Vtable800D8248 {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
};
#include "types.h"
#include "JSystem/J3D/J3DTypes.h"
#include "JSystem/J3D/J3DTevBlock.h"
extern "C" u32 lbl_80539E10;
extern "C" u32 lbl_80539E18;
extern "C" u32 lbl_8053BCC8;
inline u8 J3DColorChan::getAttnFn() const {
    u8 attnTbl[4];
    *(u32*)attnTbl = lbl_8053BCC8;
    return attnTbl[(mChanCtrl >> 9) & 3];
}
static inline void writeChanCtrl(u16 x) {
    u8 attnTbl[4];
    *(u32*)attnTbl = lbl_8053BCC8;
    GXAttnFn attn = (GXAttnFn)attnTbl[(x >> 9) & 3];
    u32 lightMask = ((x >> 2) & 0x0F) | ((x >> 11) & 0x0F) << 4;
    J3DGDWrite_u32(setChanCtrlMacro((x >> 1) & 1, (GXColorSrc)((x >> 6) & 1), (GXColorSrc)(x & 1), lightMask,
                                 (GXDiffuseFn)((x >> 7) & 3), attn));
}
struct Hdr_800DDA5C { u16 w; u8 b2; u8 b3; };
struct Col3_800DDDD0 { u8 r, g, b; };
struct Col4_800DDDD0 { u8 a; Col3_800DDDD0 c; };
struct Ent_800DDDD0 { u8 pad[1]; Col3_800DDDD0 c0; u8 pad2; Col3_800DDDD0 c1; };
struct Obj_800DDDD0 { u8 pad[0x59]; Ent_800DDDD0 ent[1]; };

struct Unk800DC64CSrc {
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;
    virtual void m18() = 0;
    virtual void m19() = 0;
    virtual s16 m20(int) = 0;
    virtual void m21() = 0;
    virtual void m22() = 0;
    virtual u32* m23(int) = 0;
    virtual void m24() = 0;
    virtual void m25() = 0;
    virtual s16* m26(int) = 0;
    virtual void m27() = 0;
    virtual void m28() = 0;
    virtual u8* m29(int) = 0;
    virtual void m30() = 0;
    virtual void m31() = 0;
    virtual u8 m32(int) = 0;
    virtual void m33() = 0;
    virtual void m34() = 0;
    virtual u8 m35(int) = 0;
    virtual void m36() = 0;
    virtual void m37() = 0;
    virtual u8 m38() = 0;
    virtual void m39() = 0;
    virtual void m40() = 0;
    virtual u8* m41(int) = 0;
    virtual void m42() = 0;
    virtual void m43() = 0;
    virtual void m44() = 0;
    virtual void m45() = 0;
    virtual u8* m46(int) = 0;
    virtual void m47() = 0;
    virtual void m48() = 0;
    virtual u32* m49(int) = 0;
};

struct Unk800DC290Src {
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual u32 m16() = 0;
    virtual void m17() = 0;
    virtual u32* m18(int) = 0;
    virtual void m19() = 0;
    virtual void* m20(int) = 0;
    virtual void m21() = 0;
    virtual void m22() = 0;
    virtual J3DNBTScaleInfo* m23() = 0;
};

static inline void setBits2_3(u8* p, u8 v) { *p = (*p & ~0xC) | (v << 2); }
static inline void setBits0_1(u8* p, u8 v) { *p = (*p & ~0x3) | v; }

struct Unk800DC3BCSrc {
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;
    virtual void m18() = 0;
    virtual void m19() = 0;
    virtual u16 m20(u32) = 0;
    virtual void m21() = 0;
    virtual void m22() = 0;
    virtual void m23() = 0;
    virtual void m24() = 0;
    virtual void m25() = 0;
    virtual s16* m26(u32) = 0;
    virtual void m27() = 0;
    virtual void m28() = 0;
    virtual u8* m29(u32) = 0;
    virtual void m30() = 0;
    virtual void m31() = 0;
    virtual void m32() = 0;
    virtual void m33() = 0;
    virtual void m34() = 0;
    virtual void m35() = 0;
    virtual void m36() = 0;
    virtual void m37() = 0;
    virtual u8 m38() = 0;
    virtual void m39() = 0;
    virtual void m40() = 0;
    virtual u8* m41(u32) = 0;
    virtual void m42() = 0;
    virtual void m43() = 0;
    virtual void m44() = 0;
    virtual void m45() = 0;
    virtual void m46() = 0;
    virtual void m47() = 0;
    virtual void m48() = 0;
    virtual u32* m49(u32) = 0;
};

struct Unk800DE29CBits {
    u8 pad : 4;
    u8 hi : 2;
    u8 lo : 2;
};

struct Unk800DE29CEntry {
    u8 pad0[0x28];
    Unk800DE29CBits bits;
};

struct Unk800DE210 {
    u8 a, b, c;
};

struct Unk800DE6DCStage {
    u8 pad[7];
    u8 mSwap;
    void setTexSel(int sel) { mSwap = (mSwap & ~0x0c) | (sel << 2); }
    void setRasSel(u8 sel) { mSwap = (mSwap & ~0x03) | sel; }
    void setSwapModeInfo(const u8* info) {
        setTexSel(info[1]);
        setRasSel(info[0]);
    }
};

struct Unk800DE6DC {
    u8 pad[0x35];
    Unk800DE6DCStage mStage[1];
};

struct Unk800DE29C {
    u8 pad[0x21];
    Unk800DE6DCStage mStage[1];
};

struct Unk800DDE5C {
    u8 pad[0x59];
    Unk800DE6DCStage mStage[1];
};

struct Unk800DD148Obj {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual s32 m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual u8* m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual u32* m16() = 0;
    virtual void m17() = 0;
    virtual void m18() = 0;
    virtual u16* m19() = 0;
    virtual void m20() = 0;
    virtual u16* m21() = 0;
    virtual u8 m22() = 0;
    virtual void m23() = 0;
    virtual void m24() = 0;
};

struct Unk800DBF04Obj {
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual u8* m14(int) = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual u8* m17(int) = 0;
    virtual void m18() = 0;
    virtual void m19() = 0;
    virtual u8 m20() = 0;
    virtual void m21() = 0;
    virtual void m22() = 0;
    virtual u16* m23(int) = 0;
};

struct Unk800DCDD4Src {
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;
    virtual void m18() = 0;
    virtual void m19() = 0;
    virtual u16 m20(u32) = 0;
    virtual void m21() = 0;
    virtual void m22() = 0;
    virtual u32* m23(u32) = 0;
    virtual void m24() = 0;
    virtual void m25() = 0;
    virtual s16* m26(u32) = 0;
    virtual void m27() = 0;
    virtual void m28() = 0;
    virtual u8* m29(u32) = 0;
    virtual void m30() = 0;
    virtual void m31() = 0;
    virtual u8 m32(u32) = 0;
    virtual void m33() = 0;
    virtual void m34() = 0;
    virtual u8 m35(u32) = 0;
    virtual void m36() = 0;
    virtual void m37() = 0;
    virtual u8 m38() = 0;
    virtual void m39() = 0;
    virtual void m40() = 0;
    virtual u8* m41(u32) = 0;
    virtual void m42() = 0;
    virtual void m43() = 0;
    virtual void m44() = 0;
    virtual void m45() = 0;
    virtual u8* m46(u32) = 0;
    virtual void m47() = 0;
    virtual void m48() = 0;
    virtual u32* m49(u32) = 0;
};

struct Unk800DDA5C {
    u16 a;
    u8 b;
    u8 c;
};
#include "JSystem/J3D/J3DSys.h"
#include "dolphin/gd.h"
#include "JSystem/J3D/J3DTevBlock.h"
extern "C" char __vt__12J3DTevBlock4[];
#include "dolphin/os/OSCache.h"
#include "JSystem/J3D/J3DPE.h"
#include "JSystem/J3D/J3DInd.h"
#include "JSystem/J3D/J3DTexMtx.h"
#include "JSystem/J3D/J3DTransform.h"
#include "JSystem/J3D/J3DGD.h"
extern "C" char __vt__13J3DTevBlock16[];
extern "C" char __vt__11J3DTevBlock[];
extern "C" char __vt__22J3DColorBlockAmbientOn[];
extern "C" char __vt__21J3DColorBlockLightOff[];
extern "C" char __vt__13J3DColorBlock[];
extern "C" char __vt__15J3DIndBlockFull[];
extern "C" char __vt__11J3DIndBlock[];
extern "C" char __vt__20J3DColorBlockLightOn[];
extern "C" char __vt__16J3DPEBlockFogOff[];
extern "C" char __vt__19J3DTexGenBlockBasic[];
extern "C" char __vt__21J3DTexGenBlockPatched[];
extern "C" char __vt__14J3DTexGenBlock[];
extern "C" char __vt__14J3DPEBlockFull[];
extern "C" char __vt__13J3DPEBlockOpa[];
extern "C" char __vt__10J3DPEBlock[];
extern "C" char __vt__13J3DPEBlockXlu[];
extern "C" char __vt__17J3DPEBlockTexEdge[];
extern "C" void __dl__FPv(void*);
extern "C" void __destroy_arr(void*, void*, u32, u32);
extern "C" void __dt__19J3DIndTexCoordScaleFv(void*);
extern "C" u8 sTexCoordScaleTable__6J3DSys[64];
extern "C" void J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(unsigned char, unsigned short, unsigned char, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void loadTexNo__FUlRCUs(unsigned long, unsigned short*);
extern "C" void loadTexCoordGens__FUlP11J3DTexCoord(unsigned long, void*);
extern "C" void load__9J3DTexMtxCFUl(void*, unsigned long);
extern "C" void DCStoreRange(void*, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void __dt__12J3DIndTexMtxFv(void*);
extern "C" void __as__16J3DIndTexMtxInfoFRC16J3DIndTexMtxInfo(J3DIndTexMtxInfo*, const J3DIndTexMtxInfo&);
struct ActorBox;
struct J3DColorBlockLightOff {
    void initialize();
    void* __vt;
    J3DGXColor mMaterialColors[2];
    u8 mColorChannelNum;
    u8 _0D;
    J3DColorChan mColorChannels[4];
    u8 mCullMode;
    u32 mMaterialColorOffset;
    u32 mColorChannelOffset;
};
struct J3DColorBlockAmbientOn {
    void initialize();
    void* __vt;
    J3DGXColor mMatColor[2];
    u8 mColorChanNum;
    u16 mColorChan[4];
    u32 mMatColorOffset;
    u32 mColorChanOffset;
    J3DGXColor mAmbColor[2];
};
struct J3DColorBlockLightOn {
    void initialize();
    void* __vt;
    J3DGXColor mMaterialColors[2];
    J3DGXColor mAmbientColors[2];
    u8 mColorChannelNum;
    	J3DColorChan mColorChannels[4];
	J3DLightObj* mLights[8];
	u8 mCullMode;
    u32 mMaterialColorOffset;
    u32 mColorChannelOffset;
};
struct UnkDC8C;
struct UnkDCF8;
struct Unk800DDC8C {
    u8 _0[0xda];
    s16 a[4][4];
    u8 b[4][4];
};
struct Unk800DF13C {
    u8 _0[0x16];
    u16 a[1];
};
struct Unk800DE50C { s16 a, b, c, d; };
struct Unk800DE4D0 {
    u8 _0[0xc];
    u32 a[2];
    Unk800DE50C b[1];
};
struct Unk800D800C {
    u8 _0[0x98];
    GXColorS10 mTevColor[4];
    GXColor mTevKColor[4];
    u8 _c8[0xd4 - 0xc8];
    s32 mDLOffset;
};
struct Unk800DE578 { u8 a, b, c, d; };
struct Unk800DE5D0 {
    u8 _0[0x45];
    Unk800DE578 a[4];
    u8 b[1];
};
struct Unk800DE0CC {
    u8 _0[0x42];
    Unk800DE50C a[4];
    Unk800DE578 b[4];
};
struct Unk800DEC3C {
    u8 _0[0x38];
    Unk800DE50C a[8];
    u32 b[8];
    Unk800DE50C c[1];
};
struct Actor {
    Actor();
    virtual ~Actor();
    void setBox70(const ActorBox& box);                 /* 0x801FF630 */
    void setPos(const JGeometry::TVec3<f32>& pos);      /* 0x801FF704 */
    u8 _base[0x22c];
};
struct QuadHalf {
    QuadHalf() {}
    f32 x, y;
};
struct Quad {
    Quad() {}
    QuadHalf a, b;
};
struct ActorBox {
    Quad q;
};


struct UnkDC8C {
    s16 m_a;
    s16 m_b;
    s16 m_c;
    s16 m_d;
};

struct UnkDCF8 {
    u8 m_a;
    u8 m_b;
    u8 m_c;
    u8 m_d;
};

struct Unk800DC058Vt {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual u32 m14() = 0;
    virtual void m15() = 0;
    virtual u32* m16(u32) = 0;
    virtual void m17() = 0;
    virtual u8* m18(u32) = 0;
};

struct Unk800DBCCCSrc {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual u8* getMatColor(u32) = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual u8* m15(u32) = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;
    virtual u8 getColorChanNum() = 0;
    virtual void m19() = 0;
    virtual void m20() = 0;
    virtual u16* getColorChan(u32) = 0;
};
struct Unk800DC574Src {
    virtual void m0() = 0;
    virtual void m1() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual void m13() = 0;
    virtual void m14() = 0;
    virtual void m15() = 0;
    virtual void m16() = 0;
    virtual void m17() = 0;
    virtual u16 m18(int) = 0;
    virtual void m19() = 0;
    virtual void m20() = 0;
    virtual u32* m21(int) = 0;
    virtual void m22() = 0;
    virtual void m23() = 0;
    virtual void m24() = 0;
    virtual void m25() = 0;
    virtual void m26() = 0;
    virtual void m27() = 0;
    virtual void m28() = 0;
    virtual void m29() = 0;
    virtual void m30() = 0;
    virtual void m31() = 0;
    virtual void m32() = 0;
    virtual void m33() = 0;
    virtual void m34() = 0;
    virtual void m35() = 0;
    virtual void m36() = 0;
    virtual void m37() = 0;
    virtual void m38() = 0;
    virtual u8* m39(int) = 0;
    virtual void m40() = 0;
    virtual void m41() = 0;
    virtual void m42() = 0;
    virtual void m43() = 0;
    virtual void m44() = 0;
    virtual void m45() = 0;
    virtual void m46() = 0;
    virtual u32* m47(int) = 0;
};

// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

void J3DTexGenBlockPatched::initialize()
{
	mTexGenCnt = 0;
	for (int i = 0; i < 8; i++) {
		mTexMatrices[i] = nullptr;
	}
	mTexMtxOffset = 0;
}

void J3DColorBlockLightOff::initialize()
{
	mColorChannelNum = 0;
	for (int i = 0; i < 2; i++) {
		GXColor c = j3dDefaultColInfo;
		mMaterialColors[i] = *(J3DGXColor*)&c;
	}
	mMaterialColorOffset = 0;
	mColorChannelOffset = 0;
}

void J3DTexGenBlockBasic::initialize()
{
	mTexGenCnt = 0;
	for (int i = 0; i < 8; i++) {
		mTexMatrices[i] = nullptr;
	}
	mTexMtxOffset = 0;
}

void J3DTevBlock1::initialize()
{
	mTexIndices[0] = 0xffff;
	mStages[0].mBPCommand1 = 0xc0;
	mStages[0].mBPCommand2 = 0xc1;
	mTexNoOffset = 0;
}

void J3DTevBlock2::initialize()
{
	GXColor kc;
	mTexIndices[0] = 0xffff;
	mTexIndices[1] = 0xffff;
	mStageNum = 1;
	mStages[0].mBPCommand1 = 0xc0;
	mStages[0].mBPCommand2 = 0xc1;
	mStages[1].mBPCommand1 = 0xc2;
	mStages[1].mBPCommand2 = 0xc3;
	mKColorSels[0] = 0xc;
	mKColorSels[1] = 0xc;
	mKAlphaSels[0] = 0x1c;
	mKAlphaSels[1] = 0x1c;
	*(u32*)&mColors[0] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[0] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&mColors[1] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[1] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&mColors[2] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[2] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[0] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[1] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[2] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[3] = kc;
	mTexNoOffset = 0;
	mRegOffset = 0;
}

void J3DTevBlock4::initialize()
{
	GXColor kc;
	mTexIndices[0] = 0xffff;
	mTexIndices[1] = 0xffff;
	mTexIndices[2] = 0xffff;
	mTexIndices[3] = 0xffff;
	mStageNum = 1;
	mStages[0].mBPCommand1 = 0xc0;
	mStages[0].mBPCommand2 = 0xc1;
	mStages[1].mBPCommand1 = 0xc2;
	mStages[1].mBPCommand2 = 0xc3;
	mStages[2].mBPCommand1 = 0xc4;
	mStages[2].mBPCommand2 = 0xc5;
	mStages[3].mBPCommand1 = 0xc6;
	mStages[3].mBPCommand2 = 0xc7;
	mKColorSels[0] = 0xc;
	mKColorSels[1] = 0xc;
	mKColorSels[2] = 0xc;
	mKColorSels[3] = 0xc;
	mKAlphaSels[0] = 0x1c;
	mKAlphaSels[1] = 0x1c;
	mKAlphaSels[2] = 0x1c;
	mKAlphaSels[3] = 0x1c;
	*(u32*)&mColors[0] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[0] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&mColors[1] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[1] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&mColors[2] = *(u32*)&j3dDefaultTevColor;
	*((u32*)&mColors[2] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[0] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[1] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[2] = kc;
	*(u32*)&kc = *(u32*)&j3dDefaultTevKColor;
	mKColors[3] = kc;
	mTexNoOffset = 0;
	mRegOffset = 0;
}

void J3DTevBlock16::initialize()
{
	for (int i = 0; i < 8; i++) {
		mTexIndices[i] = 0xffff;
	}
	mStageNum = 1;
	for (int i = 0; i < 3; i++) {
		*(u32*)&mColors[i] = *(u32*)&j3dDefaultTevColor;
		*((u32*)&mColors[i] + 1) = *((u32*)&j3dDefaultTevColor + 1);
	}
	for (int i = 0; i < 4; i++) {
		GXColor c = j3dDefaultTevKColor;
		mKColors[i] = c;
	}
	for (int i = 0; i < 16; i++) {
		mKColorSels[i] = 0xc;
	}
	for (int i = 0; i < 16; i++) {
		mKAlphaSels[i] = 0x1c;
	}
	for (int i = 0; i < 16; i++) {
		mStages[i].mBPCommand1 = 0xc0 + i * 2;
		mStages[i].mBPCommand2 = 0xc1 + i * 2;
	}
	mTexNoOffset = 0;
	mRegOffset = 0;
}

extern "C" void fn_800D36E0(u32* param_1) {
    param_1[1] = 0;
}

extern "C" void initialize__18J3DTevBlockPatchedFv(J3DTevBlockPatched* this_) {
	u32* src = (u32*)&j3dDefaultTevColor;
	for (int i = 0; i < 8; i++) {
		this_->mTexIndices[i] = 0xffff;
	}
	for (int i = 0; i < 8; i++) {
		this_->mStages[i].mBPCommand1 = 0xc0 + i * 2;
		this_->mStages[i].mBPCommand2 = 0xc1 + i * 2;
	}
	for (int i = 0; i < 3; i++) {
		u32* dst = (u32*)&this_->mColors[i];
		dst[0] = src[0];
		dst[1] = src[1];
	}
	for (int i = 0; i < 4; i++) {
		GXColor c = j3dDefaultTevKColor;
		this_->mKColors[i] = c;
	}
	for (int i = 0; i < 8; i++) {
		this_->mKColorSels[i] = 0xc;
	}
	this_->mStageNum = 1;
	this_->mTexNoOffset = 0;
	this_->mRegOffset = 0;
}

extern "C" int fn_800D3E10(void) {
    return 0x22;
}

extern "C" u32 fn_800D3E18(void) {
    return 0x2f;
}

extern "C" u32 fn_800D3E20(void) {
    return 0x26f;
}

extern "C" int fn_800D3E28(void) { return 0x1a8; }

extern "C" int fn_800D3E30(void) { return 0xfe; }

extern "C" int fn_800D3E38(void) { return 0x1f2; }

extern "C" u32 fn_800D3E40(void)
{
  return 0x230;
}

void J3DColorBlockAmbientOn::initialize()
{
	mColorChanNum = 0;
	for (int i = 0; i < 2; i++) {
		GXColor c = j3dDefaultColInfo;
		mMatColor[i] = *(J3DGXColor*)&c;
	}
	for (int i = 0; i < 2; i++) {
		GXColor c = j3dDefaultAmbInfo;
		mAmbColor[i] = *(J3DGXColor*)&c;
	}
	mMatColorOffset = 0;
	mColorChanOffset = 0;
}

void J3DColorBlockLightOn::initialize()
{
	mColorChannelNum = 0;
	for (int i = 0; i < 2; i++) {
		GXColor c = j3dDefaultColInfo;
		mMaterialColors[i] = *(J3DGXColor*)&c;
	}
	for (int i = 0; i < 2; i++) {
		GXColor c = j3dDefaultAmbInfo;
		mAmbientColors[i] = *(J3DGXColor*)&c;
	}
	for (int i = 0; i < 8; i++) {
		mLights[i] = nullptr;
	}
	mMaterialColorOffset = 0;
	mColorChannelOffset = 0;
}

extern "C" int fn_800D3E48(void) { return 0x69; }

extern "C" int fn_800D3E50(void) { return 0x14f; }

extern "C" int fn_800D3E58(void) { return 0x244; }

extern "C" int fn_800D3E60(void) { return 0x3e8; }

extern "C" int fn_800D3E68(void) { return 0x8c; }

extern "C" int fn_800D3E70(void) { return 0x1e; }

extern "C" int fn_800D3E78(void) { return 0x1e; }

extern "C" int fn_800D3E80(void) { return 0x1e; }

extern "C" int fn_800D3E88(void) { return 0x1e; }

extern "C" int fn_800D3E90(void) { return 0x55; }

extern "C" u32 lbl_8053A9F8;
// Writes material colors and channel controls to the GX display list and records their offsets.
extern "C" void fn_800D3E98(J3DColorBlockLightOff* colorBlock) {
    GDOverflowCheck(lbl_8053A9F8);
    colorBlock->mMaterialColorOffset = GDGetCurrOffset();

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 materialColor0 = *(u32*)&colorBlock->mMaterialColors[0];
    __GDWrite((u8)(materialColor0 >> 24));
    __GDWrite((u8)(materialColor0 >> 16));
    __GDWrite((u8)(materialColor0 >> 8));
    __GDWrite((u8)materialColor0);

    u32 materialColor1 = *(u32*)&colorBlock->mMaterialColors[1];
    __GDWrite((u8)(materialColor1 >> 24));
    __GDWrite((u8)(materialColor1 >> 16));
    __GDWrite((u8)(materialColor1 >> 8));
    __GDWrite((u8)materialColor1);

    colorBlock->mColorChannelOffset = GDGetCurrOffset();

    J3DGDWriteXFCmdHdr(0x100e, 4);
    colorBlock->mColorChannels[0].load();
    colorBlock->mColorChannels[2].load();
    colorBlock->mColorChannels[1].load();
    colorBlock->mColorChannels[3].load();
}

extern "C" u32 lbl_8053A9FC;
extern "C" void fn_800D43F0(void* param) {
    GDOverflowCheck(lbl_8053A9FC);
    *(s32*)((char*)param + 0x18) = GDGetCurrOffset();

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)((char*)param + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0a);

    u32 val3 = *(u32*)((char*)param + 0x20);
    __GDWrite((u8)(val3 >> 24));
    __GDWrite((u8)(val3 >> 16));
    __GDWrite((u8)(val3 >> 8));
    __GDWrite((u8)val3);

    u32 val4 = *(u32*)((char*)param + 0x24);
    __GDWrite((u8)(val4 >> 24));
    __GDWrite((u8)(val4 >> 16));
    __GDWrite((u8)(val4 >> 8));
    __GDWrite((u8)val4);

    *(s32*)((char*)param + 0x1c) = GDGetCurrOffset();

    J3DGDWriteXFCmdHdr(0x100e, 4);
    ((J3DColorChan*)((char*)param + 0x0e))->load();
    ((J3DColorChan*)((char*)param + 0x12))->load();
    ((J3DColorChan*)((char*)param + 0x10))->load();
    ((J3DColorChan*)((char*)param + 0x14))->load();
}

extern "C" void fn_800D4A70(u8* p) {
    GDOverflowCheck(lbl_8053A9FC);
    *(s32*)(p + 0x44) = GDGetCurrOffset();

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)(p + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)(p + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0a);

    u32 val3 = *(u32*)(p + 0xc);
    __GDWrite((u8)(val3 >> 24));
    __GDWrite((u8)(val3 >> 16));
    __GDWrite((u8)(val3 >> 8));
    __GDWrite((u8)val3);

    u32 val4 = *(u32*)(p + 0x10);
    __GDWrite((u8)(val4 >> 24));
    __GDWrite((u8)(val4 >> 16));
    __GDWrite((u8)(val4 >> 8));
    __GDWrite((u8)val4);

    *(s32*)(p + 0x48) = GDGetCurrOffset();

    J3DGDWriteXFCmdHdr(0x100e, 4);
    ((J3DColorChan*)(p + 0x16))->load();
    ((J3DColorChan*)(p + 0x1a))->load();
    ((J3DColorChan*)(p + 0x18))->load();
    ((J3DColorChan*)(p + 0x1c))->load();

    for (u32 i = 0; i < 8; i++) {
        J3DLightObj* light = *(J3DLightObj**)(p + 0x20);
        if (light != NULL) {
            light->load(i);
        }
        p += 4;
    }
}

extern "C" void fn_800D5120(Vtable800D8248* obj)
{
  obj->m3();
  obj->m4();
}

extern "C" void fn_800D516C(void* param) {
    GDSetCurrOffset(*(s32*)((char*)param + 0x18));
    u8* start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E10);

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)((char*)param + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);

    DCStoreRange(start, GDGetCurrPointer() - start);
}

// Rewrite the four XF color channel controls in the display list and store the changed cache range.
extern "C" void fn_800D5318(void* colorBlock) {
    u8* commandStart;
    J3DColorBlockLightOff* block = (J3DColorBlockLightOff*)colorBlock;
    GDSetCurrOffset((s32)block->mColorChannelOffset);
    commandStart = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E18);
    J3DGDWriteXFCmdHdr(GX_XF_REG_COLOR0CNTRL, 4);
    block->mColorChannels[0].load();
    block->mColorChannels[2].load();
    block->mColorChannels[1].load();
    block->mColorChannels[3].load();
    DCStoreRange(commandStart, GDGetCurrPointer() - commandStart);
}

extern "C" void fn_800D5750(Vtable800D8248* obj)
{
  obj->m3();
  obj->m4();
}

extern "C" void fn_800D579C(void* param) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((char*)param + 0x44);
    u8* start = __GDCurrentDL->pDisplayListData;
    if (start + lbl_80539E10 > __GDCurrentDL->end) {
        GDOverflowed();
    }

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)((char*)param + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);

    DCStoreRange(start, __GDCurrentDL->pDisplayListData - start);
}

// J3DColorBlockLightOn::patchLight: rewrites the color channel controls and the lights in place, in the
// display list load() recorded, then flushes the rewritten bytes from the data cache.
// lbl_80539E18 is the size of the color channel command (21 bytes).
extern "C" void fn_800D5948(J3DColorBlockLightOn* colorBlock) {
    GDSetCurrOffset(colorBlock->mColorChannelOffset);
    u8* start = GDGetCurrPointer();
    GDOverflowCheck(lbl_80539E18);
    J3DGDWriteXFCmdHdr(GX_XF_REG_COLOR0CNTRL, 4);
    colorBlock->mColorChannels[0].load();
    colorBlock->mColorChannels[2].load();
    colorBlock->mColorChannels[1].load();
    colorBlock->mColorChannels[3].load();
    for (u32 i = 0; i < 8; i++) {
        if (colorBlock->mLights[i] != NULL) {
            colorBlock->mLights[i]->load(i);
        }
    }
    DCStoreRange(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D5DAC(Vtable800D8248* param_1, u32 param_2)
{
  if ((param_2 & 1) != 0) {
    param_1->m6();
  }
  if ((param_2 & 2) != 0) {
    param_1->m7();
  }
}

extern "C" u32 lbl_80539E10;
extern "C" void fn_800D5E14(void* param) {
    GDOverflowCheck(lbl_80539E10);

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)((char*)param + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);
}

extern "C" void fn_800D5F90(J3DColorBlockLightOff* colorBlock) {
    // Write the two color and two alpha channel controls to the display list.
    GDOverflowCheck(lbl_80539E18);
    J3DGDWriteXFCmdHdr(GX_XF_REG_COLOR0CNTRL, 4);
    colorBlock->mColorChannels[0].load();
    colorBlock->mColorChannels[2].load();
    colorBlock->mColorChannels[1].load();
    colorBlock->mColorChannels[3].load();
}

extern "C" void fn_800D6394(Vtable800D8248* param_1, u32 param_2)
{
  if ((param_2 & 1) != 0) {
    param_1->m6();
  }
  if (((param_2 & 2) != 0) || (((param_2 >> 4) & 0xf) != 0)) {
    param_1->m7();
  }
}

extern "C" void fn_800D6404(void* param) {
    GDOverflowCheck(lbl_80539E10);

    __GDWrite(0x10);
    __GDWrite(0x00);
    __GDWrite(0x01);
    __GDWrite(0x10);
    __GDWrite(0x0c);

    u32 val1 = *(u32*)((char*)param + 4);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 8);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);
}

// J3DColorBlockLightOn::diffLight: writes the color channel controls and the lights that are set to the
// current display list.
extern "C" void fn_800D6580(J3DColorBlockLightOn* colorBlock) {
    GDOverflowCheck(lbl_80539E18);
    J3DGDWriteXFCmdHdr(GX_XF_REG_COLOR0CNTRL, 4);
    colorBlock->mColorChannels[0].load();
    colorBlock->mColorChannels[2].load();
    colorBlock->mColorChannels[1].load();
    colorBlock->mColorChannels[3].load();
    for (u32 i = 0; i < 8; i++) {
        if (colorBlock->mLights[i] != NULL) {
            colorBlock->mLights[i]->load(i);
        }
    }
}

extern "C" void fn_800D69B4(void* p) {
    u8* mtx = (u8*)p;
    u8* gen = (u8*)p;
    u32 i = 0;
    *(u32*)((u8*)p + 0x58) = (u8*)__GDCurrentDL->pDisplayListData - (u8*)__GDCurrentDL->begin;
    for (; i < 4; i++) {
        void* obj = *(void**)(mtx + 0x38);
        if (obj != 0 && *(u8*)(gen + 0xa) != 0x3c) {
            load__9J3DTexMtxCFUl(obj, i);
        }
        mtx += 4;
        gen += 6;
    }
    u32 val = *(u32*)((u8*)p + 4);
    if (val != 0) {
        loadTexCoordGens__FUlP11J3DTexCoord(val, (u8*)p + 8);
    }
}

extern "C" void fn_800D6A5C(void* p) {
    u8* mtx = (u8*)p;
    u8* gen = (u8*)p;
    u32 i = 0;
    *(u32*)((u8*)p + 0x58) = (u8*)__GDCurrentDL->pDisplayListData - (u8*)__GDCurrentDL->begin;
    for (; i < 8; i++) {
        void* obj = *(void**)(mtx + 0x38);
        if (obj != 0 && *(u8*)(gen + 0xa) != 0x3c) {
            load__9J3DTexMtxCFUl(obj, i);
        }
        mtx += 4;
        gen += 6;
    }
    u32 val = *(u32*)((u8*)p + 4);
    if (val != 0) {
        loadTexCoordGens__FUlP11J3DTexCoord(val, (u8*)p + 8);
    }
}

extern "C" void fn_800D6B04(void* p) {
    __GDCurrentDL->pDisplayListData = (u8*)__GDCurrentDL->begin + *(u32*)((u8*)p + 0x58);
    u8* dlStart = __GDCurrentDL->pDisplayListData;

    u8* mtx = (u8*)p;
    for (u32 i = 0; i < 8; i++) {
        void* obj = *(void**)(mtx + 0x38);
        if (obj != 0) {
            load__9J3DTexMtxCFUl(obj, i);
        }
        mtx += 4;
    }

    u8* dlEnd = __GDCurrentDL->pDisplayListData;
    DCStoreRange(dlStart, (u32)(dlEnd - dlStart));
}

extern "C" void fn_800D6B94(u8* this_) {
    u8* start;
    u8* q = this_;
    u8* p = this_;
    u32 i = 0;
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(this_ + 0x58);
    start = __GDCurrentDL->pDisplayListData;
    do {
        if (*(void**)(q + 0x38) != 0 && p[0xa] != 0x3c) {
            load__9J3DTexMtxCFUl(*(void**)(q + 0x38), i);
        }
        i++;
        q += 4;
        p += 6;
    } while (i < 4);
    DCStoreRange(start, __GDCurrentDL->pDisplayListData - start);
}

extern "C" void fn_800D6C40(u8* this_) {
    u8* start;
    u8* q = this_;
    u8* p = this_;
    u32 i = 0;
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(this_ + 0x58);
    start = __GDCurrentDL->pDisplayListData;
    do {
        if (*(void**)(q + 0x38) != 0 && p[0xa] != 0x3c) {
            load__9J3DTexMtxCFUl(*(void**)(q + 0x38), i);
        }
        i++;
        q += 4;
        p += 6;
    } while (i < 8);
    DCStoreRange(start, __GDCurrentDL->pDisplayListData - start);
}

extern "C" void fn_800D6CEC(Vtable800D8248* p, u32 flags) {
    if ((flags >> 8) & 0xf) {
        p->m8();
        if (flags & 0x1000) {
            p->m9();
        }
    }
}

extern "C" void fn_800D6D54(void* p) {
    u8* addr = (u8*)p;
    for (u32 i = 0; i < 8; i++) {
        void* obj = *(void**)((u8*)addr + 0x38);
        if (obj != 0) {
            load__9J3DTexMtxCFUl(obj, i);
        }
        addr += 4;
    }
}

extern "C" void fn_800D6DAC(void* param_1) {
    u32 val = *(u32*)((u8*)param_1 + 4);
    if (val != 0) {
        loadTexCoordGens__FUlP11J3DTexCoord(val, (u8*)param_1 + 8);
    }
}

extern "C" void fn_800D6DE0(u8* p) {
    *(u32*)(p + 4) = GDGetCurrOffset();
    GDOverflowCheck(0x69);
    if (*(u16*)(p + 8) != 0xffff) {
        loadTexNo__FUlRCUs(0, (u16*)(p + 8));
    }
    J3DGDSetTevOrder((GXTevStageID)0, (GXTexCoordID)p[10], (GXTexMapID)p[11], (GXChannelID)p[12], (GXTexCoordID)0xff, (GXTexMapID)0xff, (GXChannelID)0xff);
    u16* s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (p[11] & 7) * 8);
    J3DGDSetTexCoordScale2((GXTexCoordID)p[10], s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
    u32 v = *(u32*)(p + 0xe);
    __GDWrite(0x61);
    __GDWriteU32(v);
    v = *(u32*)(p + 0x12);
    __GDWrite(0x61);
    __GDWriteU32(v);
    v = *(u32*)(p + 0x18) | 0x10000000;
    __GDWrite(0x61);
    __GDWriteU32(v);
}

/* J3DTevBlock2::load: writes the TEV setup of a material with up to two stages to the display list, and notes where
   the textures and the color registers start so that they can be patched later. */
extern "C" void fn_800D7020(J3DTevBlock2* block) {
    u32 i;
    u8 stageNum = block->mStageNum;
    block->mTexNoOffset = GDGetCurrOffset();
    for (i = 0; i < 2; i++) {
        if (block->mTexIndices[i] != 0xffff) {
            loadTexNo(i, block->mTexIndices[i]);
        }
    }
    J3DGDSetTevOrder((GXTevStageID)0, (GXTexCoordID)block->mOrders[0].mTexCoordID, (GXTexMapID)block->mOrders[0].mTexMapID, (GXChannelID)block->mOrders[0].mChannelID,
                     (GXTexCoordID)block->mOrders[1].mTexCoordID, (GXTexMapID)block->mOrders[1].mTexMapID, (GXChannelID)block->mOrders[1].mChannelID);
    loadTexCoordScale((GXTexCoordID)block->mOrders[0].mTexCoordID, J3DSys::sTexCoordScaleTable[block->mOrders[0].mTexMapID & 7]);
    loadTexCoordScale((GXTexCoordID)(block->mOrders[1].mTexCoordID & 7), J3DSys::sTexCoordScaleTable[block->mOrders[1].mTexMapID & 7]);
    block->mRegOffset = GDGetCurrOffset();
    for (i = 0; i < 3; i++) {
        loadTevColor(i, block->mColors[i]);
    }
    for (i = 0; i < 4; i++) {
        loadTevKColor(i, block->mKColors[i]);
    }
    for (i = 0; i < stageNum; i++) {
        block->mStages[i].load(i);
        block->mIndStages[i].load(i);
    }
    /* there are only two stages, so every pair of stages gets the same konstant selections */
    for (int stage = 0; stage < 16; stage += 4) {
        int table = stage / 4;
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(stage), (GXTevKColorSel)block->mKColorSels[0], (GXTevKAlphaSel)block->mKAlphaSels[0],
                                             (GXTevKColorSel)block->mKColorSels[1], (GXTevKAlphaSel)block->mKAlphaSels[1],
                                             (GXTevColorChan)block->mSwapModeTables[table].getR(),
                                             (GXTevColorChan)block->mSwapModeTables[table].getG());
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(stage + 2), (GXTevKColorSel)block->mKColorSels[0], (GXTevKAlphaSel)block->mKAlphaSels[0],
                                             (GXTevKColorSel)block->mKColorSels[1], (GXTevKAlphaSel)block->mKAlphaSels[1],
                                             (GXTevColorChan)block->mSwapModeTables[table].getB(),
                                             (GXTevColorChan)block->mSwapModeTables[table].getA());
    }
}

// Write the four-stage TEV block to the display list and record its patch offsets.
extern "C" void fn_800D7524(u8* blockBytes) {
    u32 index;
    u8* orderPair;
    u8 stageCount = blockBytes[0x20];
    *(u32*)(blockBytes + 4) = GDGetCurrOffset();
    for (index = 0; index < 4; index++) {
        if (*(u16*)(blockBytes + 8 + index * 2) != 0xffff) {
            loadTexNo__FUlRCUs(index, (u16*)(blockBytes + 8 + index * 2));
        }
    }
    orderPair = blockBytes;
    for (u32 stage = 0; stage < stageCount; stage += 2) {
        u8* nextOrder = blockBytes + (stage + 1) * sizeof(J3DTevOrder);
        J3DGDSetTevOrder((GXTevStageID)stage, (GXTexCoordID)orderPair[0x10], (GXTexMapID)orderPair[0x11], (GXChannelID)orderPair[0x12], (GXTexCoordID)nextOrder[0x10], (GXTexMapID)nextOrder[0x11], (GXChannelID)nextOrder[0x12]);
        u16* scale = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (orderPair[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(orderPair[0x10] & 7), scale[0], scale[2] == 1, 0, scale[1], scale[3] == 1, 0);
        scale = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (nextOrder[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(nextOrder[0x10] & 7), scale[0], scale[2] == 1, 0, scale[1], scale[3] == 1, 0);
        orderPair += 2 * sizeof(J3DTevOrder);
    }
    *(u32*)(blockBytes + 0x90) = GDGetCurrOffset();
    for (index = 0; index < 3; index++) {
        J3DGDSetTevColorS10((GXTevRegID)(index + 1), *(GXColorS10*)(blockBytes + 0x42 + index * 8));
    }
    for (index = 0; index < 4; index++) {
        J3DGDSetTevKColor((GXTevKColorID)index, *(GXColor*)(blockBytes + 0x62 + index * 4));
    }
    for (index = 0; index < stageCount; index++) {
        u32 bpCommand = *(u32*)(blockBytes + 0x21 + index * 8);
        J3DGDWriteBPCmd(bpCommand);
        bpCommand = *(u32*)(blockBytes + 0x25 + index * 8);
        J3DGDWriteBPCmd(bpCommand);
        bpCommand = *(u32*)(blockBytes + 0x80 + index * 4) | ((index + 0x10) << 24);
        J3DGDWriteBPCmd(bpCommand);
    }
    for (int firstStage = 0; firstStage < 16; firstStage += 4) {
        int stage = firstStage / 4;
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(firstStage), (GXTevKColorSel)blockBytes[0x72], (GXTevKAlphaSel)blockBytes[0x76],
                                             (GXTevKColorSel)blockBytes[0x73], (GXTevKAlphaSel)blockBytes[0x77],
                                             (GXTevColorChan)j3dTevSwapTableTable[blockBytes[0x7a + stage] * 4],
                                             (GXTevColorChan)j3dTevSwapTableTable[blockBytes[0x7a + stage] * 4 + 1]);
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(firstStage + 2), (GXTevKColorSel)blockBytes[0x74], (GXTevKAlphaSel)blockBytes[0x78],
                                             (GXTevKColorSel)blockBytes[0x75], (GXTevKAlphaSel)blockBytes[0x79],
                                             (GXTevColorChan)j3dTevSwapTableTable[blockBytes[0x7a + stage] * 4 + 2],
                                             (GXTevColorChan)j3dTevSwapTableTable[blockBytes[0x7a + stage] * 4 + 3]);
    }
}

/* J3DTevBlock16::load: writes the material's whole TEV setup to the display list, and notes where the textures and
   the color registers start so that they can be patched later. */
extern "C" void fn_800D7A4C(J3DTevBlock16* block) {
    u32 i;
    u8 stageNum = block->mStageNum;
    block->mTexNoOffset = GDGetCurrOffset();
    for (i = 0; i < 8; i++) {
        if (block->mTexIndices[i] != 0xffff) {
            loadTexNo(i, block->mTexIndices[i]);
        }
    }
    for (u32 stage = 0; stage < stageNum; stage += 2) {
        J3DTevOrder& order = block->mOrders[stage];
        /* the block moved on by one order, so that its mOrders[0] is the next stage's */
        J3DTevBlock16* next = (J3DTevBlock16*)((u8*)block + (stage + 1) * sizeof(J3DTevOrder));
        J3DGDSetTevOrder((GXTevStageID)stage, (GXTexCoordID)order.mTexCoordID, (GXTexMapID)order.mTexMapID, (GXChannelID)order.mChannelID,
                         (GXTexCoordID)next->mOrders[0].mTexCoordID, (GXTexMapID)next->mOrders[0].mTexMapID, (GXChannelID)next->mOrders[0].mChannelID);
        loadTexCoordScale((GXTexCoordID)(order.mTexCoordID & 7), J3DSys::sTexCoordScaleTable[order.mTexMapID & 7]);
        loadTexCoordScale((GXTexCoordID)(next->mOrders[0].mTexCoordID & 7), J3DSys::sTexCoordScaleTable[next->mOrders[0].mTexMapID & 7]);
    }
    block->mRegOffset = GDGetCurrOffset();
    for (i = 0; i < 3; i++) {
        loadTevColor(i, block->mColors[i]);
    }
    for (i = 0; i < 4; i++) {
        loadTevKColor(i, block->mKColors[i]);
    }
    for (i = 0; i < stageNum; i++) {
        block->mStages[i].load(i);
        block->mIndStages[i].load(i);
    }
    for (int stage = 0; stage < 16; stage += 4) {
        int table = stage / 4;
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(stage), (GXTevKColorSel)block->mKColorSels[stage], (GXTevKAlphaSel)block->mKAlphaSels[stage],
                                             (GXTevKColorSel)block->mKColorSels[stage + 1], (GXTevKAlphaSel)block->mKAlphaSels[stage + 1],
                                             (GXTevColorChan)block->mSwapModeTables[table].getR(),
                                             (GXTevColorChan)block->mSwapModeTables[table].getG());
        J3DGDSetTevKonstantSel_SwapModeTable(GXTevStageID(stage + 2), (GXTevKColorSel)block->mKColorSels[stage + 2], (GXTevKAlphaSel)block->mKAlphaSels[stage + 2],
                                             (GXTevKColorSel)block->mKColorSels[stage + 3], (GXTevKAlphaSel)block->mKAlphaSels[stage + 3],
                                             (GXTevColorChan)block->mSwapModeTables[table].getB(),
                                             (GXTevColorChan)block->mSwapModeTables[table].getA());
    }
}

extern "C" void fn_800D7F78(void* p) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)p + 4);
    u8* saved = __GDCurrentDL->pDisplayListData;
    
    u8* addr = (u8*)p;
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
    
    u8* now = __GDCurrentDL->pDisplayListData;
    DCStoreRange(saved, (u32)(now - saved));
}

extern "C" void fn_800D800C(Unk800D800C* self) {
    GDSetCurrOffset(self->mDLOffset);
    u8* start = GDGetCurrPointer();
    for (u32 i = 0; i < 3; i++) {
        J3DGDSetTevColorS10(GXTevRegID(i + 1), self->mTevColor[i]);
    }
    for (u32 i = 0; i < 4; i++) {
        J3DGDSetTevKColor(GXTevKColorID(i), self->mTevKColor[i]);
    }
    DCStoreRange(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D80DC(u8* p) {
    u8* addr = p;
    u8* saved;
    u8* q;
    u8* r;
    u8 n;
    u16* s;

    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(p + 4);
    n = p[0xd0];
    saved = __GDCurrentDL->pDisplayListData;

    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }

    q = p;
    for (u32 i = 0; i < n; i += 2) {
        r = p + (i + 1) * 4;
        J3DGDSetTevOrder((GXTevStageID)i, (GXTexCoordID)q[0x18], (GXTexMapID)q[0x19], (GXChannelID)q[0x1a], (GXTexCoordID)r[0x18], (GXTexMapID)r[0x19], (GXChannelID)r[0x1a]);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (q[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(q[0x18] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (r[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(r[0x18] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        q += 8;
    }

    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

struct Vtable800D8248;
extern "C" void fn_800D8248(Vtable800D8248* p) {
    p->m9();
    p->m10();
}

extern "C" void fn_800D8294(void* p) {
    __GDCurrentDL->pDisplayListData = (u8*)__GDCurrentDL->begin + *(u32*)((u8*)p + 4);
    u8* saved = __GDCurrentDL->pDisplayListData;

    u8* addr = (u8*)p;
    if (*(u16*)(addr + 8) != 0xffff) {
        loadTexNo__FUlRCUs(0, (u16*)(addr + 8));
    }

    u8* now = __GDCurrentDL->pDisplayListData;
    DCStoreRange(saved, (u32)(now - saved));
}

extern "C" void fn_800D8300(void) {
}

extern "C" void fn_800D8304(void* p) {
    u8* addr = (u8*)p;
    u8* saved;
    u16* s;

    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(addr + 4);
    saved = __GDCurrentDL->pDisplayListData;
    if (*(u16*)(addr + 8) != 0xffff) {
        loadTexNo(0, *(u16*)(addr + 8));
    }
    J3DGDSetTevOrder((GXTevStageID)0, (GXTexCoordID)addr[10], (GXTexMapID)addr[11], (GXChannelID)addr[12], (GXTexCoordID)0xff, (GXTexMapID)0xff, (GXChannelID)0xff);
    s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (addr[11] & 7) * 8);
    J3DGDSetTexCoordScale2((GXTexCoordID)addr[10], s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

extern "C" void fn_800D83E8(Vtable800D8248* p) {
    p->m9();
}

extern "C" void fn_800D8414(void* param_1) {
    __GDCurrentDL->pDisplayListData = (u8*)__GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
    u8* dlStart = __GDCurrentDL->pDisplayListData;
    
    u8* addr = (u8*)param_1;
    for (u32 i = 0; i < 2; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
    
    u8* dlEnd = __GDCurrentDL->pDisplayListData;
    DCStoreRange(dlStart, (u32)(dlEnd - dlStart));
}

extern "C" void fn_800D84A8(u8* this_) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(this_ + 0x68);
    u8* base = __GDCurrentDL->pDisplayListData;
    u8* p = this_;
    for (u32 i = 0; i < 3; i++, p += 8) {
        J3DGDSetTevColorS10((GXTevRegID)(i + 1), *(GXColorS10*)(p + 0x14));
    }
    u32 j = 0;
    u8* q = this_;
    for (; j < 4; j++, q += 4) {
        GXColor kcol = *(GXColor*)(q + 0x45);
        J3DGDSetTevKColor((GXTevKColorID)j, kcol);
    }
    DCStoreRange(base, __GDCurrentDL->pDisplayListData - base);
}

extern "C" void fn_800D8578(u8* p) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(p + 4);
    u8* saved = __GDCurrentDL->pDisplayListData;
    u8* addr = p;
    for (u32 i = 0; i < 2; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
    J3DGDSetTevOrder((GXTevStageID)0, (GXTexCoordID)p[0xc], (GXTexMapID)p[0xd], (GXChannelID)p[0xe], (GXTexCoordID)p[0x10], (GXTexMapID)p[0x11], (GXChannelID)p[0x12]);
    u16* s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (p[0xd] & 7) * 8);
    J3DGDSetTexCoordScale2((GXTexCoordID)p[0xc], s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
    s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (p[0x11] & 7) * 8);
    J3DGDSetTexCoordScale2((GXTexCoordID)(p[0x10] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

extern "C" void fn_800D86D4(Vtable800D8248* p) {
    p->m9();
    p->m10();
}

extern "C" void fn_800D8720(void* param_1) {
    __GDCurrentDL->pDisplayListData = (u8*)__GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
    u8* dlStart = __GDCurrentDL->pDisplayListData;
    
    u8* addr = (u8*)param_1;
    for (u32 i = 0; i < 4; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
    
    u8* dlEnd = __GDCurrentDL->pDisplayListData;
    DCStoreRange(dlStart, (u32)(dlEnd - dlStart));
}

#pragma opt_propagation reset
extern "C" void fn_800D87B4(u8* this_) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(this_ + 0x90);
    u8* base = __GDCurrentDL->pDisplayListData;
    u8* p = this_;
    for (u32 i = 0; i < 3; i++) {
        J3DGDSetTevColorS10((GXTevRegID)(i + 1), *(GXColorS10*)(p + 0x42));
        p += 8;
    }
    u32 i = 0;
    u8* q = this_;
    for (; i < 4; i++) {
        J3DGDSetTevKColor((GXTevKColorID)i, *(GXColor*)(q + 0x62));
        q += 4;
    }
    DCStoreRange(base, __GDCurrentDL->pDisplayListData - base);
}
extern "C" void fn_800D8884(u8* p) {
    u8* q;
    u8* r;
    u16* s;
    u8 n;
    u32 j;
    u32 i;
    GDSetCurrOffset(*(u32*)(p + 4));
    u8* start = GDGetCurrPointer();
    n = p[0x20];

    for (i = 0; i < 8; i++) {
        if (*(u16*)(p + i * 2 + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(p + i * 2 + 8));
        }
    }

    for (j = 0; j < n; j += 2) {
        q = p + j * 4;
        r = p + (j + 1) * 4;
        J3DGDSetTevOrder((GXTevStageID)j, (GXTexCoordID)q[0x10], (GXTexMapID)q[0x11], (GXChannelID)q[0x12], (GXTexCoordID)r[0x10], (GXTexMapID)r[0x11], (GXChannelID)r[0x12]);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (q[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(q[0x10] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (r[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(r[0x10] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
    }

    DCStoreRange(start, GDGetCurrPointer() - start);
}

extern "C" void fn_800D89F0(Vtable800D8248* p) {
    p->m9();
    p->m10();
}

extern "C" void fn_800D8A3C(void* p) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)p + 4);
    u8* saved = __GDCurrentDL->pDisplayListData;
    
    u8* addr = (u8*)p;
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
    
    u8* now = __GDCurrentDL->pDisplayListData;
    DCStoreRange(saved, (u32)(now - saved));
}

#pragma opt_common_subs off
extern "C" void fn_800D8AD0(u8* this_) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(this_ + 0x170);
    u8* base = __GDCurrentDL->pDisplayListData;
    u8* p = this_;
    for (u32 i = 0; i < 3; i++) {
        J3DGDSetTevColorS10((GXTevRegID)(i + 1), *(GXColorS10*)(p + 0xda));
        p += 8;
    }
    u32 i = 0;
    u8* q = this_;
    for (; i < 4; i++) {
        J3DGDSetTevKColor((GXTevKColorID)i, *(GXColor*)(q + 0xfa));
        q += 4;
    }
    DCStoreRange(base, __GDCurrentDL->pDisplayListData - base);
}
#pragma opt_common_subs reset
extern "C" void fn_800D8BA0(u8* p) {
    u8* addr = p;
    u8* saved;
    u8* q;
    u8* r;
    u8 n;
    u16* s;

    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)(p + 4);
    n = p[0x58];
    saved = __GDCurrentDL->pDisplayListData;

    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }

    q = p;
    for (u32 i = 0; i < n; i += 2) {
        r = p + (i + 1) * 4;
        J3DGDSetTevOrder((GXTevStageID)i, (GXTexCoordID)q[0x18], (GXTexMapID)q[0x19], (GXChannelID)q[0x1a], (GXTexCoordID)r[0x18], (GXTexMapID)r[0x19], (GXChannelID)r[0x1a]);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (q[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(q[0x18] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (r[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2((GXTexCoordID)(r[0x18] & 7), s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        q += 8;
    }

    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

extern "C" void fn_800D8D0C(Vtable800D8248* p) {
    p->m9();
    p->m10();
}

#if defined(VERSION_G4SJ01)
extern "C" void fn_800D8D58(Vtable800D8248* param_1, u32 param_4) {
    if ((param_4 >> 0x10) & 0xf) {
        param_1->m5();
    }
    Vtable800D8248* p = param_1;
    if (param_4 & 0x04000000) {
        p->m7();
    }
    if ((param_4 >> 0x14) & 0xf) {
        p->m8();
        if (param_4 & 0x08000000) {
            p->m9();
        }
    }
    if (param_4 & 0x01000000) {
        p->m6();
    }
}
#else
extern "C" void fn_800D8D58(Vtable800D8248* self, u32 flags) {
    if ((flags >> 16) & 0xf) self->m3();
    if (flags & 0x04000000) self->m5();
    if ((flags >> 20) & 0xf) {
        self->m6();
        if (flags & 0x08000000) self->m7();
    }
    if (flags & 0x01000000) self->m4();
}
#endif

extern "C" void fn_800D8E14(u8* self) {
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(self + 8 + i * 2) != 0xffff) {
            loadTexNo(i, *(u16*)(self + 8 + i * 2));
        }
    }
}

extern "C" void fn_800D8E70(u8* p) {
    u8 n = p[0xd0];
    for (u32 i = 0; i < n; i++) {
        J3DGDWriteBPCmd(*(u32*)(p + 0x38));
        J3DGDWriteBPCmd(*(u32*)(p + 0x3c));
        p += 8;
    }
}

extern "C" void fn_800D8F78(u8* self) {
    u8 count = *(u8*)(self + 0xd0);

    u32 accumulator = 0;
    for (u32 i = 0; i < count; self += 4, i++) {
        u32 value = *(u32*)(self + 0x78);
        accumulator = value | ((i + 0x10) << 24);

        __GDWrite(0x61);
        __GDWrite(accumulator >> 24);
        __GDWrite((accumulator >> 16) & 0xff);
        __GDWrite((accumulator >> 8) & 0xff);
        __GDWrite(accumulator & 0xff);
    }
}

extern "C" void fn_800D9020(u8* self) {
    for (u32 i = 0; i < 3; i++) {
        J3DGDSetTevColorS10((GXTevRegID)(i + 1), *(GXColorS10*)(self + 0x98 + i * 8));
    }
    for (u32 i = 0; i < 4; i++) {
        J3DGDSetTevKColor((GXTevKColorID)i, *(GXColor*)(self + 0xb8 + i * 4));
    }
}

extern "C" void fn_800D90B8(u8* p) {
    u8* e;
    u32 n;
    u32 i;
    u8* f;
    u16* s;
    e = p;
    n = p[0xd0];
    for (i = 0; i < n; i += 2) {
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (e[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(e[0x18] & 7, s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        f = p + (i + 1) * 4;
        s = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (f[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(f[0x18] & 7, s[0], s[2] == 1, 0, s[1], s[3] == 1, 0);
        e += 8;
    }
}

extern "C" void fn_800D91A4(u8* self) {
    if (*(u16*)(self + 8) != 0xffff) {
        loadTexNo(0, *(u16*)(self + 8));
    }
}

extern "C" void fn_800D91D8(void) {
}

extern "C" void fn_800D91DC(void* param) {
    u32 val1 = *(u32*)((char*)param + 0xe);
    __GDWrite(0x61);
    __GDWrite((u8)(val1 >> 24));
    __GDWrite((u8)(val1 >> 16));
    __GDWrite((u8)(val1 >> 8));
    __GDWrite((u8)val1);

    u32 val2 = *(u32*)((char*)param + 0x12);
    __GDWrite(0x61);
    __GDWrite((u8)(val2 >> 24));
    __GDWrite((u8)(val2 >> 16));
    __GDWrite((u8)(val2 >> 8));
    __GDWrite((u8)val2);
}

extern "C" void fn_800D92CC(u8* self) {
    u32 value = *(u32*)(self + 0x18);
    __GDWriteU8(0x61);
    __GDWriteU32(value | 0x10000000);
}

extern "C" void fn_800D934C(void* param_1) {
    unsigned char texCoordID = *((unsigned char*)param_1 + 0xa);
    unsigned char scaleIdx = *((unsigned char*)param_1 + 0xb);

    unsigned short* entry = (unsigned short*)(&sTexCoordScaleTable__6J3DSys) + ((scaleIdx & 7) * 4);

    unsigned int lz0 = __cntlzw(1 - entry[2]);
    unsigned int lz1 = __cntlzw(1 - entry[3]);
    unsigned char s0 = (lz0 >> 5) & 0xFF;
    unsigned char s1 = (lz1 >> 5) & 0xFF;

    J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(texCoordID, entry[0], s0, (unsigned char)0, entry[1], s1, (unsigned char)0);
}

extern "C" void fn_800D93B4(void* param_1) {
    u8* addr = (u8*)param_1;
    for (u32 i = 0; i < 2; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            loadTexNo__FUlRCUs(i, (u16*)(addr + 8));
        }
        addr += 2;
    }
}

extern "C" void fn_800D9410(u8* this_) {
    u32 i;
    u8* p = this_;
    for (i = 0; i < 3; i++) {
        GXColorS10 c = *(GXColorS10*)(p + 0x14);
        J3DGDSetTevColorS10(GXTevRegID(i + 1), c);
        p += 8;
    }
    i = 0;
    p = this_;
    for (; i < 4; i++) {
        GXColor c = *(GXColor*)(p + 0x45);
        J3DGDSetTevKColor(GXTevKColorID(i), c);
        p += 4;
    }
}

extern "C" void fn_800D94A8(u8* p) {
    u32 n = p[0x34];
    for (u32 i = 0; i < n; i++) {
        u32 v = *(u32*)(p + 0x35);
        __GDWrite(0x61);
        __GDWriteU32(v);
        v = *(u32*)(p + 0x39);
        p += 8;
        __GDWrite(0x61);
        __GDWriteU32(v);
    }
}

extern "C" void fn_800D95B0(u8* p) {
    u8 n = p[0x34];
    for (u32 i = 0; i < n; i++) {
        J3DGDWriteBPCmd(*(u32*)(p + 0x60) | ((i + 0x10) << 24));
        p += 4;
    }
}

extern "C" void fn_800D971C(u8* self) {
	for (u32 i = 0; i < 4; i++) {
		if (*(u16*)(self + 8 + i * 2) != 0xffff) {
			loadTexNo(i, *(u16*)(self + 8 + i * 2));
		}
	}
}

extern "C" void fn_800D9778(u8* self) {
	for (u32 i = 0; i < 3; i++) {
		J3DGDSetTevColorS10((GXTevRegID)(i + 1), *(GXColorS10*)(self + 0x42 + i * 8));
	}
	for (u32 i = 0; i < 4; i++) {
		J3DGDSetTevKColor((GXTevKColorID)i, *(GXColor*)(self + 0x62 + i * 4));
	}
}

extern "C" void fn_800D9810(u8* p) {
    u8 n = p[0x20];
    for (u32 i = 0; i < n; i++) {
        J3DGDWriteBPCmd(*(u32*)(p + 0x21));
        J3DGDWriteBPCmd(*(u32*)(p + 0x25));
        p += 8;
    }
}

extern "C" void fn_800D9918(u8* self) {
    u32 count = self[0x20];
    u32 accumulator;
    u32 i = 0;
    for (; i < count; i++) {
        u32 value = *(u32*)(self + 0x80);
        accumulator = value | ((i + 0x10) << 24);
        __GDWrite(0x61);
        __GDWrite(accumulator >> 24);
        __GDWrite((accumulator >> 16) & 0xff);
        __GDWrite((accumulator >> 8) & 0xff);
        __GDWrite(accumulator & 0xff);
        self += 4;
    }
}

extern "C" void fn_800D99C0(u8* p) {
    u8* e = p;
    u32 n = p[0x20];
    for (u32 i = 0; i < n; i += 2) {
        u16* t = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (e[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(e[0x10] & 7, t[0], t[2] == 1, 0, t[1], t[3] == 1, 0);
        u8* f = p + (i + 1) * 4;
        t = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (f[0x11] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(f[0x10] & 7, t[0], t[2] == 1, 0, t[1], t[3] == 1, 0);
        e += 8;
    }
}

extern "C" void fn_800D9AAC(u8* self) {
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(self + 8 + i * 2) != 0xffff) {
            loadTexNo(i, *(u16*)(self + 8 + i * 2));
        }
    }
}

extern "C" void fn_800D9B08(u8* self) {
    for (u32 i = 0; i < 3; i++) {
        GXColorS10 c = *(GXColorS10*)(self + 0xda + i * 8);
        J3DGDSetTevColorS10(GXTevRegID(i + 1), c);
    }
    for (u32 i = 0; i < 4; i++) {
        GXColor c = *(GXColor*)(self + 0xfa + i * 4);
        J3DGDSetTevKColor(GXTevKColorID(i), c);
    }
}

extern "C" void fn_800D9BA0(u8* p) {
    u8 n = p[0x58];
    for (u32 i = 0; i < n; i++) {
        J3DGDWriteBPCmd(*(u32*)(p + 0x59));
        J3DGDWriteBPCmd(*(u32*)(p + 0x5d));
        p += 8;
    }
}

extern "C" void fn_800D9CA8(void* param_1) {
    u8 count = *(u8*)((u8*)param_1 + 0x58);
    u8* p = (u8*)param_1;
    u32 combined;
    u32 i = 0;
    for (; i < count;) {
        combined = *(u32*)(p + 0x130) | ((i + 0x10) << 24);
        p += 4;
        i++;
        __GDWrite(0x61);
        __GDWriteU32(combined);
    }
}

extern "C" void fn_800D9D50(u8* p) {
    u8* e = p;
    u32 n = p[0x58];
    for (u32 i = 0; i < n; i += 2) {
        u16* t = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (e[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(e[0x18] & 7, t[0], t[2] == 1, 0, t[1], t[3] == 1, 0);
        u8* f = p + (i + 1) * 4;
        t = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (f[0x19] & 7) * 8);
        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(f[0x18] & 7, t[0], t[2] == 1, 0, t[1], t[3] == 1, 0);
        e += 8;
    }
}

extern "C" void fn_800D9E3C(void* p) {
    u8* saved;
    u8* addr;
    u32 byteCount;
    u32 i;

    byteCount = 0;
    addr = (u8*)p;
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)p + 4);
    saved = __GDCurrentDL->pDisplayListData;

    for (i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + (*(u32*)((u8*)p + 4) + byteCount);
            patchTexNo_PtrToIdx(i, *(const u16*)(addr + 8));
            byteCount += 0x14;
            if (((u8*)(*(u32*)((u8*)j3dSys.mTexture + 4)))[(*(u16*)(addr + 8) << 5) + 8] == 1) {
                byteCount += 0x23;
            }
        }
        addr += 2;
    }

    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

extern "C" void fn_800D9F10(void* p) {
    u8* saved;
    u8* addr;
    u32 byteCount;
    u32 i;

    byteCount = 0;
    addr = (u8*)p;
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)p + 4);
    saved = __GDCurrentDL->pDisplayListData;

    for (i = 0; i < 8; i++) {
        if (*(u16*)(addr + 8) != 0xffff) {
            __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + (*(u32*)((u8*)p + 4) + byteCount);
            patchTexNo_PtrToIdx(i, *(const u16*)(addr + 8));
            byteCount += 0x14;
            if (((u8*)(*(u32*)((u8*)j3dSys.mTexture + 4)))[(*(u16*)(addr + 8) << 5) + 8] == 1) {
                byteCount += 0x23;
            }
        }
        addr += 2;
    }

    DCStoreRange(saved, (u32)(__GDCurrentDL->pDisplayListData - saved));
}

extern "C" u8 isTexNoReg__FPv(void*);
extern "C" u16 getTexNoReg__FPv(void*);
#pragma opt_common_subs off
extern "C" void fn_800D9FE4(void* param_1, u32 param_2) {
    u32 i = 0;
    GDSetCurrOffset(param_2);
    u8* start = GDGetCurrPointer();
    while (1) {
        u8* cur = GDGetCurrPointer();
        if (!isTexNoReg(cur)) break;
        u16 tex = getTexNoReg(cur);
        loadTexNo(i, tex);
        i++;
    }
    DCStoreRange(start, GDGetCurrPointer() - start);
}
#pragma opt_common_subs reset
void J3DGDSetIndTexMtx(GXIndTexMtxID, f32 (*)[3], s8);
void J3DGDSetIndTexCoordScale(GXIndTexStageID, GXIndTexScale, GXIndTexScale, GXIndTexScale, GXIndTexScale);
void J3DGDSetIndTexOrder(u32, GXTexCoordID, GXTexMapID, GXTexCoordID, GXTexMapID, GXTexCoordID, GXTexMapID, GXTexCoordID, GXTexMapID);
extern "C" void fn_800DA080(u8* p) {
    u8 num = p[4];
    u8* q = p;
    for (u32 i = 0; i < num; i++) {
        J3DGDSetIndTexMtx((GXIndTexMtxID)(i + 1), (f32(*)[3])(q + 0x18), *(s8*)(q + 0x30));
        q += 0x1c;
    }
    q = p;
    for (u32 i = 0; i < num; i += 2) {
        J3DGDSetIndTexCoordScale((GXIndTexStageID)i, (GXIndTexScale)q[0x6c], (GXIndTexScale)q[0x6d], (GXIndTexScale)q[0x70], (GXIndTexScale)q[0x71]);
        q += 8;
    }
    loadTexCoordScale((GXTexCoordID)p[5], J3DSys::sTexCoordScaleTable[p[6] & 7]);
    loadTexCoordScale((GXTexCoordID)p[9], J3DSys::sTexCoordScaleTable[p[10] & 7]);
    loadTexCoordScale((GXTexCoordID)p[13], J3DSys::sTexCoordScaleTable[p[14] & 7]);
    loadTexCoordScale((GXTexCoordID)p[17], J3DSys::sTexCoordScaleTable[p[18] & 7]);
    J3DGDSetIndTexOrder(num, (GXTexCoordID)p[5], (GXTexMapID)p[6], (GXTexCoordID)p[9], (GXTexMapID)p[10], (GXTexCoordID)p[13], (GXTexMapID)p[14], (GXTexCoordID)p[17], (GXTexMapID)p[18]);
}

extern "C" void fn_800DA280(u8* this_, u32 flags) {
    if (flags & 0x08000000) {
        u8 stageNum = this_[4];
        ((J3DIndTexMtx*)(this_ + 0x18))->load(0);
        J3DGDSetIndTexCoordScale(GX_INDTEXSTAGE0, (GXIndTexScale)this_[0x6c], (GXIndTexScale)this_[0x6d], (GXIndTexScale)this_[0x70], (GXIndTexScale)this_[0x71]);

        unsigned short* entry = (unsigned short*)(&sTexCoordScaleTable__6J3DSys) + ((this_[6] & 7) * 4);
        unsigned int lzS = __cntlzw(1 - entry[2]);
        unsigned int lzT = __cntlzw(1 - entry[3]);

        J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(this_[5], entry[0], (unsigned char)(lzS >> 5), (unsigned char)0, entry[1], (unsigned char)(lzT >> 5), (unsigned char)0);

        J3DGDSetIndTexOrder(stageNum, (GXTexCoordID)this_[5], (GXTexMapID)this_[6], (GXTexCoordID)this_[9], (GXTexMapID)this_[0xa], (GXTexCoordID)this_[0xd], (GXTexMapID)this_[0xe], (GXTexCoordID)this_[0x11], (GXTexMapID)this_[0x12]);
    }
}

extern "C" void fn_800DA35C(void) {
    GDOverflowCheck(0x1e);

    __GDWrite(0x61);
    __GDWrite(0xf3);
    __GDWrite(0x3f);
    __GDWrite(0x00);
    __GDWrite(0x00);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0x00);
    __GDWrite(0xff);
    __GDWrite(0xe3);
    __GDWrite(0x61);
    __GDWrite(0x41);
    __GDWrite(0x00);
    __GDWrite(0x31);
    __GDWrite(0x00);
    __GDWrite(0x61);
    __GDWrite(0x40);
    __GDWrite(0x00);
    __GDWrite(0x00);
    __GDWrite(0x17);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0x00);
    __GDWrite(0x00);
    __GDWrite(0x40);
    __GDWrite(0x61);
    __GDWrite(0x43);
    __GDWrite(0x00);
    __GDWrite(0x00);
    __GDWrite(0x40);
}

extern "C" void fn_800DA624(void)
{
    GDOverflowCheck(0x1e);
    __GDWrite(0x61);
    __GDWrite(0xf3);
    __GDWrite(0x1e);
    __GDWrite(0xff);
    __GDWrite(0x80);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0);
    __GDWrite(0xff);
    __GDWrite(0xe3);
    __GDWrite(0x61);
    __GDWrite(0x41);
    __GDWrite(0);
    __GDWrite(0x31);
    __GDWrite(0);
    __GDWrite(0x61);
    __GDWrite(0x40);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0x17);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0x40);
    __GDWrite(0x61);
    __GDWrite(0x43);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0);
}

extern "C" void fn_800DA8F8(void) {
    GDOverflowCheck(0x1e);
    __GDWrite(0x61);
    __GDWrite(0xf3);
    __GDWrite(0x3f);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0);
    __GDWrite(0xff);
    __GDWrite(0xe3);
    __GDWrite(0x61);
    __GDWrite(0x41);
    __GDWrite(0);
    __GDWrite(0x34);
    __GDWrite(0xa1);
    __GDWrite(0x61);
    __GDWrite(0x40);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(7);
    __GDWrite(0x61);
    __GDWrite(0xfe);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0x40);
    __GDWrite(0x61);
    __GDWrite(0x43);
    __GDWrite(0);
    __GDWrite(0);
    __GDWrite(0x40);
}

// Write the fog-disabled pixel engine settings to the current display list.
extern "C" void fn_800DABCC(J3DPEBlockFogOff* block) {
    GDOverflowCheck(0x1e);
    J3DAlphaComp* alphaCompare = &block->mAlphaComp;
    u8 ref1 = alphaCompare->mRef1;
    u8 ref0 = alphaCompare->mRef0;
    J3DGDSetAlphaCompare((GXCompare)alphaCompare->getComp0(), ref0, (GXAlphaOp)alphaCompare->getOp(),
                         (GXCompare)alphaCompare->getComp1(), ref1);
    block->mBlend.load(block->mDither);
    block->mZMode.load();
    J3DGDSetZCompLoc(block->mZCompLoc);
}

extern u8 j3dZModeTable[96];
// J3DPEBlockFogOff::diffBlend(): writes only the block's blend mode and Z mode to the current display list.
extern "C" void fn_800DB068(J3DPEBlockFogOff* block) {
    GDOverflowCheck(0xf);
    block->mBlend.load(block->mDither);
    block->mZMode.load();
}

/**
 * J3DPEBlockFull::load(): writes the block's pixel engine settings (fog, alpha compare, blend, Z mode, Z compare
 * location) to the current display list, and remembers where, so that patch() can rewrite the fog later.
 */
extern "C" void fn_800DB360(J3DPEBlockFull* block) {
    block->mFogOffset = GDGetCurrOffset();
    GDOverflowCheck(0x55);
    block->mFog.load();
    J3DAlphaComp* alphaComp = &block->mAlphaComp;
    u8 ref1 = alphaComp->mRef1;
    u8 ref0 = alphaComp->mRef0;
    J3DGDSetAlphaCompare((GXCompare)alphaComp->getComp0(), ref0, (GXAlphaOp)alphaComp->getOp(), (GXCompare)alphaComp->getComp1(), ref1);
    block->mBlend.load(block->mDither);
    block->mZMode.load();
    J3DGDSetZCompLoc(block->mZCompLoc);
}

extern "C" void fn_800DB844(void* param_1) {
    __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 0x3c);
    u8* start = __GDCurrentDL->pDisplayListData;
    if (start + 0x37 > __GDCurrentDL->end) {
        GDOverflowed();
    }

    u8* dl_ptr = __GDCurrentDL->pDisplayListData;
    J3DGDSetFog((GXFogType)*(u8*)((u8*)param_1 + 0x4), *(f32*)((u8*)param_1 + 0x8), *(f32*)((u8*)param_1 + 0xc), *(f32*)((u8*)param_1 + 0x10), *(f32*)((u8*)param_1 + 0x14), *(GXColor*)((u8*)param_1 + 0x18));

    J3DGDSetFogRangeAdj(*(u8*)((u8*)param_1 + 0x5), *(u16*)((u8*)param_1 + 0x6), (GXFogAdjTable*)((u8*)param_1 + 0x1c));

    DCStoreRange(dl_ptr, __GDCurrentDL->pDisplayListData - dl_ptr);
}

extern "C" void GDOverflowed(void);
extern "C" void J3DGDSetFog__F10_GXFogTypeffff8_GXColor(u8, u32, float, float, float, float);
extern "C" void J3DGDSetFogRangeAdj__FUcUsP14_GXFogAdjTable(u8, u16, void*);
extern "C" void fn_800DB8F4(void* param_1) {
    u8* p = (u8*)param_1;
    GDOverflowCheck(0x37);
    J3DGDSetFog((GXFogType)p[4], *(f32*)(p + 8), *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14), *(GXColor*)(p + 0x18));
    J3DGDSetFogRangeAdj(p[5], *(u16*)(p + 6), (GXFogAdjTable*)(p + 0x1c));
}

// J3DPEBlockFull::diffBlend(): writes only the block's blend mode and Z mode to the current display list.
extern "C" void fn_800DB96C(J3DPEBlockFull* block) {
    GDOverflowCheck(0xf);
    block->mBlend.load(block->mDither);
    block->mZMode.load();
}

extern "C" void fn_800DBC64(void* obj, u32 flags) {
    if (flags & 0x10000000) {
        ((Vtable800D8248*)obj)->m4();
    }
    if (flags & 0x20000000) {
        ((Vtable800D8248*)obj)->m5();
    }
}

extern "C" void fn_800DBCCC(u8* self, Unk800DBCCCSrc* src) {
    *(u8*)(self + 0xc) = src->getColorChanNum();
    u8* dst = self;
    for (u32 i = 0; i < 2; i++) {
        u8* c = src->getMatColor(i);
        dst[4] = c[0];
        dst[5] = c[1];
        dst[6] = c[2];
        dst[7] = c[3];
        dst += 4;
    }
    u32 i;
    for (i = 0, dst = self; i < 4; i++) {
        *(u16*)(dst + 0xe) = *src->getColorChan(i);
        dst += 2;
    }
}

extern "C" void fn_800DBDB0(u8* self, Unk800DBCCCSrc* src) {
    u32 i;
    *(u8*)(self + 0xc) = src->getColorChanNum();
    u8* dst = self;
    for (i = 0; i < 2; i++) {
        u8* c = src->getMatColor(i);
        dst[4] = c[0];
        dst[5] = c[1];
        dst[6] = c[2];
        dst[7] = c[3];
        dst += 4;
    }
    for (i = 0, dst = self; i < 4; i++) {
        *(u16*)(dst + 0xe) = *src->getColorChan(i);
        dst += 2;
    }
    for (i = 0, dst = self; i < 2; i++) {
        if (src->m15(i) != 0) {
            u8* c = src->m15(i);
            dst[0x20] = c[0];
            dst[0x21] = c[1];
            dst[0x22] = c[2];
            dst[0x23] = c[3];
        }
        dst += 4;
    }
}

extern "C" void fn_800DBF04(u8* param_1, Unk800DBF04Obj* param_2) {
    param_1[0x14] = param_2->m20();

    u32 i;
    u8* out;
    out = param_1;
    for (i = 0; i < 2; i++) {
        u8* src = param_2->m14(i);
        out[4] = src[0];
        out[5] = src[1];
        out[6] = src[2];
        out[7] = src[3];
        out += 4;
    }

    i = 0;
    out = param_1;
    for (; i < 4; i++) {
        u16* src = param_2->m23(i);
        *(u16*)(out + 0x16) = *src;
        out += 2;
    }

    i = 0;
    out = param_1;
    for (; i < 2; i++) {
        if (param_2->m17(i) != 0) {
            u8* src = param_2->m17(i);
            out[0xc] = src[0];
            out[0xd] = src[1];
            out[0xe] = src[2];
            out[0xf] = src[3];
        }
        out += 4;
    }
}

extern "C" void fn_800DC058(u8* self, Unk800DC058Vt* src) {
    *(u32*)(self + 4) = src->m14();
    u8* dst = self;
    for (u32 i = 0; i < 8; i++) {
        *(u32*)(dst + 8) = *src->m16(i);
        dst += 6;
    }
    u32 i;
    for (i = 0, dst = self; i < 8; i++) {
        if (src->m18(i) != 0 && *(void**)(dst + 0x38) != 0) {
            memcpy(*(void**)(dst + 0x38), src->m18(i), 0x94);
            DCStoreRange(*(void**)(dst + 0x38), 0x94);
        }
        dst += 4;
    }
}

extern "C" void fn_800DC164(u8* this_, Unk800DC290Src* src)
{
    *(u32*)(this_ + 4) = src->m16();
    u8* q = this_;
    for (u32 i = 0; i < 4; i++) {
        *(u32*)(q + 8) = *src->m18(i);
        q += 6;
    }
    for (u32 i = 0; i < 4; i++) {
        if (src->m20(i) != nullptr && *(void**)(this_ + 0x38 + i * 4) != nullptr) {
            memcpy(*(void**)(this_ + 0x38 + i * 4), src->m20(i), 0x94);
            DCStoreRange(*(void**)(this_ + 0x38 + i * 4), 0x94);
        }
    }
    *(J3DNBTScaleInfo*)(this_ + 0x5c) = *src->m23();
}

extern "C" void fn_800DC290(u8* p, Unk800DC290Src* src) {
    *(u32*)(p + 4) = src->m16();
    u8* q = p;
    for (u32 i = 0; i < 8; i++) {
        *(u32*)(q + 8) = *src->m18(i);
        q += 6;
    }
    for (u32 i = 0; i < 8; i++) {
        if (src->m20(i) != nullptr && *(void**)(p + 0x38 + i * 4) != nullptr) {
            memcpy(*(void**)(p + 0x38 + i * 4), src->m20(i), 0x94);
            DCStoreRange(*(void**)(p + 0x38 + i * 4), 0x94);
        }
    }
    *(J3DNBTScaleInfo*)(p + 0x5c) = *src->m23();
}

extern "C" void fn_800DC3BC(u8* p, Unk800DC3BCSrc* src) {
    u32 i;
    u8* q;
    s16* s;

    *(u8*)(p + 0xd0) = src->m38();

    q = p;
    for (i = 0; i < 8; i++) {
        *(s16*)(q + 8) = src->m20(i);
        q += 2;
    }

    for (i = 0, q = p; i < 4; i++) {
        s = src->m26(i);
        *(s16*)(q + 0x98) = s[0];
        *(s16*)(q + 0x9a) = s[1];
        *(s16*)(q + 0x9c) = s[2];
        *(s16*)(q + 0x9e) = s[3];
        q += 8;
    }

    for (i = 0, q = p; i < 4; i++) {
        u8* b = src->m29(i);
        *(u8*)(q + 0xb8) = b[0];
        *(u8*)(q + 0xb9) = b[1];
        *(u8*)(q + 0xba) = b[2];
        *(u8*)(q + 0xbb) = b[3];
        q += 4;
    }

    {
        u8* w;
        u32 j;
        q = p;
        w = p;
        for (j = 0; j < 8; j++) {
            u8* b = src->m41(j);
            *(u8*)(q + 0x39) = b[1];
            *(u8*)(q + 0x3a) = b[2];
            *(u8*)(q + 0x3b) = b[3];
            *(u8*)(q + 0x3d) = b[5];
            *(u8*)(q + 0x3e) = b[6];
            *(u8*)(q + 0x3f) = b[7];
            *(u32*)(w + 0x78) = *src->m49(j);
            q += 8;
            w += 4;
        }
    }
}

extern "C" void fn_800DC574(u8* param_1, Unk800DC574Src* param_2) {
    *(u16*)(param_1 + 8) = param_2->m18(0);
    *(u32*)(param_1 + 0xa) = *param_2->m21(0);
    u8* p = param_2->m39(0);
    param_1[0xf] = p[1];
    param_1[0x10] = p[2];
    param_1[0x11] = p[3];
    param_1[0x13] = p[5];
    param_1[0x14] = p[6];
    param_1[0x15] = p[7];
    *(u32*)(param_1 + 0x18) = *param_2->m47(0);
}

extern "C" void reset__12J3DTevBlock2FP11J3DTevBlock(u8* p, Unk800DC64CSrc* src) {
    p[0x34] = src->m38();
    *(s16*)(p + 8) = src->m20(0);
    *(s16*)(p + 10) = src->m20(1);
    u8* s = src->m41(0);
    p[0x36] = s[1];
    p[0x37] = s[2];
    p[0x38] = s[3];
    p[0x3a] = s[5];
    p[0x3b] = s[6];
    p[0x3c] = s[7];
    s = src->m41(1);
    p[0x3e] = s[1];
    p[0x3f] = s[2];
    p[0x40] = s[3];
    p[0x42] = s[5];
    p[0x43] = s[6];
    p[0x44] = s[7];
    *(u32*)(p + 0x60) = *src->m49(0);
    *(u32*)(p + 0x64) = *src->m49(1);
    *(u32*)(p + 0xc) = *src->m23(0);
    *(u32*)(p + 0x10) = *src->m23(1);
    p[0x55] = src->m32(0);
    p[0x56] = src->m32(1);
    p[0x57] = src->m35(0);
    p[0x58] = src->m35(1);
    u8* q = p;
    for (u32 i = 0; i < 4; i++) {
        s16* d = src->m26(i);
        *(s16*)(q + 0x14) = d[0];
        *(s16*)(q + 0x16) = d[1];
        *(s16*)(q + 0x18) = d[2];
        *(s16*)(q + 0x1a) = d[3];
        q += 8;
    }
    u32 i = 0;
    q = p;
    for (; i < 4; i++) {
        u8* d = src->m29(i);
        q[0x45] = d[0];
        q[0x46] = d[1];
        q[0x47] = d[2];
        q[0x48] = d[3];
        q += 4;
    }
    for (u32 i = 0; i < 4; i++) {
        p[0x59 + i] = *src->m46(i);
    }
}

// Copy the source TEV configuration while preserving the destination's stage register addresses.
extern "C" void fn_800DC934(J3DTevBlock4* block, J3DTevBlock* source) {
    block->mStageNum = source->getTevStageNum();
    block->mTexIndices[0] = source->getTexNo(0);
    block->mTexIndices[1] = source->getTexNo(1);
    block->mTexIndices[2] = source->getTexNo(2);
    block->mTexIndices[3] = source->getTexNo(3);
    J3DTevStage* stage = source->getTevStage(0);
    block->mStages[0].mTevColorOp = stage->mTevColorOp;
    block->mStages[0].mTevColorAB = stage->mTevColorAB;
    block->mStages[0].mTevColorCD = stage->mTevColorCD;
    block->mStages[0].mTevAlphaOp = stage->mTevAlphaOp;
    block->mStages[0].mTevAlphaAB = stage->mTevAlphaAB;
    block->mStages[0].mTevSwapModeInfo = stage->mTevSwapModeInfo;
    stage = source->getTevStage(1);
    block->mStages[1].mTevColorOp = stage->mTevColorOp;
    block->mStages[1].mTevColorAB = stage->mTevColorAB;
    block->mStages[1].mTevColorCD = stage->mTevColorCD;
    block->mStages[1].mTevAlphaOp = stage->mTevAlphaOp;
    block->mStages[1].mTevAlphaAB = stage->mTevAlphaAB;
    block->mStages[1].mTevSwapModeInfo = stage->mTevSwapModeInfo;
    stage = source->getTevStage(2);
    block->mStages[2].mTevColorOp = stage->mTevColorOp;
    block->mStages[2].mTevColorAB = stage->mTevColorAB;
    block->mStages[2].mTevColorCD = stage->mTevColorCD;
    block->mStages[2].mTevAlphaOp = stage->mTevAlphaOp;
    block->mStages[2].mTevAlphaAB = stage->mTevAlphaAB;
    block->mStages[2].mTevSwapModeInfo = stage->mTevSwapModeInfo;
    stage = source->getTevStage(3);
    block->mStages[3].mTevColorOp = stage->mTevColorOp;
    block->mStages[3].mTevColorAB = stage->mTevColorAB;
    block->mStages[3].mTevColorCD = stage->mTevColorCD;
    block->mStages[3].mTevAlphaOp = stage->mTevAlphaOp;
    block->mStages[3].mTevAlphaAB = stage->mTevAlphaAB;
    block->mStages[3].mTevSwapModeInfo = stage->mTevSwapModeInfo;
    *(u32*)&block->mIndStages[0] = *(u32*)source->getIndTevStage(0);
    *(u32*)&block->mIndStages[1] = *(u32*)source->getIndTevStage(1);
    *(u32*)&block->mIndStages[2] = *(u32*)source->getIndTevStage(2);
    *(u32*)&block->mIndStages[3] = *(u32*)source->getIndTevStage(3);
    *(u32*)&block->mOrders[0] = *(u32*)source->getTevOrder(0);
    *(u32*)&block->mOrders[1] = *(u32*)source->getTevOrder(1);
    *(u32*)&block->mOrders[2] = *(u32*)source->getTevOrder(2);
    *(u32*)&block->mOrders[3] = *(u32*)source->getTevOrder(3);
    block->mKColorSels[0] = source->getTevKColorSel(0);
    block->mKColorSels[1] = source->getTevKColorSel(1);
    block->mKColorSels[2] = source->getTevKColorSel(2);
    block->mKColorSels[3] = source->getTevKColorSel(3);
    block->mKAlphaSels[0] = source->getTevKAlphaSel(0);
    block->mKAlphaSels[1] = source->getTevKAlphaSel(1);
    block->mKAlphaSels[2] = source->getTevKAlphaSel(2);
    block->mKAlphaSels[3] = source->getTevKAlphaSel(3);
    u8* entry = (u8*)block;
    for (u32 index = 0; index < 4; index++) {
        s16* sourceColor = (s16*)source->getTevColor(index);
        *(s16*)(entry + 0x42) = sourceColor[0];
        *(s16*)(entry + 0x44) = sourceColor[1];
        *(s16*)(entry + 0x46) = sourceColor[2];
        *(s16*)(entry + 0x48) = sourceColor[3];
        entry += 8;
    }
    u32 index;
    for (index = 0, entry = (u8*)block; index < 4; index++) {
        u8* sourceColor = (u8*)source->getTevKColor(index);
        entry[0x62] = sourceColor[0];
        entry[0x63] = sourceColor[1];
        entry[0x64] = sourceColor[2];
        entry[0x65] = sourceColor[3];
        entry += 4;
    }
    for (u32 index = 0; index < 4; index++) {
        *(u8*)&block->mSwapModeTables[index] = *(u8*)source->getTevSwapModeTable(index);
    }
}

struct TevBlock800DCDD4 {
    struct TevStage { u8 b[8]; };
    struct TevColor { s16 r, g, b, a; };
    struct KColor { u8 r, g, b, a; };

    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ u16 texNo[8];
    /* 0x018 */ u32 tevOrder[16];
    /* 0x058 */ u8 tevStageNum;
    /* 0x059 */ TevStage tevStage[16];
    /* 0x0D9 */ u8 padD9;
    /* 0x0DA */ TevColor tevColor[4];
    /* 0x0FA */ KColor tevKColor[4];
    /* 0x10A */ u8 kColorSel[16];
    /* 0x11A */ u8 kAlphaSel[16];
    /* 0x12A */ u8 swapTable[4];
    /* 0x12E */ u8 pad12E[2];
    /* 0x130 */ u32 indTevStage[16];
};

extern "C" void fn_800DCDD4(TevBlock800DCDD4* block, Unk800DCDD4Src* src) {
    block->tevStageNum = src->m38();
    for (u32 i = 0; i < 8; i++) {
        block->texNo[i] = src->m20(i);
    }
    for (u32 i = 0; i < 16; i++) {
        block->tevOrder[i] = *src->m23(i);
    }
    for (u32 i = 0; i < 16; i++) {
        u8* s = src->m41(i);
        block->tevStage[i].b[1] = s[1];
        block->tevStage[i].b[2] = s[2];
        block->tevStage[i].b[3] = s[3];
        block->tevStage[i].b[5] = s[5];
        block->tevStage[i].b[6] = s[6];
        block->tevStage[i].b[7] = s[7];
        block->indTevStage[i] = *src->m49(i);
    }
    for (u32 i = 0; i < 4; i++) {
        s16* s = src->m26(i);
        block->tevColor[i].r = s[0];
        block->tevColor[i].g = s[1];
        block->tevColor[i].b = s[2];
        block->tevColor[i].a = s[3];
    }
    for (u32 i = 0; i < 4; i++) {
        u8* s = src->m29(i);
        block->tevKColor[i].r = s[0];
        block->tevKColor[i].g = s[1];
        block->tevKColor[i].b = s[2];
        block->tevKColor[i].a = s[3];
    }
    for (u32 i = 0; i < 16; i++) {
        block->kColorSel[i] = src->m32(i);
    }
    for (u32 i = 0; i < 16; i++) {
        block->kAlphaSel[i] = src->m35(i);
    }
    for (u32 i = 0; i < 4; i++) {
        block->swapTable[i] = *src->m46(i);
    }
}

extern "C" void fn_800DD040(u8* this_, J3DIndBlock* src) {
    this_[4] = src->getIndTexStageNum();
    u8* dst = this_;
    for (u32 i = 0; i < 4; i++) {
        *(u32*)(dst + 5) = *(u32*)src->getIndTexOrder(i);
        dst += 4;
    }
    for (u32 i = 0; i < 3; i++) {
        *(J3DIndTexMtxInfo*)(this_ + 0x18 + i * 0x1c) = *src->getIndTexMtx(i);
    }
    for (u32 i = 0; i < 4; i++) {
        *(u32*)(this_ + 0x6c + i * 4) = *(u32*)src->getIndTexCoordScale(i);
    }
}

extern "C" void fn_800DD148(u8* this_, Unk800DD148Obj* obj) {
    switch (obj->m7()) {
    case 0x5045464c:
    case 0x50454647: {
        u8* p = obj->m13();
        *(u16*)(this_ + 0x4) = *(u16*)p;
        this_[0x6] = p[2];
        this_[0x7] = p[3];
        *(u32*)(this_ + 0x8) = *obj->m16();
        *(u16*)(this_ + 0xc) = *obj->m19();
        this_[0xe] = obj->m22();
        break;
    }
    }
}

extern "C" void fn_800DD230(J3DPEBlockFull* this_, J3DPEBlock* src) {
    if (src->getFog() != nullptr) {
        this_->mFog = *src->getFog();
    }
    switch (src->getType()) {
    case 0x5045464c:
    case 0x50454647:
        this_->mAlphaComp = *src->getAlphaComp();
        this_->mBlend = *src->getBlend();
        this_->mZMode = *src->getZMode();
        this_->mZCompLoc = src->getZCompLoc();
        break;
    }
}

extern "C" void fn_800DD354(u8* this_, const Mtx mtx) {
    u8* tex = this_;
    u8* stage = this_;
    Mtx m;
    int i;
    for (i = 0; i < 8; i++) {
        if (*(void**)(tex + 0x38) != NULL) {
            u32 type = *((u8*)*(void**)(tex + 0x38) + 1) & 0x3f;
            *(u16*)(stage + 0xc) = stage[0xa];
            switch (type) {
            case 1:
            case 6:
            case 7:
                if ((j3dSys.mFlags & 8) == 0) {
                    PSMTXConcat(j3dSys.mViewMtx, mtx, m);
                } else {
                    PSMTXCopy(j3dSys.mViewMtx, m);
                }
                m[0][3] = 0.0f;
                m[1][3] = 0.0f;
                m[2][3] = 0.0f;
                (*(J3DTexMtx**)(tex + 0x38))->calc(m);
                break;
            case 2:
            case 8:
                if ((j3dSys.mFlags & 4) == 0) {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(mtx);
                } else {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                }
                break;
            case 3:
            case 9:
                if ((j3dSys.mFlags & 4) == 0) {
                    PSMTXConcat(j3dSys.mViewMtx, mtx, m);
                    (*(J3DTexMtx**)(tex + 0x38))->calc(m);
                } else {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(j3dSys.mViewMtx);
                }
                break;
            case 5:
            case 10:
            case 11:
                if ((j3dSys.mFlags & 8) == 0) {
                    PSMTXCopy(mtx, m);
                    m[0][3] = 0.0f;
                    m[1][3] = 0.0f;
                    m[2][3] = 0.0f;
                    (*(J3DTexMtx**)(tex + 0x38))->calc(m);
                } else {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                }
                break;
            case 0:
            case 4:
            default:
                (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                break;
            }
        }
        tex += 4;
        stage += 6;
    }
}

extern "C" void fn_800DD504(u8* this_, const Mtx mtx) {
    u8* tex = this_;
    u8* stage = this_;
    int i;
    for (i = 0; i < 8; i++) {
        if (*(void**)(tex + 0x38) != NULL) {
            u32 type = *((u8*)*(void**)(tex + 0x38) + 1) & 0x3f;
            *(u16*)(stage + 0xc) = stage[0xa];
            switch (type) {
            case 1:
            case 6:
            case 7:
                (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                break;
            case 2:
            case 8:
                if ((j3dSys.mFlags & 4) == 0) {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(mtx);
                } else {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                }
                break;
            case 3:
            case 9:
                (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                break;
            case 5:
            case 10:
            case 11:
                if ((j3dSys.mFlags & 8) == 0) {
                    Mtx m;
                    PSMTXCopy(mtx, m);
                    m[0][3] = 0.0f;
                    m[1][3] = 0.0f;
                    m[2][3] = 0.0f;
                    (*(J3DTexMtx**)(tex + 0x38))->calc(m);
                } else {
                    (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                }
                break;
            default:
                (*(J3DTexMtx**)(tex + 0x38))->calc(j3dDefaultMtx);
                break;
            }
        }
        tex += 4;
        stage += 6;
    }
}

extern "C" void calcPostTexMtx__9J3DTexMtxFPA4_Cf(void*, const Mtx);
extern "C" void fn_800DD644(u8* this_) {
    u8* tex = this_;
    u8* stage = this_;
    int i;
    for (i = 0; i < 8; i++) {
        if (*(void**)(tex + 0x38) != NULL) {
            u8 type = *((u8*)*(void**)(tex + 0x38) + 1) & 0x3f;
            *(u16*)(stage + 0xc) = stage[0xa];
            switch (type) {
            case 1:
            case 6:
            case 7:
                *(u16*)(stage + 0xc) = 0x1e;
                calcPostTexMtx__9J3DTexMtxFPA4_Cf(*(void**)(tex + 0x38), j3dDefaultMtx);
                break;
            case 2:
            case 8: {
                Mtx m;
                PSMTXInverse(j3dSys.mViewMtx, m);
                *(u16*)(stage + 0xc) = 0;
                calcPostTexMtx__9J3DTexMtxFPA4_Cf(*(void**)(tex + 0x38), m);
                break;
            }
            case 3:
            case 9:
                *(u16*)(stage + 0xc) = 0;
                calcPostTexMtx__9J3DTexMtxFPA4_Cf(*(void**)(tex + 0x38), j3dDefaultMtx);
                break;
            case 5:
            case 10:
            case 11: {
                Mtx m;
                PSMTXInverse(j3dSys.mViewMtx, m);
                m[0][3] = 0.0f;
                m[1][3] = 0.0f;
                m[2][3] = 0.0f;
                *(u16*)(stage + 0xc) = 0x1e;
                calcPostTexMtx__9J3DTexMtxFPA4_Cf(*(void**)(tex + 0x38), m);
                break;
            }
            default:
                *(u16*)(stage + 0xc) = 0x3c;
                calcPostTexMtx__9J3DTexMtxFPA4_Cf(*(void**)(tex + 0x38), j3dDefaultMtx);
                break;
            }
        }
        tex += 4;
        stage += 6;
    }
}

extern "C" void fn_800DD784(u8* this_) {
    u8* q = this_;
    u8* p = this_;
    for (s32 i = 0; i < 8; i++) {
        if (*(J3DTexMtx**)(q + 0x38) != nullptr) {
            u32 type = (*(J3DTexMtx**)(q + 0x38))->getTexMtxInfo().mInfo & 0x3f;
            *(u16*)(p + 0xc) = p[0xa];
            switch (type) {
            case 1:
            case 6:
            case 7:
                *(u16*)(p + 0xc) = 0x1e;
                (*(J3DTexMtx**)(q + 0x38))->calcPostTexMtx(j3dDefaultMtx);
                break;
            case 2:
            case 8:
                *(u16*)(p + 0xc) = 0;
                (*(J3DTexMtx**)(q + 0x38))->calcPostTexMtx(j3dDefaultMtx);
                break;
            case 3:
            case 9:
                *(u16*)(p + 0xc) = 0;
                (*(J3DTexMtx**)(q + 0x38))->calcPostTexMtx(j3dDefaultMtx);
                break;
            case 0:
            case 4:
            case 5:
            case 10:
            case 11:
                *(u16*)(p + 0xc) = 0x1e;
                (*(J3DTexMtx**)(q + 0x38))->calcPostTexMtx(j3dDefaultMtx);
                break;
            default:
                *(u16*)(p + 0xc) = 0x3c;
                (*(J3DTexMtx**)(q + 0x38))->calcPostTexMtx(j3dDefaultMtx);
                break;
            }
        }
        q += 4;
        p += 6;
    }
}

extern "C" u32 fn_800DD89C() {
    return 'PEFL';
}

extern "C" void fn_800DD8A8(u8* self, const J3DFogInfo* other) {
    *(J3DFogInfo*)(self + 4) = *other;
}

extern "C" void fn_800DD8CC(u8* self, const J3DFogInfo* other) {
    *(J3DFogInfo*)(self + 4) = *other;
}

extern "C" int fn_800DD8F0(int param_1) {
    return param_1 + 4;
}

extern "C" void fn_800DD8F8(u8* self, const u8* other) {
    *(u16*)(self + 0x30) = *(const u16*)other;
    self[0x32] = other[2];
    self[0x33] = other[3];
}

extern "C" void fn_800DD914(u8* self, const u8* other) {
    *(u16*)(self + 0x30) = *(const u16*)other;
    self[0x32] = other[2];
    self[0x33] = other[3];
}

extern "C" void* fn_800DD930(u8* this_) {
    return this_ + 0x30;
}

extern "C" void fn_800DD938(u8* this_, const u32* src) {
    *(u32*)(this_ + 0x34) = *src;
}

extern "C" void fn_800DD944(u8* this_, const u32* src) {
    *(u32*)(this_ + 0x34) = *src;
}

extern "C" u32* fn_800DD950(u8* this_) {
    return (u32*)(this_ + 0x34);
}

extern "C" void fn_800DD958(u8* this_, const u16* src) {
    *(u16*)(this_ + 0x38) = *src;
}

extern "C" void fn_800DD964(u8* this_, const u16* src) {
    *(u16*)(this_ + 0x38) = *src;
}

extern "C" u8* fn_800DD970(u8* self) {
    return self + 0x38;
}

extern "C" void fn_800DD978(int param_1, u8 param_2) {
    *(u8*)(param_1 + 0x3a) = param_2;
}

extern "C" void fn_800DD980(int param_1, u8* param_2) {
    *(u8*)(param_1 + 0x3a) = *param_2;
}

extern "C" u8 fn_800DD98C(u8* param_1) {
    return *(u8*)(param_1 + 0x3a);
}

extern "C" void fn_800DD994(u8* param_1, u8 param_2) {
    *(u8*)(param_1 + 0x3b) = param_2;
}

extern "C" void fn_800DD99C(u8* param_1, u8* param_2) {
    *(u8*)(param_1 + 0x3b) = *param_2;
}

extern "C" u8 fn_800DD9A8(u8* p) { return p[0x3b]; }

extern "C" u32 fn_800DD9B0(u8* p) { return *(u32*)(p + 0x3c); }

extern "C" void fn_800DD9B8(u8* p, u32 v) { *(u32*)(p + 0x3c) = v; }

extern "C" void* fn_800DD9C0(void* param_1, short param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = &__vt__14J3DPEBlockFull;
        if (param_1 != nullptr) {
            *(void**)param_1 = &__vt__10J3DPEBlock;
        }
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800DDA1C(void* obj, u32 flags) {
    if (flags & 0x20000000) {
        ((Vtable800D8248*)obj)->m5();
    }
}

extern "C" u32 fn_800DDA50(void) {
    return 0x50454647;
}

#if !defined(VERSION_G4SJ01)
extern "C" void fn_800DDA5C(u8* self, const u8* other) {
    *(u16*)(self + 0x4) = *(const u16*)other;
    self[0x6] = other[2];
    self[0x7] = other[3];
}

extern "C" void fn_800DDA78(u8* self, const u8* other) {
    *(u16*)(self + 0x4) = *(const u16*)other;
    self[0x6] = other[2];
    self[0x7] = other[3];
}
#else
extern "C" void fn_800DDA5C(u8* this_, u8* src) {
    u16 w = *(u16*)src;
    *(u16*)(this_ + 0x4) = w;
    u8 b2 = src[2];
    *(u8*)(this_ + 0x6) = b2;
    *(u8*)(this_ + 0x7) = src[3];
}
#endif

extern "C" void* fn_800DDA94(u8* this_) {
    return this_ + 4;
}

extern "C" void fn_800DDA9C(void* dst, const void* src) {
    *(u32*)((u8*)dst + 8) = *(const u32*)src;
}

extern "C" void fn_800DDAA8(void* dst, const void* src) {
    *(u32*)((u8*)dst + 8) = *(const u32*)src;
}

extern "C" u32* fn_800DDAB4(u8* this_) {
    return (u32*)(this_ + 8);
}

extern "C" void fn_800DDABC(u8* this_, const u16* src) {
    *(u16*)(this_ + 0xc) = *src;
}

extern "C" void fn_800DDAC8(u8* this_, const u16* src) {
    *(u16*)(this_ + 0xc) = *src;
}

extern "C" Vec* fn_800DDAD4(Actor* a);
extern "C" Vec* fn_800DDAD4(Actor* a) { return (Vec*)((u8*)a + 0xC); }

extern "C" void fn_800DDADC(u8* this_, u8 val) {
    this_[0xe] = val;
}

extern "C" void fn_800DDAE4(u8* this_, u8* src) {
    *(u8*)(this_ + 0xe) = *src;
}

extern "C" u8 fn_800DDAF0(u8* self) {
    return *(u8*)(self + 0xe);
}

extern "C" void fn_800DDAF8(u8* self, u8 val) {
    *(u8*)(self + 0xf) = val;
}

extern "C" void fn_800DDB00(int param_1, u8* param_2)
{
  *(u8*)(param_1 + 0xf) = *param_2;
}

extern "C" u8 fn_800DDB0C(int param_1)
{
  return *(u8*)(param_1 + 0xf);
}

extern "C" void* fn_800DDB14(void* param_1, short param_2)
{
  if (param_1 != nullptr) {
    *(void**)param_1 = &__vt__16J3DPEBlockFogOff;
    if (param_1 != nullptr) {
      *(void**)param_1 = &__vt__10J3DPEBlock;
    }
    if (0 < param_2) {
      __dl__FPv(param_1);
    }
  }
  return param_1;
}

extern "C" bool isTexNoReg(void*);
extern "C" u16 getTexNoReg(void*);
extern "C" void loadTexNo(u32, const u16&);
extern "C" void DCStoreRange(void* addr, u32 nBytes);
extern "C" void fn_800DDB70(void* param_1)
{
  u32 i = 0;
  __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
  void* pStart = GDGetCurrPointer();
  for (;;) {
    void* pCurr = GDGetCurrPointer();
    if (!isTexNoReg(pCurr)) break;
    u16 texNo = getTexNoReg(pCurr);
    loadTexNo(i, texNo);
    i++;
  }
  DCStoreRange(pStart, (u8*)__GDCurrentDL->pDisplayListData - (u8*)pStart);
}

extern "C" u32 fn_800DDC10() {
    return 'TV16';
}

extern "C" void fn_800DDC1C(u16* this_, s32 idx, u16 val) {
    this_[idx + 4] = val;
}

extern "C" void fn_800DDC2C(u16* this_, s32 idx, u16* src) {
    this_[idx + 4] = *src;
}

extern "C" u16 fn_800DDC40(u16* this_, s32 idx) {
    return this_[idx + 4];
}

extern "C" void fn_800DDC50(u8* this_, s32 idx, u32* src) {
    *(u32*)(this_ + 0x18 + idx * 4) = *src;
}

extern "C" void fn_800DDC64(u8* this_, s32 idx, u32* src) {
    *(u32*)(this_ + 0x18 + idx * 4) = *src;
}

extern "C" u32* fn_800DDC78(u8* this_, s32 idx) {
    return (u32*)(this_ + 0x18 + idx * 4);
}

extern "C" void fn_800DDC8C(Unk800DDC8C* this_, s32 idx, const s16* src) {
    this_->a[idx][0] = src[0];
    this_->a[idx][1] = src[1];
    this_->a[idx][2] = src[2];
    this_->a[idx][3] = src[3];
}

extern "C" void fn_800DDCB8(Unk800DDC8C* this_, s32 idx, const s16* src) {
    this_->a[idx][0] = src[0];
    this_->a[idx][1] = src[1];
    this_->a[idx][2] = src[2];
    this_->a[idx][3] = src[3];
}

extern "C" void* fn_800DDCE4(u8* this_, s32 idx) {
    return this_ + 0xda + idx * 8;
}

extern "C" void fn_800DDCF8(Unk800DDC8C* this_, s32 idx, const u8* src) {
    this_->b[idx][0] = src[0];
    this_->b[idx][1] = src[1];
    this_->b[idx][2] = src[2];
    this_->b[idx][3] = src[3];
}

extern "C" void fn_800DDD24(Unk800DDC8C* this_, s32 idx, const u8* src) {
    this_->b[idx][0] = src[0];
    this_->b[idx][1] = src[1];
    this_->b[idx][2] = src[2];
    this_->b[idx][3] = src[3];
}

extern "C" u8* fn_800DDD50(Unk800DDC8C* this_, s32 idx) {
    return this_->b[idx];
}

#if !defined(VERSION_G4SJ01)
extern "C" void fn_800DDD64(u8* p, s32 idx, u8 value) {
    p[idx + 0x10a] = value;
}
#else
extern "C" void fn_800DDD64(int param_1, int param_2, u8 param_3) {
    *(u8*)(param_1 + param_2 + 0x10a) = param_3;
}
#endif

extern "C" void fn_800DDD70(u8* param_1, int param_2, u8* param_3) {
    u8 v = *param_3;
    (param_1 + param_2)[0x10a] = v;
}

extern "C" u8 fn_800DDD80(int param_1, int param_2) {
    param_1 += param_2;
    return *(u8 *)(param_1 + 0x10a);
}

extern "C" void fn_800DDD8C(int param_1, int param_2, u8 param_3) {
    param_1 += param_2;
    *(u8 *)(param_1 + 0x11a) = param_3;
}

extern "C" void fn_800DDD98(int param_1, int param_2, u8 *param_3) {
    u8 v0 = param_3[0];
    param_1 += param_2;
    *(u8 *)(param_1 + 0x11a) = v0;
}

extern "C" u8 fn_800DDDA8(int param_1, int param_2) {
    param_1 += param_2;
    return *(u8 *)(param_1 + 0x11a);
}

extern "C" void fn_800DDDB4(int param_1, u8 param_2) {
    *(u8 *)(param_1 + 0x58) = param_2;
}

extern "C" void fn_800DDDBC(int param_1, u8 *param_2) {
    *(u8 *)(param_1 + 0x58) = *param_2;
}

extern "C" unsigned char fn_800DDDC8(int param_1) {
    return *(unsigned char *)(param_1 + 0x58);
}

extern "C" void fn_800DDDD0(u8* this_, s32 idx, const u8* src) {
    this_[idx * 8 + 0x5a] = src[1];
    this_[idx * 8 + 0x5b] = src[2];
    this_[idx * 8 + 0x5c] = src[3];
    this_[idx * 8 + 0x5e] = src[5];
    this_[idx * 8 + 0x5f] = src[6];
    this_[idx * 8 + 0x60] = src[7];
}

extern "C" void fn_800DDE0C(u8* this_, s32 idx, const u8* src) {
    this_[idx * 8 + 0x5a] = src[1];
    this_[idx * 8 + 0x5b] = src[2];
    this_[idx * 8 + 0x5c] = src[3];
    this_[idx * 8 + 0x5e] = src[5];
    this_[idx * 8 + 0x5f] = src[6];
    this_[idx * 8 + 0x60] = src[7];
}

extern "C" int fn_800DDE48(int param_1, int param_2) {
    return param_1 + param_2 * 8 + 0x59;
}

extern "C" void fn_800DDE5C(Unk800DDE5C* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DDE94(Unk800DDE5C* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DDECC(u8* this_, s32 idx, u8* src) {
    this_[idx + 0x12a] = *src;
}

extern "C" void fn_800DDEDC(u8* this_, s32 idx, u8* src) {
    this_[idx + 0x12a] = *src;
}

extern "C" u8* fn_800DDEEC(u8* this_, s32 idx) {
    return this_ + 0x12a + idx;
}

extern "C" void fn_800DDEFC(u32* this_, s32 idx, u32* src) {
    this_[idx + 0x4c] = *src;
}

extern "C" void fn_800DDF10(u32* this_, s32 idx, u32* src) {
    this_[idx + 0x4c] = *src;
}

extern "C" u32* fn_800DDF24(u8* this_, s32 idx) {
    return (u32*)(this_ + 0x130 + idx * 4);
}

extern "C" u32 fn_800DDF38(int param_1) {
    return *(u32*)(param_1 + 4);
}

extern "C" u32 fn_800DDF40(int param_1) {
    return *(u32*)(param_1 + 0x170);
}

extern "C" void fn_800DDF48(Actor* a, u32 v);
extern "C" void fn_800DDF48(Actor* a, u32 v) { *(u32*)((u8*)a + 0x170) = v; }

extern "C" void** fn_800DDF50(void** param_1, short param_2) {
    if (param_1 != NULL) {
        *param_1 = __vt__13J3DTevBlock16;
        if (param_1 != NULL) {
            *param_1 = __vt__11J3DTevBlock;
        }
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800DDFAC(void) {
}

extern "C" void fn_800DDFB0(void* param_1)
{
  u32 i = 0;
  __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
  void* pStart = GDGetCurrPointer();
  for (;;) {
    void* pCurr = GDGetCurrPointer();
    if (!isTexNoReg(pCurr)) break;
    u16 texNo = getTexNoReg(pCurr);
    loadTexNo(i, texNo);
    i++;
  }
  DCStoreRange(pStart, (u8*)__GDCurrentDL->pDisplayListData - (u8*)pStart);
}

extern "C" u32 fn_800DE050(void) {
    return 'TVB4';
}

extern "C" void fn_800DE05C(u16* this_, s32 idx, u16 val) {
    this_[idx + 4] = val;
}

extern "C" void fn_800DE06C(u16* this_, s32 idx, u16* src) {
    this_[idx + 4] = *src;
}

extern "C" u16 fn_800DE080(u16* this_, s32 idx) {
    return this_[idx + 4];
}

extern "C" void fn_800DE090(u8* this_, u32 idx, const u32* src) {
    *(u32*)(this_ + idx * 4 + 0x10) = *src;
}

extern "C" void fn_800DE0A4(u8* this_, u32 idx, const u32* src) {
    *(u32*)(this_ + idx * 4 + 0x10) = *src;
}

extern "C" u32* fn_800DE0B8(u32* this_, u32 idx) {
    return &this_[4] + idx;
}

extern "C" void fn_800DE0CC(Unk800DE0CC* p, int i, const Unk800DE50C& v) {
    p->a[i] = v;
}

extern "C" void fn_800DE0F8(Unk800DE0CC* p, int i, const Unk800DE50C& v) {
    p->a[i] = v;
}

extern "C" Unk800DE50C* fn_800DE124(Unk800DE0CC* p, int i) {
    return &p->a[i];
}

extern "C" void fn_800DE138(Unk800DE0CC* p, int i, const Unk800DE578& v) {
    p->b[i] = v;
}

extern "C" void fn_800DE164(u8* this_, u32 idx, const u8* src) {
    (this_ + idx * 4)[0x62] = src[0];
    (this_ + idx * 4)[0x63] = src[1];
    (this_ + idx * 4)[0x64] = src[2];
    (this_ + idx * 4)[0x65] = src[3];
}

extern "C" Unk800DE578* fn_800DE190(Unk800DE0CC* p, int i) {
    return &p->b[i];
}

extern "C" char __vt__13J3DTevBlock16[];
extern "C" void fn_800DE1A4(u8* param_1, int param_2, u8 param_3) {
    param_1[param_2 + 0x72] = param_3;
}

extern "C" void fn_800DE1B0(int param_1, int param_2, u8* param_3)
{
  u8* ptr = (u8*)param_1;
  *(ptr + param_2 + 0x72) = *param_3;
}

extern "C" u8 fn_800DE1C0(int param_1, int param_2)
{
  u8* ptr = (u8*)param_1;
  return *(ptr + param_2 + 0x72);
}

extern "C" void fn_800DE1CC(int param_1, int param_2, u8 param_3)
{
  u8* ptr = (u8*)param_1;
  *(ptr + param_2 + 0x76) = param_3;
}

extern "C" void fn_800DE1D8(int param_1, int param_2, u8* param_3)
{
  u8* ptr = (u8*)param_1;
  *(ptr + param_2 + 0x76) = *param_3;
}

extern "C" u8 fn_800DE1E8(u8* param_1, int param_2)
{
  return param_1[param_2 + 0x76];
}

extern "C" void fn_800DE1F4(u8* param_1, u8 param_2)
{
  *(u8*)(param_1 + 0x20) = param_2;
}

extern "C" void fn_800DE1FC(u8* param_1, u8* param_2)
{
  *(u8*)(param_1 + 0x20) = *param_2;
}

extern "C" u8 fn_800DE208(int param_1)
{
  return *(u8*)(param_1 + 0x20);
}

extern "C" void fn_800DE210(u8* this_, s32 idx, const u8* src)
{
    this_[idx * 8 + 0x22] = src[1];
    this_[idx * 8 + 0x23] = src[2];
    this_[idx * 8 + 0x24] = src[3];
    this_[idx * 8 + 0x26] = src[5];
    this_[idx * 8 + 0x27] = src[6];
    this_[idx * 8 + 0x28] = src[7];
}

extern "C" void fn_800DE24C(u8* this_, s32 idx, const u8* src)
{
    this_[idx * 8 + 0x22] = src[1];
    this_[idx * 8 + 0x23] = src[2];
    this_[idx * 8 + 0x24] = src[3];
    this_[idx * 8 + 0x26] = src[5];
    this_[idx * 8 + 0x27] = src[6];
    this_[idx * 8 + 0x28] = src[7];
}

extern "C" int fn_800DE288(int param_1, int param_2)
{
  return param_1 + param_2 * 8 + 0x21;
}

struct fn_800DE29C_Bits2 {
  u8 hi : 4;
  u8 b : 2;
  u8 a : 2;
};

extern "C" void fn_800DE29C(Unk800DE29C* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DE2D4(Unk800DE29C* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DE30C(u8* this_, s32 idx, u8* src) {
    this_[idx + 0x7a] = *src;
}

extern "C" void fn_800DE31C(u8* this_, s32 idx, u8* src) {
    this_[idx + 0x7a] = *src;
}

extern "C" u8* fn_800DE32C(u8* this_, s32 idx) {
    return this_ + 0x7a + idx;
}

extern "C" void fn_800DE33C(u32* this_, s32 idx, u32* src) {
    this_[idx + 0x20] = *src;
}

extern "C" void fn_800DE350(u32* this_, s32 idx, u32* src) {
    this_[idx + 0x20] = *src;
}

extern "C" u32* fn_800DE364(u8* this_, s32 idx) {
    return (u32*)(this_ + 0x80 + idx * 4);
}

extern "C" void* fn_800DE378(u8* this_) {
    return *(void**)(this_ + 4);
}

extern "C" void* fn_800DE380(u8* this_) {
    return *(void**)(this_ + 0x90);
}

extern "C" void fn_800DE388(Actor* a, u32 v);
extern "C" void fn_800DE388(Actor* a, u32 v) { *(u32*)((u8*)a + 0x90) = v; }

extern "C" J3DTevBlock4* fn_800DE390(J3DTevBlock4* this_, s16 flags) {
    if (this_) {
        *(void**)this_ = __vt__12J3DTevBlock4;
        this_->J3DTevBlock::~J3DTevBlock();
        if (flags > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_800DE3EC(void) {
}

extern "C" void fn_800DE3F0(void* param_1)
{
  u32 i = 0;
  __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
  void* pStart = GDGetCurrPointer();
  for (;;) {
    void* pCurr = GDGetCurrPointer();
    if (!isTexNoReg(pCurr)) break;
    u16 texNo = getTexNoReg(pCurr);
    loadTexNo(i, texNo);
    i++;
  }
  DCStoreRange(pStart, (u8*)__GDCurrentDL->pDisplayListData - (u8*)pStart);
}

extern "C" u32 fn_800DE490(void) {
    return 'TVB2';
}

extern "C" void fn_800DE49C(u16* this_, s32 idx, u16 val) {
    this_[idx + 4] = val;
}

extern "C" void fn_800DE4AC(u16* this_, s32 idx, u16* src) {
    this_[idx + 4] = *src;
}

extern "C" u16 fn_800DE4C0(u16* this_, s32 idx) {
    return this_[idx + 4];
}

extern "C" void fn_800DE4D0(Unk800DE4D0* p, int i, const u32& v) {
    ((u32*)p)[i + 3] = v;
}

extern "C" void fn_800DE4E4(Unk800DE4D0* p, int i, const u32& v) {
    ((u32*)p)[i + 3] = v;
}

extern "C" u32* fn_800DE4F8(Unk800DE4D0* p, int i) {
    return &p->a[i];
}

extern "C" void fn_800DE50C(Unk800DE4D0* p, int i, const Unk800DE50C& v) {
    p->b[i] = v;
}

extern "C" void fn_800DE538(Unk800DE4D0* p, int i, const Unk800DE50C& v) {
    p->b[i] = v;
}

extern "C" Unk800DE50C* fn_800DE564(Unk800DE4D0* p, int i) {
    return &p->b[i];
}

extern "C" void fn_800DE578(Unk800DE5D0* p, int i, const Unk800DE578& v) {
    p->a[i] = v;
}

extern "C" void fn_800DE5A4(Unk800DE5D0* p, int i, const Unk800DE578& v) {
    p->a[i] = v;
}

extern "C" Unk800DE578* fn_800DE5D0(Unk800DE5D0* p, int i) {
    return &p->a[i];
}

extern "C" void fn_800DE5E4(Unk800DE5D0* p, int i, u8 v) {
    p->b[i] = v;
}

extern "C" void fn_800DE5F0(Unk800DE5D0* p, int i, const u8& v) {
    p->b[i] = v;
}

extern "C" u8 fn_800DE600(int param_1, int param_2)
{
  u8* p = (u8*)param_1;
  p += param_2;
  return p[0x55];
}

extern "C" void fn_800DE60C(int param_1, int param_2, u8 param_3)
{
  u8* ptr = (u8*)param_1;
  ptr = ptr + param_2;
  ptr[0x57] = param_3;
}

extern "C" void fn_800DE618(int param_1, int param_2, u8* param_3)
{
  u8* ptr = (u8*)param_1;
  u8 val = *param_3;
  ptr += param_2;
  ptr[0x57] = val;
}

extern "C" u8 fn_800DE628(u8* param_1, int param_2) {
    u8* addr = param_1;
    addr += param_2;
    return addr[0x57];
}

extern "C" void fn_800DE634(u8* param_1, u8 param_2) {
    *(u8*)(param_1 + 0x34) = param_2;
}

extern "C" void fn_800DE63C(u8* param_1, u8* param_2) {
    *(u8*)(param_1 + 0x34) = *param_2;
}

extern "C" u8 fn_800DE648(int param_1) {
    return *(u8*)(param_1 + 0x34);
}

extern "C" void fn_800DE650(u8* this_, s32 idx, const u8* src)
{
    this_[idx * 8 + 0x36] = src[1];
    this_[idx * 8 + 0x37] = src[2];
    this_[idx * 8 + 0x38] = src[3];
    this_[idx * 8 + 0x3a] = src[5];
    this_[idx * 8 + 0x3b] = src[6];
    this_[idx * 8 + 0x3c] = src[7];
}

extern "C" void fn_800DE68C(u8* this_, s32 idx, const u8* src)
{
    this_[idx * 8 + 0x36] = src[1];
    this_[idx * 8 + 0x37] = src[2];
    this_[idx * 8 + 0x38] = src[3];
    this_[idx * 8 + 0x3a] = src[5];
    this_[idx * 8 + 0x3b] = src[6];
    this_[idx * 8 + 0x3c] = src[7];
}

extern "C" int fn_800DE6C8(int param_1, int param_2) {
    return param_1 + param_2 * 8 + 0x35;
}

extern "C" void fn_800DE6DC(Unk800DE6DC* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DE714(Unk800DE6DC* param_1, int param_2, const u8* param_3) {
    param_1->mStage[param_2].setSwapModeInfo(param_3);
}

extern "C" void fn_800DE74C(u8* this_, u32 idx, const u8* src) {
    this_[idx + 0x59] = *src;
}

extern "C" void fn_800DE75C(u8* this_, u32 idx, const u8* src) {
    this_[idx + 0x59] = *src;
}

extern "C" u8* fn_800DE76C(u8* this_, u32 idx) {
    return &this_[0x59] + idx;
}

extern "C" void fn_800DE77C(u32* this_, u32 idx, const u32* src) {
    this_[idx + 0x18] = *src;
}

extern "C" void fn_800DE790(u32* this_, u32 idx, const u32* src) {
    this_[idx + 0x18] = *src;
}

extern "C" u32* fn_800DE7A4(u32* this_, u32 idx) {
    return &this_[0x18] + idx;
}

extern "C" u32 fn_800DE7B8(u8* p) { return *(u32*)(p + 4); }

extern "C" u32 fn_800DE7C0(u8* p) { return *(u32*)(p + 0x68); }

extern "C" void fn_800DE7C8(u8* p, u32 v) { *(u32*)(p + 0x68) = v; }

extern "C" char __vt__12J3DTevBlock4[];
extern "C" char __vt__12J3DTevBlock2[];
extern "C" char __vt__11J3DTevBlock[];
extern "C" void* fn_800DE7D0(void* p, s16 del) {
    if (p) {
        *(void**)p = __vt__12J3DTevBlock2;
        if (p) {
            *(void**)p = __vt__11J3DTevBlock;
        }
        if (del > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_800DE82C(void) {}

extern "C" void fn_800DE830(void* param_1)
{
  u32 i = 0;
  __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
  void* pStart = GDGetCurrPointer();
  for (;;) {
    void* pCurr = GDGetCurrPointer();
    if (!isTexNoReg(pCurr)) break;
    u16 texNo = getTexNoReg(pCurr);
    loadTexNo(i, texNo);
    i++;
  }
  DCStoreRange(pStart, (u8*)__GDCurrentDL->pDisplayListData - (u8*)pStart);
}

extern "C" u32 fn_800DE8D0() {
    return 0x54564231;
}

extern "C" void fn_800DE8DC(u16* this_, s32 idx, u16 val) {
    this_[idx + 4] = val;
}

extern "C" void fn_800DE8EC(u16* this_, s32 idx, u16* src) {
    this_[idx + 4] = *src;
}

extern "C" u16 fn_800DE900(u16* this_, s32 idx) {
    return this_[idx + 4];
}

extern "C" void fn_800DE910(char* p, int i, u32* v) {
    *(u32*)(p + i * 4 + 10) = *v;
}

extern "C" void fn_800DE924(char* p, int i, u32* v) {
    *(u32*)(p + i * 4 + 10) = *v;
}

extern "C" u8* fn_800DE938(u8* this_, u32 idx) {
    return this_ + idx * 4 + 10;
}

extern "C" void fn_800DE94C(void) {}

extern "C" void fn_800DE950(void) {}

extern "C" u32 fn_800DE954() {
    return 1;
}

extern "C" void fn_800DE95C(u8* this_, s32 idx, const u8* src) {
    this_[idx * 8 + 0xf] = src[1];
    this_[idx * 8 + 0x10] = src[2];
    this_[idx * 8 + 0x11] = src[3];
    this_[idx * 8 + 0x13] = src[5];
    this_[idx * 8 + 0x14] = src[6];
    this_[idx * 8 + 0x15] = src[7];
}

extern "C" void fn_800DE998(u8* this_, s32 idx, const u8* src) {
    this_[idx * 8 + 0xf] = src[1];
    this_[idx * 8 + 0x10] = src[2];
    this_[idx * 8 + 0x11] = src[3];
    this_[idx * 8 + 0x13] = src[5];
    this_[idx * 8 + 0x14] = src[6];
    this_[idx * 8 + 0x15] = src[7];
}

extern "C" u8* fn_800DE9D4(u8* this_, s32 idx) {
    return this_ + idx * 8 + 0xe;
}

extern "C" void fn_800DE9E8(u8* this_, s32 idx, u32* src) {
    ((u32*)(this_ + 0x18))[idx] = *src;
}

extern "C" void fn_800DE9FC(u8* this_, s32 idx, u32* src) {
    ((u32*)(this_ + 0x18))[idx] = *src;
}

extern "C" u32* fn_800DEA10(u8* this_, s32 idx) {
    return (u32*)(this_ + 0x18 + idx * 4);
}

extern "C" u32 fn_800DEA24(u8* this_) {
    return *(u32*)(this_ + 4);
}

extern char __vt__12J3DTevBlock1[];
void __dl__FPv(void*);
extern "C" u32* fn_800DEA2C(u32* self, short flag) {
    if (self != NULL) {
        u32 tmp;
        tmp = (u32)&__vt__12J3DTevBlock1;
        self[0] = tmp;
        if (self != NULL) {
            tmp = (u32)&__vt__11J3DTevBlock;
            self[0] = tmp;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void fn_800DEA88(void) {}

extern "C" void fn_800DEA8C(void* param_1)
{
  u32 i = 0;
  __GDCurrentDL->pDisplayListData = __GDCurrentDL->begin + *(u32*)((u8*)param_1 + 4);
  void* pStart = GDGetCurrPointer();
  for (;;) {
    void* pCurr = GDGetCurrPointer();
    if (!isTexNoReg(pCurr)) break;
    u16 texNo = getTexNoReg(pCurr);
    loadTexNo(i, texNo);
    i++;
  }
  DCStoreRange(pStart, (u8*)__GDCurrentDL->pDisplayListData - (u8*)pStart);
}

extern "C" u32 fn_800DEB2C(void) {
    return 0x54565054;
}

extern "C" void fn_800DEB38(u8* p, u8 v) {
    p[0xd0] = v;
}

extern "C" void fn_800DEB40(u8* p, const u8* v) {
    p[0xd0] = *v;
}

extern "C" u8 fn_800DEB4C(u8* p) {
    return p[0xd0];
}

extern "C" void fn_800DEB54(u16* this_, s32 idx, u16 val) {
    this_[idx + 4] = val;
}

extern "C" void fn_800DEB64(u16* this_, s32 idx, u16* src) {
    this_[idx + 4] = *src;
}

extern "C" u16 fn_800DEB78(u16* this_, s32 idx) {
    return this_[idx + 4];
}

extern "C" void fn_800DEB88(u8* this_, s32 idx, u32* src) {
    *(u32*)(this_ + 0x18 + idx * 4) = *src;
}

extern "C" void fn_800DEB9C(u8* this_, s32 idx, u32* src) {
    *(u32*)(this_ + 0x18 + idx * 4) = *src;
}

extern "C" u32* fn_800DEBB0(u8* this_, s32 idx) {
    return (u32*)(this_ + 0x18 + idx * 4);
}

extern "C" void fn_800DEBC4(u8* p, int i, const u8* v) {
    (p + i * 8)[0x39] = v[1];
    (p + i * 8)[0x3a] = v[2];
    (p + i * 8)[0x3b] = v[3];
    (p + i * 8)[0x3d] = v[5];
    (p + i * 8)[0x3e] = v[6];
    (p + i * 8)[0x3f] = v[7];
}

extern "C" void fn_800DEC00(u8* p, int i, const u8* v) {
    (p + i * 8)[0x39] = v[1];
    (p + i * 8)[0x3a] = v[2];
    (p + i * 8)[0x3b] = v[3];
    (p + i * 8)[0x3d] = v[5];
    (p + i * 8)[0x3e] = v[6];
    (p + i * 8)[0x3f] = v[7];
}

extern "C" Unk800DE50C* fn_800DEC3C(Unk800DEC3C* p, int i) {
    return &p->a[i];
}

extern "C" void fn_800DEC50(Unk800DEC3C* p, int i, const u32& v) {
    p->b[i] = v;
}

extern "C" void fn_800DEC64(u8* p, int i, const u32& v) {
    ((u32*)(p + 0x78))[i] = v;
}

extern "C" u32* fn_800DEC78(Unk800DEC3C* p, int i) {
    return &p->b[i];
}

extern "C" void fn_800DEC8C(Unk800DEC3C* p, int i, const Unk800DE50C& v) {
    p->c[i] = v;
}

extern "C" void fn_800DECB8(Unk800DEC3C* p, int i, const Unk800DE50C& v) {
    p->c[i] = v;
}

extern "C" int fn_800DECE4(int p, int i) {
    return p + i * 8 + 0x98;
}

extern "C" void fn_800DECF8(int p, int i, const u8* v)
{
    u8* base = (u8*)p;
    int offset = i << 2;
    base[offset + 0xb8] = v[0];
    base[offset + 0xb9] = v[1];
    base[offset + 0xba] = v[2];
    base[offset + 0xbb] = v[3];
}

extern "C" void fn_800DED24(int p, int i, const u8* v)
{
    u8* base = (u8*)p;
    int offset = i << 2;
    base[offset + 0xb8] = v[0];
    base[offset + 0xb9] = v[1];
    base[offset + 0xba] = v[2];
    base[offset + 0xbb] = v[3];
}

extern "C" int fn_800DED50(int p, int i) {
    return p + i * 4 + 0xb8;
}

extern "C" void fn_800DED64(int p, int i, u8 v) {
    u8* addr = (u8*)p;
    addr += i;
    addr[0xc8] = v;
}

extern "C" void fn_800DED70(int param_1, int param_2, const u8* param_3)
{
    u8* base = (u8*)param_1;
    base[param_2 + 0xc8] = param_3[0];
}

extern "C" u8 fn_800DED80(int param_1, int param_2)
{
    u8* base = (u8*)param_1;
    return base[param_2 + 0xc8];
}

extern "C" u32 fn_800DED8C(int param_1)
{
    return *(u32*)(param_1 + 4);
}

extern "C" u32 fn_800DED94(u8* param_1) {
    return *(u32*)(param_1 + 0xd4);
}

extern "C" void fn_800DED9C(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 0xd4) = param_2;
}

extern char __vt__18J3DTevBlockPatched[];
extern char __vt__11J3DTevBlock[];
extern "C" u32* fn_800DEDA4(u32* self, short flag) {
    if (self != NULL) {
        u32 tmp;
        tmp = (u32)__vt__18J3DTevBlockPatched;
        self[0] = tmp;
        if (self != NULL) {
            tmp = (u32)&__vt__11J3DTevBlock;
            self[0] = tmp;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" u32 fn_800DEE00(void) {
    return 0x54474243;
}

extern "C" void fn_800DEE0C(u8* self, const J3DNBTScaleInfo* other) {
    *(J3DNBTScaleInfo*)(self + 0x5c) = *other;
}

extern "C" void fn_800DEE30(u8* self, const J3DNBTScaleInfo* other) {
    *(J3DNBTScaleInfo*)(self + 0x5c) = *other;
}

extern "C" u8* fn_800DEE54(u8* self) {
    return self + 0x5c;
}

extern "C" void* fn_800DEE5C(void* param_1, short param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)&__vt__19J3DTexGenBlockBasic;
        if (param_1 != nullptr) {
            *(void**)param_1 = (void*)&__vt__21J3DTexGenBlockPatched;
            if (param_1 != nullptr) {
                *(void**)param_1 = (void*)&__vt__14J3DTexGenBlock;
            }
        }
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800DEEC8(Actor* a, s32 v);
extern "C" void fn_800DEEC8(Actor* a, s32 v) { *(s32*)((u8*)a + 0x4) = v; }

extern "C" void fn_800DEED0(int param_1, u32* param_2)
{
  *(u32*)(param_1 + 4) = *param_2;
}

extern "C" u32 fn_800DEEDC(int param_1)
{
  return *(u32*)(param_1 + 4);
}

extern "C" void fn_800DEEE4(int param_1, int param_2, u32* param_3)
{
  *(u32*)(param_1 + param_2 * 6 + 8) = *param_3;
}

extern "C" int fn_800DEEF8(int param_1, int param_2)
{
  return param_1 + param_2 * 6 + 8;
}

extern "C" void fn_800DEF0C(u8* self, int i, u32 val) {
    self = self + i * 4;
    *(u32*)(self + 0x38) = val;
}

extern "C" u32 fn_800DEF1C(u8* self, int i) {
    self = self + i * 4;
    return *(u32*)(self + 0x38);
}

extern "C" u32 fn_800DEF2C(u8* self) {
    return *(u32*)(self + 0x58);
}

extern "C" void fn_800DEF34(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 0x58) = param_2;
}

extern "C" u32 fn_800DEF3C(void) {
    return 0x54474234;
}

extern "C" void fn_800DEF48(u8* self, const J3DNBTScaleInfo* other) {
    *(J3DNBTScaleInfo*)(self + 0x5c) = *other;
}

extern "C" void fn_800DEF6C(u8* self, const J3DNBTScaleInfo* other) {
    *(J3DNBTScaleInfo*)(self + 0x5c) = *other;
}

extern "C" u8* fn_800DEF90(u8* self) {
    return self + 0x5c;
}

extern "C" char __vt__15J3DTexGenBlock4[];
extern "C" char __vt__21J3DTexGenBlockPatched[];
extern "C" char __vt__14J3DTexGenBlock[];
extern "C" void* fn_800DEF98(void* self, short flag) {
    if (self) {
        *(void**)self = __vt__15J3DTexGenBlock4;
        if (self) {
            *(void**)self = __vt__21J3DTexGenBlockPatched;
            if (self) {
                *(void**)self = __vt__14J3DTexGenBlock;
            }
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void fn_800DF004(void) {}

extern "C" int fn_800DF008(void) { return 0x54475054; }

extern "C" int fn_800DF014(void) { return 0x434c4f4e; }

extern "C" void fn_800DF020(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 1] = *param_3;
}

extern "C" void fn_800DF04C(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 1] = *param_3;
}

extern "C" u8* fn_800DF078(u8* self, int i) {
    return self + i * 4 + 4;
}

#if !defined(VERSION_G4SJ01)
extern "C" void fn_800DF08C(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 3] = *param_3;
}
#else
extern "C" void fn_800DF08C(u8* self, int i, const u8* c) {
    u8 c0 = c[0];
    u8* p = self + i * 4;
    p[0xc] = c0;
    p[0xd] = c[1];
    p[0xe] = c[2];
    p[0xf] = c[3];
}
#endif

extern "C" u32* fn_800DF0E4(Unk800DE4D0* p, int i) {
    return &p->a[i];
}

extern "C" void fn_800DF0F8(u8* self, const u8* v) {
    self[0x14] = *v;
}

extern "C" void fn_800DF104(u8* self, u8 v) {
    self[0x14] = v;
}

extern "C" u8 fn_800DF10C(u8* self) {
    return self[0x14];
}

extern "C" void fn_800DF114(u8* self, int i, const u16* v) {
    ((u16*)(self + 0x16))[i] = *v;
}

extern "C" void fn_800DF128(u8* self, int i, const u16* v) {
    ((u16*)(self + 0x16))[i] = *v;
}

extern "C" u16* fn_800DF13C(Unk800DF13C* self, int i) {
    return &self->a[i];
}

extern "C" void fn_800DF150(u8* self, int i, void* v) {
    ((void**)(self + 0x20))[i] = v;
}

extern "C" u32 fn_800DF160(u8* self, int i) {
    self = self + i * 4;
    return *(u32*)(self + 0x20);
}

extern "C" void fn_800DF170(u8* self, u8 val) {
    *(u8*)(self + 0x40) = val;
}

extern "C" void fn_800DF178(u8* self, u8* src) {
    *(u8*)(self + 0x40) = *src;
}

extern "C" u8 fn_800DF184(int param_1) {
    return *(u8*)(param_1 + 0x40);
}

extern "C" u32 fn_800DF18C(int param_1) {
    return *(u32*)(param_1 + 0x44);
}

extern "C" u32 fn_800DF194(int param_1) {
    return *(u32*)(param_1 + 0x48);
}

extern "C" void fn_800DF19C(int param_1, u32 param_2) {
    *(u32*)(param_1 + 0x44) = param_2;
}

extern "C" void fn_800DF1A4(int param_1, u32 param_2) {
    *(u32*)(param_1 + 0x48) = param_2;
}

extern "C" void* fn_800DF1AC(void* self, short flag) {
    if (self) {
        *(void**)self = __vt__20J3DColorBlockLightOn;
        if (self) {
            *(void**)self = __vt__13J3DColorBlock;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" u32 fn_800DF208(void) {
    return 0x434c4142;
}

extern "C" void fn_800DF214(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 8] = *param_3;
}

extern "C" void fn_800DF240(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 8] = *param_3;
}

extern "C" int fn_800DF26C(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 0x20;
}

extern "C" void* fn_800DF280(void* self, short flag) {
    if (self) {
        *(void**)self = __vt__22J3DColorBlockAmbientOn;
        if (self) {
            *(void**)self = __vt__21J3DColorBlockLightOff;
            if (self) {
                *(void**)self = __vt__13J3DColorBlock;
            }
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void fn_800DF2EC(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 1] = *param_3;
}

extern "C" void fn_800DF318(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 1] = *param_3;
}

extern "C" u8* fn_800DF344(u8* self, int i) {
    return self + i * 4 + 4;
}

extern "C" void fn_800DF374(u8* this_, s32 idx, u16* src) {
    u16* p = (u16*)(this_ + 0xe);
    p[idx] = *src;
}

extern "C" void fn_800DF388(u8* this_, s32 idx, u16* src) {
    u16* p = (u16*)(this_ + 0xe);
    p[idx] = *src;
}

extern "C" u8* fn_800DF39C(u8* this_, s32 idx) {
    return this_ + idx * 2 + 0xe;
}

extern "C" void fn_800DF3B0(u8* this_, u8 val) {
    *(u8*)(this_ + 0x16) = val;
}

extern "C" void fn_800DF3B8(u8* this_, u8* src) {
    *(u8*)(this_ + 0x16) = *src;
}

extern "C" u8 fn_800DF3C4(u8* this_) {
    return *(u8*)(this_ + 0x16);
}

extern "C" u32 fn_800DF3CC(u8* this_) { return *(u32*)(this_ + 0x18); }

extern "C" u32 fn_800DF3D4(u8* this_) { return *(u32*)(this_ + 0x1c); }

extern "C" void fn_800DF3DC(u8* this_, u32 val) { *(u32*)(this_ + 0x18) = val; }

extern "C" void fn_800DF3E4(u8* this_, u32 val) { *(u32*)(this_ + 0x1c) = val; }

extern "C" u32 fn_800DF3EC(void) {
    return 0x5045584c;
}

extern "C" void* fn_800DF3F8(void* self, short flag) {
    if (self) {
        *(void**)self = __vt__13J3DPEBlockXlu;
        if (self) {
            *(void**)self = __vt__10J3DPEBlock;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" u32 fn_800DF454(void) {
    return 0x50454544;
}

extern "C" void* fn_800DF460(void* self, short flag) {
    if (self) {
        *(void**)self = __vt__17J3DPEBlockTexEdge;
        if (self) {
            *(void**)self = __vt__10J3DPEBlock;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" u32 fn_800DF4BC(void) {
    return 0x50454f50;
}

extern "C" void* fn_800DF4C8(void* param_1, short param_2) {
    if (param_1) {
        *(void**)param_1 = __vt__13J3DPEBlockOpa;
        if (param_1) {
            *(void**)param_1 = __vt__10J3DPEBlock;
        }
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" unsigned long fn_800DF524(void) {
    return 'IBLF';
}

extern "C" void fn_800DF530(void* self, unsigned char num) {
    *((unsigned char*)self + 4) = num;
}

extern "C" unsigned char fn_800DF538(void* self) {
    return *((unsigned char*)self + 4);
}

extern "C" void fn_800DF540(int param_1, int param_2, u32* param_3) {
    *(u32*)(param_1 + param_2 * 4 + 5) = *param_3;
}

extern "C" void fn_800DF554(int param_1, int param_2, u32* param_3) {
    *(u32*)(param_1 + param_2 * 4 + 5) = *param_3;
}

extern "C" int fn_800DF568(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 5;
}

extern "C" void fn_800DF57C(int param_1, int param_2, J3DIndTexMtxInfo param_3) {
    __as__16J3DIndTexMtxInfoFRC16J3DIndTexMtxInfo((J3DIndTexMtxInfo*)(param_1 + param_2 * 0x1c + 0x18), param_3);
}

extern "C" void fn_800DF5B0(int param_1, int param_2, J3DIndTexMtxInfo param_3) {
    __as__16J3DIndTexMtxInfoFRC16J3DIndTexMtxInfo((J3DIndTexMtxInfo*)(param_1 + param_2 * 0x1c + 0x18), param_3);
}

extern "C" int fn_800DF5E4(int param_1, int param_2)
{
  return param_1 + param_2 * 0x1c + 0x18;
}

extern "C" void fn_800DF5F8(int param_1, int param_2, u32* param_3)
{
  *(u32*)(param_1 + param_2 * 4 + 0x6c) = *param_3;
}

extern "C" void fn_800DF60C(int param_1, int param_2, u32* param_3)
{
  *(u32*)(param_1 + param_2 * 4 + 0x6c) = *param_3;
}

extern "C" int fn_800DF620(int param_1, int param_2)
{
  return param_1 + param_2 * 4 + 0x6c;
}

extern "C" void* fn_800DF634(void* param_1, short param_2)
{
  if (param_1 != nullptr) {
    *(void**)param_1 = &__vt__15J3DIndBlockFull;
    __destroy_arr((u8*)param_1 + 0x6c, &__dt__19J3DIndTexCoordScaleFv, 4, 4);
    __destroy_arr((u8*)param_1 + 0x18, &__dt__12J3DIndTexMtxFv, 0x1c, 3);
    if (param_1 != nullptr) {
      *(void**)param_1 = &__vt__11J3DIndBlock;
    }
    if (0 < param_2) {
      __dl__FPv(param_1);
    }
  }
  return param_1;
}

extern "C" unsigned long fn_800DF6D0(void) {
    return 'CLOF';
}

struct UnkVtableTest8248 {
    int x;
};struct fn_800DE29C_Bits {
  u8 hi : 4;
  u8 b : 2;
  u8 a : 2;
};

extern "C" void fn_800D9658(u8* p) {
    u16* e = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (p[0xd] & 7) * 8);
    J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(p[0xc], e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    e = (u16*)((u8*)&sTexCoordScaleTable__6J3DSys + (p[0x11] & 7) * 8);
    J3DGDSetTexCoordScale2__F13_GXTexCoordIDUsUcUcUsUcUc(p[0x10] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
}

void J3DIndBlockFull::initialize() {
    mIndTexStageNum = 0;
}

void J3DTexGenBlock4::initialize() {
    mTexGenCnt = 0;
    mTexMatrices[0] = nullptr;
    mTexMatrices[1] = nullptr;
    mTexMatrices[2] = nullptr;
    mTexMatrices[3] = nullptr;
    mTexMtxOffset = 0;
}

// Keep regional definitions that were present before source-tree consolidation.
#if defined(VERSION_G4SJ01) || defined(VERSION_G4SE01)
extern "C" void fn_800DF364(void* param_1, u8 param_2) {
    *(u8*)((u32)param_1 + 0xc) = param_2;
}
#endif
#if defined(VERSION_G4SJ01)

#endif
#if defined(VERSION_G4SJ01) || defined(VERSION_G4SE01)
extern "C" u8 fn_800DF36C(void* param_1) {
    return *((u8*)param_1 + 0xc);
}
#endif
#if defined(VERSION_G4SJ01) || defined(VERSION_G4SE01)
extern "C" void fn_800DF358(void* param_1, u8* param_2) {
    *(u8*)((u32)param_1 + 0xc) = *param_2;
}
#endif
#if defined(VERSION_G4SJ01)

extern "C" void fn_800DDA78(u8* this_, u8* src) {
    u16 w = *(u16*)src;
    u8 b2 = src[2];
    *(u16*)(this_ + 0x4) = w;
    u8 b3 = src[3];
    *(u8*)(this_ + 0x6) = b2;
    *(u8*)(this_ + 0x7) = b3;
}

#endif

extern "C" void fn_800DF0B8(GXColor* param_1, int param_2, const GXColor* param_3) {
    param_1[param_2 + 3] = *param_3;
}

struct Rgb3_800DE210 {
    u8 r, g, b;
};
void J3DPEBlockFull::initialize()
{
    mAlphaComp.mAlphaCmpID = 0xffff;
    mZMode.mZModeID = 0xffff;
    mZCompLoc = 0xff;
    mDither = 1;
    mFogOffset = 0;
}
void J3DPEBlockFogOff::initialize() {
    mAlphaComp.mAlphaCmpID = 0xffff;
    mZMode.mZModeID = 0xffff;
    mZCompLoc = 0xff;
    mDither = 1;
}
