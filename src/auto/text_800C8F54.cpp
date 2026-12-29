// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

#pragma exceptions off
#include "types.h"
#include <dolphin/gx.h>

struct J3DMaterialDLBlock {
    u32 _00;
    u32 _04;
    u16 mEntries;                   // _08
    void* mPacketOffset;            // _0C
    void* mSubPacketLocationOffset; // _10
    void* mMatrixIndexOffset;       // _14
    void* mPixelEngineModesOffset;  // _18
    void* mIndexesOffset;           // _1C
    void* mStringTableOffset;       // _20
};

struct J3DMaterialBlock {
    u32 _00;
    u32 _04;
    u16 mNumMaterials;                 // _08
    void* mMatEntryDataOffset;         // _0C
    void* mMatRemapTableOffset;        // _10
    void* mStringTableOffset;          // _14
    void* mIndTextureInfoOffset;       // _18
    void* mCullModeInfoOffset;         // _1C
    void* mMatColorsOffset;            // _20
    void* mNumColorChansOffset;        // _24
    void* mColorChanInfoOffset;        // _28
    void* mAmbientColorOffset;         // _2C
    void* mLightInfoOffset;            // _30
    void* mNumTexCoordsOffset;         // _34
    void* mTexCoordInfoOffset;         // _38
    void* mTexCoord2InfoOffset;        // _3C
    void* mTexMtxInfoOffset;           // _40
    void* mTexMtxInfo2Offset;          // _44
    void* mTextureRemapTableOffset;    // _48
    void* mTevOrderInfoOffset;         // _4C
    void* mTevColorsOffset;            // _50
    void* mTevKColorsOffset;           // _54
    void* mNumTevStagesOffset;         // _58
    void* mTevStageInfoOffset;         // _5C
    void* mTevSwapModeInfoOffset;      // _60
    void* mTevSwapModeTableInfoOffset; // _64
    void* mFogInfoOffset;              // _68
    void* mAlphaCompInfoOffset;        // _6C
    void* mBlendInfoOffset;            // _70
    void* mZModeInfoOffset;            // _74
    void* mZCompareInfoOffset;         // _78
    void* mDitherInfoOffset;           // _7C
    void* mNBTScaleInfoOffset;         // _80
};

class J3DIndTexMtxInfo {
public:
    J3DIndTexMtxInfo& operator=(const J3DIndTexMtxInfo&);
    f32 mMtx[2][3]; // _00
    s8 mScaleExp;   // _18
};
extern J3DIndTexMtxInfo j3dDefaultIndTexMtxInfo;

struct J3DIndTexMtx : public J3DIndTexMtxInfo {
    J3DIndTexMtx() { *(J3DIndTexMtxInfo*)this = j3dDefaultIndTexMtxInfo; }
    J3DIndTexMtx(const J3DIndTexMtxInfo& info) { *(J3DIndTexMtxInfo*)this = info; }
    ~J3DIndTexMtx() {}
};

class J3DFogInfo {
public:
    J3DFogInfo& operator=(const J3DFogInfo&);
    u8 _00[0x2c];
};
extern J3DFogInfo j3dDefaultFogInfo;

struct J3DColorChanInfo {
    u8 mEnable;    // _00
    u8 mMatSrc;    // _01
    u8 mLightMask; // _02
    u8 mDiffuseFn; // _03
    u8 mAttnFn;    // _04
    u8 mAmbSrc;    // _05
    u8 _06;        // _06
    u8 _07;        // _07
};
extern J3DColorChanInfo j3dDefaultColorChanInfo;

struct J3DMaterialInitData {
    u8 _00[0x08];
    u16 mMatColorIndex[2];         // _08
    u16 mColorChanControlIndex[4]; // _0C
    u16 mAmbientColorIndex[2]; // _14
    u8 _18[0x94 - 0x18];
    u16 mTevKColorIndex[4]; // _94
    u8 _9C[0xBC - 0x9C];
    u16 mTevOrderInfoIndex[16]; // _BC
    u8 _DC[8];
    u16 mTevStageInfoIndex[16]; // _E4
    u16 mTevSwapModeIndex[16]; // _104
    u16 mTevSwapModeTableIndex[4]; // _124
    u8 _12C[0x14C - 0x12C];
};

inline u16 calcColorChanID(u16 enable, u8 matSrc, u32 lightMask, u8 diffuseFn, GXAttnFn attnFn, u8 ambSrc)
{
    u32 reg = 0;
    reg = reg & ~0x0002 | enable << 1;
    reg = reg & ~0x0001 | matSrc;
    reg = reg & ~0x0040 | ambSrc << 6;
    reg = reg & ~0x0004 | bool(lightMask & 0x01) << 2;
    reg = reg & ~0x0008 | bool(lightMask & 0x02) << 3;
    reg = reg & ~0x0010 | bool(lightMask & 0x04) << 4;
    reg = reg & ~0x0020 | bool(lightMask & 0x08) << 5;
    reg = reg & ~0x0800 | bool(lightMask & 0x10) << 11;
    reg = reg & ~0x1000 | bool(lightMask & 0x20) << 12;
    reg = reg & ~0x2000 | bool(lightMask & 0x40) << 13;
    reg = reg & ~0x4000 | bool(lightMask & 0x80) << 14;
    reg = reg & ~0x0180 | (attnFn == GX_AF_SPEC ? 0 : diffuseFn) << 7;
    reg = reg & ~0x0200 | (attnFn != GX_AF_NONE) << 9;
    reg = reg & ~0x0400 | (attnFn != GX_AF_SPEC) << 10;
    return reg;
}

struct J3DColorChan {
    J3DColorChan() { setColorChanInfo(j3dDefaultColorChanInfo); }
    J3DColorChan(const J3DColorChanInfo& info)
    {
        mChanCtrl = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, (GXAttnFn)info.mAttnFn,
                                    info.mAmbSrc == 0xFF ? 0 : info.mAmbSrc);
    }
    void setColorChanInfo(const J3DColorChanInfo& info)
    {
        mChanCtrl = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, (GXAttnFn)info.mAttnFn,
                                    info.mAmbSrc == 0xFFFF ? 0 : info.mAmbSrc);
    }

    u16 mChanCtrl;
};

struct J3DIndTevStageInfo {
    u8 mIndStage;  // _00
    u8 mIndFormat; // _01
    u8 mBiasSel;   // _02
    u8 mMtxSel;    // _03
    u8 mWrapS;     // _04
    u8 mWrapT;     // _05
    u8 mPrev;      // _06
    u8 mLod;       // _07
    u8 mAlphaSel;  // _08
    u8 _09;
    u8 _0A;
    u8 _0B;
};
extern J3DIndTevStageInfo j3dDefaultIndTevStageInfo;

class J3DIndTevStage {
public:
    J3DIndTevStage() {
        mInfo = 0;
        setIndTevStageInfo(j3dDefaultIndTevStageInfo);
    }
    void setIndTevStageInfo(const J3DIndTevStageInfo& info) {
        setIndStage(info.mIndStage);
        setIndFormat(info.mIndFormat);
        setBiasSel(info.mBiasSel);
        setMtxSel(info.mMtxSel);
        setWrapS(info.mWrapS);
        setWrapT(info.mWrapT);
        setPrev(info.mPrev);
        setLod(info.mLod);
        setAlphaSel(info.mAlphaSel);
    }
    void setIndStage(u32 stage) { mInfo = mInfo & ~0x03 | stage; }
    void setIndFormat(u32 format) { mInfo = mInfo & ~0x0C | format << 2; }
    void setBiasSel(u32 sel) { mInfo = mInfo & ~0x70 | sel << 4; }
    void setAlphaSel(u32 sel) { mInfo = mInfo & ~0x0180 | sel << 7; }
    void setMtxSel(u32 sel) { mInfo = mInfo & ~0x1E00 | sel << 9; }
    void setWrapS(u32 wrap) { mInfo = mInfo & ~0xE000 | wrap << 13; }
    void setWrapT(u32 wrap) { mInfo = mInfo & ~0x070000 | wrap << 16; }
    void setLod(u32 lod) { mInfo = mInfo & ~0x080000 | lod << 19; }
    void setPrev(u32 prev) { mInfo = mInfo & ~0x100000 | prev << 20; }

    u32 mInfo;
};

class J3DColorBlock {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(u32, void*);
    virtual void v14();
    virtual void v15();
    virtual void v16(u32, void*);
    virtual void v17();
    virtual void v18(u8);
    virtual void v19();
    virtual void v20();
    virtual void v21(u32, void*);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(u8);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(u16);
    virtual void v32(u16);
};
class J3DTexGenBlock {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(u8);
    virtual void v16();
    virtual void v17(u32, void*);
    virtual void v18();
    virtual void v19(u32, void*);
    virtual void v20();
    virtual void v21();
    virtual void v22(void*);
    virtual void v23();
    virtual void v24();
    virtual void v25(u16);
    virtual ~J3DTexGenBlock() {}
};
class J3DTevBlock {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(u32, u16);
    virtual void v20();
    virtual void v21();
    virtual void v22(u32, void*);
    virtual void v23();
    virtual void v24();
    virtual void v25(u32, void*);
    virtual void v26();
    virtual void v27();
    virtual void v28(u32, void*);
    virtual void v29();
    virtual void v30();
    virtual void v31(u32, u8);
    virtual void v32();
    virtual void v33();
    virtual void v34(u32, u8);
    virtual void v35();
    virtual void v36();
    virtual void v37(u8);
    virtual u8 v38();
    virtual void v39();
    virtual void v40(u32, void*);
    virtual u8* v41(u32);
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(u32, void*);
    virtual void v46();
    virtual void v47();
    virtual void v48(u32, void*);
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52(u16);
    virtual void v53(u16);
    virtual ~J3DTevBlock() {}
};
class J3DIndBlock {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u8);
    virtual void v8();
    virtual void v9(u32, void*);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(u32, void*);
    virtual void v14();
    virtual void v15();
    virtual void v16(u32, void*);
};
class J3DIndBlockNull : public J3DIndBlock {
public:
    J3DIndBlockNull() {}

    virtual void v2();
};
class J3DPEBlock {
public:
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(void*);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(void*);
    virtual void v15();
    virtual void v16();
    virtual void v17(void*);
    virtual void v18();
    virtual void v19();
    virtual void v20(void*);
    virtual void v21();
    virtual void v22();
    virtual void v23(u8);
    virtual void v24();
    virtual void v25();
    virtual void v26(u8);
    virtual void v27();
    virtual void v28();
    virtual void v29(u16);
};

struct J3DCurrentMtxInfo {
    u32 mMtxIdxRegA; // _00
    u32 mMtxIdxRegB; // _04
};

struct J3DCurrentMtx {
    J3DCurrentMtx() {
        mMtxIdxRegA = 0x3CF3CF00;
        mMtxIdxRegB = 0x00F3CF3C;
    }

    u32 mMtxIdxRegA; // _00
    u32 mMtxIdxRegB; // _04

    void setCurrentTexMtx(u8 mtx0, u8 mtx1, u8 mtx2, u8 mtx3, u8 mtx4, u8 mtx5, u8 mtx6, u8 mtx7)
    {
        mMtxIdxRegA = (mtx0 << 6) | (mtx1 << 12) | (mtx2 << 18) | (mtx3 << 24);
        mMtxIdxRegB = mtx4 | (mtx5 << 6) | (mtx6 << 12) | (mtx7 << 18);
    }
};

class J3DMaterial {
public:
    J3DMaterial() { initialize(); }
    ~J3DMaterial() {}

    virtual void calc(const f32 (*)[4]);
    virtual void calcDiffTexMtx(const f32 (*)[4]);
    virtual void makeDisplayList();
    virtual void makeSharedDisplayList();
    virtual void load();
    virtual void loadSharedDL();
    virtual void patch();
    virtual void diff(u32);
    virtual void reset();
    virtual void change();

    void initialize();

    u8 m04[0xC];
    u32 mMaterialMode;
    u16 mIndex;
    u8 m16[0xE];
    J3DColorBlock* mColorBlock;
    J3DTexGenBlock* mTexGenBlock;
    J3DTevBlock* mTevBlock;
    J3DIndBlock* mIndBlock;
    J3DPEBlock* mPEBlock;
    u8 m38[8];
    J3DCurrentMtx mCurrentMtx; // _40
    void* mSharedDLObj;        // _48
};
class J3DLockedMaterial : public J3DMaterial {
public:
    J3DLockedMaterial() { initialize(); }

    virtual void calc(const f32 (*)[4]);
    virtual void makeDisplayList();
    virtual void makeSharedDisplayList();
    virtual void load();
    virtual void loadSharedDL();
    virtual void patch();
    virtual void diff(u32);
    virtual void reset();
    virtual void change();

    void initialize();
};
class J3DPatchedMaterial : public J3DMaterial {
public:
    J3DPatchedMaterial() { initialize(); }

    virtual void makeDisplayList();
    virtual void makeSharedDisplayList();
    virtual void load();
    virtual void loadSharedDL();
    virtual void reset();
    virtual void change();

    void initialize();
};
class J3DDisplayListObj {
public:
    void setSingleDisplayList(void*, u32);
};
struct J3DMaterialPatchInfo {
    u16 color, colorSize, texGen, tev, tevSize, pe;
    u32 reserved;
};
class J3DMaterialFactory {
public:
    enum MaterialType {
        NORMAL = 0,
        LOCKED = 1,
        PATCHED = 2,
    };
    J3DMaterialFactory(const J3DMaterialBlock& block);
    J3DMaterialFactory(const J3DMaterialDLBlock& block);
    size_t calcSize(J3DMaterial*, MaterialType, int, u32) const;
    size_t calcSizeNormalMaterial(J3DMaterial*, int, u32) const;
    size_t calcSizePatchedMaterial(J3DMaterial*, int, u32) const;
    size_t calcSizeLockedMaterial(J3DMaterial*, int, u32) const;
    u32 countUniqueMaterials();
    u32 countTexGens(int idx) const;
    u32 countStages(int idx) const;
          J3DMaterial* create(J3DMaterial*, MaterialType, int, u32) const;
      void modifyPatchedCurrentMtx(J3DMaterial*, int) const;


    u16 mMaterialNum;    // _00
    void* mInitData;     // _04
    u16* mMatRemapTable; // _08
    union {
        void* unk_0C[27]; // _0C
        struct {
            void* mIndInitData;          // _0C
            GXColor* mMaterialColors;    // _10
            u8* mNumColorChans;          // _14
            void* mColorChanInfo;        // _18
            GXColor* mAmbientColors;     // _1C
            void* mLightInfo;            // _20
            u8* mTexGenNums;             // _24
            void* mTexCoordInfo;         // _28
            void* mTexCoord2Info;        // _2C
            void* mTexMtxInfo;           // _30
            void* mTexMtxInfo2;          // _34
            u16* mTextureRemapTable;     // _38
            GXCullMode* mCullModeInfo;   // _3C
            void* mTevOrderInfo;         // _40
            GXColorS10* mTevColors;      // _44
            GXColor* mTevKColors;        // _48
            u8* mTevStageNums;           // _4C
            void* mTevStageInfo;         // _50
            void* mTevSwapModeInfo;      // _54
            void* mTevSwapModeTableInfo; // _58
            void* mFogInfo;              // _5C
            void* mAlphaCompInfo;        // _60
            void* mBlendInfo;            // _64
            void* mZModeInfo;            // _68
            u8* mZCompareInfo;           // _6C
            u8* mDitherInfo;             // _70
            void* mNBTScaleInfo;         // _74
        };
    };
    void* mDisplayLists; // _78
    void* mPatchInfo;    // _7C
    void* mCurrMtxInfo;  // _80
    u8* mPEModes;        // _84
};

extern s32 lbl_8053BC70;

template <typename T>
T* JSUConvertOffsetToPtr(const void* ptr, const void* offset)
{
    if (offset == NULL) {
        return NULL;
    }
    return (T*)((s32)ptr + (s32)offset);
}

extern "C" void* fn_800CBEC0(const void* base, const void* offset);
extern "C" void* fn_800CBED8(const void* base, const void* offset);
extern "C" void* fn_800CBEF0(const void* base, const void* offset);
extern "C" J3DMaterial* J3DMaterialFactory_createLockedMaterial(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags);
extern "C" J3DMaterial* fn_800C92E8(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags);
extern "C" J3DMaterial* fn_800C9D20(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags);
extern "C" char __vt__11J3DMaterial[];
extern "C" char __vt__17J3DLockedMaterial[];
extern "C" char __vt__13J3DColorBlock[];
extern "C" char __vt__17J3DColorBlockNull[];
extern "C" char __vt__14J3DTexGenBlock[];
extern "C" char __vt__18J3DTexGenBlockNull[];
extern "C" char __vt__11J3DTevBlock[];
extern "C" char __vt__15J3DTevBlockNull[];
extern "C" void initialize__15J3DTevBlockNullFv(void* tev);
extern "C" char __vt__11J3DIndBlock[];
extern "C" char __vt__15J3DIndBlockNull[];
extern "C" char __vt__10J3DPEBlock[];
extern "C" char __vt__14J3DPEBlockNull[];

struct J3DNBTScaleInfo {
    u8 mHasScale;
    f32 mScale[3];
};
extern "C" J3DNBTScaleInfo j3dDefaultNBTScaleInfo;

struct J3DNBTScale : public J3DNBTScaleInfo {
    J3DNBTScale(const J3DNBTScaleInfo& info) {
        mHasScale=info.mHasScale;
        mScale[0]=info.mScale[0]; mScale[1]=info.mScale[1]; mScale[2]=info.mScale[2];
    }
    J3DNBTScale() {
        mHasScale = j3dDefaultNBTScaleInfo.mHasScale;
        mScale[0] = j3dDefaultNBTScaleInfo.mScale[0];
        mScale[1] = j3dDefaultNBTScaleInfo.mScale[1];
        mScale[2] = j3dDefaultNBTScaleInfo.mScale[2];
    }
};
extern u32 j3dDefaultTexCoordInfo[];
extern "C" void fn_800CB194(u32* out, u8* p, s32 idx, s32 b);
extern "C" char __vt__14J3DPEBlockNull[];
extern "C" char __vt__10J3DPEBlock[];
extern "C" void* fn_800CC070(const void* base, const void* offset);
extern "C" void* fn_800CC058(const void* base, const void* offset);
extern "C" void* fn_800CC040(const void* base, const void* offset);
extern "C" void* fn_800CC028(const void* base, const void* offset);
extern "C" void* fn_800CC010(const void* base, const void* offset);
extern "C" void* fn_800CBFF8(const void* base, const void* offset);
extern "C" void* fn_800CBFE0(const void* base, const void* offset);
extern "C" void* fn_800CBFC8(const void* base, const void* offset);
extern "C" void* fn_800CBFB0(const void* base, const void* offset);
extern "C" void* fn_800CBF98(const void* base, const void* offset);
extern "C" void* fn_800CBF80(const void* base, const void* offset);
extern "C" void* fn_800CBF68(const void* base, const void* offset);
extern "C" void* fn_800CBF50(const void* base, const void* offset);
extern "C" void* fn_800CBF38(const void* base, const void* offset);
extern "C" void* fn_800CBF20(const void* base, const void* offset);
extern "C" void* fn_800CBF08(const void* base, const void* offset);
extern "C" u32 calcSizeColorBlock__11J3DMaterialFUl(u32);
extern "C" u32 calcSizeTexGenBlock__11J3DMaterialFUl(u32);
extern "C" u32 calcSizeTevBlock__11J3DMaterialFi(int);
extern "C" u32 calcSizeIndBlock__11J3DMaterialFi(int);
extern "C" u32 calcSizePEBlock__11J3DMaterialFUlUl(u32, u32);
extern "C" s32 calcSizeLockedMaterial__18J3DMaterialFactoryCFP11J3DMaterialiUl(void* self, void* mat, s32 idx, u32 flags);
extern "C" void* createColorBlock__11J3DMaterialFUl(u32);
extern "C" void* createIndBlock__11J3DMaterialFi(int);
extern "C" void* createPEBlock__11J3DMaterialFUlUl(u32, u32);
extern "C" void initialize__18J3DTevBlockPatchedFv(void* tev);
extern "C" char __vt__18J3DPatchedMaterial[];
extern "C" char __vt__21J3DTexGenBlockPatched[];
extern "C" char __vt__18J3DTevBlockPatched[];
extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void initialize__21J3DTexGenBlockPatchedFv(void* p);
extern "C" void __ct__11J3DTexCoordFv(void* self);
extern "C" void __ct__11J3DTevOrderFv(void* self);
extern "C" void __ct__11J3DTevStageFv(void* self);
extern "C" u8 fn_800CB428(u8* p, s32 idx);
extern "C" u8 fn_800CAF38(u8* p, s32 idx);
extern "C" u8 fn_800CB28C(u8* p, s32 idx);
extern "C" void fn_800CBACC(unsigned short* out, void* self, int idx);
extern "C" unsigned char fn_800CBB2C(void* self, int idx);
extern "C" u8 fn_800CBB64(u8* p, s32 idx);
extern "C" u16 fn_800CB2CC(u8* p, s32 idx, s32 b);
extern "C" J3DFogInfo fn_800CB8C8(u8* p, s32 idx);
extern "C" void fn_800CBA08(u16* param_1, u8* param_2, s32 param_3);
extern "C" void fn_800CBA88(unsigned int* out, void* self, int idx);
extern "C" void fn_800CB314(u32* out, u8* p, s32 idx, s32 b);
struct TevKColorWord {
    TevKColorWord(u32 rgba) : mRGBA(rgba) {}
    u32 mRGBA;
};
extern "C" TevKColorWord fn_800CB3D0(const J3DMaterialFactory* self, int idx, int no);
struct TevColorWords {
    TevColorWords(u32 first, u32 second) { mWords[0] = first; mWords[1] = second; }
    u32 mWords[2];
};
extern "C" TevColorWords fn_800CB360(const J3DMaterialFactory* self, int idx, int no);
struct J3DTevStageInfo {
    u8 _00[0x14];
};
extern "C" void* __ct__11J3DTevStageFRC15J3DTevStageInfo(void* out, u8* e);
struct J3DTevStage {
    J3DTevStage();
    J3DTevStage(const J3DTevStageInfo& info);

    u8 _00[8];
};
extern "C" J3DTevStage fn_800CB460(const J3DMaterialFactory* self, int idx, int stage);
extern "C" u8 fn_800CB5BC(u8* p, s32 idx);
extern "C" J3DIndTexMtx fn_800CB628(u8* p, s32 idx, s32 b);
extern "C" void fn_800CB5E4(u32* out, const J3DMaterialFactory* self, s32 idx, s32 stage);
extern "C" void fn_800CB6F0(J3DIndTevStage* out, u8* p, s32 idx, s32 stage);
extern "C" TevKColorWord fn_800CAEE0(const J3DMaterialFactory* self, int idx, int no);
extern "C" u8 fn_800CB15C(u8* p, s32 idx);
extern "C" void* fn_800CB1F4(const J3DMaterialFactory* self, int idx, int no);
struct J3DIndTexCoordScaleInfo;
struct J3DIndTexCoordScale;
extern "C" J3DColorChan fn_800CAF70(const J3DMaterialFactory* self, int idx, int no);
extern "C" J3DIndTexCoordScale fn_800CB884(const J3DMaterialFactory* self, s32 idx, s32 no);
extern "C" void __ct__14J3DIndTevStageFv(void* self);
extern "C" void __ct__13J3DGXColorS10Fv(void* self);
extern "C" void __ct__10J3DGXColorFv(void* self);

#include <types.h>

// Initializes the material factory by resolving each relative offset in a MAT3
// J3DMaterialBlock into a pointer to its corresponding material data table
// (matching the layout of J3DMaterialFactory in J3DMaterialFactory.h).
J3DMaterialFactory::J3DMaterialFactory(const J3DMaterialBlock& block)
{
    enum TableIndex {
        TABLE_IND_INIT_DATA = 0,
        TABLE_MATERIAL_COLORS = 1,
        TABLE_NUM_COLOR_CHANS = 2,
        TABLE_COLOR_CHAN_INFO = 3,
        TABLE_AMBIENT_COLORS = 4,
        TABLE_LIGHT_INFO = 5,
        TABLE_TEX_GEN_NUMS = 6,
        TABLE_TEX_COORD_INFO = 7,
        TABLE_TEX_COORD2_INFO = 8,
        TABLE_TEX_MTX_INFO = 9,
        TABLE_TEX_MTX_INFO2 = 10,
        TABLE_TEXTURE_REMAP = 11,
        TABLE_CULL_MODE_INFO = 12,
        TABLE_TEV_ORDER_INFO = 13,
        TABLE_TEV_COLORS = 14,
        TABLE_TEV_KCOLORS = 15,
        TABLE_TEV_STAGE_NUMS = 16,
        TABLE_TEV_STAGE_INFO = 17,
        TABLE_TEV_SWAP_MODE_INFO = 18,
        TABLE_TEV_SWAP_MODE_TABLE_INFO = 19,
        TABLE_FOG_INFO = 20,
        TABLE_ALPHA_COMP_INFO = 21,
        TABLE_BLEND_INFO = 22,
        TABLE_ZMODE_INFO = 23,
        TABLE_ZCOMPARE_INFO = 24,
        TABLE_DITHER_INFO = 25,
        TABLE_NBT_SCALE_INFO = 26
    };

    mMaterialNum = block.mNumMaterials;
    mInitData = fn_800CC070(&block, block.mMatEntryDataOffset); // JSUConvertOffsetToPtr<J3DMaterialInitData>
    mMatRemapTable = JSUConvertOffsetToPtr<u16>(&block, block.mMatRemapTableOffset);
    // Indirect texture data is only present if the offset lies more than 4 bytes past the string table.
    if (block.mIndTextureInfoOffset != NULL && (u32)block.mIndTextureInfoOffset - (u32)block.mStringTableOffset > 4) {
        unk_0C[TABLE_IND_INIT_DATA] = fn_800CC058(&block, block.mIndTextureInfoOffset); // JSUConvertOffsetToPtr<J3DIndInitData>
    } else {
        unk_0C[TABLE_IND_INIT_DATA] = NULL;
    }
    unk_0C[TABLE_CULL_MODE_INFO] = JSUConvertOffsetToPtr<GXCullMode>(&block, block.mCullModeInfoOffset);
    unk_0C[TABLE_MATERIAL_COLORS] = JSUConvertOffsetToPtr<GXColor>(&block, block.mMatColorsOffset);
    unk_0C[TABLE_NUM_COLOR_CHANS] = JSUConvertOffsetToPtr<u8>(&block, block.mNumColorChansOffset);
    unk_0C[TABLE_COLOR_CHAN_INFO] = fn_800CC040(&block, block.mColorChanInfoOffset); // JSUConvertOffsetToPtr<J3DColorChanInfo>
    unk_0C[TABLE_AMBIENT_COLORS] = JSUConvertOffsetToPtr<GXColor>(&block, block.mAmbientColorOffset);
    unk_0C[TABLE_LIGHT_INFO] = fn_800CC028(&block, block.mLightInfoOffset); // JSUConvertOffsetToPtr<J3DLightInfo>
    unk_0C[TABLE_TEX_GEN_NUMS] = JSUConvertOffsetToPtr<u8>(&block, block.mNumTexCoordsOffset);
    unk_0C[TABLE_TEX_COORD_INFO] = fn_800CC010(&block, block.mTexCoordInfoOffset); // JSUConvertOffsetToPtr<J3DTexCoordInfo>
    unk_0C[TABLE_TEX_COORD2_INFO] = fn_800CBFF8(&block, block.mTexCoord2InfoOffset); // JSUConvertOffsetToPtr<J3DTexCoord2Info>
    unk_0C[TABLE_TEX_MTX_INFO] = fn_800CBFE0(&block, block.mTexMtxInfoOffset); // JSUConvertOffsetToPtr<J3DTexMtxInfo>
    unk_0C[TABLE_TEX_MTX_INFO2] = fn_800CBFE0(&block, block.mTexMtxInfo2Offset); // JSUConvertOffsetToPtr<J3DTexMtxInfo>
    unk_0C[TABLE_TEXTURE_REMAP] = JSUConvertOffsetToPtr<u16>(&block, block.mTextureRemapTableOffset);
    unk_0C[TABLE_TEV_ORDER_INFO] = fn_800CBFC8(&block, block.mTevOrderInfoOffset); // JSUConvertOffsetToPtr<J3DTevOrderInfo>
    unk_0C[TABLE_TEV_COLORS] = JSUConvertOffsetToPtr<GXColorS10>(&block, block.mTevColorsOffset);
    unk_0C[TABLE_TEV_KCOLORS] = JSUConvertOffsetToPtr<GXColor>(&block, block.mTevKColorsOffset);
    unk_0C[TABLE_TEV_STAGE_NUMS] = JSUConvertOffsetToPtr<u8>(&block, block.mNumTevStagesOffset);
    unk_0C[TABLE_TEV_STAGE_INFO] = fn_800CBFB0(&block, block.mTevStageInfoOffset); // JSUConvertOffsetToPtr<J3DTevStageInfo>
    unk_0C[TABLE_TEV_SWAP_MODE_INFO] = fn_800CBF98(&block, block.mTevSwapModeInfoOffset); // JSUConvertOffsetToPtr<J3DTevSwapModeInfo>
    unk_0C[TABLE_TEV_SWAP_MODE_TABLE_INFO] = fn_800CBF80(&block, block.mTevSwapModeTableInfoOffset); // JSUConvertOffsetToPtr<J3DTevSwapModeTableInfo>
    unk_0C[TABLE_FOG_INFO] = fn_800CBF68(&block, block.mFogInfoOffset); // JSUConvertOffsetToPtr<J3DFogInfo>
    unk_0C[TABLE_ALPHA_COMP_INFO] = fn_800CBF50(&block, block.mAlphaCompInfoOffset); // JSUConvertOffsetToPtr<J3DAlphaCompInfo>
    unk_0C[TABLE_BLEND_INFO] = fn_800CBF38(&block, block.mBlendInfoOffset); // JSUConvertOffsetToPtr<J3DBlendInfo>
    unk_0C[TABLE_ZMODE_INFO] = fn_800CBF20(&block, block.mZModeInfoOffset); // JSUConvertOffsetToPtr<J3DZModeInfo>
    unk_0C[TABLE_ZCOMPARE_INFO] = JSUConvertOffsetToPtr<u8>(&block, block.mZCompareInfoOffset);
    unk_0C[TABLE_DITHER_INFO] = JSUConvertOffsetToPtr<u8>(&block, block.mDitherInfoOffset);
    unk_0C[TABLE_NBT_SCALE_INFO] = fn_800CBF08(&block, block.mNBTScaleInfoOffset); // JSUConvertOffsetToPtr<J3DNBTScaleInfo>
    mDisplayLists = NULL;
    mPatchInfo = NULL;
    mCurrMtxInfo = NULL;
    mPEModes = NULL;
}

J3DMaterialFactory::J3DMaterialFactory(const J3DMaterialDLBlock& block)
{
    mMaterialNum = block.mEntries;
    mInitData = NULL;
    mDisplayLists = fn_800CBEF0(&block, block.mPacketOffset);
    mPatchInfo = fn_800CBED8(&block, block.mSubPacketLocationOffset);
    mCurrMtxInfo = fn_800CBEC0(&block, block.mMatrixIndexOffset);
    mPEModes = JSUConvertOffsetToPtr<u8>(&block, block.mPixelEngineModesOffset);
}

u32 J3DMaterialFactory::countUniqueMaterials()
{
    u32 count = 0;
    s32 max = -1;
    for (u16 i = 0; i < mMaterialNum; i++) {
        u16 id = mMatRemapTable[i];
        if (max < id) {
            max = id;
            count++;
        }
    }
    return count;
}

J3DMaterial* J3DMaterialFactory::create(J3DMaterial* material, MaterialType type, int idx, u32 flags) const
{
    switch (type) {
    case NORMAL:
        material = fn_800C92E8(this, material, idx, flags);
        break;
    case LOCKED:
        material = J3DMaterialFactory_createLockedMaterial(this, material, idx, flags);
        break;
    case PATCHED:
        material = fn_800C9D20(this, material, idx, flags);
        break;
    }
    return material;
}

extern "C" void* createTexGenBlock__11J3DMaterialFUl(u32);
extern "C" void* createTevBlock__11J3DMaterialFi(int);
extern "C" J3DNBTScale fn_800CBB9C(const J3DMaterialFactory* self, int idx);
extern "C" TevKColorWord fn_800CB104(const J3DMaterialFactory* self, int idx, int no);
struct J3DTevSwapModeTable;
extern "C" J3DTevSwapModeTable fn_800CB520(const J3DMaterialFactory* self, int idx, int stage);
inline u32 J3DMaterialFactory::countTexGens(int idx) const
{
    u8* init = (u8*)mInitData + mMatRemapTable[idx] * 0x14c;
    if (init[3] != 0xff) {
        return ((u8*)unk_0C[6])[init[3]];
    }
    return 0;
}

inline u32 J3DMaterialFactory::countStages(int idx) const
{
    u8* init = (u8*)mInitData + mMatRemapTable[idx] * 0x14c;
    u32 manualCount = 0;
    u32 storedCount = 0;
    if (init[4] != 0xff) {
        storedCount = ((u8*)unk_0C[16])[init[4]];
    }

    for (int i = 0; i < 8; i++) {
        if (((u16*)(init + 0x84))[i] != 0xffff) {
            manualCount++;
        }
    }

    if (storedCount != manualCount && manualCount != 0) {
        return (storedCount > manualCount) ? storedCount : manualCount;
    }
    return storedCount;
}

extern "C" J3DMaterial* fn_800C92E8(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags) {
    u32 nTev, colorFlag, nTex, peFlag, texFlag, indFlag, nTexNo;
    u8 nInd;
    u8 swapAlpha;
    u8 swapColor;
    J3DFogInfo fog;
    J3DIndTexMtxInfo imtx;
    J3DNBTScaleInfo nbtCopy, nbt;
    u32 texCoordCopy[2], stageCopy[2], stage[2], color[2], texCoord[2];
    u16 alpha[2];
    unsigned int blend;
    u32 orderCopy, order, kcolor;
    s32 ambient, matcolor;
    u32 indOrderCopy, indOrder, indScale, indStageCopy, indStage;
    u16 chanCopy[2], zCopy[2], z[2], chan[2];
    u8 kselCopy[4], ksel[4];
    if (self->mDisplayLists != 0) return J3DMaterialFactory_createLockedMaterial(self,material,idx,flags);
    u32 stages=self->countStages(idx);
    nTev=(flags>>16)&0x1f;
    if (stages>nTev) nTev=stages;
    nTexNo=nTev<=8?nTev:8;
    nTex=self->countTexGens(idx);
    colorFlag=flags&0xc0000000;
    texFlag=nTex>4?0:flags&0x0c000000;
    peFlag=flags&0x30000000;
    indFlag=(flags & 0x01000000)>>24;
    if (!material) {
        material=(J3DMaterial*)operator new(0x4c);
        if (material) {
            *(void**)material=__vt__11J3DMaterial;
            material->mCurrentMtx.mMtxIdxRegA=0x3cf3cf00;
            material->mCurrentMtx.mMtxIdxRegB=0x00f3cf3c;
            material->initialize();
        }
    }
    *(void**)((u8*)material + 0x24)=createColorBlock__11J3DMaterialFUl(colorFlag);
    *(void**)((u8*)material + 0x28)=createTexGenBlock__11J3DMaterialFUl(texFlag);
    *(void**)((u8*)material + 0x2c)=createTevBlock__11J3DMaterialFi((u16)nTev);
    *(void**)((u8*)material + 0x30)=createIndBlock__11J3DMaterialFi(indFlag);
    *(void**)((u8*)material + 0x34)=createPEBlock__11J3DMaterialFUlUl(peFlag,((u8*)self->mInitData)[self->mMatRemapTable[idx]*0x14c]);
    *(u16*)((u8*)material+0x14)=idx;
    *(u32*)((u8*)material+0x10)=((u8*)self->mInitData)[self->mMatRemapTable[idx]*0x14c];
    ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v18(((u8 (*)(const J3DMaterialFactory*, int))fn_800CAF38)(self,idx));
    ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v27(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB28C)(self,idx));
    ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v15(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB15C)(self,idx));
    ((void (*)(void*, const J3DMaterialFactory*, int))fn_800CBB9C)(&nbt,self,idx);
    ((u32*)&nbtCopy)[0]=((u32*)&nbt)[0];
    ((u32*)&nbtCopy)[1]=((u32*)&nbt)[1];
    ((u32*)&nbtCopy)[2]=((u32*)&nbt)[2];
    ((u32*)&nbtCopy)[3]=((u32*)&nbt)[3];
    ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v22(&nbtCopy);
    ((void (*)(void*,const J3DMaterialFactory*,int))fn_800CB8C8)(&fog,self,idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v10(&fog);
    ((void (*)(void*, const J3DMaterialFactory*, int))fn_800CBA08)(alpha,self,idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v14(alpha);
    fn_800CBA88(&blend,(void*)self,idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v17(&blend);
    fn_800CBACC(z,(void*)self,idx);
    zCopy[0]=z[0];
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v20(zCopy);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v23(fn_800CBB2C((void*)self,idx));
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v26(((u8 (*)(const J3DMaterialFactory*, int))fn_800CBB64)(self,idx));
    ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v37(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB428)(self,idx));
    for(u8 i=0;i<nTexNo;i++) {
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v19(i,((u16 (*)(const J3DMaterialFactory*, int, int))fn_800CB2CC)(self,idx,i));
    }
    for(u8 i=0;i<nTev;i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB314)(&order,self,idx,i); orderCopy=order;
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v22(i, &orderCopy);
    }
    u32 no;
    u16* swap;
    u8 i;
    u8* data=(u8*)self->mInitData;
    for(i=0;i<nTev;i++) {
        u8* entry=data+self->mMatRemapTable[idx]*0x14c;
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB460)(stage,self,idx,i);
        no=i;
        stageCopy[0]=stage[0];stageCopy[1]=stage[1];
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v40(no, stageCopy);
        swap=(u16*)(entry+0x104+no*2);
        if (*swap!=0xffff) {
            swapAlpha=((u8*)self->unk_0C[18])[*swap*4+1];
            u8* st=((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v41(no);
            st[7]=(st[7]&~0xc)|(swapAlpha<<2);
            u8* swapTable=(u8*)self->unk_0C[18];
            swapColor=swapTable[*swap*4];
            st=((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v41(no);
            st[7]=(st[7]&~3)|swapColor;
        }
    }
    for(u8 i=0;i<4;i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB3D0)(&kcolor,self,idx,i);
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v28(i, &kcolor);
    }
    for(u8 i=0;i<4;i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB360)(color,self,idx,i);
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v25(i, color);
    }
    for(u8 i=0;i<4;i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB520)(ksel,self,idx,i);kselCopy[0]=ksel[0];
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v45(i, kselCopy);
    }
    for(u8 i=0;i<2;i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB104)(&ambient,self,idx,i);
        ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v16(i, &ambient);
    }
    for(u8 i=0;i<2;i++) {
        ((void (*)(void*,const J3DMaterialFactory*,int,int))fn_800CAEE0)(&matcolor,self,idx,i);
        ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v13(i, &matcolor);
    }
    for(u8 i=0;i<4;i++) {
        ((void (*)(void*,const J3DMaterialFactory*,int,int))fn_800CAF70)(chan,self,idx,i);
        chanCopy[0]=chan[0];
        ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v21(i, chanCopy);
    }
    for(u8 i=0;i<nTex;i++) {
        ((void (*)(u32*,const J3DMaterialFactory*,int,int))fn_800CB194)(texCoord,self,idx,i);
        texCoordCopy[0]=texCoord[0];*(u16*)&texCoordCopy[1]=*(u16*)&texCoord[1];
        ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v17(i, texCoordCopy);
    }
    for(u8 i=0;i<8;i++) {
        ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v19(i,((void* (*)(const J3DMaterialFactory*, int, int))fn_800CB1F4)(self,idx,i));
    }
    u8* tevInit=(u8*)self->mInitData+self->mMatRemapTable[idx]*0x14c;
    for(u8 i=0;i<nTev;i++) {
        u32 no=i;
        u8 v=tevInit[0x9c+no];
        if(v!=0xff) ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v31(no,v);
        else ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v31(no,0xc);
    }
    for(u8 i=0;i<nTev;i++) {
        u32 no=i;
        u8 v=tevInit[0xac+no];
        if(v!=0xff) ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v34(no,v);
        else ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v34(no,0x1c);
    }
    if(self->unk_0C[0]) {
        nInd=((u8 (*)(const J3DMaterialFactory*, int))fn_800CB5BC)(self,idx);
        ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v7(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB5BC)(self,idx));
        for(u8 i=0;i<nInd;i++) {
            ((void (*)(void*,const J3DMaterialFactory*,int,int))fn_800CB628)(&imtx,self,idx,i);
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v13(i, &imtx);
        }
        for(u8 i=0;i<nInd;i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB5E4)(&indOrder,self,idx,i);indOrderCopy=indOrder;
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v9(i, &indOrderCopy);
        }
        for(u8 i=0;i<nInd;i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB884)((J3DIndTexCoordScaleInfo*)&indScale,self,idx,i);
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v16(i, &indScale);
        }
        for(u8 i=0;i<nTev;i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB6F0)((J3DIndTevStage*)&indStage,self,idx,i);indStageCopy=indStage;
            ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v48(i, &indStageCopy);
        }
    }
    return material;
}

extern "C" void fn_800C9CF4(void)
{
}

extern "C" void fn_800C9CF8() {
}

extern "C" void fn_800C9CFC(void) {
}

extern "C" void fn_800C9D00(void) {}

extern "C" void fn_800C9D04(void) {
}

extern "C" void fn_800C9D08(void) {
}

extern "C" s32 fn_800C9D0C(void) {
    return 0;
}

extern "C" void fn_800C9D14(void) {
}

extern "C" void fn_800C9D18(void) {}

extern "C" s32 lbl_8053BC74;
extern "C" void fn_800C9D1C(void) {
}

struct J3DTexCoord {
    J3DTexCoord();
    u16 mData[3];
};
struct J3DTevOrder {
    J3DTevOrder();
    u8 mData[4];
};
struct J3DGXColorS10 {
    J3DGXColorS10();
    s16 r, g, b, a;
};
struct J3DGXColor {
    J3DGXColor();
    u8 r, g, b, a;
};

class J3DColorBlockNull : public J3DColorBlock {
public:
    J3DColorBlockNull() {}

    virtual void v2();
};

class J3DTexGenBlockNull : public J3DTexGenBlock {
public:
    J3DTexGenBlockNull() {}

    virtual void v2();
};

class J3DTevBlockNull : public J3DTevBlock {
public:
    J3DTevBlockNull() { initialize(); }

    virtual void v2();
    void initialize();

    u32 mTevStageOffset; // _04
};

class J3DPEBlockNull : public J3DPEBlock {
public:
    J3DPEBlockNull() {}

    virtual void v2();
};

class J3DTexGenBlockPatched : public J3DTexGenBlock {
public:
    J3DTexGenBlockPatched() { initialize(); }
    virtual void v2();
    void initialize();

    u32 mTexGenNum;           // _04
    J3DTexCoord mTexCoord[8]; // _08
    void* mTexMtx[8];         // _38
    u32 mTexMtxOffset;        // _58
};

class J3DTevBlockPatched : public J3DTevBlock {
public:
    J3DTevBlockPatched() { initialize(); }
    virtual void v2();
    void initialize();

    u8 _04[0x18 - 0x04];
    J3DTevOrder mTevOrder[8];       // _18
    J3DTevStage mTevStage[8];       // _38
    J3DIndTevStage mIndTevStage[8]; // _78
    J3DGXColorS10 mTevColor[4];     // _98
    J3DGXColor mTevKColor[4];       // _B8
    u8 _C8[0xD8 - 0xC8];
};

extern "C" J3DMaterial* fn_800C9D20(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags)
{
    J3DFogInfo fog;
    J3DIndTexMtxInfo imtx;
    u32 texCoordCopy[2], color[2], stageCopy[2], stage[2], texCoord[2];
    u16 alpha[2];
    unsigned int blend;
    u32 orderCopy, order, kcolor;
    s32 matcolor;
    u32 indOrderCopy, indOrder, indScale, indStageCopy, indStage;
    u16 chanCopy[2], zCopy[2], z[2], chan[2];
    u8 nTev;
    u8 nInd;
    u8 swapAlpha;
    u8 swapColor;
    if (!material) {
        material = new J3DPatchedMaterial;
    }
    bool indFlag = (flags & 0x03000000) != 0;
    *(void**)((u8*)material + 0x24) = createColorBlock__11J3DMaterialFUl(0x40000000);
    *(void**)((u8*)material + 0x28) = new J3DTexGenBlockPatched;
    *(void**)((u8*)material + 0x2c) = new J3DTevBlockPatched;
    *(void**)((u8*)material + 0x30) = createIndBlock__11J3DMaterialFi(indFlag);
    *(void**)((u8*)material + 0x34) = createPEBlock__11J3DMaterialFUlUl(0x10000000, ((u8*)self->mInitData)[self->mMatRemapTable[idx] * 0x14c]);
    *(u16*)((u8*)material + 0x14) = idx;
    *(u32*)((u8*)material + 0x10) = ((u8*)self->mInitData)[self->mMatRemapTable[idx] * 0x14c];
    ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v37(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB428)(self, idx));
    ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v18(((u8 (*)(const J3DMaterialFactory*, int))fn_800CAF38)(self, idx));
    ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v27(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB28C)(self, idx));
    ((void (*)(void*, const J3DMaterialFactory*, int))fn_800CB8C8)(&fog, self, idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v10(&fog);
    ((void (*)(void*, const J3DMaterialFactory*, int))fn_800CBA08)(alpha, self, idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v14(alpha);
    fn_800CBA88(&blend, (void*)self, idx);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v17(&blend);
    fn_800CBACC(z, (void*)self, idx);
    zCopy[0] = z[0];
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v20(zCopy);
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v23(fn_800CBB2C((void*)self, idx));
    ((J3DPEBlock*)*(void**)((u8*)material + 0x34))->v26(((u8 (*)(const J3DMaterialFactory*, int))fn_800CBB64)(self, idx));
    nTev = ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v38();
    for (u8 i = 0; i < 8; i++) {
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v19(i, ((u16 (*)(const J3DMaterialFactory*, int, int))fn_800CB2CC)(self, idx, i));
    }
    for (u8 i = 0; i < nTev; i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB314)(&order, self, idx, i);
        orderCopy = order;
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v22(i, &orderCopy);
    }
    for (u8 i = 0; i < 4; i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB3D0)(&kcolor, self, idx, i);
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v28(i, &kcolor);
    }
    for (u8 i = 0; i < 4; i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB360)(color, self, idx, i);
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v25(i, color);
    }
    u32 no;
    u16* swap;
    for (u8 i = 0; i < nTev; i++) {
        u8* entry = (u8*)self->mInitData + self->mMatRemapTable[idx] * 0x14c;
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB460)(stage, self, idx, i);
        no = i;
        stageCopy[0] = stage[0];
        stageCopy[1] = stage[1];
        ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v40(no, stageCopy);
        swap = (u16*)(entry + 0x104 + no * 2);
        if (*swap != 0xffff) {
            swapAlpha = ((u8*)self->unk_0C[18])[*swap * 4 + 1];
            u8* st = ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v41(no);
            st[7] = (st[7] & ~0xc) | (swapAlpha << 2);
            u8* swapTable = (u8*)self->unk_0C[18];
            swapColor = swapTable[*swap * 4];
            st = ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v41(no);
            st[7] = (st[7] & ~3) | swapColor;
        }
    }
    u8* tevInit = (u8*)self->mInitData + self->mMatRemapTable[idx] * 0x14c;
    for (u8 i = 0; i < nTev; i++) {
        u32 n = i;
        u8 v = tevInit[0x9c + n];
        if (v != 0xff) ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v31(n, v);
        else ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v31(n, 0xc);
    }
    for (u8 i = 0; i < 2; i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CAEE0)(&matcolor, self, idx, i);
        ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v13(i, &matcolor);
    }
    for (u8 i = 0; i < 4; i++) {
        ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CAF70)(chan, self, idx, i);
        chanCopy[0] = chan[0];
        ((J3DColorBlock*)*(void**)((u8*)material + 0x24))->v21(i, chanCopy);
    }
    u8* init = (u8*)self->mInitData + self->mMatRemapTable[idx] * 0x14c;
    u32 nTex;
    if (init[3] != 0xff) nTex = ((u8*)self->unk_0C[6])[init[3]];
    else nTex = 0;
    ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v15(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB15C)(self, idx));
    for (u8 i = 0; i < 8; i++) {
        ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v19(i, ((void* (*)(const J3DMaterialFactory*, int, int))fn_800CB1F4)(self, idx, i));
    }
    for (u8 i = 0; i < nTex; i++) {
        ((void (*)(u32*, const J3DMaterialFactory*, int, int))fn_800CB194)(texCoord, self, idx, i);
        texCoordCopy[0] = texCoord[0];
        *(u16*)&texCoordCopy[1] = *(u16*)&texCoord[1];
        ((J3DTexGenBlock*)*(void**)((u8*)material + 0x28))->v17(i, texCoordCopy);
    }
    if (indFlag && self->unk_0C[0]) {
        nInd = ((u8 (*)(const J3DMaterialFactory*, int))fn_800CB5BC)(self, idx);
        ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v7(((u8 (*)(const J3DMaterialFactory*, int))fn_800CB5BC)(self, idx));
        for (u8 i = 0; i < nInd; i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB628)(&imtx, self, idx, i);
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v13(i, &imtx);
        }
        for (u8 i = 0; i < nInd; i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB5E4)(&indOrder, self, idx, i);
            indOrderCopy = indOrder;
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v9(i, &indOrderCopy);
        }
        for (u8 i = 0; i < nInd; i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB884)(&indScale, self, idx, i);
            ((J3DIndBlock*)*(void**)((u8*)material + 0x30))->v16(i, &indScale);
        }
        for (u8 i = 0; i < nTev; i++) {
            ((void (*)(void*, const J3DMaterialFactory*, int, int))fn_800CB6F0)(&indStage, self, idx, i);
            indStageCopy = indStage;
            ((J3DTevBlock*)*(void**)((u8*)material + 0x2c))->v48(i, &indStageCopy);
        }
    }
    return material;
}

extern "C" void** __dt__11J3DMaterialFv(void** param_1, short param_2)
{
    if (param_1 != NULL) {
        *param_1 = __vt__11J3DMaterial;
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

void J3DMaterialFactory::modifyPatchedCurrentMtx(J3DMaterial* material, int idx) const {
    struct TexCoord {
        u8 mTexGenType;
        u8 mTexGenSrc;
        u8 mTexGenMtx;
        u8 pad;
        u16 mTexMtxReg;
        TexCoord() {
            *(u32*)this = j3dDefaultTexCoordInfo[0];
            mTexMtxReg = mTexGenMtx;
        }
        u8 getTexGenMtx() { return mTexGenMtx; }
    };
    struct CurrentMtx {
        u32 mA;
        u32 mB;
        void setCurrentTexMtx(u8 p1, u8 p2, u8 p3, u8 p4, u8 p5, u8 p6, u8 p7, u8 p8) {
            mA = (p1 << 6) | (p2 << 12) | (p3 << 18) | (p4 << 24);
            mB = p5 | (p6 << 6) | (p7 << 12) | (p8 << 18);
        }
    };
    TexCoord coord[8];
    u32 tmp[2];
    u32 count;
    u8 gen = ((u8*)mInitData)[mMatRemapTable[idx] * 0x14c + 3];
    if (gen != 0xff) {
        count = (*(u8**)((u8*)this + 0x24))[gen];
    } else {
        count = 0;
    }
    for (u8 i = 0; i < count; i++) {
        ((void (*)(u32*, const J3DMaterialFactory*, int, int))fn_800CB194)(tmp, this, idx, i);
        *(u32*)&coord[i] = tmp[0];
    }
    ((CurrentMtx*)((u8*)material + 0x40))->setCurrentTexMtx(
        coord[0].getTexGenMtx(), coord[1].getTexGenMtx(), coord[2].getTexGenMtx(), coord[3].getTexGenMtx(),
        coord[4].getTexGenMtx(), coord[5].getTexGenMtx(), coord[6].getTexGenMtx(), coord[7].getTexGenMtx());
}

#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" J3DMaterial* J3DMaterialFactory_createLockedMaterial(const J3DMaterialFactory* factory, J3DMaterial* material, int materialIndex, u32 flags)
{
    // Bind the locked material to its patch offsets and prebuilt display list.
    struct Patch {
        static const J3DMaterialPatchInfo* get(const J3DMaterialFactory* factory, int index) {
            const J3DMaterialPatchInfo* patch;
            index *= (int)sizeof(J3DMaterialPatchInfo);
            patch = (const J3DMaterialPatchInfo*)factory->mPatchInfo;
            patch = (const J3DMaterialPatchInfo*)((u32)patch + index);
            return patch;
        }
    };
    if (material == NULL) {
        material = new J3DLockedMaterial;
        *(void**)((u8*)material + 0x24) = new J3DColorBlockNull;
        *(void**)((u8*)material + 0x28) = new J3DTexGenBlockNull;
        *(void**)((u8*)material + 0x2c) = new J3DTevBlockNull;
        *(void**)((u8*)material + 0x30) = new J3DIndBlockNull;
        *(void**)((u8*)material + 0x34) = new J3DPEBlockNull;
        *(u16*)((u8*)material + 0x14) = materialIndex;
        *(u32*)((u8*)material + 0x10) = factory->mPEModes[materialIndex];
    }
    *(J3DCurrentMtxInfo*)&material->mCurrentMtx = ((J3DCurrentMtxInfo*)factory->mCurrMtxInfo)[materialIndex];
    (*(J3DColorBlock**)((u8*)material + 0x24))->v31(((J3DMaterialPatchInfo*)factory->mPatchInfo)[materialIndex].color);
    (*(J3DColorBlock**)((u8*)material + 0x24))->v32(Patch::get(factory, materialIndex)->colorSize);
    (*(J3DTexGenBlock**)((u8*)material + 0x28))->v25(Patch::get(factory, materialIndex)->texGen);
    (*(J3DTevBlock**)((u8*)material + 0x2c))->v52(Patch::get(factory, materialIndex)->tev);
    (*(J3DTevBlock**)((u8*)material + 0x2c))->v53(Patch::get(factory, materialIndex)->tevSize);
    (*(J3DPEBlock**)((u8*)material + 0x34))->v29(Patch::get(factory, materialIndex)->pe);
    if (*(void**)((u8*)material + 0x48) == NULL) {
        void** displayList = (void**)operator new(0x10);
        if (displayList != NULL) {
            displayList[0] = NULL;
            displayList[1] = NULL;
            displayList[2] = NULL;
            displayList[3] = NULL;
        }
        *(void***)((u8*)material + 0x48) = displayList;
        u32* entry = (u32*)factory->mDisplayLists + materialIndex * 2;
        (*(J3DDisplayListObj**)((u8*)material + 0x48))->setSingleDisplayList((void*)(entry[0] + (u32)entry), entry[1]);
    }
    return material;
}
extern "C" void fn_800CAAA8(void) {
}

extern "C" void fn_800CAAAC(void* a, s32 v) {
    *(s32*)((u8*)a + 0x4) = v;
}

size_t J3DMaterialFactory::calcSize(J3DMaterial* mat, MaterialType type, int idx, u32 flags) const {
    size_t size = 0;
    switch (type) {
    case NORMAL:
        size = calcSizeNormalMaterial(mat, idx, flags);
        break;
    case LOCKED:
        size = calcSizeLockedMaterial(mat, idx, flags);
        break;
    case PATCHED:
        size = calcSizePatchedMaterial(mat, idx, flags);
        break;
    }
    return size;
}

#pragma opt_propagation on
static inline u32 countMaterialStages(const J3DMaterialFactory* self, int idx)
{
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    u32 manualCount = 0;
    u32 storedCount = 0;
    if (((u8*)initData)[4] != 0xff) {
        storedCount = ((u8*)self->unk_0C[16])[((u8*)initData)[4]];
    }
    u16* texNo = (u16*)((u8*)initData + 0x84);
    if (texNo[0] != 0xffff) manualCount++;
    if (texNo[1] != 0xffff) manualCount++;
    if (texNo[2] != 0xffff) manualCount++;
    if (texNo[3] != 0xffff) manualCount++;
    if (texNo[4] != 0xffff) manualCount++;
    if (texNo[5] != 0xffff) manualCount++;
    if (texNo[6] != 0xffff) manualCount++;
    if (texNo[7] != 0xffff) manualCount++;
    if (storedCount != manualCount && manualCount != 0) {
        return storedCount > manualCount ? storedCount : manualCount;
    }
    return storedCount;
}

static inline u32 getMaterialTevStageNum(u32 stages, u32 flags)
{
    u32 stageNum = (flags >> 16) & 0x1f;
    if (stages > stageNum) {
        stageNum = stages;
    }
    return stageNum;
}

static inline u32 getMaterialColorFlag(u32 flags) { return flags & 0xc0000000; }
static inline u32 getMaterialPEFlag(u32 flags) { return flags & 0x30000000; }

static inline u32 getMaterialTexGenFlag(u32 texGenNum, u32 flags)
{
    return texGenNum > 4 ? 0 : flags & 0x0c000000;
}

static inline u32 getMaterialTexGenNum(const J3DMaterialFactory* self, int idx)
{
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (((u8*)initData)[3] != 0xff) {
        return ((u8*)self->unk_0C[6])[((u8*)initData)[3]];
    }
    return 0;
}

// Returns the bytes needed to build material idx: the J3DMaterial itself (unless one is passed in), its
// color, tex gen, TEV, indirect and pixel blocks sized by the load flags, and a J3DTexMtx for each of
// the 8 texture matrix slots in use. With display lists the material is a locked one, sized elsewhere.
extern "C" u32 calcSizeNormalMaterial__18J3DMaterialFactoryCFP11J3DMaterialiUl(const J3DMaterialFactory* self, J3DMaterial* material, int idx, u32 flags) {
    enum {
        MATERIAL_SIZE = 0x4c,
        TEX_MTX_SIZE = 0x94,
        INIT_DATA_SIZE = 0x14c,
        INIT_TEX_MTX_INDEX = 0x48, // u16 per slot in the init data
        NO_INDEX = 0xffff,
        FLAG_INDIRECT = 0x01000000
    };
    u32 size = 0;
    if (self->mDisplayLists != NULL) {
        return calcSizeLockedMaterial__18J3DMaterialFactoryCFP11J3DMaterialiUl((void*)self, material, idx, flags);
    }
    u32 tevStageNum = getMaterialTevStageNum(countMaterialStages(self, idx), flags);
    u32 texGenNum = getMaterialTexGenNum(self, idx);
    u32 texGenFlags = getMaterialTexGenFlag(texGenNum, flags);
    u32 colorFlags = getMaterialColorFlag(flags);
    u32 peFlags = getMaterialPEFlag(flags);
    u32 indFlag = (flags & FLAG_INDIRECT) ? 1 : 0;
    if (material == NULL) {
        size = MATERIAL_SIZE;
    }
    size += calcSizeColorBlock__11J3DMaterialFUl(colorFlags);
    size += calcSizeTexGenBlock__11J3DMaterialFUl(texGenFlags);
    size += calcSizeTevBlock__11J3DMaterialFi((u16)tevStageNum);
    size += calcSizeIndBlock__11J3DMaterialFi(indFlag);
    // the init data's first byte is the pixel engine mode
    size += calcSizePEBlock__11J3DMaterialFUlUl(peFlags, ((u8*)self->mInitData)[self->mMatRemapTable[idx] * INIT_DATA_SIZE]);
    u8* initData = (u8*)self->mInitData + self->mMatRemapTable[idx] * INIT_DATA_SIZE;
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 2) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 4) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 6) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 8) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 10) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 12) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    if (*(u16*)(initData + INIT_TEX_MTX_INDEX + 14) != NO_INDEX) {
        size += TEX_MTX_SIZE;
    }
    return size;
}
#pragma opt_propagation reset
extern "C" u32 calcSizeColorBlock__11J3DMaterialFUl(u32);
extern "C" u32 calcSizeIndBlock__11J3DMaterialFi(int);
extern "C" u32 calcSizePEBlock__11J3DMaterialFUlUl(u32, u32);
#pragma opt_propagation off
extern "C" u32 calcSizePatchedMaterial__18J3DMaterialFactoryCFP11J3DMaterialiUl(u8* p, void* mat, int idx, u32 flags) {
    u32 baseSize = 0;
    if (mat == NULL) {
        baseSize = 0x4c;
    }
    int ind = (flags & 0x03000000) ? 1 : 0;
    baseSize += calcSizeColorBlock__11J3DMaterialFUl(0x40000000);
    baseSize += 0x134;
    u32 size = baseSize;
    size += calcSizeIndBlock__11J3DMaterialFi(ind);
    size += calcSizePEBlock__11J3DMaterialFUlUl(0x10000000, *(u8*)(*(u8**)(p + 4) + ((u16*)*(u8**)(p + 8))[idx] * 0x14c));
    u8* cur = *(u8**)(p + 4) + ((u16*)*(u8**)(p + 8))[idx] * 0x14c;
    if (*(u16*)(cur + 0x48) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x4a) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x4c) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x4e) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x50) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x52) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x54) != 0xffff) {
        size += 0x94;
    }
    if (*(u16*)(cur + 0x56) != 0xffff) {
        size += 0x94;
    }
    return size;
}
#pragma opt_propagation reset
extern "C" s32 calcSizeLockedMaterial__18J3DMaterialFactoryCFP11J3DMaterialiUl(void* self, void* mat, s32 idx, u32 flags) {
    s32 result = 0;
    if (mat == 0) {
        result = 100;
    }
    return result + 0x10;
}

extern "C" TevKColorWord fn_800CAEE0(const J3DMaterialFactory* self, int idx, int no) {
    GXColor dflt = *(GXColor*)&lbl_8053BC70;
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (initData->mMatColorIndex[no] != 0xffff) {
        return TevKColorWord(((u32*)self->unk_0C[1])[initData->mMatColorIndex[no]]);
    }
    return TevKColorWord(*(u32*)&dflt);
}

extern "C" u8 fn_800CAF38(u8* p, s32 idx) {
    u8 b = *(u8*)(*(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c + 2);
    if (b != 0xff) {
        return (*(u8**)(p + 0x14))[b];
    }
    return 0;
}

extern "C" J3DColorChan fn_800CAF70(const J3DMaterialFactory* self, int idx, int no)
{
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (initData->mColorChanControlIndex[no] != 0xffff) {
        J3DColorChanInfo* chanInfo = *(J3DColorChanInfo**)((u8*)self + 0x18);
        return J3DColorChan(chanInfo[initData->mColorChanControlIndex[no]]);
    }
    return J3DColorChan();
}

extern "C" TevKColorWord fn_800CB104(const J3DMaterialFactory* self, int idx, int no) {
    GXColor dflt = *(GXColor*)&lbl_8053BC74;
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (initData->mAmbientColorIndex[no] != 0xffff) {
        return TevKColorWord(((u32*)self->unk_0C[4])[initData->mAmbientColorIndex[no]]);
    }
    return TevKColorWord(*(u32*)&dflt);
}

extern "C" u8 fn_800CB15C(u8* p, s32 idx) {
    u8 b = *(u8*)(*(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c + 3);
    if (b != 0xff) {
        return (*(u8**)(p + 0x24))[b];
    }
    return 0;
}

extern u32 j3dDefaultTexCoordInfo[];
extern "C" void fn_800CB194(u32* out, u8* p, s32 idx, s32 b) {
    u16* tbl = (u16*)(*(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c + 0x28);
    if (tbl[b] != 0xffff) {
        *out = (*(u32**)(p + 0x28))[tbl[b]];
        ((u16*)out)[2] = ((u8*)out)[2];
        return;
    }
    *out = j3dDefaultTexCoordInfo[0];
    ((u16*)out)[2] = ((u8*)out)[2];
}

extern "C" void* __nw__FUl(u32);
extern "C" void __as__13J3DTexMtxInfoFRC13J3DTexMtxInfo(void*, const void*);
#pragma opt_propagation off
extern "C" void* fn_800CB1F4(const J3DMaterialFactory* self, int idx, int b) {
    u16* ids = self->mMatRemapTable;
    u8* base = (u8*)self->mInitData;
    void* ret;
    u32 materialOffset = ids[idx] * 0x14c + 0x48;
    u32 off = materialOffset + b * 2;
    void* result = NULL;
    if (*(u16*)(base + off) != 0xffff) {
        ret = __nw__FUl(0x94);
        if (ret != NULL) {
            __as__13J3DTexMtxInfoFRC13J3DTexMtxInfo(ret, (u8*)self->unk_0C[9] + *(u16*)(base + off) * 0x64);
        }
        result = ret;
    }
    return result;
}

#pragma opt_propagation reset
extern "C" u8 fn_800CB28C(u8* p, s32 idx) {
    u8 b = *(u8*)(*(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c + 1);
    if (b != 0xff) {
        return (*(u32**)(p + 0x3c))[b];
    }
    return 0xff;
}

extern "C" u16 fn_800CB2CC(u8* p, s32 idx, s32 b) {
    u8* data = (u8*)&((J3DMaterialInitData*)*(void**)(p + 4))[(*(u16**)(p + 8))[idx]] + 0x84;
    u16 v = *(u16*)(data + b * 2);
    if (v != 0xffff) return (*(u16**)(p + 0x38))[v];
    return 0xffff;
}

extern unsigned int j3dDefaultTevOrderInfoNull;
extern "C" void fn_800CB314(u32* out, u8* p, s32 idx, s32 b) {
    J3DMaterialInitData* data = &(*(J3DMaterialInitData**)(p + 4))[(*(u16**)(p + 8))[idx]];
    if (data->mTevOrderInfoIndex[b] != 0xffff) {
        *out = (*(u32**)(p + 0x40))[data->mTevOrderInfoIndex[b]];
        return;
    }
    *out = j3dDefaultTevOrderInfoNull;
}

struct FsaTevColorS10 {
    u32 rg, ba;
};
extern u32 lbl_80543F08;
extern u32 lbl_80543F0C;
extern u32 lbl_8053BC78;
extern "C" void* __ct__11J3DTevStageFRC15J3DTevStageInfo(void* out, u8* e);
extern "C" void __ct__11J3DTevStageFv(void* self);
extern "C" TevColorWords fn_800CB360(const J3DMaterialFactory* self, int idx, int no) {
    u32 defaultColor[2];
    defaultColor[0] = lbl_80543F08;
    defaultColor[1] = lbl_80543F0C;
    J3DMaterialInitData* data = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (((u16*)data->_DC)[no] != 0xffff) {
        return ((TevColorWords*)self->unk_0C[14])[((u16*)data->_DC)[no]];
    }
    return *(TevColorWords*)defaultColor;
}

extern "C" TevKColorWord fn_800CB3D0(const J3DMaterialFactory* self, int idx, int no) {
    GXColor def = *(GXColor*)&lbl_8053BC78;
    J3DMaterialInitData* data = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (data->mTevKColorIndex[no] != 0xffff) {
        return TevKColorWord((*(u32**)((u8*)self + 0x48))[data->mTevKColorIndex[no]]);
    }
    return TevKColorWord(*(u32*)&def);
}

extern "C" u8 fn_800CB428(u8* p, s32 idx) {
    u32 off = ((u16*)*(u8**)(p + 8))[idx] * 0x14c;
    u8* base = *(u8**)(p + 4);
    u8 v = *(u8*)(base + off + 4);
    if (v != 0xff) {
        return (*(u8**)(p + 0x4c))[v];
    }
    return 0xff;
}

extern "C" J3DTevStage fn_800CB460(const J3DMaterialFactory* self, int idx, int stage) {
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (initData->mTevStageInfoIndex[stage] != 0xffff) {
        return J3DTevStage(((J3DTevStageInfo*)self->unk_0C[17])[initData->mTevStageInfoIndex[stage]]);
    }
    return J3DTevStage();
}

struct J3DTevSwapModeInfo {
    u8 mRasSel; // _00
    u8 mTexSel; // _01
};
#include "JSystem/J3D/J3DTevSwapModeTable.h"
extern J3DTevSwapModeInfo j3dDefaultTevSwapMode;
extern const J3DTevSwapModeTableInfo j3dDefaultTevSwapModeTable;
extern u32 j3dDefaultIndTexOrderNull;
extern "C" void setTevStageInfo__11J3DTevStageFRC15J3DTevStageInfo(void* self, const void* info);
extern "C" void* __ct__11J3DTevStageFRC15J3DTevStageInfo(void* out, u8* e) {
    u8* p = (u8*)out;
    setTevStageInfo__11J3DTevStageFRC15J3DTevStageInfo(out, e);
    p[7] = (p[7] & ~0x0C) | (j3dDefaultTevSwapMode.mTexSel << 2);
    p[7] = (p[7] & ~0x03) | j3dDefaultTevSwapMode.mRasSel;
    return out;
}

#pragma opt_propagation on
extern "C" J3DTevSwapModeTable fn_800CB520(const J3DMaterialFactory* self, int idx, int stage) {
    J3DMaterialInitData* initData = &((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]];
    if (initData->mTevSwapModeTableIndex[stage] != 0xffff) {
        return J3DTevSwapModeTable(((J3DTevSwapModeTableInfo*)self->unk_0C[19])[initData->mTevSwapModeTableIndex[stage]]);
    }
    return J3DTevSwapModeTable(j3dDefaultTevSwapModeTable);
}
#pragma opt_propagation reset
extern "C" u8 fn_800CB5BC(u8* p, s32 idx) {
    u8* base = *(u8**)(p + 0xc);
    s32 off = idx * 0x138;
    if (base[off] == 1) {
        return base[off + 1];
    }
    return 0;
}

extern "C" void fn_800CB5E4(u32* out, const J3DMaterialFactory* self, s32 idx, s32 stage) {
    u32 def = j3dDefaultIndTexOrderNull;
    u32* defp = &def;
    const u8* e = (const u8*)self->unk_0C[0] + idx * 0x138;
    if (e[0] == 1) {
        *out = *(const u32*)(e + stage * 4 + 4);
        return;
    }
    *out = *defp;
}

extern "C" J3DIndTexMtx fn_800CB628(u8* p, s32 idx, s32 stage) {
    J3DIndTexMtx local;
    u8* data = *(u8**)(p + 0xc) + idx * 0x138;
    if (data[0] == 1) {
        return J3DIndTexMtx(*(J3DIndTexMtxInfo*)(data + stage * 0x1c + 0x14));
    }
    return local;
}

extern "C" void fn_800CB6F0(J3DIndTevStage* out, u8* p, s32 idx, s32 stage) {
    J3DIndTevStage dflt;
    u8* data = *(u8**)(p + 0xc) + idx * 0x138;
    if (data[0] == 1) {
        out->mInfo = 0;
        out->setIndTevStageInfo(*(J3DIndTevStageInfo*)(data + stage * 0xc + 0x78));
    } else {
        *out = dflt;
    }
}

struct J3DIndTexCoordScaleInfo {
    void operator=(const J3DIndTexCoordScaleInfo& other) { __memcpy(this, &other, sizeof(J3DIndTexCoordScaleInfo)); }

    u8 mScaleS; // _00
    u8 mScaleT; // _01
    u8 _02;
    u8 _03;
};
extern const J3DIndTexCoordScaleInfo j3dDefaultIndTexCoordScaleInfo;
struct J3DIndTexCoordScale : J3DIndTexCoordScaleInfo {
    J3DIndTexCoordScale() { *(J3DIndTexCoordScaleInfo*)this = j3dDefaultIndTexCoordScaleInfo; }
    J3DIndTexCoordScale(const J3DIndTexCoordScaleInfo& info) { *(J3DIndTexCoordScaleInfo*)this = info; }
    ~J3DIndTexCoordScale() {}
};
struct J3DIndInitData {
    bool mEnabled;                                   // _00
    u8 mIndTexStageNum;                              // _01
    u32 mIndTexOrderInfo[4];                         // _04
    J3DIndTexMtxInfo mIndTexMtxInfo[3];              // _14
    J3DIndTexCoordScaleInfo mIndTexCoordScaleInfo[4]; // _68
    u8 mIndTevStageInfo[16][0xc];                    // _78
};
#pragma peephole on
extern "C" J3DIndTexCoordScale fn_800CB884(const J3DMaterialFactory* self, s32 idx, s32 no) {
    J3DIndTexCoordScale dflt;
    if (((const J3DIndInitData*)self->unk_0C[0])[idx].mEnabled == true) {
        return J3DIndTexCoordScale(((const J3DIndInitData*)self->unk_0C[0])[idx].mIndTexCoordScaleInfo[no]);
    }
    return dflt;
}
extern "C" J3DFogInfo fn_800CB8C8(u8* p, s32 idx)
{
    struct Fog : J3DFogInfo {
        Fog() { *(J3DFogInfo*)this = j3dDefaultFogInfo; }
        ~Fog() {}
        void setFogInfo(J3DFogInfo info) { *(J3DFogInfo*)this = info; }
    };
    Fog fog;
    u16 v = *(u16*)(*(u8**)(p + 4) + ((u16*)*(u8**)(p + 8))[idx] * 0x14c + 0x144);
    if (v != 0xffff) {
        fog.setFogInfo(((J3DFogInfo*)*(u8**)(p + 0x5c))[v]);
    }
    return fog;
}
#pragma opt_lifetimes reset
extern "C" void fn_800CBA08(u16* param_1, u8* param_2, s32 param_3) {
    u16 uVar1;
    u8* pbVar2;

    uVar1 = *(u16*)(*(u8**)(param_2 + 4) + ((u16*)*(u8**)(param_2 + 8))[param_3] * 0x14c + 0x146);
    if (uVar1 != 0xffff) {
        pbVar2 = *(u8**)(param_2 + 0x60) + uVar1 * 8;
        param_1[0] = pbVar2[0] * 0x20 + pbVar2[2] * 8 + pbVar2[3];
        ((u8*)param_1)[2] = pbVar2[1];
        ((u8*)param_1)[3] = pbVar2[4];
        return;
    }
    param_1[0] = -1;
    ((u8*)param_1)[2] = 0;
    ((u8*)param_1)[3] = 0;
}

extern unsigned int j3dDefaultBlendInfo;
extern "C" void fn_800CBA88(unsigned int* out, void* self, int idx) {
    unsigned char* p = (unsigned char*)self;
    unsigned short i = *(unsigned short*)(*(unsigned char**)(p + 4) + (*(unsigned short**)(p + 8))[idx] * 0x14c + 0x148);
    if (i != 0xffff) {
        *out = (*(unsigned int**)(p + 0x64))[i];
        return;
    }
    *out = j3dDefaultBlendInfo;
}

extern unsigned short j3dDefaultZModeID;
extern unsigned int j3dDefaultTevOrderInfoNull;
extern "C" void fn_800CBACC(unsigned short* out, void* self, int idx) {
    unsigned char* p = (unsigned char*)self;
    unsigned char i = *(unsigned char*)(*(unsigned char**)(p + 4) + (*(unsigned short**)(p + 8))[idx] * 0x14c + 6);
    if (i != 0xff) {
        unsigned char* z = *(unsigned char**)(p + 0x68) + i * 4;
        *out = z[1] * 2 + z[0] * 16 + z[2];
        return;
    }
    *out = j3dDefaultZModeID;
}

extern "C" unsigned char fn_800CBB2C(void* self, int idx) {
    unsigned char* p = (unsigned char*)self;
    unsigned char i = *(unsigned char*)(*(unsigned char**)(p + 4) + (*(unsigned short**)(p + 8))[idx] * 0x14c + 5);
    if (i != 0xff) {
        return (*(unsigned char**)(p + 0x6c))[i];
    }
    return 0;
}

extern "C" u8 fn_800CBB64(u8* param_1, s32 param_2) {
    u8 bVar1;

    bVar1 = *(u8*)(*(u8**)(param_1 + 4) + (u32)*(u16*)(*(u8**)(param_1 + 8) + param_2 * 2) * 0x14c + 7);
    if (bVar1 != 0xff) {
        return *(u8*)(*(u8**)(param_1 + 0x70) + bVar1);
    }
    return 1;
}

extern "C" J3DNBTScale fn_800CBB9C(const J3DMaterialFactory* self, int idx) {
    J3DNBTScale defaultScale;
    u16 index=*(u16*)((u8*)&((J3DMaterialInitData*)self->mInitData)[self->mMatRemapTable[idx]]+0x14a);
    if(index!=0xffff) {
        return J3DNBTScale(((J3DNBTScaleInfo*)self->unk_0C[26])[index]);
    }
    return defaultScale;
}

extern "C" void fn_800CBC44(void) {
}

extern "C" u32 fn_800CBC48(void) {
    return 0x50454E4C;
}

extern "C" void** fn_800CBC54(void** param_1, short param_2) {
    if (param_1 != NULL) {
        *param_1 = __vt__14J3DPEBlockNull;
        if (param_1 != NULL) {
            *param_1 = __vt__10J3DPEBlock;
        }
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800CBCB0(void) {
}

extern "C" void fn_800CBCB4(void) {
}

extern "C" void fn_800D9FE4(int param_1, int param_2);
extern "C" void fn_800CBCB8(int param_1) {
    fn_800D9FE4(param_1, *(int*)(param_1 + 4));
}

extern "C" u32 fn_800CBCDC(void) {
    return 0x54564E4C;
}

extern "C" char __vt__15J3DTevBlockNull[];
extern "C" char __vt__11J3DTevBlock[];
extern "C" void** fn_800CBCE8(void** param_1, short param_2) {
    if (param_1 != NULL) {
        *param_1 = __vt__15J3DTevBlockNull;
        if (param_1 != NULL) {
            *param_1 = __vt__11J3DTevBlock;
        }
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_800CBD44(void) {}

extern "C" void fn_800CBD48(void) {}

extern "C" void fn_800CBD4C(void) {}

extern "C" void fn_800CBD50(void) {}

extern "C" void fn_800CBD54(void) {}

extern "C" void fn_800CBD58(void) {
}

extern "C" void fn_800CBD5C(void) {
}

extern "C" void fn_800CBD60(void) {
}

extern "C" void fn_800CBD64(void) {
}

extern "C" void fn_800CBD68(void) {
}

extern "C" s32 fn_800CBD6C(void) {
    return 0;
}

extern "C" void fn_800CBD74(void) {
}

extern "C" void fn_800CBD78(void)
{
}

extern "C" void fn_800CBD7C(void)
{
}

extern "C" s32 fn_800CBD80(void)
{
    return 0;
}

extern "C" void fn_800CBD88(void)
{
}

extern "C" s32 fn_800CBD8C(void) {
    return 0;
}

extern "C" void fn_800CBD94(void) {
}

extern "C" void fn_800CBD98(void) {
}

extern "C" void fn_800CBD9C(void) {
}

extern "C" void fn_800CBDA0(void) {
}

extern "C" void fn_800CBDA4(void) {
}

extern "C" int fn_800CBDA8(void) {
    return 0;
}

extern "C" void fn_800CBDB0(void) {
}

extern "C" int fn_800CBDB4(void) {
    return 0;
}

extern "C" int fn_800CBDBC(void) {
    return 0;
}

extern "C" int fn_800CBDC4(void) {
    return 0;
}

extern "C" void fn_800CBDCC(void) {
}

extern "C" void fn_800CBDD0(void) {}

extern "C" void fn_800CBDD4(void) {}

extern "C" void fn_800CBDD8(void) {}

extern "C" void fn_800CBDDC(void) {
}

extern "C" void fn_800CBDE0(void) {
}

extern "C" void fn_800CBDE4(void) {
}

extern "C" void fn_800CBDE8(void) {
}

extern "C" void fn_800CBDEC(void) {
}

extern "C" u32 fn_800CBDF0(void) {
    return 0x54474E4C;
}

extern "C" char __vt__17J3DColorBlockNull[];
extern "C" char __vt__13J3DColorBlock[];
extern "C" void __dl__FPv(void*);
extern "C" char __vt__18J3DTexGenBlockNull[];
extern "C" char __vt__14J3DTexGenBlock[];
extern "C" void** fn_800CBDFC(void** param_1, short param_2) {
    if (param_1 != NULL) {
        *param_1 = __vt__18J3DTexGenBlockNull;
        if (param_1 != NULL) {
            *param_1 = __vt__14J3DTexGenBlock;
        }
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" u32 fn_800CBE58(void) {
    return 0x434c4e4c;
}

extern "C" void** fn_800CBE64(void** param_1, short param_2) {
    if (param_1 != NULL) {
        *param_1 = __vt__17J3DColorBlockNull;
        if (param_1 != NULL) {
            *param_1 = __vt__13J3DColorBlock;
        }
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_800CBEC0(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBED8(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBEF0(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBF08(const void* base, const void* offset) {
    if (offset == 0) return 0;
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CBF20(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CBF38(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CBF50(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CBF68(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CBF80(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBF98(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBFB0(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBFC8(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBFE0(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CBFF8(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CC010(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CC028(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CC040(const void* base, const void* offset) {
    if (offset == 0) return 0;
    return (void*)((int)base + (int)offset);
}

extern "C" void* fn_800CC058(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

extern "C" void* fn_800CC070(const void* base, const void* offset) {
    if (offset == 0) {
        return 0;
    }
    return (void*)((unsigned int)base + (unsigned int)offset);
}

