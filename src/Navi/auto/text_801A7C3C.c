#include "types.h"
#include "JSystem/JSupport.h"
#include "Navi/JSystem/J3DModel.h"
#include "JSystem/J3D/J3DFileBlock.h"
#include "JSystem/JMath/JMath.h"
#include "Navi/JSystem/J3DAnimation.h"
#include "JSystem/J3D/J3DAnmCluster.h"
#include "JSystem/J3D/J3DShapeFactory.h"
#include "JSystem/J3D/J3DAnmTevRegKey.h"
#include "JSystem/J3D/J3DTypes.h"
#include "JSystem/J3D/J3DTransform.h"
#include "dolphin/os/OSFastCast.h"
#include "JSystem/J3D/J3DAnmTransform.h"
#include "string.h"
extern void* lbl_8029BBB0[];
extern void* lbl_8027F1FC[];
struct Ctx_801B0240 { void* vt; u16 a; u16 b; void* obj; };

typedef struct { u32 v[8]; } Blk32_801AF8F8;
typedef struct { f32 x, y, z; } Vec3f_801AF8F8;
extern "C" Blk32_801AF8F8 J3DTransformInfo_default;
extern "C" Vec3f_801AF8F8 J3DJoint_defaultMin;
extern "C" Vec3f_801AF8F8 J3DJoint_defaultMax;
extern "C" f32 lbl_80301DD4;


struct Unk801B425C { u32 v; };

typedef struct { f32 x, y; } Vec2f_7C90;
typedef struct {
    u8 a, b;
    Vec2f_7C90 c;
    f32 d;
    Vec2f_7C90 e;
    u32 f;
    Vec2f_7C90 g[9];
} Unk7C90;

struct Ent_801B2C08 {
    u8 pad[0xe4];
    u16 idx[52];
};

extern "C" void* fn_801B3580(void* p, void* q);
extern "C" void* fn_8000F018(void* self);
extern "C" u8 lbl_80301D20;

struct JointTree_801A9F2C {
    virtual void calc(void*, const void*, const void*);
};

struct ModelHook_801A9F2C {
    virtual void apply(void*);
    virtual void update(void*);
};

struct VObj_801AE5C8 {
    virtual void vf0(void* a, s32 b);
    virtual void vf1(void* a, s32 b);
    virtual void vf2(void* a, s32 b);
};

struct VObj_801A9EE0 {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
};

struct VObj_801A9E44 {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual void vf4(void);
    virtual void vf5(void);
    virtual void vf6(void);
    virtual void vf7(s32 a);
};

extern "C" f32 lbl_80301D68;
extern "C" void* lbl_8029B254[];
extern "C" void fn_801A91FC(void*);
extern "C" u16 lbl_80301D34;
extern "C" u32 lbl_80301D24;
extern "C" u32 lbl_80301D04;
extern "C" u32 lbl_80302390;
extern "C" u32 lbl_80302394;
extern "C" void* fn_8015A90C(u32 size);
extern "C" void fn_801A7C90(void* a, void* b);
extern "C" void* fn_8015AA14(u32 size);
extern "C" void* fn_8011939C(void* a, void* b);
extern "C" void* fn_8018C2C0(void* base, u32 offset);
extern "C" void* fn_801B7DE8(void** a, u16 idx);
extern "C" void* fn_801B7D90(void** a, u8* b);
extern u8 g_j3dSys[];
struct NaviVtxColorFull {
    u8 pad00[8];
    f32 frame;
    u8 pad0C[12];
    u16* tables[2];
    u8* red;
    u8* green;
    u8* blue;
    u8* alpha;
};

struct NaviClusterAnimation {
    virtual ~NaviClusterAnimation();
    virtual int getKind() const;
    virtual f32 getWeight(u32) const;
};

struct Material_801A9CFC {
    virtual void calcMaterial(void*);
    virtual void calc(void*);
};
struct TexGenBlock_801A9CFC {
    virtual void vf8();
    virtual void vfc();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual u8* getTexCoord(u32);
    virtual void setTexMtx(u32, void*);
    virtual u8* getTexMtx(u32);
};

extern "C" void fn_801AD000(const void*, u16, void*);
extern "C" void fn_801AD2CC(const void*, u16, void*);
extern "C" void fn_801ABC38(const void*, f32, u16, void*);

struct AnmColor_801AE194 {
    virtual ~AnmColor_801AE194() {}
    virtual s32 getKind() const { return 0; }
    virtual void getColor(u16, void*) const {}
};

struct ColorBlock_801AE194 {
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void* getMatColor(u32);
};

struct TevBlock_801AE194 {
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void setTexNo(u32, u16);
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void* getTevColor(u32);
    virtual void vf6c();
    virtual void vf70();
    virtual void* getTevKColor(u32);
};

struct Material_801AE194 {
    u8 pad00[0x24];
    ColorBlock_801AE194* mColorBlock;
    TexGenBlock_801A9CFC* mTexGenBlock;
    TevBlock_801AE194* mTevBlock;
};

struct MatColorAnm_801AE194 {
    u16 mIndex;
    u16 mAnmFlag;
    AnmColor_801AE194* mAnm;
    bool getAnmFlag() const { return mAnmFlag; }
    void calc(void* color) const { mAnm->getColor(*(u16*)&mIndex, color); }
};

struct TexMtxAnm_801AE194 {
    u16 mIndex;
    u16 mAnmFlag;
    u8* mAnm;
    bool getAnmFlag() const { return mAnmFlag; }
    void calc(void* srt) const { fn_801ABC38(mAnm, *(f32*)(mAnm + 8), mIndex, srt); }
};

struct TexNoAnm_801AE194 {
    virtual void calc(u16* data) const;
    u16 mIndex;
    u16 mAnmFlag;
    void* mAnm;
    bool getAnmFlag() const { return mAnmFlag; }
};

struct TevColorAnm_801AE194 {
    u16 mIndex;
    u16 mAnmFlag;
    void* mAnm;
    bool getAnmFlag() const { return mAnmFlag; }
    void calc(void* color) const { fn_801AD000(mAnm, *(u16*)&mIndex, color); }
};

struct TevKColorAnm_801AE194 {
    u16 mIndex;
    u16 mAnmFlag;
    void* mAnm;
    bool getAnmFlag() const { return mAnmFlag; }
    void calc(void* color) const { fn_801AD2CC(mAnm, *(u16*)&mIndex, color); }
};

struct MaterialAnm_801AE194 {
    void* vtbl;
    MatColorAnm_801AE194 mMatColAnmList[2];
    TexMtxAnm_801AE194 mTexMtxAnmList[8];
    TexNoAnm_801AE194 mTexNoAnmList[8];
    TevColorAnm_801AE194 mTevColAnmList[4];
    TevKColorAnm_801AE194 mTevKColAnmList[4];
};
extern "C" void fn_80192F60(void* p, s32 param_2);
extern "C" void* fn_80192FD4(void* ptr, s16 param_2);

struct VObj_801A8440 {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual void vf4(void);
    virtual void vf5(void);
    virtual void vf6(void);
    virtual void vf7(void);
    virtual void vf8(void);
    virtual void vf9(void);
    virtual void vf10(void);
    virtual void vf11(void);
    virtual void vf12(void);
    virtual void vf13(void);
};
struct VObj_801B75D0 {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual void vf4(void);
    virtual void vf5(void);
    virtual void vf6(void);
    virtual void vf7(void);
    virtual void vf8(void);
    virtual void vf9(void* a, u32 b);
    virtual void vf10(void* a, u32 b);
    virtual void vf11(void* a, u32 b);
    virtual void vf12(void* a, u32 b);
    virtual void vf13(void);
    virtual s32 vf14(void* a, u32 b);
};
extern "C" void fn_801AFD48(void* param_1);
extern "C" void fn_801B6B7C(u8* a, u8* b);
struct Pair_801A7D54 { f32 x, y; };
struct Blk_801A7D54 { Pair_801A7D54 p[3]; u8 b; };
extern void* lbl_8029BBBC[];

extern "C" void* lbl_8029B5AC[];
extern "C" void* lbl_8027F240[];

extern void* lbl_8029B49C[];
extern "C" u8 lbl_80202634[];
extern "C" void fn_801A7D78(u8* dst, u8* src);
extern "C" void* fn_801B73A8(void* base, u32 offset);
extern "C" void* fn_801B7390(void* base, u32 offset);
extern "C" void* __nw__FUl(u32);
extern "C" int fn_801A95FC(u8* param_1, u8* param_2);
extern "C" int fn_801A96BC(u8* self, u8* data, u32 flags);
extern "C" void fn_80192EA8(u8* dst, u8* src);
extern "C" void fn_801AA5B0(u8* p);
extern void* lbl_8029B288[];
extern void* lbl_80204948[];
extern "C" void* lbl_8020474C[];
extern "C" void* lbl_8029BB78[];
extern "C" void* lbl_8029BAEC[];
extern "C" void* lbl_80204720[];
struct NaviJ3DFogInfo {
    u8 mType;
    u8 mAdjEnable;
    u16 mCenter;
    f32 mStartZ;
    f32 mEndZ;
    f32 mNearZ;
    f32 mFarZ;
    u8 r, g, b, a;
    u16 mFogAdjTable[10];
};
struct NaviJ3DFog : public NaviJ3DFogInfo {
    NaviJ3DFog() { fn_801A7D78((u8*)this, lbl_80202634); }
    NaviJ3DFog(const NaviJ3DFog& other) : NaviJ3DFogInfo(other) {}
    void setFogInfo(NaviJ3DFogInfo info) { fn_801A7D78((u8*)this, (u8*)&info); }
};
extern "C" int fn_801A87B4(u8* p1, u8* p2);
extern "C" u32 fn_801A881C(u8* p1, u8* p2);
extern "C" u32 fn_801A887C(u8* p);
extern "C" s32 fn_801A88A8(u8* arg0, u8* arg1, u32 arg2);
// What J3DMtxBuffer::createBumpMtxArray uses of the model
struct TevBlock_801A8994 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual u8* getNBTScale();
};
struct Shape_801A8994 {
    /* 0x00 */ u8 unk_0x00[0x64];
    /* 0x64 */ u32 bumpMtxOffset;
    void setBumpMtxOffset(u32 offset) { bumpMtxOffset = offset; }
};
struct Material_801A8994 {
    /* 0x00 */ u8 unk_0x00[8];
    /* 0x08 */ Shape_801A8994* shape;
    /* 0x0C */ u8 unk_0x0C[0x1C];
    /* 0x28 */ TevBlock_801A8994* tevBlock;
    u8* getNBTScale() { return tevBlock->getNBTScale(); }
    Shape_801A8994* getShape() { return shape; }
};
struct ModelData_801A8994 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u16 bumpFlag;
    /* 0x0E */ u8 unk_0x0E[0xE];
    /* 0x1C */ u32 modelDataType;
    /* 0x20 */ u8 unk_0x20[0x24];
    /* 0x44 */ u16 drawMtxNum;
    /* 0x46 */ u8 unk_0x46[0x16];
    /* 0x5C */ u16 materialNum;
    /* 0x60 */ Material_801A8994** materials;
    u32 getModelDataType() const { return modelDataType; }
    u16 getMaterialNum() const { return materialNum; }
    Material_801A8994* getMaterialNodePointer(u16 i) const { return materials[i]; }
    u16 getDrawMtxNum() const { return drawMtxNum; }
    void setBumpFlag(u16 flag) { bumpFlag = flag; }
};
struct MtxBuffer_801A8994 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void*** bumpMtx[2];
};
extern "C" s32 fn_801964C0(void* self);
extern "C" s32 fn_801A8994(MtxBuffer_801A8994* buffer, ModelData_801A8994* data, u32 mtxNum);

// What J3DMtxBuffer::calcDrawMtx uses of the buffer and its joint tree
struct JointTree_801A8DD0 {
    /* 0x00 */ u8 unk_0x00[0x1E];
    /* 0x1E */ u16 wEvlpMtxNum;
    /* 0x20 */ u8 unk_0x20[0x14];
    /* 0x34 */ u16 drawMtxNum;
    /* 0x36 */ u16 drawFullWgtMtxNum;
    /* 0x38 */ u8* drawMtxFlag;
    /* 0x3C */ u16* drawMtxIndex;
    u16 getWEvlpMtxNum() const { return wEvlpMtxNum; }
    u16 getDrawMtxNum() const { return drawMtxNum; }
    u16 getDrawFullWgtMtxNum() const { return drawFullWgtMtxNum; }
    u16 getDrawMtxIndex(u16 i) const { return drawMtxIndex[i]; }
};
struct MtxBuffer_801A8DD0 {
    /* 0x00 */ JointTree_801A8DD0* jointTree;
    /* 0x04 */ u8 unk_0x04[8];
    /* 0x0C */ Mtx* anmMtx;
    /* 0x10 */ Mtx* weightEnvelopeMtx;
    /* 0x14 */ Mtx** noUseDrawMtx;
    /* 0x18 */ Mtx** drawMtx;
    /* 0x1C */ u8 unk_0x1C[0x14];
    /* 0x30 */ u32 currentView;
    Mtx* getAnmMtx(int i) { return &anmMtx[i]; }
    Mtx* getWeightAnmMtx(int i) { return &weightEnvelopeMtx[i]; }
    Mtx* getDrawMtx(int i) { return &drawMtx[currentView][i]; }
};
extern "C" void fn_80193940(void* a, void* b, void* out, u32 count); // J3DPSMtxArrayConcat
extern "C" void fn_801A9354(void* param_1, f32* param_2, f32* param_3, void* param_4);
extern "C" void fn_801C5D74(void*, void*);
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" void fn_801A8DD0(void* self, s32 mtxCalcMode, void* scale, void* mtx);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801a7c3c-0x801ba678 (389 functions). split_file divides it into the game's real files.

extern void* lbl_8029B220[];
struct Src_801B9BBC {
    u8 pad0[8];
    u8 b8;
    u8 b9;
    s16 hA;
    u16 hC;
    u8 padE[6];
    u32 w14;
    u32 w18;
    u32 w1C;
    u32 w20;
};
struct Dst_801B9BBC {
    u8 pad0[4];
    u8 b4;
    u8 pad5;
    s16 h6;
    f32 f8;
    void* pC;
    void* p10;
    void* p14;
    u8 pad18[6];
    u16 h1E;
    u32 w20;
    void* p24;
};
typedef struct { u16 count; u16 offset; } Key_801ABEA8;
typedef struct {
    u8 pad0[8];
    f32 frame;
    f32* values;
    Key_801ABEA8* keys;
} Anim_801ABEA8;
typedef struct { u16 type; u16 offset; u16 unk4; } Key_801ABF3C;
typedef struct {
    u8 pad0[8];
    f32 frame;
    f32* values;
    Key_801ABF3C* keys;
} Anim_801ABF3C;
struct Entry_801B4B54 {
    u8 a;
    f32 b;
    f32 c;
    f32 d;
};
extern "C" Entry_801B4B54 lbl_80202660;
extern "C" void* lbl_8029B50C[];
extern void* lbl_8027F214[];
extern void* lbl_8029B430[];
extern void* lbl_8029B41C[];
extern "C" f32 lbl_80301D6C;
struct Base_801ABFC0 {
    void* vt;
    u8 b4;
    u8 b5;
    s16 h6;
    f32 f8;
};
struct Mid_801ABFC0 : Base_801ABFC0 {
    s16 hc;
    s16 he;
    s32 x10;
    s32 x14;
};
struct Der_801ABFC0 : Mid_801ABFC0 {
    s32 x18;
    s32 x1c;
};
inline void initBase_801ABFC0(Base_801ABFC0* b) {
    b->vt = lbl_8027F214;
    b->b4 = 0;
    f32 f = lbl_80301D6C;
    b->b5 = 0;
    b->h6 = 0;
    b->f8 = f;
}
inline void initMid_801ABFC0(Mid_801ABFC0* m) {
    initBase_801ABFC0(m);
    m->vt = lbl_8029B430;
    m->hc = 0;
    m->he = 0;
    m->x10 = 0;
    m->x14 = 0;
}
extern void* lbl_8029B388[];
extern void* lbl_8029B374[];

extern void* lbl_8029B1FC[];
struct Vec6_801A7C3C {
    f32 v[6];
};

struct Struct_801A7C3C {
    Vec6_801A7C3C a;
    u8 b[4];
    Vec6_801A7C3C c;
};
struct VObj_801A82CC {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual void vf4(void);
    virtual void vf5(void);
    virtual void vf6(void);
    virtual void vf7(void* a, void* b);
    virtual void vf8(void* a, void* b);
    virtual void vf9(void* a, void* b);
};

extern "C" void fn_8011935C(void* p);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_801B075C(void* selfPtr, const J3DMaterialBlock& block);
extern "C" void* fn_80174AC8(void*, u32);
extern "C" void* fn_80174B40(void*, u32);
extern "C" void* fn_80174B58(void*, u32);
extern "C" void* fn_80174B70(void*, u32);
extern "C" void* fn_80174BA0(void*, u32);
extern "C" void* fn_801B3670(void*, u32);
extern "C" void* fn_801B3688(void*, u32);
extern "C" void* fn_801B36A0(void*, u32);
extern "C" void* fn_801B36B8(void*, u32);
extern "C" void* fn_801B36D0(void*, u32);
extern "C" void* fn_801B36E8(void*, u32);
extern "C" void* fn_801B3700(void*, u32);
extern "C" void* fn_801B3718(void*, u32);
extern "C" void* fn_801B3730(void*, u32);
extern "C" void* fn_801B3748(void*, u32);
extern "C" void* fn_801B3760(void*, u32);
extern "C" void* fn_801B3778(void*, u32);
extern "C" void* fn_801B3790(void*, u32);
extern "C" void* fn_801B37A8(void*, u32);
extern "C" void* fn_801B37C0(void*, u32);
extern "C" void* fn_801B37D8(void*, u32);
extern "C" int fn_801B2254(void* param_1, s32 param_2, s32 param_3, u16 param_4, void* param_5);
extern "C" void* fn_801B7F68(void* param_1, void* param_2);
struct J3DShapeFactory;
struct J3DShape;
extern "C" J3DShape* fn_801B8018(J3DShapeFactory* factory, int id, u32 flags, void* vtxDescList); // J3DShapeFactory::create
extern "C" void* fn_801B81D4(void* factory, u32 flags, int shapeID, int mtxIndex);    // J3DShapeFactory::newShapeMtx
extern void* lbl_80299CF8[]; // vtable of J3DShapeMtxYBBoardConcatView
extern void* lbl_80299D50[]; // vtable of J3DShapeMtxBBoardConcatView
extern void* lbl_80299DA8[]; // vtable of J3DShapeMtxMultiConcatView
extern void* lbl_80299DF0[]; // vtable of J3DShapeMtxMulti
extern void* lbl_80299E10[]; // vtable of J3DShapeMtxConcatView
extern void* lbl_80299E38[]; // vtable of J3DShapeMtx

// The shape matrix classes, as J3DShapeFactory::newShapeMtx builds them.
struct NaviShapeMtxBase {
    void* vtbl;
    NaviShapeMtxBase() { vtbl = lbl_80299E38; }
};
struct NaviShapeMtx : public NaviShapeMtxBase {
    u16 useMtxIndex;
    NaviShapeMtx(u16 index) { useMtxIndex = index; }
};
struct NaviShapeMtxMulti : public NaviShapeMtx {
    u16 useMtxNum;
    u16* useMtxIndexTable;
    NaviShapeMtxMulti(u16* table, u16 index, u16 num) : NaviShapeMtx(index) {
        vtbl = lbl_80299DF0;
        useMtxNum = num;
        useMtxIndexTable = table;
    }
};
struct NaviShapeMtxConcatView : public NaviShapeMtx {
    NaviShapeMtxConcatView(u16 index) : NaviShapeMtx(index) { vtbl = lbl_80299E10; }
};
struct NaviShapeMtxBBoardConcatView : public NaviShapeMtxConcatView {
    NaviShapeMtxBBoardConcatView(u16 index) : NaviShapeMtxConcatView(index) { vtbl = lbl_80299D50; }
};
struct NaviShapeMtxYBBoardConcatView : public NaviShapeMtxConcatView {
    NaviShapeMtxYBBoardConcatView(u16 index) : NaviShapeMtxConcatView(index) { vtbl = lbl_80299CF8; }
};
struct NaviShapeMtxMultiConcatView : public NaviShapeMtxConcatView {
    u16 useMtxNum;
    u16* useMtxIndexTable;
    NaviShapeMtxMultiConcatView(u16* table, u16 index, u16 num) : NaviShapeMtxConcatView(index) {
        vtbl = lbl_80299DA8;
        useMtxNum = num;
        useMtxIndexTable = table;
    }
};
extern "C" void* fn_801B8420(u8* param_1, int param_2, int param_3);                  // J3DShapeFactory::newShapeDraw
extern "C" void fn_801B84AC(u8* self, u32 count);
extern "C" int fn_801B864C(void* param_1);
extern "C" int fn_801B85B8(void* param_1, u16 param_2, void* param_3);
// Fields of the material block (J3DMaterialBlock / J3DMaterialDLBlock) the loader reads.
inline u16 NaviMaterialBlockNum(const u8* block) { return *(const u16*)(block + 8); }
inline u32 NaviMaterialBlockNames(const u8* block) { return *(const u32*)(block + 0x14); }
extern "C" void* lbl_802FF700;
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" void* fn_80174B40(void* base, u32 offset);
extern "C" void* fn_80174BA0(void* base, u32 offset);
extern "C" void* fn_8018C2F0(void* base, u32 offset);
extern "C" void* fn_801B7348(void* base, u32 offset);
extern "C" void* fn_8015AA14(u32 size);
extern "C" void fn_801A7C3C(Struct_801A7C3C* dst, const Struct_801A7C3C* src) {
    *dst = *src;
}

extern "C" void fn_801A7C90(void* a, void* b) {
    *(Unk7C90*)a = *(Unk7C90*)b;
}

extern f32 lbl_80301D4C;
extern f32 lbl_80301D48;
extern "C" void fn_801A7D0C(f32* dst, f32* src)
{
    typedef struct { f32 m[12]; } M;
    f32 z;
    *(M*)(dst + 9) = *(M*)src;
    z = lbl_80301D4C;
    dst[21] = z;
    dst[22] = z;
    dst[23] = z;
    dst[24] = lbl_80301D48;
}

extern "C" void fn_801A7D54(Blk_801A7D54* dst, Blk_801A7D54* src) {
    *dst = *src;
}

struct NaviFogInfo { u32 words[11]; };

extern "C" void fn_801A7D78(u8* dst, u8* src)
{
    int i;
    dst[0] = src[0];
    dst[1] = src[1];
    *(u16*)(dst + 2) = *(u16*)(src + 2);
    *(f32*)(dst + 4) = *(f32*)(src + 4);
    *(f32*)(dst + 8) = *(f32*)(src + 8);
    *(f32*)(dst + 0xc) = *(f32*)(src + 0xc);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    dst[0x14] = src[0x14];
    dst[0x15] = src[0x15];
    dst[0x16] = src[0x16];
    dst[0x17] = src[0x17];
    for (i = 0; i < 10; i++) {
        ((u16*)(dst + 0x18))[i] = ((u16*)(src + 0x18))[i];
    }
}

extern "C" void fn_801A7E24(u8* dst, u8* src) {
    typedef struct { u8 b; f32 x, y, z; } S;
    *(S*)dst = *(S*)src;
}

extern "C" void fn_80196928(void*);
#pragma use_lmw_stmw off
extern "C" void fn_801A7E48(u8* obj, u32 a, u32 b) {
    u16 n = *(u16*)(obj + 4);
    u16 i;
    for (i = 0; i < n; i++) {
        u8* e = (*(u8***)(obj + 8))[i];
        *(u32*)(e + 0x50) = a;
        *(u32*)(e + 0x4c) = b;
        fn_80196928(e);
    }
}

extern "C" u8 fn_80196540(void*, void*);
#pragma use_lmw_stmw off
extern "C" void fn_801A7EB4(u8* obj) {
    u16 n = *(u16*)(obj + 4);
    u16 i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < i; j++) {
            if (fn_80196540((*(u8***)(obj + 8))[i], (*(u8***)(obj + 8))[j])) {
                *(u32*)((*(u8***)(obj + 8))[i] + 0x2c) = *(u32*)((*(u8***)(obj + 8))[j] + 0x2c);
            }
        }
    }
}

extern "C" void fn_801AF8C4(u8*, void*);
extern "C" void fn_801A7FD4(u8* tree, u8* parent, u16** hierarchy, u8* materials, u8* shapes) {
    u8* current = parent;
    for (;;) {
        u8* joint = 0;
        u8* mat = 0;
        u8* shape = 0;
        u16* entry = *hierarchy;
        switch (entry[0]) {
        case 1:
            *hierarchy += 2;
            fn_801A7FD4(tree, current, hierarchy, materials, shapes);
            break;
        case 2:
            *hierarchy += 2;
            return;
        case 0:
            return;
        case 0x10: {
            u8** joints = *(u8***)(tree + 0x18);
            *hierarchy += 2;
            joint = joints[entry[1]];
            break;
        }
        case 0x11:
            *hierarchy += 2;
            mat = (*(u8***)(materials + 8))[entry[1]];
            break;
        case 0x12:
            *hierarchy += 2;
            shape = (*(u8***)(shapes + 8))[entry[1]];
            break;
        }
        if (joint) {
            current = joint;
            if (!parent) {
                *(u8**)(tree + 0x10) = joint;
            } else {
                fn_801AF8C4(parent, joint);
            }
        } else if (mat) {
            u8* prev = *(u8**)(parent + 0x58);
            if (prev) {
                *(u8**)(mat + 4) = prev;
            }
            *(u8**)(parent + 0x58) = mat;
            *(u8**)(mat + 12) = parent;
        } else if (shape) {
            u8* last = *(u8**)(parent + 0x58);
            *(u8**)(last + 8) = shape;
            *(u8**)(shape + 4) = last;
        }
    }
}

extern "C" void fn_801A8138(u8* p) {
    u16 count = *(u16*)(p + 0x1e);
    u16* indices = *(u16**)(p + 0x24);
    f32* weights = *(f32**)(p + 0x28);
    u16* dst = *(u16**)(p + 0x30);
    u16 rigid = *(u16*)(p + 0x36);
    for (u16 i = 0; i < rigid; i++) {
        dst[i] = (*(u16**)(p + 0x3c))[i];
    }
    for (int i = 0; i < count; i++) {
        u16* index = indices;
        f32* weight = weights;
        int n = (*(u8**)(p + 0x20))[(u16)i];
        u16 best = 0;
        f32 maxWeight = -0.1f;
        for (int j = 0; j < n; j++) {
            if (maxWeight < *weight) {
                maxWeight = *weight;
                best = *index;
            }
            weight++;
            index++;
            weights++;
            indices++;
        }
        dst[*(u16*)(p + 0x36) + i] = best;
    }
}

extern "C" void fn_801A833C(void* p);
extern "C" void fn_801AFB98(void* p);
extern "C" void* lbl_802FF708;
extern "C" void fn_801A82CC(u8* p, void* a, void* b, void* c) {
    VObj_801A82CC* obj = *(VObj_801A82CC**)(p + 0x14);
    obj->vf7(b, c);
    fn_801A833C(a);
    void* q = *(void**)(p + 0x10);
    if (q != nullptr) {
        lbl_802FF708 = *(void**)(p + 0x14);
        fn_801AFB98(q);
    }
}

extern void* lbl_8029B23C[];
extern "C" void fn_801A7F50(void*);
extern "C" void* fn_801AFD70(void*);
extern "C" void fn_80192E40(void*);

extern "C" void fn_801A833C(void* p) {
    lbl_802FF700 = p;
}

extern "C" void* fn_801A8344(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_8029B1FC;
        fn_80192FD4((u8*)param_1 + 0x34, -1);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_801A83A8(u8* p) {
    *(u32*)(p + 4) = 0;
    *(u32*)(p + 8) = 0;
    *(u16*)(p + 0xc) = 0;
    *(u16*)(p + 0xe) = 0;
}

extern "C" u8* fn_801A83C0(u8* p) {
    *(void**)p = lbl_8029B23C;
    fn_801A7F50(p + 0x10);
    fn_801AFD70(p + 0x58);
    *(void**)(p + 0x78) = lbl_8029B220;
    *(s16*)(p + 0x7c) = 0;
    *(s32*)(p + 0x80) = 0;
    *(s32*)(p + 0x84) = 0;
    fn_80192E40(p + 0x88);
    *(s32*)(p + 4) = 0;
    *(s32*)(p + 8) = 0;
    *(s16*)(p + 0xc) = 0;
    *(s16*)(p + 0xe) = 0;
    return p;
}

extern "C" s32 OSDisableInterrupts(void);
extern "C" void OSDisableScheduler(void);
extern "C" void OSEnableScheduler(void);
extern "C" void OSRestoreInterrupts(s32 level);
extern "C" void fn_801DFFF0(void* a, u32 b, u32 c);
extern "C" void fn_801A8440(u8* self) {
    u8 buf[16];
    u8* p;
    u16 n;
    u8* ent;
    u16 i;
    extern s8 lbl_802FF6FC;
    extern s32 lbl_802FF6F8;
    extern u32 lbl_802FFA80;

    *(u32*)(g_j3dSys + 0x58) = *(u32*)(self + 0x6c);
    if (lbl_802FF6FC == 0) {
        lbl_802FF6F8 = OSDisableInterrupts();
        lbl_802FF6FC = 1;
    }
    OSDisableScheduler();
    n = *(u16*)(self + 0x5c);
    p = buf;
    for (i = 0; i < n; i++) {
        u32* s;
        ent = ((u8**)*(u32*)(self + 0x60))[i];
        s = *(u32**)(ent + 0x48);
        fn_801DFFF0(buf, s[0], s[2]);
        lbl_802FFA80 = (u32)p;
        ((VObj_801A8440*)*(void**)(ent + 0x2c))->vf13();
    }
    lbl_802FFA80 = 0;
    OSEnableScheduler();
    OSRestoreInterrupts(lbl_802FF6F8);
}

extern "C" void fn_801A850C(u8* p) {
    u32 e, c, b, a;
    u8* d;
    a = *(u32*)(p + 0x6c);
    d = (u8*)g_j3dSys;
    b = *(u32*)(p + 0xa0);
    c = *(u32*)(p + 0xa4);
    e = *(u32*)(p + 0xac);
    *(u32*)(d + 0x58) = a;
    *(u32*)(d + 0x10c) = b;
    *(u32*)(d + 0x110) = c;
    *(u32*)(d + 0x114) = e;
}

extern "C" void fn_801A8538(u8* p) {
    if (*(u32*)(p + 8) & 0x20) {
        *(u32*)(g_j3dSys + 0x34) |= 0x40000000;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~0x40000000;
    }
}

extern "C" void* fn_801A8574(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B220;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801AFDA4(void* ptr, s16 param_2);
extern "C" void* fn_80192FD4(void* ptr, s16 param_2);
extern void* lbl_8029B23C[];
extern void* lbl_8029B1FC[];
extern "C" void* fn_801A85BC(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_8029B23C;
        if ((s32)param_1 + 0x78 != 0) {
            *(void**)((char*)param_1 + 0x78) = lbl_8029B220;
        }
        fn_801AFDA4((char*)param_1 + 0x58, -1);
        if ((s32)param_1 + 0x10 != 0) {
            *(void**)((char*)param_1 + 0x10) = lbl_8029B1FC;
            fn_80192FD4((char*)param_1 + 0x44, -1);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

#pragma push
#pragma dont_inline on
extern "C" void fn_801A8654(u32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 1;
    p[12] = 0;
    p[13] = 0;
}
#pragma pop

#pragma dont_inline on
extern "C" s32 fn_801A8698(u8* self, u8* data, u32 viewNum) {
    *(u32*)(self + 0x2c) = viewNum;
    *(u8**)(self + 0x0) = data + 0x10;

    s32 result = fn_801A87B4(self, data);
    if (result != 0) {
        return result;
    }
    result = fn_801A881C(self, data);
    if (result != 0) {
        return result;
    }
    if ((*(u32*)(data + 8) & 0x100) ? true : false) {
        fn_801A887C(self);
    } else {
        switch (*(u32*)(data + 8) & 0x10) {
        case 0x10:
            result = fn_801A887C(self);
            break;
        case 0x0:
        default:
            result = fn_801A88A8(self, data, viewNum);
            break;
        }
    }
    if (result != 0) {
        return result;
    }
    if (*(u32*)(data + 8) & 0x10) {
        *(u16*)(data + 0xc) = 0;
    } else {
        result = fn_801A8994((MtxBuffer_801A8994*)self, (ModelData_801A8994*)data, viewNum);
        if (result != 0) {
            return result;
        }
    }
    return result;
}
#pragma dont_inline reset
extern "C" int fn_801A87B4(u8* p1, u8* p2);
extern "C" u32 fn_801A881C(u8* p1, u8* p2);
extern "C" u32 fn_801A887C(u8* p);
extern "C" s32 fn_801A88A8(u8* arg0, u8* arg1, u32 arg2);

extern "C" int fn_801A87B4(u8* p1, u8* p2) {
    u16 n = *(u16*)(p2 + 0x2c);
    if (n != 0) {
        *(void**)(p1 + 4) = fn_8015AA14((u16)n);
        n = *(u16*)(p2 + 0x2c);
        *(void**)(p1 + 0xc) = fn_8015AA14(n * 0x30);
        *(void**)(p1 + 0x34) = *(void**)(p1 + 0xc);
    }
    return 0;
}

extern "C" u32 fn_801A881C(u8* p1, u8* p2) {
    if (*(u16*)(p2 + 0x2e) != 0) {
        *(void**)(p1 + 8) = fn_8015AA14(*(u16*)(p2 + 0x2e));
        *(void**)(p1 + 0x10) = fn_8015AA14(*(u16*)(p2 + 0x2e) * 0x30);
    }
    return 0;
}

extern "C" u32 fn_801A887C(u8* p) {
    extern s32 lbl_802FE7E0;
    extern s32 lbl_802FE7E4;
    s32 b = (s32)&lbl_802FE7E4;
    s32 a = (s32)&lbl_802FE7E0;
    *(s32*)(p + 0x18) = a;
    *(s32*)(p + 0x14) = a;
    *(s32*)(p + 0x20) = b;
    *(s32*)(p + 0x1c) = b;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x24) = 0;
    return 0;
}

extern "C" void* fn_8015AA60(u32 size, u32 align);
extern "C" s32 fn_801A88A8(u8* arg0, u8* arg1, u32 arg2) {
    u32 j;
    s32 k;
    u8* p;
    u32 off;
    if (arg2 != 0) {
        p = arg0;
        k = 0;
        do {
            *(void**)(p + 0x14) = fn_8015AA14(arg2 * 4);
            *(void**)(p + 0x1c) = fn_8015AA14(arg2 * 4);
            *(u32*)(p + 0x24) = 0;
            k += 1;
            p += 4;
        } while (k < 2);
    }
    k = 0;
    p = arg0;
    do {
        off = 0;
        j = 0;
        for (; j < arg2; j++) {
            if (*(u16*)(arg1 + 0x44) != 0) {
                *(void**)(*(u8**)(p + 0x14) + off) = fn_8015AA60(*(u16*)(arg1 + 0x44) * 0x30, 0x20);
                *(void**)(*(u8**)(p + 0x1c) + off) = fn_8015AA60(*(u16*)(arg1 + 0x44) * 0x24, 0x20);
            }
            off += 4;
        }
        k += 1;
        p += 4;
    } while (k < 2);
    return 0;
}

extern "C" s32 fn_801964C0(void* self);
extern "C" s32 fn_801A8994(MtxBuffer_801A8994* buffer, ModelData_801A8994* data, u32 mtxNum) {
    if (data->getModelDataType() == 0) {
        u32 bumpMtxNum = 0;
        u16 materialCount = 0;
        const u16 materialNum = data->getMaterialNum();
        for (u16 i = 0; i < materialNum; i++) {
            Material_801A8994* material = data->getMaterialNodePointer(i);
            if (*material->getNBTScale() == 1) {
                bumpMtxNum += fn_801964C0(material->getShape());
                materialCount++;
            }
        }
        if ((u16)bumpMtxNum != 0 && mtxNum != 0) {
            for (int i = 0; i < 2; i++) {
                buffer->bumpMtx[i] = (void***)fn_8015AA14(materialCount * sizeof(void**));
            }
        }
        for (int i = 0; i < 2; i++) {
            const u16 num = data->getMaterialNum();
            u32 offset = 0;
            for (u16 j = 0; j < num; j++) {
                Material_801A8994* material = data->getMaterialNodePointer(j);
                if (*material->getNBTScale() == 1) {
                    buffer->bumpMtx[i][offset] = (void**)fn_8015AA14(mtxNum * sizeof(void*));
                    material->getShape()->setBumpMtxOffset(offset);
                    offset++;
                }
            }
        }
        for (int i = 0; i < 2; i++) {
            const u16 num = data->getMaterialNum();
            u32 offset = 0;
            for (u16 j = 0; j < num; j++) {
                Material_801A8994* material = data->getMaterialNodePointer(j);
                if (*material->getNBTScale() == 1) {
                    for (u32 k = 0; k < mtxNum; k++) {
                        buffer->bumpMtx[i][offset][k] = fn_8015AA60(data->getDrawMtxNum() * 0x24, 0x20);
                    }
                    offset++;
                }
            }
        }
        if (materialCount != 0) {
            data->setBumpFlag(1);
        }
    }
    return 0;
}

extern "C" f32 __psq_l(void*, int, int, int);
extern "C" void __psq_st(f32, void*, int, int, int);
extern "C" f32 __ps_merge00(f32, f32);
extern "C" f32 __ps_muls0(f32, f32);
extern "C" f32 __ps_madds0(f32, f32, f32);
extern "C" f32 __ps_madds1(f32, f32, f32);
extern "C" f32 __ps_madd(f32, f32, f32);
#pragma opt_unroll_loops off
extern "C" void fn_801A8BB0(void* self) {
    u8* p = (u8*)self;
    u8* data = *(u8**)p;
    u16* indices = *(u16**)(data + 0x24) - 1;
    f32* weights = *(f32**)(data + 0x28) - 1;
    int count = *(u16*)(data + 0x1e);
    int i = -1;
    while (++i < count) {
        u8* flags = *(u8**)(p + 8);
        flags[i] = 1;
        int n = (*(u8**)(*(u8**)p + 0x20))[(u16)i];
        u8* dst = *(u8**)(p + 0x10) + i * 48;
        f32* out = (f32*)dst;
        for (int k = 0; k < 12; k++) out[k] = 0.0f;
        int j = 0;
        do {
            u16 index = *++indices;
            u8* b = *(u8**)(*(u8**)p + 0x2c) + index * 48;
            u8* a = *(u8**)(p + 12) + index * 48;
            f32 w = *++weights;
            f32* lhs = (f32*)a;
            f32* rhs = (f32*)b;
            for (int row = 0; row < 3; ++row) {
                for (int col = 0; col < 4; ++col) {
                    f32 value = lhs[0] * rhs[col] + lhs[1] * rhs[col + 4] + lhs[2] * rhs[col + 8];
                    if (col == 3) value += lhs[3];
                    out[row * 4 + col] += w * value;
                }
                lhs += 4;
            }
            flags[i] &= (*(u8**)(p + 4))[index];
        } while (++j < n);
    }
}

extern "C" void fn_801A8DD0(void* self, s32 mtxCalcMode, void* scale, void* mtx) {
    MtxBuffer_801A8DD0* buffer = (MtxBuffer_801A8DD0*)self;
    switch (mtxCalcMode) {
    case 0: {
        Mtx* viewMtx = (Mtx*)g_j3dSys;
        const u32 fullWgtNum = buffer->jointTree->getDrawFullWgtMtxNum();
        for (u16 i = 0; i < (u16)fullWgtNum; i++) {
            fn_801C5DA8(viewMtx, buffer->getAnmMtx(buffer->jointTree->getDrawMtxIndex(i)), buffer->getDrawMtx(i));
        }
        if (buffer->jointTree->getDrawMtxNum() > (u16)fullWgtNum) {
            fn_80193940(viewMtx, buffer->getWeightAnmMtx(0), buffer->getDrawMtx((u16)fullWgtNum), buffer->jointTree->getWEvlpMtxNum());
        }
        break;
    }
    case 1: {
        const u16 fullWgtNum = buffer->jointTree->getDrawFullWgtMtxNum();
        for (u16 i = 0; i < fullWgtNum; i++) {
            fn_801C5D74(buffer->getAnmMtx(buffer->jointTree->getDrawMtxIndex(i)), buffer->getDrawMtx(i));
        }
        const u16 num = buffer->jointTree->getDrawFullWgtMtxNum();
        for (u16 i = 0; i < num; i++) {
            fn_801C5D74(buffer->getWeightAnmMtx(i), buffer->getDrawMtx(i + buffer->jointTree->getDrawFullWgtMtxNum()));
        }
        break;
    }
    case 2: {
        Mtx viewBaseMtx;
        fn_801A9354(g_j3dSys, (f32*)scale, (f32*)mtx, viewBaseMtx);
        const u16 fullWgtNum = buffer->jointTree->getDrawFullWgtMtxNum();
        for (u16 i = 0; i < fullWgtNum; i++) {
            fn_801C5DA8(viewBaseMtx, buffer->getAnmMtx(buffer->jointTree->getDrawMtxIndex(i)), buffer->getDrawMtx(i));
        }
        if (buffer->jointTree->getDrawMtxNum() > buffer->jointTree->getDrawFullWgtMtxNum()) {
            fn_80193940(viewBaseMtx, buffer->getWeightAnmMtx(0), buffer->getDrawMtx(buffer->jointTree->getDrawFullWgtMtxNum()), buffer->jointTree->getWEvlpMtxNum());
        }
        break;
    }
    }
}

#pragma opt_unroll_loops reset
extern "C" void fn_8019323C(f32* src, f32* dst);
#pragma push
#pragma dont_inline off
extern "C" void fn_801A9040(void* self) {
    u16 i;
    const u16 count = *(u16*)(*(u8**)self + 0x34);
    u8* p = (u8*)self;
    for (i = 0; i < count; i++) {
        u8* data = *(u8**)p;
        if ((*(u8**)(data + 0x38))[i] == 0) {
            if ((*(u8**)(p + 4))[(*(u16**)(data + 0x3c))[i]] == 1) {
                MtxP src = (*(Mtx***)(p + 0x18))[*(u32*)(p + 0x30)][i];
                f32 (*dst)[3] = (*(Mtx33***)(p + 0x20))[*(u32*)(p + 0x30)][i];
                J3DPSMtx33CopyFrom34(src, dst);
            } else {
                fn_8019323C((*(f32***)(p + 0x18))[*(u32*)(p + 0x30)] + i * 12, (*(f32***)(p + 0x20))[*(u32*)(p + 0x30)] + i * 9);
            }
        } else {
            if ((*(u8**)(p + 8))[(*(u16**)(data + 0x3c))[i]] == 1) {
                MtxP src = (*(Mtx***)(p + 0x18))[*(u32*)(p + 0x30)][i];
                f32 (*dst)[3] = (*(Mtx33***)(p + 0x20))[*(u32*)(p + 0x30)][i];
                J3DPSMtx33CopyFrom34(src, dst);
            } else {
                fn_8019323C((*(f32***)(p + 0x18))[*(u32*)(p + 0x30)] + i * 12, (*(f32***)(p + 0x20))[*(u32*)(p + 0x30)] + i * 9);
            }
        }
    }
}
#pragma pop

extern "C" void fn_80193010(f32*);
extern "C" void fn_80193100(f32*);
extern "C" void fn_8019323C(f32*, f32*);
#pragma push
#pragma dont_inline on
extern "C" void fn_801A91FC(void* self) {
    extern const f32 lbl_80301D58, lbl_80301D5C;
    u16 i;
    const u16 count = *(u16*)(*(u8**)self + 0x34);
    u8* p = (u8*)self;
    for (i = 0; i < count; i++) {
        u8* data = *(u8**)p;
        if ((*(u8**)(data + 0x38))[i] == 0) {
            u8* joint = (*(u8***)(data + 0x18))[(*(u16**)(data + 0x3c))[i]];
            u32 type = ((u32)joint[0x16] >> 4) & 15;
            if (type == 1) {
                f32* m = (*(f32***)(p + 0x18))[*(u32*)(p + 0x30)] + i * 12;
                fn_80193010(m);
                f32* n = (*(f32***)(p + 0x20))[*(u32*)(p + 0x30)] + i * 9;
                n[0] = lbl_80301D58 / m[0];
                n[1] = lbl_80301D5C;
                n[2] = lbl_80301D5C;
                n[3] = lbl_80301D5C;
                n[4] = lbl_80301D58 / m[5];
                n[5] = lbl_80301D5C;
                n[6] = lbl_80301D5C;
                n[7] = lbl_80301D5C;
                n[8] = lbl_80301D58 / m[10];
            } else if (type == 2) {
                f32* m = (*(f32***)(p + 0x18))[*(u32*)(p + 0x30)] + i * 12;
                fn_80193100(m);
                fn_8019323C(m, (*(f32***)(p + 0x20))[*(u32*)(p + 0x30)] + i * 9);
            }
        }
    }
}
#pragma pop

extern "C" void fn_801A9354(void* param_1, f32* param_2, f32* param_3, void* param_4) {
    f32 m[12];
    f32 m0 = param_3[0] * param_2[0];
    f32 m1 = param_3[1] * param_2[1];
    f32 m2 = param_3[2] * param_2[2];
    f32 m3 = param_3[3];
    f32 m4 = param_3[4] * param_2[0];
    f32 m5 = param_3[5] * param_2[1];
    f32 m6 = param_3[6] * param_2[2];
    f32 m7 = param_3[7];
    f32 m8 = param_3[8] * param_2[0];
    f32 m9 = param_3[9] * param_2[1];
    f32 m10 = param_3[10] * param_2[2];
    f32 m11 = param_3[11];
    m[0] = m0;
    m[1] = m1;
    m[2] = m2;
    m[3] = m3;
    m[4] = m4;
    m[5] = m5;
    m[6] = m6;
    m[7] = m7;
    m[8] = m8;
    m[9] = m9;
    m[10] = m10;
    m[11] = m11;
    fn_801C5DA8(param_1, m, param_4);
}

extern "C" void fn_801C5D48(void* p);
extern "C" f32 lbl_80301D60;
extern "C" void fn_801A940C(u8* param_1) {
    *(u32*)(param_1 + 0x4) = 0;
    *(u32*)(param_1 + 0x8) = 0;
    *(u32*)(param_1 + 0xc) = 0;
    *(u32*)(param_1 + 0x10) = 0;
    *(u32*)(param_1 + 0x14) = 0;
    *(f32*)(param_1 + 0x18) = lbl_80301D60;
    *(f32*)(param_1 + 0x1c) = lbl_80301D60;
    *(f32*)(param_1 + 0x20) = lbl_80301D60;
    fn_801C5D48(param_1 + 0x24);
    fn_801C5D48(param_1 + 0x54);
    *(u32*)(param_1 + 0x84) = 0;
    *(u32*)(param_1 + 0xc0) = 0;
    *(u32*)(param_1 + 0xc4) = 0;
    *(u32*)(param_1 + 0xc8) = 0;
    *(u32*)(param_1 + 0xcc) = 0;
    *(u32*)(param_1 + 0xd0) = 0;
    *(u32*)(param_1 + 0xd4) = 0;
    *(u32*)(param_1 + 0xd8) = 0;
}

#pragma push
#pragma auto_inline off
extern "C" s32 fn_801A9490(u8* self, u8* pModelData, u32 mdlFlags, u32 mtxNum) {
    *(u8**)(self + 4) = pModelData;
    u32* buf = (u32*)__nw__FUl(0x3c);
    if (buf != nullptr) {
        *(void**)((u8*)buf + 0x38) = lbl_8029B288;
        fn_801A8654(buf);
    }
    *(u32**)(self + 0x84) = buf;

    s32 ret = fn_801A8698(*(u8**)(self + 0x84), pModelData, mtxNum);
    if (ret != 0) {
        return ret;
    }

    ret = fn_801A95FC(self, pModelData);
    if (ret != 0) {
        return ret;
    }

    ret = fn_801A96BC(self, pModelData, mdlFlags);
    if (ret != 0) {
        return ret;
    }

    fn_80192EA8(self + 0x88, pModelData + 0x88);
    fn_801AA5B0(self);

    if (mdlFlags & 0x1) {
        *(u32*)(self + 8) |= 0x1;
    }
    if (mdlFlags & 0x2) {
        *(u32*)(self + 8) |= 0x2;
    }
    if (mdlFlags & 0x10) {
        *(u32*)(self + 8) |= 0x10;
    }
    if (mdlFlags & 0x20000) {
        *(u32*)(self + 8) |= 0x20000;
    }
    if (mdlFlags & 0x40000) {
        *(u32*)(self + 8) |= 0x40000;
    }
    if (mdlFlags & 0x80000) {
        *(u32*)(self + 8) |= 0x80000;
    }
    if (mdlFlags & 0x4) {
        *(u32*)(self + 8) |= 0x4;
    }
    if (mdlFlags & 0x8) {
        *(u32*)(self + 8) |= 0x8;
    }

    return 0;
}
#pragma pop
extern "C" int fn_801A95FC(u8* param_1, u8* param_2);
extern "C" int fn_801A96BC(u8* self, u8* data, u32 flags);
extern "C" void fn_80192EA8(u8* dst, u8* src);
extern "C" void fn_801AA5B0(u8* p);
extern void* lbl_8029B288[];
extern "C" void* fn_801E0F6C(void* a, void* b, void* c, u32 d, u32 e);
extern "C" void fn_8019428C(void);
extern "C" void fn_801942E4(void);
extern "C" int fn_801945C4(void* a, void* b);
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" int fn_801A95FC(u8* param_1, u8* param_2) {
    s32 i;
    u32 n = (u16)*(u16*)(param_2 + 0x7c);
    if (n != 0) {
        *(void**)(param_1 + 0xc4) = fn_801E0F6C(fn_8015AA14(n * 0x3c + 0x10), fn_8019428C, fn_801942E4, 0x3c, n);
        for (i = 0; i < *(u16*)(param_2 + 0x7c); i++) {
            *(u32*)(*(u8**)(param_1 + 0xc4) + i * 0x3c + 0x28) = ((u32*)(*(u8**)(param_2 + 0x80)))[(u16)i];
            *(u8**)(*(u8**)(param_1 + 0xc4) + i * 0x3c + 0x38) = param_1;
        }
    }
    return 0;
}

extern "C" void fn_80194028(void);
extern "C" void fn_80194084(void);
extern "C" void J3DMatPacket_addShapePacket(void*, void*);
extern "C" int fn_80193C2C(void*);
extern "C" u32 fn_80197B4C(void*);
extern "C" void fn_80198A58(void*, u32);
extern "C" void fn_801989C4(void*, u32);
extern "C" void fn_80193F60(void*, u32);
extern "C" void fn_80193EBC(void*, u32);
extern "C" int fn_801A96BC(u8* self, u8* data, u32 flags) {
    u16 n = *(u16*)(data + 0x5c);
    if (n != 0) {
        *(void**)(self + 0xc0) = fn_801E0F6C(fn_8015AA14(n * 0x40 + 0x10), fn_80194028, fn_80194084, 0x40, n);
    }
    u16 count = *(u16*)(data + 0x5c);
    for (u16 i = 0; i < count; i++) {
        u8* mat = (*(u8***)(data + 0x60))[i];
        u8* packet = *(u8**)(self + 0xc0) + i * 0x40;
        u8* shape = *(u8**)(self + 0xc4) + *(u16*)(*(u8**)(mat + 8) + 8) * 0x3c;
        *(u8**)(packet + 0x30) = mat;
        *(u8**)(packet + 0x28) = shape;
        J3DMatPacket_addShapePacket(packet, shape);
        *(void**)(packet + 0x38) = *(void**)(data + 0x6c);
        *(void**)(packet + 0x34) = *(void**)(mat + 0x20);
        if (*(u32*)(data + 0x1c) == 1)
            *(u32*)(packet + 0x10) |= 1;
        if (flags & 0x80000) {
            *(void**)(packet + 0x20) = *(void**)(mat + 0x48);
        } else if (*(u32*)(data + 0x1c) == 1) {
            if (flags & 0x40000) {
                *(void**)(packet + 0x20) = *(void**)(mat + 0x48);
            } else {
                void* dl = *(void**)(mat + 0x48);
                int ret = fn_80193C2C(dl);
                if (ret != 0)
                    return ret;
                *(void**)(packet + 0x20) = dl;
            }
        } else if (flags & 0x20000) {
            if (flags & 0x40000) {
                fn_80198A58(mat, fn_80197B4C(mat));
                *(void**)(packet + 0x20) = *(void**)(mat + 0x48);
            } else {
                fn_801989C4(mat, fn_80197B4C(mat));
                void* dl = *(void**)(mat + 0x48);
                fn_80193C2C(dl);
                *(void**)(packet + 0x20) = dl;
            }
        } else if (flags & 0x40000) {
            fn_80193F60(packet, fn_80197B4C(mat));
        } else {
            fn_80193EBC(packet, fn_80197B4C(mat));
        }
    }
    return 0;
}

extern "C" int fn_801A98A0(u8* param_1, void* param_2) {
    u16 n;
    u16 i;
    int r;
    *(void**)(param_1 + 0xc) = param_2;
    n = *(u16*)(*(u8**)(param_1 + 4) + 0x7c);
    for (i = 0; i < n; i++) {
        r = fn_801945C4(*(u8**)(param_1 + 0xc4) + i * 0x3c, param_2);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

extern "C" void fn_801A9930(u8* self) {
    struct MatPacket {
        u8 pad[0x10];
        u32 flags;
        u8 pad14[0x2c];
        void lock() { flags |= 1; }
    };
    struct ModelData {
        u8 pad[0x5c];
        u16 matNum;
        u16 getMaterialNum() const { return matNum; }
    };
    struct Model {
        u8 pad0[4];
        ModelData* mModelData;
        u8 pad8[0xb8];
        MatPacket* mMatPackets;
        ModelData* getModelData() { return mModelData; }
        MatPacket* getMatPacket(u16 idx) { return &mMatPackets[idx]; }
    };

    Model* model = (Model*)self;
    int matNum = model->getModelData()->getMaterialNum();
    for (int i = 0; i < matNum; i++) {
        model->mMatPackets[i].lock();
    }
}

extern "C" void fn_801A9A60(u8* p) {
    struct ShapePacket {
        u8 pad00[0x10];
        u32 mFlags;
        u8 pad14[0x2c];
    };
    struct ModelData {
        u16 getShapeNum() const { return mShapeNum; }

        u8 pad00[0x5c];
        u16 mShapeNum;
    };
    struct Model {
        ModelData* getModelData() { return mModelData; }

        void* vt;
        ModelData* mModelData;
        u8 pad08[0xb8];
        ShapePacket* mShapePacket;
    };
    Model* model = (Model*)p;
    int num = model->getModelData()->getShapeNum();
    for (int i = 0; i < num; i++) {
        model->mShapePacket[i].mFlags &= ~1;
    }
}

extern "C" void fn_801A9B90(u8* p) {
    *(u8**)(g_j3dSys + 0x38) = p;
    if (*(u32*)(p + 8) & 4) {
        *(u32*)(g_j3dSys + 0x34) |= 4;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~4;
    }
    if (*(u32*)(p + 8) & 8) {
        *(u32*)(g_j3dSys + 0x34) |= 8;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~8;
    }
    extern void fn_801A8538(void*);
    fn_801A8538(*(void**)(p + 4));
    u8* data = *(u8**)(p + 4);
    *(u32*)(g_j3dSys + 0x58) = *(u32*)(data + 0x6c);
    u16 i;
    u16 count = *(u16*)(data + 0x5c);
    for (i = 0; i < count; i++) {
        *(u8**)(g_j3dSys + 0x3c) = *(u8**)(p + 0xc0) + i * 0x40;
        NaviJ3DMaterial* mat = (*(NaviJ3DMaterial***)(*(u8**)(p + 4) + 0x60))[i];
        if (mat->getMaterialAnm()) {
            ((Material_801A9CFC*)mat->getMaterialAnm())->calc(mat);
        }
        u16 idx = *(u16*)(*(u8**)((u8*)mat + 12) + 0x14);
        u8* mtx = *(u8**)(*(u8**)(p + 0x84) + 12);
        ((Material_801A9CFC*)mat)->calcMaterial(mtx + idx * 0x30);
    }
}

extern "C" void fn_801C5D74(void*, void*);
extern "C" void fn_801A9CFC(u8* model) {
    u8* self = model;
    u8* sys = g_j3dSys;
    u16 shapes;
    u16 i = 0;
    
    *(u8**)(sys + 0x38) = self;
    u16 count = *(u16*)(*(u8**)(self + 4) + 0x5c);
    for (; i < count; i++) {
        *(u8**)(sys + 0x3c) = *(u8**)(self + 0xc0) + i * 0x40;
        u8* mat = (*(u8***)(*(u8**)(self + 4) + 0x60))[i];
        u8* mtx = *(u8**)(*(u8**)(self + 0x84) + 0xc);
        ((Material_801A9CFC*)mat)->calc(mtx + *(u16*)(*(u8**)(mat + 0xc) + 0x14) * 0x30);
    }
    shapes = *(u16*)(*(u8**)(self + 4) + 0x7c);
    for (i = 0; i < shapes; i++) {
        u8* shape = (*(u8***)(*(u8**)(self + 4) + 0x80))[i];
        u8* packet = *(u8**)(self + 0xc4) + i * 0x3c;
        u8* block = *(u8**)(*(u8**)(shape + 4) + 0x28);
        u32 index;
        for (u16 j = 0; (int)j < 8; j++) {
            index = j;
            u8* tex = ((TexGenBlock_801A9CFC*)block)->getTexMtx(index);
            u8** dst = *(u8***)(packet + 0x24);
            if (tex && dst) {
                fn_801C5D74(tex + 0x64, *dst + index * 0x30);
            }
        }
    }
}

extern "C" void fn_801A9E44(u8* p) {
    u16 n = *(u16*)(*(u8**)(p + 4) + 0x5c);
    u8* g = g_j3dSys;
    u16 i;
    for (i = 0; i < n; i++) {
        *(u8**)(g + 0x3c) = *(u8**)(p + 0xc0) + (i << 6);
        ((VObj_801A9E44*)(*(void***)(*(u8**)(p + 4) + 0x60))[i])->vf7(*(s32*)(p + 0xc));
    }
}

extern "C" void fn_801A9EE0(VObj_801A9EE0* p) {
    p->vf2();
    p->vf1();
}

extern "C" void fn_801AE6B8(void*, u8*);
extern "C" void fn_801AE650(VObj_801AE5C8*, u8*, s32);
extern "C" void fn_801AE5C8(u8*, u8*);
extern "C" void fn_801A8BB0(void*);
extern "C" void fn_801A9F2C(void* arg0) {
    extern void fn_801AE650(void*, u8*);
    extern void fn_801A8538(void*);
    u8* p = (u8*)arg0;

    *(void**)(g_j3dSys + 0x38) = p;
    if (*(u32*)((u8*)arg0 + 8) & 4) {
        *(u32*)(g_j3dSys + 0x34) |= 4;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~4;
    }
    if (*(u32*)(p + 8) & 8) {
        *(u32*)(g_j3dSys + 0x34) |= 8;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~8;
    }
    fn_801A8538(*(void**)(p + 4));
    *(void**)(p + 0xb4) = *(void**)(p + 0x8c);
    *(void**)(p + 0xb8) = *(void**)(p + 0x94);
    *(void**)(p + 0xbc) = *(void**)(p + 0x9c);
    if (*(ModelHook_801A9F2C**)(p + 0xd8))
        (*(ModelHook_801A9F2C**)(p + 0xd8))->update(*(void**)(p + 4));
    if (*(void**)(p + 0xc8))
        fn_801AE6B8(*(void**)(p + 0xc8), p);
    if (*(VObj_801AE5C8**)(p + 0xd0))
        fn_801AE650(*(void**)(p + 0xd0), p);
    if (*(ModelHook_801A9F2C**)(p + 0xd4))
        (*(ModelHook_801A9F2C**)(p + 0xd4))->apply(p);
    *(void**)(g_j3dSys + 0x38) = p;
    if (*(u32*)(p + 8) & 2) {
        extern const u8 lbl_802024F8[], lbl_80202504[];
        ((JointTree_801A9F2C*)(*(u8**)(p + 4) + 0x10))->calc(*(void**)(p + 0x84), lbl_802024F8, lbl_80202504);
    } else {
        ((JointTree_801A9F2C*)(*(u8**)(p + 4) + 0x10))->calc(*(void**)(p + 0x84), p + 0x18, p + 0x24);
    }
    u8* data = *(u8**)(p + 4);
    if (*(u16*)(data + 0x2e) && !(*(u32*)(p + 8) & 0x10) && !(*(u32*)(data + 8) & 0x100))
        fn_801A8BB0(*(void**)(p + 0x84));
    if (*(u8**)(p + 0xcc))
        fn_801AE5C8(*(u8**)(p + 0xcc), p);
    void (*cb)(void*, int) = *(void (**)(void*, int))(p + 0x10);
    if (cb)
        cb(p, 0);
}

extern void fn_801A8538(void* p);
extern "C" u8 g_j3dSys[];
extern "C" void fn_801A8538(void* p);
extern "C" void fn_801AF9F4(void*);
extern "C" void fn_801A8538(u8* p);
extern "C" void fn_801AA10C(void* arg0) {
    u8* p = (u8*)arg0;
    u16 i;
    u8* q;

    *(void**)(g_j3dSys + 0x38) = arg0;
    if (p[8] & 4) {
        *(u32*)(g_j3dSys + 0x34) |= 4;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~4;
    }
    if (p[8] & 8) {
        *(u32*)(g_j3dSys + 0x34) |= 8;
    } else {
        *(u32*)(g_j3dSys + 0x34) &= ~8;
    }
    fn_801A8538(*(void**)(p + 4));
    q = *(u8**)(p + 4);
    *(u32*)(g_j3dSys + 0x58) = *(u32*)(q + 0x6c);
    for (i = 0; i < *(u16*)(q + 0x2c); i++) {
        u8* e = *(u8**)(*(u8**)(q + 0x28) + i * 4);
        if (*(u32*)(e + 0x58) != 0) {
            fn_801AF9F4(e);
        }
    }
}

extern "C" void fn_801A8DD0(void* self, s32 mtxCalcMode, void* scale, void* mtx);
extern "C" void fn_801BC2AC(s32, s32);
extern "C" void DCStoreRange(void*, u32);
extern "C" void fn_801AA450(u8*);
extern "C" void fn_801AA474(u8*);
extern "C" void fn_801AA57C(u8*);
extern "C" void fn_801AA5B0(u8*);
#pragma push
#pragma inline_depth(0)
extern "C" void fn_801AA200(u8* p) {
    struct MtxBuffer {
        u8 pad[0x14];
        void** oldDraw;
        void** draw;
        void** oldNormal;
        void** normal;
        u8 pad2[12];
        u32 view;
    };
    MtxBuffer** buffer = (MtxBuffer**)(p+0x84);
    register MtxBuffer* b = *buffer;
    register void* tmp = b->oldDraw[b->view];
    b->oldDraw[b->view] = b->draw[b->view];
    b->draw[b->view] = tmp;
    b = *buffer;
    tmp = b->oldNormal[b->view];
    b->oldNormal[b->view] = b->normal[b->view];
    b->normal[b->view] = tmp;

    if (*(u32*)(*(u8**)(p+4)+8) & 16) {
        if ((*(u32*)(p+8) & 3) == 2) fn_801A9354(g_j3dSys, (f32*)(p+0x18), (f32*)(p+0x24), p+0x54);
    } else {
        bool both = (*(u32*)(p+8) & 4) && (*(u32*)(p+8) & 8);
        if (both) {
            if ((*(u32*)(p+8) & 3) == 2) fn_801A9354(g_j3dSys, (f32*)(p+0x18), (f32*)(p+0x24), p+0x54);
        } else if (*(u32*)(p+8) & 4) {
            fn_801A8DD0(*buffer, *(u32*)(p+8) & 3, p+0x18, p+0x24);
            fn_801AA450(p);
            fn_801AA474(p);
            fn_801BC2AC((s32)(*buffer)->draw[(*buffer)->view], *(u16*)(*(u8**)(p+4)+0x44) * 48);
            DCStoreRange((*buffer)->normal[(*buffer)->view], *(u16*)(*(u8**)(p+4)+0x44) * 36);
        } else if (*(u32*)(p+8) & 8) {
            fn_801A8DD0(*buffer, *(u32*)(p+8) & 3, p+0x18, p+0x24);
            fn_801AA57C(p);
            DCStoreRange((*buffer)->draw[(*buffer)->view], *(u16*)(*(u8**)(p+4)+0x44) * 48);
        } else {
            fn_801A8DD0(*buffer, *(u32*)(p+8) & 3, p+0x18, p+0x24);
            fn_801AA450(p);
            fn_801AA57C(p);
            fn_801AA474(p);
            fn_801BC2AC((s32)(*buffer)->draw[(*buffer)->view], *(u16*)(*(u8**)(p+4)+0x44) * 48);
            DCStoreRange((*buffer)->normal[(*buffer)->view], *(u16*)(*(u8**)(p+4)+0x44) * 36);
        }
    }
    fn_801AA5B0(p);
}
#pragma pop
extern "C" void fn_801A9040(void* p);
#pragma push
#pragma dont_inline on
extern "C" void fn_801AA450(u8* p) {
    fn_801A9040(*(void**)(p + 0x84));
}
#pragma pop

extern "C" void DCStoreRange(void* addr, u32 size);
extern "C" void fn_80196440(void* self, void* a, void* b, void* c);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_801AA474(u8* p) {
    struct TevBlock {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20();
        virtual u8* getNBTScale();
    };
    struct Material {
        u8 pad[8]; void* shape; u8 pad2[0x1c]; TevBlock* block;
        u8* getNBTScale() { return block->getNBTScale(); }
        void* getShape() { return shape; }
    };
    struct ModelData {
        u8 pad[0xc]; u16 bumpFlag; u8 pad2[0x36]; u16 drawMtxNum; u8 pad3[0x16]; u16 materialNum; Material** materials;
        u16 getMaterialNum() { return materialNum; }
        Material* getMaterialNodePointer(u16 i) { return materials[i]; }
        u16 getDrawMtxNum() { return drawMtxNum; }
    };
    struct MtxBuffer {
        u8 pad[0x20]; void** nrmMtx; u32 unk24; void*** bumpMtx; u32 unk2C; u32 view;
        void* getNrmMtxPtr() { return nrmMtx[view]; }
        void* getBumpMtxPtr(u32 idx) { return bumpMtx[idx][view]; }
    };
    struct Model {
        u32 unk0; ModelData* data; u8 pad[0x7c]; MtxBuffer* mtxBuffer;
        ModelData* getModelData() { return data; }
        void* getNrmMtxPtr() { return mtxBuffer->getNrmMtxPtr(); }
        void* getBumpMtxPtr(u32 idx) { return mtxBuffer->getBumpMtxPtr(idx); }
    };
    if (((Model*)p)->getModelData()->bumpFlag == 1) {
        u16 i;
        u32 bumpIdx = 0;
        const u16 num = ((Model*)p)->data->materialNum;
        for (i = 0; i < num; i++) {
            Material* material = ((Model*)p)->getModelData()->getMaterialNodePointer(i);
            if (*material->getNBTScale() == 1) {
                fn_80196440(material->getShape(), material->getNBTScale() + 4, ((Model*)p)->getNrmMtxPtr(),
                            ((Model*)p)->getBumpMtxPtr(bumpIdx));
                DCStoreRange(((Model*)p)->getBumpMtxPtr(bumpIdx), ((Model*)p)->getModelData()->getDrawMtxNum() * 0x24);
                bumpIdx++;
            }
        }
    }
}
#pragma pop

extern "C" void fn_801AA57C(u8* p) {
    if (*(u16*)(*(u8**)(p + 4) + 0xe) == 1) {
        fn_801A91FC(*(void**)(p + 0x84));
    }
}

extern "C" void fn_801AA5B0(u8* p) {
    u16 n = *(u16*)(*(u8**)(p + 4) + 0x7c);
    void* a = p + 0x54;
    void* b = g_j3dSys;
    u16 i;
    for (i = 0; i < n; i++) {
        u8* e = *(u8**)(p + 0xc4) + i * 0x3c;
        *(void**)(e + 0x2c) = *(void**)(p + 0x84);
        if ((*(u32*)(p + 8) & 3) == 2) {
            *(void**)(e + 0x30) = a;
        } else {
            *(void**)(e + 0x30) = b;
        }
    }
}

extern "C" void* fn_801AA614(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_8029B254;
        fn_80192F60((u8*)param_1 + 0x88, -1);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern void* lbl_8029B288[];
extern "C" void* fn_801AA678(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((u8*)ptr + 0x38) = lbl_8029B288;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A91FC(void*);
extern u8 g_j3dSys[];
extern void* lbl_8027F240[];
extern "C" void fn_801AA6C0(u8* p, s16 param_2) {
    p[4] = 2;
    f32 b = lbl_80301D6C;
    p[5] = 0;
    f32 a = lbl_80301D68;
    *(s16*)(p + 6) = 0;
    *(s16*)(p + 8) = param_2;
    *(s16*)(p + 0xa) = 0;
    *(f32*)(p + 0xc) = a;
    *(f32*)(p + 0x10) = b;
}

extern "C" void fn_801AAB64(u8* p, s16 param_2, void* param_3, void* param_4, void* param_5) {
    *(void**)p = lbl_8027F214;
    f32 f = lbl_80301D6C;
    p[4] = 0;
    p[5] = 0;
    *(s16*)(p + 6) = param_2;
    *(f32*)(p + 8) = f;
    *(void**)p = lbl_8027F240;
    *(void**)(p + 0xc) = param_3;
    *(void**)(p + 0x10) = param_4;
    *(void**)(p + 0x14) = param_5;
    *(s16*)(p + 0x18) = 0;
    *(s16*)(p + 0x1a) = 0;
    *(s16*)(p + 0x1c) = 0;
    *(s16*)(p + 0x1e) = 0;
}

extern "C" void fn_801AABB4(const J3DAnmTransformFull* self, u16 index, J3DTransformInfo* out) {
    f32 time = self->mCurrentFrame;
    index *= 3;
    const J3DAnmTransformFullTable* x = &self->mTable[index];
    const J3DAnmTransformFullTable* y = &self->mTable[index + 1];
    const J3DAnmTransformFullTable* z = &self->mTable[index + 2];
    if (time < 0.0f) {
        f32* scale = self->mScaleVals;
        s16* rotation = self->mRotationVals;
        f32* translation = self->mTranslationVals;
        out->mScale.x = scale[x->mScaleOffset];
        out->mScale.y = scale[y->mScaleOffset];
        out->mScale.z = scale[z->mScaleOffset];
        out->mRotation.x = rotation[x->mRotationOffset];
        out->mRotation.y = rotation[y->mRotationOffset];
        out->mRotation.z = rotation[z->mRotationOffset];
        out->mTranslation.x = translation[x->mTranslationOffset];
        out->mTranslation.y = translation[y->mTranslationOffset];
        out->mTranslation.z = translation[z->mTranslationOffset];
        return;
    }
    u32 frame = (int)(time + 0.5f);
    if (frame >= x->mScaleMaxFrame) {
        u32 last = x->mScaleMaxFrame + x->mScaleOffset - 1;
        out->mScale.x = self->mScaleVals[last];
    } else {
        out->mScale.x = self->mScaleVals[x->mScaleOffset + frame];
    }
    if (frame >= x->mRotationMaxFrame) {
        u32 last = x->mRotationMaxFrame + x->mRotationOffset - 1;
        out->mRotation.x = self->mRotationVals[last];
    } else {
        out->mRotation.x = self->mRotationVals[x->mRotationOffset + frame];
    }
    if (frame >= x->mTranslationMaxFrame) {
        u32 last = x->mTranslationMaxFrame + x->mTranslationOffset - 1;
        out->mTranslation.x = self->mTranslationVals[last];
    } else {
        out->mTranslation.x = self->mTranslationVals[x->mTranslationOffset + frame];
    }
    if (frame >= y->mScaleMaxFrame) {
        u32 last = y->mScaleMaxFrame + y->mScaleOffset - 1;
        out->mScale.y = self->mScaleVals[last];
    } else {
        out->mScale.y = self->mScaleVals[y->mScaleOffset + frame];
    }
    if (frame >= y->mRotationMaxFrame) {
        u32 last = y->mRotationMaxFrame + y->mRotationOffset - 1;
        out->mRotation.y = self->mRotationVals[last];
    } else {
        out->mRotation.y = self->mRotationVals[y->mRotationOffset + frame];
    }
    if (frame >= y->mTranslationMaxFrame) {
        u32 last = y->mTranslationMaxFrame + y->mTranslationOffset - 1;
        out->mTranslation.y = self->mTranslationVals[last];
    } else {
        out->mTranslation.y = self->mTranslationVals[y->mTranslationOffset + frame];
    }
    if (frame >= z->mScaleMaxFrame) {
        u32 last = z->mScaleMaxFrame + z->mScaleOffset - 1;
        out->mScale.z = self->mScaleVals[last];
    } else {
        out->mScale.z = self->mScaleVals[z->mScaleOffset + frame];
    }
    if (frame >= z->mRotationMaxFrame) {
        u32 last = z->mRotationMaxFrame + z->mRotationOffset - 1;
        out->mRotation.z = self->mRotationVals[last];
    } else {
        out->mRotation.z = self->mRotationVals[z->mRotationOffset + frame];
    }
    if (frame >= z->mTranslationMaxFrame) {
        u32 last = z->mTranslationMaxFrame + z->mTranslationOffset - 1;
        out->mTranslation.z = self->mTranslationVals[last];
    } else {
        out->mTranslation.z = self->mTranslationVals[z->mTranslationOffset + frame];
    }
}

extern "C" void* fn_801ABB80(u8* p) {
    f32 f = lbl_80301D6C;
    *(void**)p = lbl_8027F214;
    p[4] = 0;
    p[5] = 0;
    *(u16*)(p + 6) = 0;
    *(f32*)(p + 8) = f;
    *(void**)p = lbl_8029B50C;
    fn_8011935C(p + 0x30);
    fn_8011935C(p + 0x64);
    *(u32*)(p + 0xc) = 0;
    *(u16*)(p + 0x1a) = 0;
    *(u16*)(p + 0x18) = 0;
    *(u16*)(p + 0x16) = 0;
    *(u16*)(p + 0x14) = 0;
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u16*)(p + 0x48) = 0;
    *(u16*)(p + 0x46) = 0;
    *(u16*)(p + 0x44) = 0;
    *(u16*)(p + 0x4a) = 0;
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x54) = 0;
    *(u32*)(p + 0x4c) = 0;
    *(u32*)(p + 0x50) = 0;
    *(u32*)(p + 0x78) = 0;
    return p;
}

extern "C" f32 fn_801AD8D8(u16*, f32, f32*);
extern "C" f32 fn_801AD6A4(u16*, f32, s16*);
extern "C" void fn_801ABC38(const void* self, f32 time, u16 index, void* result) {
    const u8* p = (const u8*)self;
    f32* out = (f32*)result;
    u16 i = index * 3;
    u16 (*keys)[9] = *(u16 (**)[9])(p + 0x10);
    u16* x = keys[i];
    u16* y = keys[i + 1];
    u16* z = keys[i + 2];
    switch (x[0]) {
    case 0:
        out[0] = 1.0f;
        break;
    case 1:
        out[0] = (*(f32**)(p + 0x1C))[x[1]];
        break;
    default:
        out[0] = fn_801AD8D8(&x[0], time, &(*(f32**)(p + 0x1C))[x[1]]);
        break;
    }
    switch (y[0]) {
    case 0:
        out[1] = 1.0f;
        break;
    case 1:
        out[1] = (*(f32**)(p + 0x1C))[y[1]];
        break;
    default:
        out[1] = fn_801AD8D8(&y[0], time, &(*(f32**)(p + 0x1C))[y[1]]);
        break;
    }
    switch (z[3]) {
    case 0:
        *(s16*)&out[2] = 0;
        break;
    case 1:
        *(s16*)&out[2] = (*(s16**)(p + 0x20))[z[4]] << *(u32*)(p + 0xC);
        break;
    default:
        *(s16*)&out[2] = (int)fn_801AD6A4(&z[3], time, &(*(s16**)(p + 0x20))[z[4]]) << *(u32*)(p + 0xC);
        break;
    }
    switch (x[6]) {
    case 0:
        out[3] = 0.0f;
        break;
    case 1:
        out[3] = (*(f32**)(p + 0x24))[x[7]];
        break;
    default:
        out[3] = fn_801AD8D8(&x[6], time, &(*(f32**)(p + 0x24))[x[7]]);
        break;
    }
    switch (y[6]) {
    case 0:
        out[4] = 0.0f;
        break;
    case 1:
        out[4] = (*(f32**)(p + 0x24))[y[7]];
        break;
    default:
        out[4] = fn_801AD8D8(&y[6], time, &(*(f32**)(p + 0x24))[y[7]]);
        break;
    }
}

extern f32 lbl_80301D80;
extern "C" f32 lbl_80301D80;
extern "C" f32 fn_801ABEA8(Anim_801ABEA8* self, u16 idx)
{
    s32 frame = self->frame + lbl_80301D80;
    s32 count = self->keys[idx].count;
    if (self->frame < lbl_80301D6C) {
        return self->values[self->keys[idx].offset];
    }
    if (frame >= count) {
        return self->values[count + self->keys[idx].offset - 1];
    }
    return self->values[frame + self->keys[idx].offset];
}

extern "C" f32 lbl_80301D68;
extern "C" f32 fn_801AD8D8(u16* hdr, f32 t, f32* k);
extern "C" f32 fn_801ABF3C(Anim_801ABF3C* self, u16 idx)
{
    Key_801ABF3C* key = &self->keys[idx];
    switch (key->type) {
    case 0:
        return lbl_80301D68;
    case 1:
        return self->values[key->offset];
    default:
        return fn_801AD8D8(&self->keys[idx].type, self->frame, &self->values[self->keys[idx].offset]);
    }
}

extern "C" void fn_801ABFC0(u8* p) {
    void* v0 = lbl_8027F214;
    void* v1 = lbl_8029B430;
    void* v2 = lbl_8029B41C;
    f32 f = lbl_80301D6C;
    *(void**)p = v0;
    p[4] = 0;
    p[5] = 0;
    *(s16*)(p + 6) = 0;
    *(f32*)(p + 8) = f;
    *(void**)p = v1;
    *(s16*)(p + 0xc) = 0;
    *(s16*)(p + 0xe) = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x14) = 0;
    *(void**)p = v2;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1c) = 0;
}

extern "C" void fn_801AC018(NaviVtxColorFull* self, u8 table, u16 idx, GXColor* color) {
    u16* key = self->tables[table] + idx * 8;
    if (self->frame < 0.0f) {
        u8* green = self->green;
        color->r = self->red[key[1]];
        color->g = green[key[3]];
        color->b = self->blue[key[5]];
        color->a = self->alpha[key[7]];
    } else {
        s32 frame = lbl_80301D80 + self->frame;
        if (frame >= key[0]) {
            color->r = self->red[key[1] + key[0] - 1];
        } else {
            color->r = self->red[key[1] + frame];
        }
        if (frame >= key[2]) {
            color->g = self->green[key[3] + key[2] - 1];
        } else {
            color->g = self->green[key[3] + frame];
        }
        if (frame >= key[4]) {
            color->b = self->blue[key[5] + key[4] - 1];
        } else {
            color->b = self->blue[key[5] + frame];
        }
        if (frame >= key[6]) {
            color->a = self->alpha[key[7] + key[6] - 1];
        } else {
            color->a = self->alpha[key[7] + frame];
        }
    }
}

extern "C" void fn_801AC1E8(const void* obj, u8 channel, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    u8* out = (u8*)dst;
    u16* key = ((u16**)(p + 0x18))[channel] + index * 12;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 32))[key[1]];
        break;
    default:
        value = fn_801AD6A4(&key[0], *(f32*)(p + 8), *(s16**)(p + 32) + key[1]);
        if (value <= 0.0f)
            out[0] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[0]);
        else
            out[0] = 255;
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 36))[key[4]];
        break;
    default:
        value = fn_801AD6A4(&key[3], *(f32*)(p + 8), *(s16**)(p + 36) + key[4]);
        if (value <= 0.0f)
            out[1] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[1]);
        else
            out[1] = 255;
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 40))[key[7]];
        break;
    default:
        value = fn_801AD6A4(&key[6], *(f32*)(p + 8), *(s16**)(p + 40) + key[7]);
        if (value <= 0.0f)
            out[2] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[2]);
        else
            out[2] = 255;
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 44))[key[10]];
        break;
    default:
        value = fn_801AD6A4(&key[9], *(f32*)(p + 8), *(s16**)(p + 44) + key[10]);
        if (value <= 0.0f)
            out[3] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[3]);
        else
            out[3] = 255;
        break;
    }
}

extern "C" int fn_801194B4(void*, unsigned short);
extern "C" int fn_80119414(int, int);
extern "C" void fn_801AC4DC(char* self, char* other)
{
    int a;
    unsigned short i;
    for (i = 0; i < *(unsigned short*)(self + 0x14); i++) {
        a = *(int*)(other + 0xc);
        int r = fn_80119414(a, fn_801194B4(self + 0x1c, i));
        if (r != -1) {
            (*(unsigned short**)(self + 0x18))[i] = r;
        } else {
            (*(unsigned short**)(self + 0x18))[i] = 0xffff;
        }
    }
}

extern "C" void* fn_801AC584(u8* p) {
    f32 f = lbl_80301D6C;
    *(void**)p = lbl_8027F214;
    p[4] = 0;
    p[5] = 0;
    *(u16*)(p + 6) = 0;
    *(f32*)(p + 8) = f;
    *(void**)p = lbl_8029B388;
    *(u16*)(p + 0xc) = 0;
    *(u16*)(p + 0xe) = 0;
    *(u16*)(p + 0x10) = 0;
    *(u16*)(p + 0x12) = 0;
    *(u16*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    fn_8011935C(p + 0x1c);
    *(void**)p = lbl_8029B374;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3c) = 0;
    return p;
}

#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801AC628(const void* self_p, u16 tableIndex, void* color_p) {
    struct Color {
        u8 r, g, b, a;
    };
    struct Table {
        u16 mData[4][2];
    };
    struct AnmColorFull {
        u8 pad0[8];
        f32 mCurrentFrame;
        u8 padC[0x20];
        const u8* mColorR;
        const u8* mColorG;
        const u8* mColorB;
        const u8* mColorA;
        Table* mTable;
        f32 getFrame() const { return mCurrentFrame; }
    };

    const AnmColorFull* self = (const AnmColorFull*)self_p;
    Color* color = (Color*)color_p;
    Table* table = self->mTable + tableIndex;

    if (self->getFrame() < lbl_80301D6C) {
        const u8* p = self->mColorR;
        const u8* pG = self->mColorG;
        u8 rVal = p[table->mData[0][1]];
        p = self->mColorB;
        color->r = rVal;
        const u8* pA = self->mColorA;
        color->g = pG[table->mData[1][1]];
        color->b = p[table->mData[2][1]];
        color->a = pA[table->mData[3][1]];
        return;
    }

    int frame = self->getFrame() + 0.5f;
    int redMax = table->mData[0][0];
    if (frame >= redMax) {
        color->r = self->mColorR[table->mData[0][1] - 1 + redMax];
    } else {
        color->r = self->mColorR[table->mData[0][1] + frame];
    }

    int greenMax = table->mData[1][0];
    if (frame >= greenMax) {
        color->g = self->mColorG[table->mData[1][1] - 1 + greenMax];
    } else {
        color->g = self->mColorG[table->mData[1][1] + frame];
    }

    int blueMax = table->mData[2][0];
    if (frame >= blueMax) {
        color->b = self->mColorB[table->mData[2][1] - 1 + blueMax];
    } else {
        color->b = self->mColorB[table->mData[2][1] + frame];
    }

    int alphaMax = table->mData[3][0];
    if (frame >= alphaMax) {
        color->a = self->mColorA[table->mData[3][1] - 1 + alphaMax];
    } else {
        color->a = self->mColorA[table->mData[3][1] + frame];
    }
}

extern "C" void fn_801AC83C(u8* self, u16 index, GXColor* color) {
    f32 value;
    u16* table = *(u16**)(self + 0x3c) + index * 12;
    switch (table[0]) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = (*(s16**)(self + 0x2c))[table[1]];
        break;
    default: {
        value = fn_801AD6A4(table + 0, *(f32*)(self + 8), *(s16**)(self + 0x2c) + table[1]);
        if (value < 0.0f) {
            color->r = 0;
        } else if (value > 255.0f) {
            color->r = 255;
        } else {
            OSf32tou8(&value, &color->r);
        }
        break;
    }
    }
    switch (table[3]) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = (*(s16**)(self + 0x30))[table[4]];
        break;
    default: {
        value = fn_801AD6A4(table + 3, *(f32*)(self + 8), *(s16**)(self + 0x30) + table[4]);
        if (value < 0.0f) {
            color->g = 0;
        } else if (value > 255.0f) {
            color->g = 255;
        } else {
            OSf32tou8(&value, &color->g);
        }
        break;
    }
    }
    switch (table[6]) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = (*(s16**)(self + 0x34))[table[7]];
        break;
    default: {
        value = fn_801AD6A4(table + 6, *(f32*)(self + 8), *(s16**)(self + 0x34) + table[7]);
        if (value < 0.0f) {
            color->b = 0;
        } else if (value > 255.0f) {
            color->b = 255;
        } else {
            OSf32tou8(&value, &color->b);
        }
        break;
    }
    }
    switch (table[9]) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = (*(s16**)(self + 0x38))[table[10]];
        break;
    default: {
        value = fn_801AD6A4(table + 9, *(f32*)(self + 8), *(s16**)(self + 0x38) + table[10]);
        if (value < 0.0f) {
            color->a = 0;
        } else if (value > 255.0f) {
            color->a = 255;
        } else {
            OSf32tou8(&value, &color->a);
        }
        break;
    }
    }
}

#pragma pop
extern void* lbl_8029B388[];
extern void* lbl_8029B374[];
extern void* lbl_8029B2F0[];
extern void* lbl_8029B2C4[];
extern "C" void* fn_801ACBC8(u8* p) {
    f32 f = lbl_80301D6C;
    *(void**)p = lbl_8027F214;
    p[4] = 0;
    p[5] = 0;
    *(u16*)(p + 6) = 0;
    *(f32*)(p + 8) = f;
    *(void**)p = lbl_8029B2C4;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 0;
    *(u16*)(p + 0x14) = 0;
    *(u16*)(p + 0x16) = 0;
    *(u32*)(p + 0x18) = 0;
    fn_8011935C(p + 0x1c);
    return p;
}

extern "C" void fn_801ACC40(u8* self, u16 idx, u16* out) {
    f32 t = *(f32*)(self + 8);
    u16* e = (u16*)(*(u8**)(self + 0x10) + idx * 8);
    u32 n = e[0];
    if (t < lbl_80301D6C) {
        *out = (*(u16**)(self + 0xc))[e[1]];
    } else if (t >= (f32)n) {
        *out = (*(u16**)(self + 0xc))[n + e[1] - 1];
    } else {
        *out = (*(u16**)(self + 0xc))[(int)t + e[1]];
    }
}

extern "C" void fn_801ACCF4(u8* self, u16 idx, u8* out) {
    u16* tbl = *(u16**)(self + 0x10);
    s32 count = tbl[idx * 2];
    s32 i = (s32)(lbl_80301D80 + *(f32*)(self + 8));
    if (i < 0) {
        *out = (*(u8**)(self + 0x14))[tbl[idx * 2 + 1]];
    } else if (i >= count) {
        *out = (*(u8**)(self + 0x14))[count + tbl[idx * 2 + 1] - 1];
    } else {
        *out = (*(u8**)(self + 0x14))[i + tbl[idx * 2 + 1]];
    }
}

extern "C" void fn_801ACD84(char* self, char* other)
{
    int a;
    unsigned short i;
    for (i = 0; i < *(unsigned short*)(self + 0x16); i++) {
        a = *(int*)(other + 0xc);
        int r = fn_80119414(a, fn_801194B4(self + 0x1c, i));
        if (r != -1) {
            (*(unsigned short**)(self + 0x18))[i] = r;
        } else {
            (*(unsigned short**)(self + 0x18))[i] = 0xffff;
        }
    }
}

extern "C" void fn_801ACE2C(char* self, char* other)
{
    unsigned short i;
    int a;
    for (i = 0; i < *(unsigned short*)(self + 0x16); i++) {
        a = *(int*)(other + 0x64);
        int r = fn_80119414(a, fn_801194B4(self + 0x1c, i));
        if (r != -1) {
            (*(unsigned short**)(self + 0x18))[i] = r;
        } else {
            (*(unsigned short**)(self + 0x18))[i] = 0xffff;
        }
    }
}

extern "C" void fn_801ACED4(char* self, char* other)
{
    int a;
    int b;
    unsigned short i;
    unsigned short j;
    for (i = 0; i < (unsigned short)(*(unsigned short*)(self + 0x14) / 3); i++) {
        a = *(int*)(other + 0xc);
        int r = fn_80119414(a, fn_801194B4(self + 0x30, i));
        if (r != -1) {
            (*(unsigned short**)(self + 0x2c))[i] = r;
        } else {
            (*(unsigned short**)(self + 0x2c))[i] = 0xffff;
        }
    }
    for (j = 0; j < (unsigned short)(*(unsigned short*)(self + 0x4a) / 3); j++) {
        b = *(int*)(other + 0xc);
        int r = fn_80119414(b, fn_801194B4(self + 0x64, j));
        if (r != -1) {
            (*(unsigned short**)(self + 0x60))[j] = r;
        } else {
            (*(unsigned short**)(self + 0x60))[j] = 0xffff;
        }
    }
}

extern "C" void fn_801AD000(const void* obj, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    s16* out = (s16*)dst;
    u16* key = *(u16**)(p + 0x48) + index * 14;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 80))[key[1]];
        break;
    default:
        value = fn_801AD6A4(&key[0], *(f32*)(p + 8), *(s16**)(p + 80) + key[1]);
        if (value < -1024.0f)
            out[0] = -1024;
        else if (value > 1023.0f)
            out[0] = 1023;
        else
            OSf32tos16(&value, &out[0]);
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 84))[key[4]];
        break;
    default:
        value = fn_801AD6A4(&key[3], *(f32*)(p + 8), *(s16**)(p + 84) + key[4]);
        if (value < -1024.0f)
            out[1] = -1024;
        else if (value > 1023.0f)
            out[1] = 1023;
        else
            OSf32tos16(&value, &out[1]);
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 88))[key[7]];
        break;
    default:
        value = fn_801AD6A4(&key[6], *(f32*)(p + 8), *(s16**)(p + 88) + key[7]);
        if (value < -1024.0f)
            out[2] = -1024;
        else if (value > 1023.0f)
            out[2] = 1023;
        else
            OSf32tos16(&value, &out[2]);
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 92))[key[10]];
        break;
    default:
        value = fn_801AD6A4(&key[9], *(f32*)(p + 8), *(s16**)(p + 92) + key[10]);
        if (value < -1024.0f)
            out[3] = -1024;
        else if (value > 1023.0f)
            out[3] = 1023;
        else
            OSf32tos16(&value, &out[3]);
        break;
    }
}

extern "C" void fn_801AD2CC(const void* obj, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    u8* out = (u8*)dst;
    u16* key = *(u16**)(p + 0x4C) + index * 14;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 96))[key[1]];
        break;
    default:
        value = fn_801AD6A4(&key[0], *(f32*)(p + 8), *(s16**)(p + 96) + key[1]);
        if (value < 0.0f)
            out[0] = 0;
        else if (value > 255.0f)
            out[0] = 255;
        else
            OSf32tou8(&value, &out[0]);
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 100))[key[4]];
        break;
    default:
        value = fn_801AD6A4(&key[3], *(f32*)(p + 8), *(s16**)(p + 100) + key[4]);
        if (value < 0.0f)
            out[1] = 0;
        else if (value > 255.0f)
            out[1] = 255;
        else
            OSf32tou8(&value, &out[1]);
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 104))[key[7]];
        break;
    default:
        value = fn_801AD6A4(&key[6], *(f32*)(p + 8), *(s16**)(p + 104) + key[7]);
        if (value < 0.0f)
            out[2] = 0;
        else if (value > 255.0f)
            out[2] = 255;
        else
            OSf32tou8(&value, &out[2]);
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 108))[key[10]];
        break;
    default:
        value = fn_801AD6A4(&key[9], *(f32*)(p + 8), *(s16**)(p + 108) + key[10]);
        if (value < 0.0f)
            out[3] = 0;
        else if (value > 255.0f)
            out[3] = 255;
        else
            OSf32tou8(&value, &out[3]);
        break;
    }
}

extern "C" void fn_801AD598(char* self, char* other)
{
    int a;
    int b;
    unsigned short i;
    unsigned short j;
    for (i = 0; i < *(unsigned short*)(self + 0xc); i++) {
        a = *(int*)(other + 0xc);
        int r = fn_80119414(a, fn_801194B4(self + 0x24, i));
        if (r != -1) {
            (*(unsigned short**)(self + 0x20))[i] = r;
        } else {
            (*(unsigned short**)(self + 0x20))[i] = 0xffff;
        }
    }
    for (j = 0; j < *(unsigned short*)(self + 0xe); j++) {
        b = *(int*)(other + 0xc);
        int r = fn_80119414(b, fn_801194B4(self + 0x38, j));
        if (r != -1) {
            (*(unsigned short**)(self + 0x34))[j] = r;
        } else {
            (*(unsigned short**)(self + 0x34))[j] = 0xffff;
        }
    }
}

extern "C" f32 fn_801AD8D8(u16* hdr, f32 t, f32* k) {
    if (t < k[0]) {
        return k[1];
    }
    if (hdr[2] == 0) {
        u32 n = hdr[0];
        if (k[(n - 1) * 3] <= t) {
            return k[(n - 1) * 3 + 1];
        }
        while (n > 1) {
            u32 half = n >> 1;
            u32 idx = half * 3;
            if (t >= k[idx]) {
                k += idx;
                n -= half;
            } else {
                n = half;
            }
        }
        return JMAHermiteInterpolation(t, k[0], k[1], k[2], k[3], k[4], k[5]);
    } else {
        u32 n = hdr[0];
        if (k[(n - 1) * 4] <= t) {
            return k[(n - 1) * 4 + 1];
        }
        while (n > 1) {
            u32 half = n >> 1;
            if (t >= k[half * 4]) {
                k += half * 4;
                n -= half;
            } else {
                n = half;
            }
        }
        return JMAHermiteInterpolation(t, k[0], k[1], k[3], k[4], k[5], k[6]);
    }
}

extern void* lbl_8029B430[];
extern void* lbl_8027F214[];
extern "C" void* fn_801ADA54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B430;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80286A4C[];
extern "C" void fn_8015AB1C(void* p);
extern "C" void* fn_801ADAB0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B388;
        if ((s32)ptr + 0x1c != 0) {
            ((void**)(ptr))[7] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801ADB24(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B2C4;
        if ((s32)ptr + 0x1c != 0) {
            ((void**)(ptr))[7] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801ADB98(void) {
    return 2;
}

extern "C" void* fn_801ADBA0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B2F0;
        if ((s32)ptr + 0x38 != 0) {
            ((void**)(ptr))[0xe] = lbl_80286A4C;
        }
        if ((s32)ptr + 0x24 != 0) {
            ((void**)(ptr))[0x9] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801ADC28(void) {
    return 5;
}

extern void* lbl_8029B33C[];
extern "C" void* fn_801ADC30(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B33C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B388;
            if ((s32)ptr + 0x1c != 0) {
                ((void**)(ptr))[7] = lbl_80286A4C;
            }
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" s32 fn_801ADCB4(void) {
    return 0xb;
}

extern "C" void* fn_801ADCBC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B374;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B388;
            if ((s32)ptr + 0x1c != 0) {
                ((void**)(ptr))[7] = lbl_80286A4C;
            }
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801ADD40(void)
{
  return 10;
}

extern "C" BOOL fn_801ADD48(void);
extern "C" BOOL fn_801ADD48(void)
{
    return TRUE;
}

extern "C" void fn_801ADD50(void)
{
  return;
}

extern "C" void* lbl_8029B3E0[];
extern "C" void* fn_801ADD54(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B3E0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B430;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801ADDC0(void)
{
  return 0xf;
}

extern "C" void* lbl_8029B41C[];
extern "C" void* fn_801ADDC8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B41C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B430;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" s32 fn_801ADE34(void) {
    return 0xe;
}

extern "C" s32 fn_801ADE3C(void) {
    return 0x7;
}

extern "C" void fn_801ADE44(void) {
}

extern void* lbl_8029B488[];
extern "C" void* fn_801ADE48(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B488;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B49C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" s32 fn_801ADEB4(void) {
    return 0xd;
}

extern void* lbl_8029B49C[];
extern "C" void* fn_801ADEBC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B49C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801ADF18(void) {
    return 3;
}

extern "C" float lbl_80301D68;
extern "C" float fn_801ADF20(void) {
    return lbl_80301D68;
}

extern "C" void* lbl_8029B4D8[];
extern "C" void* fn_801ADF28(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B4D8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B49C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" s32 fn_801ADF94(void) {
    return 0xc;
}

extern "C" void* fn_801ADF9C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B50C;
        if ((s32)ptr + 0x64 != 0) {
            ((void**)(ptr))[0x19] = lbl_80286A4C;
        }
        if ((s32)ptr + 0x30 != 0) {
            ((void**)(ptr))[0xc] = lbl_80286A4C;
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801AE024(void) {
    return 4;
}

extern void* lbl_8029B598[];
extern "C" void* fn_801AE02C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B598;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B5AC;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F240;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_8027F214;
                }
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801AE0A8(void) { return 0x10; }

extern "C" void* lbl_8029B5AC[];
extern "C" void* lbl_8027F240[];
extern "C" void* fn_801AE0B0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B5AC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F240;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" s32 fn_801AE11C(void) {
    return 9;
}

extern "C" void fn_801AE124(u8* p) {
    *(s16*)(p + 0x6) = 0;
    *(s16*)(p + 0xe) = 0;
    *(s16*)(p + 0x5a) = 0;
    *(s16*)(p + 0x66) = 0;
    *(s16*)(p + 0x72) = 0;
    *(s16*)(p + 0x7e) = 0;
    *(s16*)(p + 0x8a) = 0;
    *(s16*)(p + 0x96) = 0;
    *(s16*)(p + 0xa2) = 0;
    *(s16*)(p + 0xae) = 0;
    *(s16*)(p + 0xb6) = 0;
    *(s16*)(p + 0xbe) = 0;
    *(s16*)(p + 0xc6) = 0;
    *(s16*)(p + 0xce) = 0;
    *(s16*)(p + 0xd6) = 0;
    *(s16*)(p + 0xde) = 0;
    *(s16*)(p + 0xe6) = 0;
    *(s16*)(p + 0xee) = 0;
    *(s16*)(p + 0x16) = 0;
    *(s16*)(p + 0x1e) = 0;
    *(s16*)(p + 0x26) = 0;
    *(s16*)(p + 0x2e) = 0;
    *(s16*)(p + 0x36) = 0;
    *(s16*)(p + 0x3e) = 0;
    *(s16*)(p + 0x46) = 0;
    *(s16*)(p + 0x4e) = 0;
}

extern "C" void fn_801AE194(const MaterialAnm_801AE194* self, Material_801AE194* material) {
    for (u32 i = 0; i < 2; i++) {
        if (self->mMatColAnmList[i].getAnmFlag()) {
            void* color = material->mColorBlock->getMatColor(i);
            self->mMatColAnmList[i].mAnm->getColor(self->mMatColAnmList[i].mIndex, color);
        }
    }

    for (u32 i = 0; i < 8; i++) {
        if (self->mTexNoAnmList[i].getAnmFlag()) {
            u16 tmp;
            self->mTexNoAnmList[i].calc(&tmp);
            material->mTevBlock->setTexNo(i, tmp);
        }
    }

    for (u32 i = 0; i < 3; i++) {
        if (self->mTevColAnmList[i].getAnmFlag()) {
            fn_801AD000(self->mTevColAnmList[i].mAnm, self->mTevColAnmList[i].mIndex, material->mTevBlock->getTevColor(i));
        }
    }

    for (u32 i = 0; i < 4; i++) {
        if (self->mTevKColAnmList[i].getAnmFlag()) {
            fn_801AD2CC(self->mTevKColAnmList[i].mAnm, self->mTevKColAnmList[i].mIndex, material->mTevBlock->getTevKColor(i));
        }
    }

    for (u32 i = 0; i < 8; i++) {
        if (self->mTexMtxAnmList[i].getAnmFlag()) {
            self->mTexMtxAnmList[i].calc(material->mTexGenBlock->getTexMtx(i) + 0x10);
        }
    }
}

#pragma dont_inline on
extern "C" void fn_801AE378(u8* base, u32 idx, u16* src) {
    if (src == nullptr) {
        base += idx * 8;
        *(u16*)(base + 6) = 0;
        return;
    }
    base += idx * 8;
    *(u32*)(base + 8) = *(u32*)(src + 2);
    *(u16*)(base + 4) = src[0];
    *(u16*)(base + 6) = src[1];
}
#pragma dont_inline reset

// Out of line: the animator functions that call it are in another file of the original.
#pragma dont_inline on
extern "C" void fn_801AE3B8(u8* p, s32 i, u8* src) {
    if (src == 0) {
        u16 zero = 0;
        p = p + i * 8;
        *(u16*)(p + 0x16) = zero;
        return;
    }
    p = p + i * 8;
    *(u32*)(p + 0x18) = *(u32*)(src + 4);
    *(u16*)(p + 0x14) = *(u16*)(src + 0);
    *(u16*)(p + 0x16) = *(u16*)(src + 2);
}
#pragma dont_inline reset

extern "C" void fn_801AE3F8(u8* p, s32 i, u8* src) {
    if (src == 0) {
        p = p + i * 12;
        *(u16*)(p + 0x5a) = 0;
        return;
    }
    p = p + i * 12;
    *(u32*)(p + 0x5c) = *(u32*)(src + 8);
    *(u16*)(p + 0x58) = *(u16*)(src + 4);
    *(u16*)(p + 0x5a) = *(u16*)(src + 6);
}

// Out of line: the animator functions that call these are in another file of the original.
#pragma dont_inline on
extern "C" void fn_801AE438(u8* p, s32 i, u8* src) {
    if (src == 0) {
        p = p + (i << 3);
        *(u16*)(p + 0xb6) = 0;
        return;
    }
    p = p + (i << 3);
    *(u32*)(p + 0xb8) = *(u32*)(src + 4);
    *(u16*)(p + 0xb4) = *(u16*)(src + 0);
    *(u16*)(p + 0xb6) = *(u16*)(src + 2);
}

extern "C" void fn_801AE478(u8* p, s32 i, u8* src) {
    if (src == 0) {
        p = p + i * 8;
        *(u16*)(p + 0xd6) = 0;
        return;
    }
    p = p + i * 8;
    *(u32*)(p + 0xd8) = *(u32*)(src + 4);
    *(u16*)(p + 0xd4) = *(u16*)(src + 0);
    *(u16*)(p + 0xd6) = *(u16*)(src + 2);
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" void fn_801AE4B8(u8* self, u8* other) {
    u16 i;
    u8 flag;
    if ((*(u32*)(self + 8) & 1) && *(void**)(self + 4) != NULL) {
        for (i = 0; i < *(u16*)(other + 0x7c); i++) {
            flag = 0;
            fn_801ACCF4(*(u8**)(self + 4), i, &flag);
            if (flag != 0) {
                *(u32*)(((u8**)*(u32*)(other + 0x80))[i] + 0xc) &= ~1;
            } else {
                *(u32*)(((u8**)*(u32*)(other + 0x80))[i] + 0xc) |= 1;
            }
        }
    }
}
#pragma dont_inline reset
extern void* lbl_8029B5F8[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_801AE580(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B5F8;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801AE5C8(u8* p, u8* src) {
    if (*(u32*)(src + 8) & 4) {
        *(u32*)(p + 0x14) |= 2;
    } else {
        *(u32*)(p + 0x14) &= ~2;
    }
    if (*(u32*)(src + 8) & 8) {
        *(u32*)(p + 0x14) |= 1;
    } else {
        *(u32*)(p + 0x14) &= ~1;
    }
    ((VObj_801AE5C8*)p)->vf0(src + 0x88, *(s32*)(src + 0x84));
}

extern "C" void fn_801AE6DC(void* a, u8* p);
extern "C" void fn_801AE650(VObj_801AE5C8* self, u8* p, s32 b) {
    self->vf0(p + 0x88, b);
}

extern "C" void* fn_801AE680(void* p) {
    *(u16*)((u8*)p + 0x0) = 0;
    *(u16*)((u8*)p + 0x2) = 0;
    *(u16*)((u8*)p + 0x4) = 0;
    *(u32*)((u8*)p + 0x8) = 0;
    *(u32*)((u8*)p + 0xc) = 0;
    *(u32*)((u8*)p + 0x10) = 0;
    *(u16*)((u8*)p + 0x14) = 0;
    *(u16*)((u8*)p + 0x16) = 0;
    *(u32*)((u8*)p + 0x18) = 0;
    *(u32*)((u8*)p + 0x1c) = 0;
    *(u32*)((u8*)p + 0x20) = 0;
    *(u32*)((u8*)p + 0x24) = 0;
    return p;
}

extern "C" void fn_801AE6B8(void* a, u8* p) {
    fn_801AE6DC(a, p + 0x88);
}

extern "C" void fn_801AE7D0(void* a, u8* b, u16 c);
extern "C" void fn_801BC2AC(s32 a, s32 b);
extern "C" void PPCSync(void);
extern "C" void fn_801AE6DC(void* a, u8* p) {
    u16 i;
    s32 tmp;

    i = 0;
    tmp = *(s32*)(p + 4);
    *(s32*)(p + 4) = *(s32*)(p + 8);
    *(s32*)(p + 8) = tmp;
    tmp = *(s32*)(p + 0xc);
    *(s32*)(p + 0xc) = *(s32*)(p + 0x10);
    *(s32*)(p + 0x10) = tmp;
    for (; i < *(u16*)a; i++) {
        fn_801AE7D0(*(void**)(*(u8**)((u8*)a + 8) + i * 0x24 + 0x20), p, i);
    }
    fn_801BC2AC(*(s32*)(p + 4), *(s32*)(*(u8**)p) * 0xc);
    fn_801BC2AC(*(s32*)(p + 0xc), *(s32*)(*(u8**)p + 4) * 0xc);
    PPCSync();
    *(s32*)(p + 0x2c) = *(s32*)(p + 4);
    *(s32*)(p + 0x30) = *(s32*)(p + 0xc);
}

#pragma dont_inline on
extern "C" u32* fn_801AE7B0(u32* p, u32 v) {
    p[0] = v;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 3;
    return p;
}
#pragma dont_inline reset

extern "C" void fn_801AF074(u8*, void*, u16, f32*);
extern "C" void fn_801AE7D0(void* a, u8* model, u16 cluster) {
    u32 index = 0;
    if (*(NaviClusterAnimation**)(((u8*)a) + 4)) {
        for (u16 i = 0; i < cluster; i++) {
            index += *(u16*)(*(u8**)(*(u8**)((u8*)a) + 8) + i * 0x24 + 0x10);
        }
        u16 count = *(u16*)(*(u8**)(*(u8**)((u8*)a) + 8) + cluster * 0x24 + 0x10);
        for (u16 i = 0; i < count; i++) {
            (*(f32**)(((u8*)a) + 8))[i] = (*(NaviClusterAnimation**)(((u8*)a) + 4))->getWeight(index++);
        }
        fn_801AF074(((u8*)a), model, cluster, *(f32**)(((u8*)a) + 8));
    }
}

#pragma push
#pragma fp_contract off
#pragma use_lmw_stmw off
extern "C" void fn_801AE940(void* arg0, void* arg1, void* arg2, void* arg3, f32* weights) {
    struct LocalCluster {
        f32 maxAngle;
        f32 minAngle;
        void* clusterKey;
        u8 flags;
        u8 pad_0d[3];
        u16 keyNum;
        u16 posNum;
        u16 nrmNum;
        u16 clusterVertexNum;
        u16* posDstIdx;
    };
    struct LocalClusterKey {
        u16 posNum;
        u16 nrmNum;
        u16* posFlag;
        u16* nrmFlag;
    };
    struct LocalDeformData {
        u8 pad[0x18];
        Vec* vtxPos;
    };
    struct LocalDeformer {
        LocalDeformData* deformData;
    };
    struct LocalVtxBuf {
        void* vtxData;
        f32* currentVtxPos;
    };

    LocalDeformer* self = (LocalDeformer*)arg0;
    LocalVtxBuf* vtxBuf = (LocalVtxBuf*)arg1;
    LocalCluster* cluster = (LocalCluster*)arg2;
    LocalClusterKey* key = (LocalClusterKey*)arg3;

    int posNum;
    Vec* srcPos;
    int keyNum;
    f32* dstPos;
    u16* posDstIdx;
    posNum = cluster->posNum;
    keyNum = cluster->keyNum;
    dstPos = vtxBuf->currentVtxPos;
    srcPos = self->deformData->vtxPos;
    posDstIdx = cluster->posDstIdx;

    for (int i = 0; i < posNum; i++) {
        int idx = posDstIdx[i] * 3;
        dstPos[idx + 0] = 0.0f;
        dstPos[idx + 1] = 0.0f;
        dstPos[idx + 2] = 0.0f;
    }

    f32 sign[2] = { 1.0f, -1.0f };
    for (u16 i = 0; i < posNum; i++) {
        int dstIdx = cluster->posDstIdx[i] * 3;
        f32* dst = &dstPos[dstIdx];
        Vec* src;
        for (u16 j = 0; j < keyNum; j++) {
            int flag = key[j].posFlag[i];
            src = &srcPos[flag & ~0xE000];
            f32 x = src->x;
            f32 y = src->y;
            f32 z = src->z;
            x *= sign[(flag & 0x8000) >> 15];
            y *= sign[(flag & 0x4000) >> 14];
            z *= sign[(flag & 0x2000) >> 13];
            dst[0] += x * weights[j];
            dst[1] += y * weights[j];
            dst[2] += z * weights[j];
        }
    }
}
#pragma pop

struct Cluster_801AF074 {
    u8 pad_00[0xc];
    u8 flags;
    u8 pad_0d[3];
    u16 keyNum;
    u8 pad_12[0x12];
};
struct ClusterKey_801AF074 {
    u8 pad[0xc];
};
struct DeformData_801AF074 {
    u8 pad_00[8];
    Cluster_801AF074* clusters;
    ClusterKey_801AF074* clusterKeys;
    Cluster_801AF074* getClusterPointer(u16 idx) { return &clusters[idx]; }
    ClusterKey_801AF074* getClusterKeyPointer(u16 idx) { return &clusterKeys[idx]; }
};
struct Deformer_801AF074 {
    DeformData_801AF074* deformData;
    u8 pad_04[0xc];
    u32 flags;
    bool checkFlag(u32 flag) const { return flags & flag; }
};
struct VtxData_801AF074 {
    u8 pad_00[0x50];
    s32 vtxPosType;
    u8 pad_54[4];
    s32 vtxNrmType;
    s32 getVtxPosType() const { return vtxPosType; }
    s32 getVtxNrmType() const { return vtxNrmType; }
};
struct VtxBuf_801AF074 {
    VtxData_801AF074* vtxData;
    VtxData_801AF074* getVertexData() const { return vtxData; }
};

extern "C" void fn_801AF248(void* self, int count, f32* weights);
extern "C" void fn_801AE940(void*, void*, void*, void*, f32*);
extern "C" void fn_801AEBD0(void*, void*, void*, void*, f32*);
extern "C" void fn_801AF074(u8* self, void* vtxbuffer, u16 index, f32* weights) {
    if (((Deformer_801AF074*)self)->checkFlag(2) && ((VtxBuf_801AF074*)vtxbuffer)->getVertexData()->getVtxPosType() == 4) {
        Cluster_801AF074* cluster = ((Deformer_801AF074*)self)->deformData->getClusterPointer(index);
        u16 size = 0;
        for (u16 i = 0; i < index; i++) {
            size += ((Deformer_801AF074*)self)->deformData->getClusterPointer(i)->keyNum + 1;
        }
        ClusterKey_801AF074* key = ((Deformer_801AF074*)self)->deformData->getClusterKeyPointer(size);
        fn_801AF248(self, cluster->keyNum, weights);
        fn_801AE940(self, vtxbuffer, cluster, key, weights);
        if (((Deformer_801AF074*)self)->checkFlag(1) && cluster->flags && ((VtxBuf_801AF074*)vtxbuffer)->getVertexData()->getVtxNrmType() == 4) {
            fn_801AEBD0(self, vtxbuffer, cluster, key, weights);
        }
    }
}

extern "C" void fn_801AF248(void* self, int count, f32* weights) {
    f32 total = 0.0f;
    for (u16 i = 0; i < count; i++) {
        total += weights[i];
    }
    total = 1.0f / total;

    for (u16 i = 0; i < count; i++) {
        weights[i] *= total;
    }
}

extern "C" void fn_80193304(void* transInfo, void* outMtx);
extern "C" void fn_801C5D74(void* p, void* q);
extern "C" char* lbl_802FF704;
extern "C" void fn_801BA614(void* a, void* b, f32 x, f32 y, f32 z);
extern "C" void* fn_801B3658(void* base, u32 offset);
extern "C" void* fn_801B3640(void* base, u32 offset);
extern "C" void* fn_801B3628(void* base, u32 offset);
extern "C" void* fn_801B0AF0(void* a, void* b, void* c, void* d);
extern "C" void* fn_801B1F9C(void* a, void* b, void* c, void* d);
extern "C" void* fn_801B1504(void* a, void* b, void* c, void* d);
extern "C" void fn_801AF42C(void* a, void* b) {
    extern u32 lbl_8020268C[];
    extern f32 lbl_802EE5BC[];
    extern f32 lbl_802EE5C8[];
    extern u8 lbl_802EE58C[];
    typedef union {
        u32 i[3];
        f32 f[3];
    } Pun_801AF42C;
    Pun_801AF42C v = *(Pun_801AF42C*)lbl_8020268C;
    f32* fa = (f32*)a;
    lbl_802EE5BC[0] = fa[0];
    lbl_802EE5BC[1] = fa[1];
    lbl_802EE5BC[2] = fa[2];
    lbl_802EE5C8[0] = v.f[0];
    lbl_802EE5C8[1] = v.f[1];
    lbl_802EE5C8[2] = v.f[2];
    fn_801BA614(b, lbl_802EE58C, fa[0], fa[1], fa[2]);
}

#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801AF4B4(void* param_1) {
    extern f32 lbl_802EE5BC[];
    extern u8 lbl_802EE58C[];

    struct Trans {
        f32 x, y, z;
    };
    struct MtxBuf {
        u8 pad0[4];
        u8* scaleFlag;
        u8 pad8[4];
        f32 (*anmMtx)[3][4];
        void setScaleFlag(int idx, u8 flag) { scaleFlag[idx] = flag; }
    };

    const Trans* transInfo = (const Trans*)param_1;
    u16 jntNo = *(u16*)(lbl_802FF704 + 0x14);
    void* anmMtx;
    MtxBuf* mtxBuf = (MtxBuf*)lbl_802FF700;
    anmMtx = mtxBuf->anmMtx[jntNo];

    f32 sz = transInfo->z * lbl_802EE5BC[2];
    f32 sx = lbl_802EE5BC[0] * transInfo->x;
    f32 sy = lbl_802EE5BC[1] * transInfo->y;
    lbl_802EE5BC[2] = sz;
    lbl_802EE5BC[0] = sx;
    lbl_802EE5BC[1] = sy;

    fn_80193304((void*)transInfo, anmMtx);

    int scaleOne;
    if (1.0f == lbl_802EE5BC[0] && 1.0f == lbl_802EE5BC[1] && 1.0f == lbl_802EE5BC[2]) {
        scaleOne = 1;
    } else {
        scaleOne = 0;
    }

    if (!scaleOne) {
        mtxBuf->setScaleFlag(jntNo, 0);
        fn_801BA614(anmMtx, anmMtx, transInfo->x, transInfo->y, transInfo->z);
    } else {
        mtxBuf->setScaleFlag(jntNo, 1);
    }

    fn_801C5DA8(lbl_802EE58C, anmMtx, lbl_802EE58C);
    fn_801C5D74(lbl_802EE58C, anmMtx);
}

extern "C" void fn_801933DC(s16 rx, s16 ry, s16 rz, f32 (*out)[4], f32 x, f32 y, f32 z);
extern "C" void fn_801AF5D4(void* param_1) {
    extern f32 lbl_802EE5BC[];
    extern f32 lbl_802EE58C[3][4];

    struct MtxBuf {
        u8 pad0[4];
        u8* scaleFlag;
        u8 pad8[4];
        f32 (*anmMtx)[3][4];
        void setScaleFlag(int idx, u8 flag) { scaleFlag[idx] = flag; }
    };

    const NaviJ3DTransformInfo* transInfo = (const NaviJ3DTransformInfo*)param_1;
    MtxBuf* mtxBuf = (MtxBuf*)lbl_802FF700;
    u16 jntNo = ((NaviJ3DJoint*)lbl_802FF704)->jointNo;
    f32 (*anmMtx)[4] = mtxBuf->anmMtx[jntNo];

    fn_801933DC(transInfo->rotation[0], transInfo->rotation[1], transInfo->rotation[2], anmMtx,
                transInfo->translation.x * lbl_802EE5BC[0], transInfo->translation.y * lbl_802EE5BC[1],
                transInfo->translation.z * lbl_802EE5BC[2]);
    fn_801C5DA8(lbl_802EE58C, anmMtx, lbl_802EE58C);

    f32 sx = lbl_802EE5BC[0] * transInfo->scale.x;
    f32 sy = lbl_802EE5BC[1] * transInfo->scale.y;
    lbl_802EE5BC[2] = transInfo->scale.z * lbl_802EE5BC[2];
    lbl_802EE5BC[0] = sx;
    lbl_802EE5BC[1] = sy;

    int scaleOne;
    if (1.0f == lbl_802EE5BC[0] && 1.0f == lbl_802EE5BC[1] && 1.0f == lbl_802EE5BC[2]) {
        scaleOne = 1;
    } else {
        scaleOne = 0;
    }

    if (!scaleOne) {
        mtxBuf->setScaleFlag(jntNo, 0);
        fn_801BA614(lbl_802EE58C, anmMtx, lbl_802EE5BC[0], lbl_802EE5BC[1], lbl_802EE5BC[2]);
        anmMtx[0][3] = lbl_802EE58C[0][3];
        anmMtx[1][3] = lbl_802EE58C[1][3];
        anmMtx[2][3] = lbl_802EE58C[2][3];
    } else {
        mtxBuf->setScaleFlag(jntNo, 1);
        fn_801C5D74(lbl_802EE58C, anmMtx);
    }
}

extern "C" f32 __fres(f32);
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801AF744(f32* scale) {
    extern f32 lbl_802EE5C8[];
    extern u8 lbl_802EE58C[];
    u16 index;
    f32* m;
    char* const joint = lbl_802FF704;
    u8* buffer = (u8*)lbl_802FF700;
    index = *(u16*)(joint + 0x14);
    m = *(f32**)(buffer + 12) + index * 12;
    fn_80193304(scale, m);
    if (scale[0] == 1.0f && scale[1] == 1.0f && scale[2] == 1.0f) {
        (*(u8**)(buffer + 4))[index] = 1;
    } else {
        f32 sx = scale[0];
        (*(u8**)(buffer + 4))[index] = 0;
        fn_801BA614(m, m, sx, scale[1], scale[2]);
    }
    if ((u8)joint[0x17] == 1) {
        f32 x = __fres(lbl_802EE5C8[0]);
        f32 y = __fres(lbl_802EE5C8[1]);
        f32 z = __fres(lbl_802EE5C8[2]);
        m[0] *= x;
        m[1] *= x;
        m[2] *= x;
        m[4] *= y;
        m[5] *= y;
        m[6] *= y;
        m[8] *= z;
        m[9] *= z;
        m[10] *= z;
    }
    fn_801C5DA8(lbl_802EE58C, m, lbl_802EE58C);
    fn_801C5D74(lbl_802EE58C, m);
    lbl_802EE5C8[0] = scale[0];
    lbl_802EE5C8[1] = scale[1];
    lbl_802EE5C8[2] = scale[2];
}
#pragma pop
extern "C" void fn_801AF8C4(u8* self, void* node) {
    if (*(u8**)(self + 0xc) == 0) {
        *(void**)(self + 0xc) = node;
        return;
    }
    self = *(u8**)(self + 0xc);
    while (*(u8**)(self + 0x10) != 0) {
        self = *(u8**)(self + 0x10);
    }
    *(void**)(self + 0x10) = node;
}

// J3DJoint::J3DJoint(): an unlinked joint with the default transform and an empty bounding box and sphere.
extern "C" void __ct__8J3DJointFv(NaviJ3DJoint* joint) {
    joint->callBackUserData = 0;
    joint->callBack = NULL;
    joint->unk_0x8 = 0;
    joint->child = NULL;
    joint->younger = NULL;
    joint->jointNo = 0;
    joint->kind = 1;
    joint->scaleCompensate = FALSE;
    *(Blk32_801AF8F8*)&joint->transformInfo = J3DTransformInfo_default; // copied as words
    joint->radius = 0.0f;
    joint->mtxCalc = NULL;
    joint->mesh = NULL;
    Vec3f_801AF8F8 min = J3DJoint_defaultMin;
    joint->min.x = min.x;
    joint->min.y = min.y;
    joint->min.z = min.z;
    Vec3f_801AF8F8 max = J3DJoint_defaultMax;
    joint->max.x = max.x;
    joint->max.y = max.y;
    joint->max.z = max.z;
}

extern "C" void fn_80198608(void*);
extern s32 lbl_802FF6F0;
extern "C" void fn_801AF9F4(void* selfPtr) {
    struct MatAnm {
        virtual void v0();
        virtual void calc(void*);
    };
    struct Mat {
        virtual void calc(void*);
        virtual void v1();
        virtual void makeDisplayList();
        Mat* next;
        u8* shape;
        u8 pad_0c[4];
        u32 mode;
        u16 idx;
        u8 pad_16[0x26];
        MatAnm* matAnm;
        MatAnm* getMaterialAnm() const {
            if ((u32)matAnm < 0xC0000000) {
                return matAnm;
            } else {
                return 0;
            }
        }
        u32 isDrawModeOpaTexEdge() const { return (mode & 3) == 0; }
    };
    struct DrawBuf {
        u8 pad[0x1c];
        void* zMtx;
    };
    struct MatPacket {
        virtual u8 entry(DrawBuf*);
        u8 pad_04[0xc];
        u32 locked;
        u8 pad_14[0x18];
        void* shapePacket;
        u8 pad_30[0xc];
        void* matAnm;
    };
    struct MtxBuf {
        u8 pad[0xc];
        u8* anmMtx;
    };
    struct Model {
        u8 pad_00[0x84];
        MtxBuf* mtxBuf;
        u8 pad_88[0x38];
        MatPacket* matPackets;
        u8* shapePackets;
    };
    struct Sys {
        u8 pad_00[0x38];
        Model* model;
        MatPacket* matPacket;
        u8 pad_40[8];
        DrawBuf* drawBuf[2];
    };
    struct Joint {
        u8 pad_00[0x14];
        u16 jntNo;
        u8 pad_16[0x42];
        Mat* mesh;
    };

    Joint* self = (Joint*)selfPtr;
    void* anmMtx = ((Sys*)g_j3dSys)->model->mtxBuf->anmMtx + self->jntNo * 0x30;
    ((Sys*)g_j3dSys)->drawBuf[0]->zMtx = anmMtx;
    ((Sys*)g_j3dSys)->drawBuf[1]->zMtx = anmMtx;

    MatPacket* matPacket;
    for (Mat* mesh = self->mesh; mesh != 0;) {
        if (*(u32*)(mesh->shape + 0xc) & 1) {
            mesh = mesh->next;
        } else {
            matPacket = &((Sys*)g_j3dSys)->model->matPackets[mesh->idx];
            void* shapePacket = ((Sys*)g_j3dSys)->model->shapePackets + *(u16*)(mesh->shape + 8) * 0x3c;
            if (!(matPacket->locked & 1)) {
                if (mesh->getMaterialAnm() != 0) {
                    mesh->getMaterialAnm()->calc(mesh);
                }
                mesh->calc(anmMtx);
            }
            fn_80198608(mesh);
            matPacket->matAnm = mesh->getMaterialAnm();
            matPacket->shapePacket = shapePacket;
            DrawBuf* drawBuffer = ((Sys*)g_j3dSys)->drawBuf[mesh->isDrawModeOpaTexEdge()];
            if (matPacket->entry(drawBuffer)) {
                ((Sys*)g_j3dSys)->matPacket = matPacket;
                lbl_802FF6F0++;
                mesh->makeDisplayList();
            }
            mesh = mesh->next;
        }
    }
}

extern "C" void fn_801AFB98(void* p) {
    extern f32 lbl_802EE5BC[];
    extern f32 lbl_802EE5C8[];
    extern u8 lbl_802EE58C[];
    struct MtxCalc {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void calc();
    };
    typedef void (*Callback)(void*, int);
    char* joint = (char*)p;
    Callback cb;
    void* prev = 0;
    f32 m[3][4];
    fn_801C5D74(lbl_802EE58C, m);
    f32 x = lbl_802EE5BC[0];
    f32 y = lbl_802EE5BC[1];
    f32 z = lbl_802EE5BC[2];
    f32 px = lbl_802EE5C8[0];
    f32 py = lbl_802EE5C8[1];
    f32 pz = lbl_802EE5C8[2];
    MtxCalc* calc = *(MtxCalc**)(joint + 0x54);
    if (calc) {
        prev = lbl_802FF708;
        lbl_802FF704 = joint;
        lbl_802FF708 = calc;
        calc->calc();
    } else if (lbl_802FF708) {
        lbl_802FF704 = joint;
        ((MtxCalc*)lbl_802FF708)->calc();
    }
    cb = *(Callback*)(joint + 4);
    if (cb) cb(p, 0);
    if (*(void**)(joint + 12)) fn_801AFB98(*(void**)(joint + 12));
    fn_801C5D74(m, lbl_802EE58C);
    lbl_802EE5BC[0] = x;
    lbl_802EE5BC[1] = y;
    lbl_802EE5BC[2] = z;
    lbl_802EE5C8[0] = px;
    lbl_802EE5C8[1] = py;
    lbl_802EE5C8[2] = pz;
    if (prev) lbl_802FF708 = prev;
    if (cb) cb(p, 1);
    if (*(void**)(joint + 16)) fn_801AFB98(*(void**)(joint + 16));
}

// Called, not inlined, by the model loader: in the original they're in another file.
#pragma push
#pragma auto_inline off
extern "C" void fn_801AFD48(void* param_1) {
    *(u16*)((u8*)param_1 + 0x4) = 0;
    *(u16*)((u8*)param_1 + 0x6) = 0;
    *(u32*)((u8*)param_1 + 0x8) = 0;
    *(u32*)((u8*)param_1 + 0xc) = 0;
    *(u32*)((u8*)param_1 + 0x10) = 0;
    *(u32*)((u8*)param_1 + 0x14) = 0;
    *(u32*)((u8*)param_1 + 0x18) = 0;
    *(u16*)((u8*)param_1 + 0x1c) = 0;
}

extern "C" void* lbl_8029B61C[];
extern "C" void* fn_801AFD70(void* param_1) {
    *(void**)param_1 = lbl_8029B61C;
    *(u16*)((u8*)param_1 + 0x4) = 0;
    *(u16*)((u8*)param_1 + 0x6) = 0;
    *(u32*)((u8*)param_1 + 0x8) = 0;
    *(u32*)((u8*)param_1 + 0xc) = 0;
    *(u32*)((u8*)param_1 + 0x10) = 0;
    *(u32*)((u8*)param_1 + 0x14) = 0;
    *(u32*)((u8*)param_1 + 0x18) = 0;
    *(u16*)((u8*)param_1 + 0x1c) = 0;
    return param_1;
}
#pragma pop

extern void* lbl_8029B61C[];
extern "C" void* fn_801AFDA4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B61C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 J3DMaterialTable_removeMatColorAnimator(u8* p1, u8* p2) {
    u16 n = *(u16*)(p2 + 0x14);
    u32 ret = 0;
    u16 i;
    for (i = 0; i < n; i++) {
        u16 idx = ((u16*)*(u8**)(p2 + 0x18))[i];
        if (idx != 0xffff) {
            u8** arr = *(u8***)(p1 + 8);
            u32 v = *(u32*)(arr[idx] + 0x3c);
            if (v >= 0xc0000000) {
                v = 0;
            }
            if (v == 0) {
                ret = 1;
            } else {
                fn_801AE378((u8*)v, 0, 0);
            }
        }
    }
    return ret;
}

extern "C" u32 fn_801AFE98(u8* p1, u8* p2) {
    u16 n = *(u16*)(p2 + 0x16);
    u8* base = *(u8**)(p2 + 0x10);
    u32 ret = 0;
    u16 i;
    for (i = 0; i < n; i++) {
        u16 idx = ((u16*)*(u8**)(p2 + 0x18))[i];
        if (idx != 0xffff) {
            u8** arr = *(u8***)(p1 + 8);
            u32 v = *(u32*)(arr[idx] + 0x3c);
            if (v >= 0xc0000000) {
                v = 0;
            }
            if (v == 0) {
                ret = 1;
            } else {
                fn_801AE3F8((u8*)v, base[i * 8 + 4], 0);
            }
        }
    }
    return ret;
}

extern "C" s32 J3DMaterialTable_removeTexMtxAnimator(NaviJ3DMaterialTable* table, NaviJ3DAnmTextureSRTKey* anm) {
    u16 num = anm->getUpdateMaterialNum();
    s32 ret = 0;
    for (u16 i = 0; i < num; i++) {
        u16 matID = anm->getUpdateMaterialID(i);
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            u8 texMtxID = anm->updateTexMtxID[i].getIndex();
            if (matAnm == NULL) {
                ret = 1;
            } else if (texMtxID != 0xff) {
                fn_801AE3B8((u8*)matAnm, texMtxID, NULL);
            }
        }
    }
    return ret;
}

#pragma push
#pragma dont_inline off
extern "C" s32 J3DMaterialTable_removeTevRegAnimator(NaviJ3DMaterialTable* table, NaviJ3DAnmTevRegKey* anm) {
    u16 cRegNum = anm->getCRegUpdateMaterialNum();
    u16 kRegNum = anm->getKRegUpdateMaterialNum();
    s32 ret = 0;
    for (u16 i = 0; i < cRegNum; i++) {
        u16 matID = anm->cRegUpdateMaterialID[i];
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            u8 colorId = anm->cRegKeyTable[i].colorId;
            if (matAnm == NULL) {
                ret = 1;
            } else {
                fn_801AE438((u8*)matAnm, colorId, NULL);
            }
        }
    }
    for (u16 i = 0; i < kRegNum; i++) {
        u16 matID = anm->kRegUpdateMaterialID[i];
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            u8 colorId = anm->kRegKeyTable[i].colorId;
            if (matAnm == NULL) {
                ret = 1;
            } else {
                fn_801AE478((u8*)matAnm, colorId, NULL);
            }
        }
    }
    return ret;
}
#pragma pop

extern "C" void fn_801AE378(u8* base, u32 idx, u16* src);
extern "C" s32 fn_801B016C(NaviJ3DMaterialTable* table, NaviJ3DAnmColor* anm) {
    u16 num = anm->getUpdateMaterialNum();
    s32 ret = 0;
    if (table->locked == TRUE) {
        return 2;
    }
    for (u16 i = 0; i < num; i++) {
        u16 matID = anm->updateMaterialID[i];
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            if (matAnm == NULL) {
                ret = 1;
            } else {
                NaviJ3DTevColorAnm colorAnm(i, anm);
                fn_801AE378((u8*)matAnm, 0, (u16*)&colorAnm);
            }
        }
    }
    return ret;
}

#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" s32 fn_801B0240(u8* a, u8* p) {
    s32 r;
    u16 i;
    u16 n = *(u16*)(p + 0x16);
    u32 v;
    u16 t;
    struct Ctx_801B0240 c;

    r = 0;
    if (*(u16*)(a + 0x1c) == 1) {
        return 2;
    }
    for (i = 0; i < n; i++) {
        t = *(u16*)(*(u8**)(p + 0x18) + i * 2);
        if (t != 0xffff) {
            v = *(u32*)(*(u8**)(*(u8**)(a + 8) + t * 4) + 0x3c);
            if (v >= 0xC0000000) {
                v = 0;
            }
            if (v == 0) {
                r = 1;
            } else {
                c.vt = lbl_8027F1FC;
                c.a = i;
                c.b = 1;
                c.obj = p;
                fn_801AE3F8((u8*)v, *(u8*)(*(u8**)(p + 0x10) + i * 8 + 4), (u8*)&c);
                c.vt = lbl_8027F1FC;
            }
        }
    }
    return r;
}

extern u8 lbl_80202594[];
#pragma push
#pragma dont_inline off
#pragma inline_max_size(50)
extern "C" s32 fn_801B033C(NaviJ3DMaterialTable* self, NaviJ3DAnmTextureSRTKey* key) {
    NaviJ3DAnmTextureSRTKey* const anm = key;
    NaviJ3DMaterialTable* const table = self;
    u16 num = anm->getUpdateMaterialNum();
    int result = 0;
    if (table->locked == TRUE) {
        result = 2;
    } else {
        for (u16 i = 0; i < num; i++) {
            u16 matID = anm->getUpdateMaterialID(i);
            if (matID == NAVI_J3D_MATERIAL_ID_NONE) continue;
            NaviJ3DMaterial* mat = table->materials[matID];
            u8 id = anm->updateTexMtxID[i].getIndex();
            if (!mat->getMaterialAnm()) {
                result = 1;
            } else if (id != 0xff) {
                if (!(*(TexGenBlock_801A9CFC**)((u8*)mat + 0x28))->getTexMtx(id)) {
                    void* mtx = __nw__FUl(0x94);
                    if (mtx) fn_801A7C90(mtx, lbl_80202594);
                    result = 4;
                    (*(TexGenBlock_801A9CFC**)((u8*)mat + 0x28))->setTexMtx(id, mtx);
                }
            }
        }
    }
    s32 ret = result;
    if (ret) return ret;
    if (table->locked == TRUE) return 2;
    for (u16 i = 0; i < num; i++) {
        u16 matID = anm->getUpdateMaterialID(i);
        if (matID == NAVI_J3D_MATERIAL_ID_NONE) continue;
        NaviJ3DMaterial* mat = table->materials[matID];
        void* matAnm = mat->getMaterialAnm();
        u8 id = anm->updateTexMtxID[i].getIndex();
        if (!matAnm) {
            ret = 1;
        } else if (id != 0xff) {
            if ((*(TexGenBlock_801A9CFC**)((u8*)mat + 0x28))->getTexCoord(id)) {
                u8* coord = (*(TexGenBlock_801A9CFC**)((u8*)mat + 0x28))->getTexCoord(id);
                u32 index = (u8)id;
                coord[2] = 30 + index * 3;
            }
            u8* mtx = (*(TexGenBlock_801A9CFC**)((u8*)mat + 0x28))->getTexMtx(id);
            mtx[1] = (mtx[1] & 0x3f) | (*(u32*)((u8*)anm + 0x78) << 7);
            Vec*& centers = *(Vec**)((u8*)anm + 0x40);
            *(f32*)(mtx + 4) = centers[i].x;
            *(f32*)(mtx + 8) = centers[i].y;
            *(f32*)(mtx + 12) = centers[i].z;
            NaviJ3DTevColorAnm animator(i, anm);
            fn_801AE3B8((u8*)matAnm, id, (u8*)&animator);
        }
    }
    return ret;
}
#pragma inline_max_size(250)
extern "C" s32 fn_801B05E0(NaviJ3DMaterialTable* table, NaviJ3DAnmTevRegKey* anm) {
    u16 cRegNum = anm->getCRegUpdateMaterialNum();
    u16 kRegNum = anm->getKRegUpdateMaterialNum();
    s32 ret = 0;
    if (table->locked == TRUE) {
        return 2;
    }
    for (u16 i = 0; i < cRegNum; i++) {
        u16 matID = anm->cRegUpdateMaterialID[i];
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            u8 colorId = anm->cRegKeyTable[i].getColorId();
            if (matAnm == NULL) {
                ret = 1;
            } else {
                NaviJ3DTevColorAnm colorAnm(i, anm);
                fn_801AE438((u8*)matAnm, colorId, (u8*)&colorAnm);
            }
        }
    }
    for (u16 i = 0; i < kRegNum; i++) {
        u16 matID = anm->kRegUpdateMaterialID[i];
        if (matID != NAVI_J3D_MATERIAL_ID_NONE) {
            void* matAnm = table->materials[matID]->getMaterialAnm();
            u8 colorId = anm->kRegKeyTable[i].colorId;
            if (matAnm == NULL) {
                ret = 1;
            } else {
                NaviJ3DTevColorAnm kColorAnm(i, anm);
                fn_801AE478((u8*)matAnm, colorId, (u8*)&kColorAnm);
            }
        }
    }
    return ret;
}

#pragma push
#pragma opt_propagation off
extern "C" void* fn_801B075C(void* selfPtr, const J3DMaterialBlock& block) {
    struct Factory {
        u16 mMaterialNum;
        void* mInitData;
        void* mMatRemapTable;
        void* mIndInitData;
        void* mMatColors;
        void* mNumColorChans;
        void* mColorChanInfo;
        void* mAmbientColors;
        void* mLightInfo;
        void* mTexGenNums;
        void* mTexCoordInfo;
        void* mTexCoord2Info;
        void* mTexMtxInfo;
        void* mTexMtxInfo2;
        void* mTextureRemapTable;
        void* mCullModeInfo;
        void* mTevOrderInfo;
        void* mTevColors;
        void* mTevKColors;
        void* mTevStageNums;
        void* mTevStageInfo;
        void* mTevSwapModeInfo;
        void* mTevSwapModeTableInfo;
        void* mFogInfo;
        void* mAlphaCompInfo;
        void* mBlendInfo;
        void* mZModeInfo;
        void* mZCompareInfo;
        void* mDitherInfo;
        void* mNBTScaleInfo;
        void* mDisplayLists;
        void* mPatchInfo;
        void* mCurrMtxInfo;
        void* mPEModes;
    };
    ((Factory*)selfPtr)->mMaterialNum = block.mNumMaterials;
    ((Factory*)selfPtr)->mInitData = fn_801B37D8((void*)&block, (u32)block.mMatEntryDataOffset);
    ((Factory*)selfPtr)->mMatRemapTable = fn_80174BA0((void*)&block, (u32)block.mMatRemapTableOffset);
    if (block.mIndTextureInfoOffset && (u32)block.mIndTextureInfoOffset - (u32)block.mStringTableOffset > 4) {
        ((Factory*)selfPtr)->mIndInitData = fn_801B37C0((void*)&block, (u32)block.mIndTextureInfoOffset);
    } else {
        ((Factory*)selfPtr)->mIndInitData = nullptr;
    }
    ((Factory*)selfPtr)->mCullModeInfo = fn_80174B70((void*)&block, (u32)block.mCullModeInfoOffset);
    ((Factory*)selfPtr)->mMatColors = fn_80174B58((void*)&block, (u32)block.mMatColorsOffset);
    ((Factory*)selfPtr)->mNumColorChans = fn_80174B40((void*)&block, (u32)block.mNumColorChansOffset);
    ((Factory*)selfPtr)->mColorChanInfo = fn_801B37A8((void*)&block, (u32)block.mColorChanInfoOffset);
    ((Factory*)selfPtr)->mAmbientColors = fn_80174B58((void*)&block, (u32)block.mAmbientColorOffset);
    ((Factory*)selfPtr)->mLightInfo = fn_801B3790((void*)&block, (u32)block.mLightInfoOffset);
    ((Factory*)selfPtr)->mTexGenNums = fn_80174B40((void*)&block, (u32)block.mNumTexCoordsOffset);
    ((Factory*)selfPtr)->mTexCoordInfo = fn_801B3778((void*)&block, (u32)block.mTexCoordInfoOffset);
    ((Factory*)selfPtr)->mTexCoord2Info = fn_801B3760((void*)&block, (u32)block.mTexCoord2InfoOffset);
    ((Factory*)selfPtr)->mTexMtxInfo = fn_801B3748((void*)&block, (u32)block.mTexMtxInfoOffset);
    ((Factory*)selfPtr)->mTexMtxInfo2 = fn_801B3748((void*)&block, (u32)block.mTexMtxInfo2Offset);
    ((Factory*)selfPtr)->mTextureRemapTable = fn_80174BA0((void*)&block, (u32)block.mTextureRemapTableOffset);
    ((Factory*)selfPtr)->mTevOrderInfo = fn_801B3730((void*)&block, (u32)block.mTevOrderInfoOffset);
    ((Factory*)selfPtr)->mTevColors = fn_80174AC8((void*)&block, (u32)block.mTevColorsOffset);
    ((Factory*)selfPtr)->mTevKColors = fn_80174B58((void*)&block, (u32)block.mTevKColorsOffset);
    ((Factory*)selfPtr)->mTevStageNums = fn_80174B40((void*)&block, (u32)block.mNumTevStagesOffset);
    ((Factory*)selfPtr)->mTevStageInfo = fn_801B3718((void*)&block, (u32)block.mTevStageInfoOffset);
    ((Factory*)selfPtr)->mTevSwapModeInfo = fn_801B3700((void*)&block, (u32)block.mTevSwapModeInfoOffset);
    ((Factory*)selfPtr)->mTevSwapModeTableInfo = fn_801B36E8((void*)&block, (u32)block.mTevSwapModeTableInfoOffset);
    ((Factory*)selfPtr)->mFogInfo = fn_801B36D0((void*)&block, (u32)block.mFogInfoOffset);
    ((Factory*)selfPtr)->mAlphaCompInfo = fn_801B36B8((void*)&block, (u32)block.mAlphaCompInfoOffset);
    ((Factory*)selfPtr)->mBlendInfo = fn_801B36A0((void*)&block, (u32)block.mBlendInfoOffset);
    ((Factory*)selfPtr)->mZModeInfo = fn_801B3688((void*)&block, (u32)block.mZModeInfoOffset);
    ((Factory*)selfPtr)->mZCompareInfo = fn_80174B40((void*)&block, (u32)block.mZCompareInfoOffset);
    ((Factory*)selfPtr)->mDitherInfo = fn_80174B40((void*)&block, (u32)block.mDitherInfoOffset);
    ((Factory*)selfPtr)->mNBTScaleInfo = fn_801B3670((void*)&block, (u32)block.mNBTScaleInfoOffset);
    ((Factory*)selfPtr)->mDisplayLists = nullptr;
    ((Factory*)selfPtr)->mPatchInfo = nullptr;
    ((Factory*)selfPtr)->mCurrMtxInfo = nullptr;
    ((Factory*)selfPtr)->mPEModes = nullptr;
    return selfPtr;
}
#pragma pop

#pragma use_lmw_stmw reset
#pragma dont_inline reset
extern "C" void* fn_801B09A4(void* self, void* src) {
    u8* d = (u8*)self;
    u8* s = (u8*)src;
    *(u16*)d = *(u16*)(s + 8);
    *(u32*)(d + 4) = 0;
    *(void**)(d + 0x78) = fn_801B3658(src, *(u32*)(s + 0xc));
    *(void**)(d + 0x7c) = fn_801B3640(src, *(u32*)(s + 0x10));
    *(void**)(d + 0x80) = fn_801B3628(src, *(u32*)(s + 0x14));
    *(void**)(d + 0x84) = fn_80174B40(src, *(u32*)(s + 0x18));
    return self;
}

extern "C" s32 fn_801B0A2C(void* self) {
    u16 n = *(u16*)self;
    s32 cnt = 0;
    s32 max = -1;
    u16 i;
    for (i = 0; i < n; i++) {
        if (max < ((u16*)*(u8**)((u8*)self + 8))[i]) {
            max = ((u16*)*(u8**)((u8*)self + 8))[i];
            cnt++;
        }
    }
    return cnt;
}

extern "C" void* fn_801B3658(void* base, u32 offset);
extern "C" void* fn_801B3640(void* base, u32 offset);
extern "C" void* fn_801B3628(void* base, u32 offset);
extern "C" void* fn_801B0AF0(void* a, void* b, void* c, void* d);
extern "C" void* fn_801B1F9C(void* a, void* b, void* c, void* d);
extern "C" void* fn_801B1504(void* a, void* b, void* c, void* d);
extern "C" void* fn_801B0A74(void* a, void* b, s32 sel, void* c, void* d) {
    switch (sel) {
    case 0:
        b = fn_801B0AF0(a, b, c, d);
        break;
    case 1:
        b = fn_801B1F9C(a, b, c, d);
        break;
    case 2:
        b = fn_801B1504(a, b, c, d);
        break;
    }
    return b;
}

extern "C" void fn_801B293C(u32*, u8*, s32, s32);
extern "C" void fn_801B1E30(void* self, void* material, u16 index) {
    struct Coord {
        u8 type, source, matrix, pad;
        u16 reg;
    };
    u8* p = (u8*)self;
    extern u32 lbl_80202574[];
    Coord coords[8];
    *(u32*)&coords[0] = lbl_80202574[0];
    coords[0].reg = coords[0].matrix;
    *(u32*)&coords[1] = lbl_80202574[0];
    coords[1].reg = coords[1].matrix;
    *(u32*)&coords[2] = lbl_80202574[0];
    coords[2].reg = coords[2].matrix;
    *(u32*)&coords[3] = lbl_80202574[0];
    coords[3].reg = coords[3].matrix;
    *(u32*)&coords[4] = lbl_80202574[0];
    coords[4].reg = coords[4].matrix;
    *(u32*)&coords[5] = lbl_80202574[0];
    coords[5].reg = coords[5].matrix;
    *(u32*)&coords[6] = lbl_80202574[0];
    coords[6].reg = coords[6].matrix;
    *(u32*)&coords[7] = lbl_80202574[0];
    coords[7].reg = coords[7].matrix;
    u8 id = *(*(u8**)(p + 4) + (*(u16**)(p + 8))[index] * 0x14c + 3);
    u32 count = id != 0xff ? (*(u8**)(p + 0x24))[id] : 0;
    for (u8 i = 0; i < count; i++) {
        Coord info;
        fn_801B293C((u32*)&info, p, index, i);
        *(u32*)&coords[i] = *(u32*)&info;
    }
    ((u32*)material)[16] = (coords[0].matrix << 6) | (coords[1].matrix << 12) |
                           (coords[2].matrix << 18) | (coords[3].matrix << 24);
    ((u32*)material)[17] = coords[4].matrix | (coords[5].matrix << 6) |
                           (coords[6].matrix << 12) | (coords[7].matrix << 18);
}

extern "C" int fn_801B22D4(void* a, s32 b, u16 c, void* d);
extern "C" s32 fn_801B2670(void* a, u32 b, u16 c, void* d);
extern "C" int fn_801B2534(void* a, s32 b, u16 c, void* d);
extern "C" int fn_801B2254(void* a, s32 b, s32 sel, u16 c, void* d) {
    int r = 0;
    switch (sel) {
    case 0:
        r = fn_801B22D4(a, b, c, d);
        break;
    case 1:
        r = fn_801B2670(a, b, c, d);
        break;
    case 2:
        r = fn_801B2534(a, b, c, d);
        break;
    }
    return r;
}

extern "C" int fn_80197A0C(u32);
extern "C" int fn_80197A38(u16);
#pragma use_lmw_stmw off
extern "C" int fn_801B22D4(void* a, s32 b, u16 c, void* d) {
    u8* p = (u8*)a;
    extern int fn_801979BC(u32);
    extern int fn_80197A80(int);
    extern int fn_80197A94(u32, u8);
    int size = 0;
    if (*(void**)(p + 0x78)) return fn_801B2670(a, b, c, d);
    u32 textures = 0;
    u32 idx = c;
    u8* e = *(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c;
    u32 stages = textures;
    if (e[4] != 0xff) stages = (*(u8**)(p + 0x4c))[e[4]];
    for (int i = 0; i < 8; i++) {
        if (*(u16*)(e + 0x84 + i * 2) != 0xffff) textures++;
    }
    if (stages != textures && textures) {
        if (stages > textures) textures = stages;
    } else {
        textures = stages;
    }
    u32 pe;
    int enabled;
    u32 num;
    num = ((u32)d >> 16) & 31;
    if (textures > num) num = textures;
    u32 coords = e[3] != 0xff ? (*(u8**)(p + 0x24))[e[3]] : 0;
    pe = (u32)d & 0x30000000;
    u32 color = (u32)d & 0xc0000000;
    enabled = ((u32)d >> 24) & 1;
    u32 tex = coords > 4 ? 0 : (u32)d & 0xc000000;
    if ((u32)b == 0) size += 0x4c;
    size += fn_801979BC(color);
    size += fn_80197A0C(tex);
    size += fn_80197A38((u16)num);
    size += fn_80197A80(enabled);
    size += fn_80197A94(pe, (*(u8**)(p + 4))[(*(u16**)(p + 8))[idx] * 0x14c]);
    e = *(u8**)(p + 4) + (*(u16**)(p + 8))[idx] * 0x14c;
    for (int i = 0; i < 8; i++) {
        if (*(u16*)(e + 0x48 + i * 2) != 0xffff) size += 0x94;
    }
    return size;
}
#pragma use_lmw_stmw reset

extern "C" int fn_801979BC(u32);
extern "C" int fn_80197A80(int);
extern "C" int fn_80197A94(u32, u8);
extern "C" int fn_801B2534(void* a, s32 b, u16 c, void* d)
{
    u8* p = (u8*)a;
    int size = 0;
    if ((u32)b == 0) {
        size += 0x4c;
    }
    int enabled = ((u32)d & 0x03000000) ? 1 : 0;
    size += fn_801979BC(0x40000000);
    size += 0x134;
    size += fn_80197A80(enabled);

    size += fn_80197A94(0x10000000, (*(u8**)(p + 4))[(*(u16**)(p + 8))[c] * 0x14c]);
    u16 idx = (*(u16**)(p + 8))[c];
    u8* e = *(u8**)(p + 4) + idx * 0x14c;
    for (int i = 0; i < 8; i++) {
        if (*(u16*)(e + 0x48 + i * 2) != 0xffff) {
            size += 0x94;
        }
    }
    return size;
}

// J3DColorChan (J3DTypes.h), with its id built in separate steps as this game's code needs.
struct NaviColorChan {
    static inline u16 calcColorChanID(u16 enable, u8 matSrc, u8 lightMask, u8 diffuseFn, u8 attnFn, u8 ambSrc) {
        u32 source = enable << 1 | matSrc;
        u32 ambient = source & ~0x0040 | ambSrc << 6;
        u32 light0 = ambient & ~0x0004 | (lightMask & 0x01 ? 1 : 0) << 2;
        u32 light1 = light0 & ~0x0008 | (lightMask & 0x02 ? 1 : 0) << 3;
        u32 light2 = light1 & ~0x0010 | (lightMask & 0x04 ? 1 : 0) << 4;
        u32 light3 = light2 & ~0x0020 | (lightMask & 0x08 ? 1 : 0) << 5;
        u32 light4 = light3 & ~0x0800 | (lightMask & 0x10 ? 1 : 0) << 11;
        u32 light5 = light4 & ~0x1000 | (lightMask & 0x20 ? 1 : 0) << 12;
        u32 light6 = light5 & ~0x2000 | (lightMask & 0x40 ? 1 : 0) << 13;
        u32 light7 = light6 & ~0x4000 | (lightMask & 0x80 ? 1 : 0) << 14;
        u32 diffuse = light7 & ~0x0180 | (attnFn == GX_AF_SPEC ? 0 : diffuseFn) << 7;
        u32 attn = diffuse & ~0x0200 | (attnFn != GX_AF_NONE) << 9;
        return attn & ~0x0400 | (attnFn != GX_AF_SPEC) << 10;
    }

    void setColorChanInfo(const J3DColorChanInfo& info) {
        // The 0xFFFF is the original's mistake: mAmbSrc is a u8 (see J3DTypes.h).
        mChanCtrl = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, info.mAttnFn,
                                    info.mAmbSrc == 0xFFFF ? 0 : info.mAmbSrc);
    }
    NaviColorChan() {
        extern const J3DColorChanInfo lbl_80301D28; // j3dDefaultColorChanInfo
        setColorChanInfo(lbl_80301D28);
    }
    NaviColorChan(const J3DColorChanInfo& info) {
        mChanCtrl = calcColorChanID(info.mEnable, info.mMatSrc, info.mLightMask, info.mDiffuseFn, info.mAttnFn,
                                    info.mAmbSrc == 0xFF ? 0 : info.mAmbSrc);
    }

    u16 mChanCtrl;
};

// The part of J3DMaterialFactory (and J3DMaterialInitData) that newColorChan reads.
struct NaviMaterialFactory {
    struct InitData {
        u8 pad0[0xc];
        u16 mColorChanIndex[4];
        u8 pad14[0x138];
    };
    u16 mMaterialNum;
    InitData* mInitData;
    u16* mMaterialID;
    u8 padC[0xc];
    J3DColorChanInfo* mColorChanInfo;
};

extern "C" s32 fn_801B2670(void* a, u32 b, u16 c, void* d) {
    s32 r = 0;
    if (b == 0) {
        r = 100;
    }
    return r + 0x10;
}

extern u32 lbl_80301DD8;
extern "C" void fn_801B2688(u32* out, u8* p, s32 a, s32 b) {
    u32 def = lbl_80301DD8;
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u16 v = *(u16*)(*(u8**)(p + 4) + idx * 0x14c + 8 + b * 2);
    if (v != 0xffff) {
        *out = ((u32*)*(u8**)(p + 0x10))[v];
    } else {
        *out = def;
    }
}

extern u32 lbl_80301DDC;
extern "C" u8 fn_801B26E0(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x14c + 2);
    if (v != 0xff) {
        return ((u8*)*(u8**)(p + 0x14))[v];
    }
    return 0;
}

#pragma push
#pragma dont_inline off
extern "C" NaviColorChan fn_801B2718(NaviMaterialFactory* self, int idx, int chan) {
    u16* indices = self->mInitData[self->mMaterialID[idx]].mColorChanIndex;
    u16 v = indices[chan];
    if (v != 0xffff) {
        return NaviColorChan(self->mColorChanInfo[v]);
    } else {
        return NaviColorChan();
    }
}
#pragma pop
extern "C" void fn_801B28AC(u32* out, u8* p, s32 a, s32 b) {
    volatile u32 def = lbl_80301DDC;
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u16 v = *(u16*)(*(u8**)(p + 4) + idx * 0x14c + 0x14 + b * 2);
    if (v != 0xffff) {
        *out = ((u32*)*(u8**)(p + 0x1c))[v];
    } else {
        *out = def;
    }
}

extern "C" u8 fn_801B2904(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x14c + 3);
    if (v != 0xff) {
        return ((u8*)*(u8**)(p + 0x24))[v];
    }
    return 0;
}

extern u32 lbl_80202574[];
extern "C" void fn_801B293C(u32* out, u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x14c + 0x28;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x28))[v];
        *(u16*)(out + 1) = *(u8*)((u8*)out + 2);
        return;
    }
    out[0] = lbl_80202574[0];
    *(u16*)(out + 1) = *(u8*)((u8*)out + 2);
}

extern "C" void* fn_801B299C(u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x14c + 0x48;
    void* r = 0;
    if (*(u16*)(e + b * 2) != 0xffff) {
        r = fn_8015A90C(0x94);
        if (r != 0) {
            fn_801A7C90(r, *(u8**)(p + 0x30) + *(u16*)(e + b * 2) * 100);
        }
    }
    return r;
}

extern "C" void fn_801A7C90(void* a, void* b);

extern "C" u32 fn_801B2A34(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x14c + 1);
    if (v != 0xff) {
        return ((u32*)*(u8**)(p + 0x3c))[v] & 0xff;
    }
    return 0xff;
}

extern "C" u32 lbl_80301D04;
extern "C" u32 lbl_80302390;
extern "C" u32 lbl_80302394;
extern "C" u16 fn_801B2A74(u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x14c + 0x84;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        return ((u16*)*(u8**)(p + 0x38))[v];
    }
    return 0xffff;
}

extern "C" u32 lbl_80302398;
extern "C" u32 lbl_8030239C;
extern "C" u32 lbl_80301DEC;

extern "C" void fn_801B2ABC(u32* out, u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x14c + 0xbc;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x40))[v];
        return;
    }
    out[0] = lbl_80301D04;
}

extern "C" void fn_801B2B08(u32* out, u8* p, s32 a, s32 b) {
    u32 d[2] = {lbl_80302390, lbl_80302394};
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x14c;
    u16 v = *(u16*)(e + 0xdc + b * 2);
    if (v != 0xffff) {
        u32* t = (u32*)(*(u8**)(p + 0x44) + v * 8);
        u32 x = t[0];
        u32 y = t[1];
        out[0] = x;
        out[1] = y;
        return;
    }
    out[0] = d[0];
    out[1] = d[1];
}

extern "C" u32 lbl_80301DE0;
extern "C" void fn_801B2B78(u32* out, u8* p, s32 a, s32 b) {
    u32 d = lbl_80301DE0;
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u16 v = *(u16*)(*(u8**)(p + 4) + idx * 0x14c + 0x94 + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x48))[v];
        return;
    }
    out[0] = d;
}

extern "C" u8 fn_801B2BD0(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x14c + 4);
    if (v != 0xff) {
        return *(u8*)(*(u8**)(p + 0x4c) + v);
    }
    return 0xff;
}

extern "C" void fn_801B2C08(void* p, u8* obj, s32 a, s32 b) {
    u16 idx = ((u16*)(*(u8**)(obj + 4) + *(u16*)(*(u8**)(obj + 8) + a * 2) * 0x14c + 0xe4))[b];
    if (idx != 0xffff) {
        fn_801B3580(p, *(u8**)(obj + 0x50) + idx * 0x14);
    } else {
        fn_8000F018(p);
    }
}

extern "C" void fn_801B2C68(u8* p, u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16 idx = ((u16*)(*(u8**)(s + 4) + row * 0x14c + 0x124))[b];
    if (idx != 0xffff) {
        u8* t = *(u8**)(s + 0x58) + idx * 4;
        p[0] = ((u8)t[0] << 6) + ((u8)t[1] << 4) + ((u8)t[2] << 2) + (u8)t[3];
    } else {
        u8* t = &lbl_80301D20;
        p[0] = ((u8)t[0] << 6) + ((u8)t[1] << 4) + ((u8)t[2] << 2) + (u8)t[3];
    }
}

extern "C" u8 fn_801B2D04(u8* p, u32 n) {
    if ((*(u8**)(p + 0xc))[n * 0x138] == 1) {
        return (*(u8**)(p + 0xc))[n * 0x138 + 1];
    }
    return 0;
}

extern "C" u32 lbl_80301D08;
extern "C" void fn_801B2D2C(u32* out, u8* p, u32 n, u32 idx) {
    u32 dflt = lbl_80301D08;
    u8* t = *(u8**)(p + 0xc) + n * 0x138;
    u32* pd = &dflt;
    if (t[0] == 1) {
        *out = *(u32*)(t + 4 + idx * 4);
    } else {
        *out = *pd;
    }
}

extern Blk_801A7D54 lbl_802025F8;
#pragma opt_propagation off
extern "C" void fn_801B2D70(Blk_801A7D54* out, u8* self, s32 idx, s32 j) {
    Blk_801A7D54* dst = out;
    Blk_801A7D54 tmp;
    u8* e;
    u32* d;
    u32* s;
    u32 b;
    u32 a;
    fn_801A7D54(&tmp, &lbl_802025F8);
    e = *(u8**)(self + 0xc) + idx * 0x138;
    if (e[0] == 1) {
        fn_801A7D54(dst, (Blk_801A7D54*)(e + j * 0x1c + 0x14));
    } else {
        d = (u32*)dst;
        s = (u32*)&tmp;
        a = s[0];
        b = s[1];
        d[0] = a;
        d[1] = b;
        a = s[2];
        b = s[3];
        d[2] = a;
        d[3] = b;
        a = s[4];
        b = s[5];
        d[4] = a;
        d[5] = b;
        d[6] = s[6];
    }
}
#pragma opt_propagation reset

#pragma push
#pragma dont_inline off
// J3DIndTevStage with the setters of this game's version, which take u8.
struct NaviJ3DIndTevStage {
    u32 mInfo;

    void setIndStage(u8 stage) { mInfo = mInfo & ~0x03 | stage; }
    void setIndFormat(u8 format) { mInfo = mInfo & ~0x0C | format << 2; }
    void setBiasSel(u8 sel) { mInfo = mInfo & ~0x70 | sel << 4; }
    void setAlphaSel(u8 sel) { mInfo = mInfo & ~0x0180 | sel << 7; }
    void setMtxSel(u8 sel) { mInfo = mInfo & ~0x1E00 | sel << 9; }
    void setWrapS(u8 wrap) { mInfo = mInfo & ~0xE000 | wrap << 13; }
    void setWrapT(u8 wrap) { mInfo = mInfo & ~0x070000 | wrap << 16; }
    void setLod(u8 lod) { mInfo = mInfo & ~0x080000 | lod << 19; }
    void setPrev(u8 prev) { mInfo = mInfo & ~0x100000 | prev << 20; }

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

    NaviJ3DIndTevStage() {}
    NaviJ3DIndTevStage(const J3DIndTevStageInfo& info) {
        mInfo = 0;
        setIndTevStageInfo(info);
    }
};

extern "C" J3DIndTevStageInfo lbl_80202628;
extern "C" void fn_801B2E38(NaviJ3DIndTevStage* out, u8* p, s32 index, s32 stage) {
    struct IndInitData {
        u8 mHasIndirect;
        u8 pad[0x77];
        J3DIndTevStageInfo mIndTevStageInfo[16];
    };
    u32 dflt = 0;
    dflt = dflt & ~0x03 | lbl_80202628.mIndStage;
    u32 dflt1 = dflt & ~0x0C | (u8)lbl_80202628.mIndFormat << 2;
    u32 dflt2 = dflt1 & ~0x70 | (u8)lbl_80202628.mBiasSel << 4;
    u32 dflt3 = dflt2 & ~0x1E00 | (u8)lbl_80202628.mMtxSel << 9;
    u32 dflt4 = dflt3 & ~0xE000 | (u8)lbl_80202628.mWrapS << 13;
    u32 dflt5 = dflt4 & ~0x070000 | (u8)lbl_80202628.mWrapT << 16;
    u32 dflt6 = dflt5 & ~0x100000 | (u8)lbl_80202628.mPrev << 20;
    u32 dflt7 = dflt6 & ~0x080000 | (u8)lbl_80202628.mLod << 19;
    u32 dflt8 = dflt7 & ~0x0180 | (u8)lbl_80202628.mAlphaSel << 7;
    IndInitData* entry = &(*(IndInitData**)(p + 0xc))[index];
    if (entry->mHasIndirect == 1) {
        const J3DIndTevStageInfo* info = &entry->mIndTevStageInfo[stage];
        out->mInfo = 0;
        out->setIndStage(info->mIndStage);
        out->setIndFormat(info->mIndFormat);
        out->setBiasSel(info->mBiasSel);
        out->setMtxSel(info->mMtxSel);
        out->setWrapS(info->mWrapS);
        out->setWrapT(info->mWrapT);
        out->setPrev(info->mPrev);
        out->setLod(info->mLod);
        out->setAlphaSel(info->mAlphaSel);
    } else {
        out->mInfo = dflt8;
    }
}
#pragma pop

extern "C" u32 lbl_80301D14;
extern "C" void fn_801B2FCC(u32* out, void* ptr, s32 index, s32 sub) {
    typedef struct { u32 v; } W;
    W def = *(W*)&lbl_80301D14;
    u8* entry = *(u8**)((u8*)ptr + 0xc) + index * 0x138;
    if (entry[0] == 1) {
        *(W*)out = *(W*)(entry + sub * 4 + 0x68);
    } else {
        *(W*)out = def;
    }
}

#pragma push
#pragma optimization_level 2
extern "C" NaviJ3DFogInfo fn_801B3010(u8* factory, int i) {
    NaviJ3DFogInfo fog;
    fn_801A7D78((u8*)&fog, lbl_80202634);
    u16 idx = *(u16*)(*(u8**)(factory + 4) + (*(u16**)(factory + 8))[i] * 0x14c + 0x144);
    if (idx != 0xffff) {
        NaviJ3DFogInfo info = (*(NaviJ3DFogInfo**)(factory + 0x5c))[idx];
        fn_801A7D78((u8*)&fog, (u8*)&info);
    }
    return fog;
}
#pragma pop
extern "C" void fn_801B3150(u16* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u16 value = *(u16*)(data + indices[index] * 0x14c + 0x146);
    if (value != 0xffff) {
        u8* entry = *(u8**)((u8*)ptr + 0x60) + (u16)value * 8;
        out[0] = ((u8)entry[0] << 5) + ((u8)entry[2] << 3) + entry[3];
        ((u8*)out)[2] = entry[1];
        ((u8*)out)[3] = entry[4];
        return;
    }
    out[0] = 0xffff;
    ((u8*)out)[2] = 0;
    ((u8*)out)[3] = 0;
}

extern "C" void fn_801B31D0(u32* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u16 value = *(u16*)(data + indices[index] * 0x14c + 0x148);
    if (value != 0xffff) {
        u32* table = *(u32**)((u8*)ptr + 0x64);
        *out = table[value];
        return;
    }
    *out = lbl_80301D24;
}

extern u16 lbl_80301D34;
extern "C" void fn_801B3214(u16* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u8 value = data[indices[index] * 0x14c + 6];
    if (value != 0xff) {
        u8* entry = *(u8**)((u8*)ptr + 0x68) + value * 4;
        out[0] = (entry[1] << 1) + ((entry[0] << 4) + entry[2]);
        return;
    }
    out[0] = lbl_80301D34;
}

extern "C" u8 fn_801B3274(void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u8 value = *(data + (5 + indices[index] * 0x14c));
    if (value != 0xff) {
        return (*(u8**)((u8*)ptr + 0x6c))[value];
    }
    return 0;
}

extern "C" u8 fn_801B32AC(void* ptr, u32 index) {
    u8 (*data)[0x14c] = *(u8 (**)[0x14c])((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u8 value = data[indices[index]][7];
    if (value != 0xff) {
        return (*(u8**)((u8*)ptr + 0x70))[value];
    }
    return 1;
}

extern "C" void fn_801B32E4(Entry_801B4B54* out, u8* p, s32 a) {
    Entry_801B4B54 def = lbl_80202660;
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u16 v = *(u16*)(*(u8**)(p + 4) + idx * 0x14c + 0x14a);
    if (v != 0xffff) {
        Entry_801B4B54* e = (Entry_801B4B54*)(*(u8**)(p + 0x74) + v * 0x10);
        out->a = e->a;
        out->b = e->b;
        out->c = e->c;
        out->d = e->d;
        return;
    }
    *out = def;
}

extern "C" void fn_801B338C(void) {}

extern "C" u32 fn_801B3390(void) {
    return 0x50454e4c;
}

extern void* lbl_8029B650[];
extern void* lbl_80299F88[];
extern "C" void* fn_801B339C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B650;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801B33F8(void) {}

extern "C" void fn_801B33FC(void) {}

extern "C" void fn_8019FC0C(void* a, void* b);
extern "C" void fn_801B3400(void* p) {
    fn_8019FC0C(p, *(void**)((u8*)p + 4));
}

extern "C" u32 fn_801B3424(void) {
    return 0x54564e4c;
}

extern void* lbl_8029B6F4[];
extern void* lbl_8029AE58[];
extern "C" void* fn_801B3430(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B6F4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801B348C(void) {}

extern "C" void fn_801B3490(void) {}

extern "C" void fn_801B3494(void) {}

extern "C" void fn_801B3498(void) {}

extern "C" void fn_801B349C(void) {}

extern "C" void fn_801B34A0(void) {}

extern "C" void fn_801B34A4(void) {}

extern "C" void fn_801B34A8(void) {
    return;
}

extern "C" void fn_801B34AC(void) {
    return;
}

extern "C" u32 fn_801B34B0(void) {
    return 0x54474e4c;
}

extern void* lbl_8029B800[];
extern void* lbl_8029A0D4[];
extern "C" void* fn_801B34BC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B800;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A0D4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801B3518(void) {
    return 0x434c4e4c;
}

extern void* lbl_8029B89C[];
extern void* lbl_8029A150[];
extern "C" void* fn_801B3524(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B89C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A150;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8000F080(void* p);
extern "C" void* fn_801B3580(void* p, void* q);
extern "C" u8 lbl_80301D1C[2];
extern "C" void* fn_801B3580(void* param_1, void* param_2) {
    u8* p = (u8*)param_1;
    fn_8000F080(param_1);
    p[7] = (p[7] & ~0x0c) | (((u8)lbl_80301D1C[1]) << 2);
    p[7] = (p[7] & ~3) | lbl_80301D1C[0];
    return param_1;
}

extern void* lbl_80299F4C[];
extern "C" void* fn_801B35E0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299F4C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801B3628(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3640(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3658(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3670(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3688(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B36A0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B36B8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B36D0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B36E8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3700(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3718(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3730(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3748(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3760(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3778(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3790(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B37A8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B37C0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B37D8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B3A1C(void*, void*, int, void*);
extern "C" void* fn_801B7294(void*);
// J3DModelLoader (JSystem/J3D/J3DModelLoader.h)
struct NaviJ3DModelLoader {
    /* 0x0 */ void* vtable;
    /* 0x4 */ NaviJ3DModelData* modelData;
    /* 0x8 */ NaviJ3DMaterialTable* materialTable;
};
extern "C" void* fn_80174AC8(void*, u32);
extern "C" void* fn_80174B40(void*, u32);
extern "C" void* fn_80174B58(void*, u32);
extern "C" void* fn_80174B70(void*, u32);
extern "C" void* fn_80174BA0(void*, u32);
extern "C" void* fn_801B3670(void*, u32);
extern "C" void* fn_801B3688(void*, u32);
extern "C" void* fn_801B36A0(void*, u32);
extern "C" void* fn_801B36B8(void*, u32);
extern "C" void* fn_801B36D0(void*, u32);
extern "C" void* fn_801B36E8(void*, u32);
extern "C" void* fn_801B3700(void*, u32);
extern "C" void* fn_801B3718(void*, u32);
extern "C" void* fn_801B3730(void*, u32);
extern "C" void* fn_801B3748(void*, u32);
extern "C" void* fn_801B3760(void*, u32);
extern "C" void* fn_801B3778(void*, u32);
extern "C" void* fn_801B37A8(void*, u32);
extern "C" void* fn_801B4BFC(void*, u32);
#pragma push
#pragma scheduling 603
#pragma use_lmw_stmw off
extern "C" void* fn_801B37F0(void** factory, u32* block) {
    u16 count = ((u16*)block)[4];
    *(u16*)factory = count;
    factory[1] = fn_801B4BFC(block, block[3]);
    factory[2] = fn_80174BA0(block, block[4]);
    factory[12] = fn_80174B70(block, block[6]);
    factory[3] = fn_80174B58(block, block[7]);
    factory[4] = fn_80174B40(block, block[8]);
    factory[5] = fn_801B37A8(block, block[9]);
    factory[6] = fn_80174B40(block, block[10]);
    factory[7] = fn_801B3778(block, block[11]);
    factory[8] = fn_801B3760(block, block[12]);
    factory[9] = fn_801B3748(block, block[13]);
    factory[10] = fn_801B3748(block, block[14]);
    factory[11] = fn_80174BA0(block, block[15]);
    factory[13] = fn_801B3730(block, block[16]);
    factory[14] = fn_80174AC8(block, block[17]);
    factory[15] = fn_80174B58(block, block[18]);
    factory[16] = fn_80174B40(block, block[19]);
    factory[17] = fn_801B3718(block, block[20]);
    factory[18] = fn_801B3700(block, block[21]);
    factory[19] = fn_801B36E8(block, block[22]);
    factory[20] = fn_801B36D0(block, block[23]);
    factory[21] = fn_801B36B8(block, block[24]);
    factory[22] = fn_801B36A0(block, block[25]);
    factory[23] = fn_801B3688(block, block[26]);
    factory[24] = fn_80174B40(block, block[27]);
    factory[25] = fn_80174B40(block, block[28]);
    factory[26] = fn_801B3670(block, block[29]);
    return factory;
}
#pragma pop
extern "C" u16 fn_801B39D0(u16* p) {
    u16 n = *p;
    u16 i = 0;
    if (n == 0) {
        return 0;
    }
    if (n > 8) {
        for (; i < (u16)(n - 8); i += 8) {
        }
    }
    for (; i < n; i++) {
    }
    return i;
}

extern u32 lbl_80301DE8;
extern "C" void fn_801B425C(Unk801B425C* out, u8* p, s32 a, s32 b) {
    Unk801B425C def = *(Unk801B425C*)&lbl_80301DE8;
    u16 v = ((u16*)((*(u8**)(p + 4) + 8) + ((u16*)*(u8**)(p + 8))[a] * 0x138))[b];
    if (v != 0xffff) {
        *out = ((Unk801B425C*)*(u8**)(p + 0xc))[v];
    } else {
        *out = def;
    }
}

extern "C" u8 fn_801B42B4(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x138 + 2);
    if (v != 0xff) {
        return (*(u8**)(p + 0x10))[v];
    }
    return 0;
}

extern u8 lbl_80301D28[];
extern "C" void fn_801B42EC(u16* out, u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)((*(u8**)(p + 4) + 0xc) + (*(u16**)(p + 8))[a] * 0x138))[b];
    if (idx != 0xffff) {
        u8* info = *(u8**)(p + 0x14) + (u16)(u32)idx * 8;
        u32 val = ((u16)info[0] << 1) | info[1];
        int src = info[5];
        u8 amb = src & ~(~((src - 0xff) | (0xff - src)) >> 31);
        val = (val & ~0x40) | (amb << 6);
        u32 lights = info[2];
        val = (val & ~4) | (((lights >> 0) & 1) << 2);
        val = (val & ~8) | (((lights >> 1) & 1) << 3);
        val = (val & ~16) | (((lights >> 2) & 1) << 4);
        val = (val & ~32) | (((lights >> 3) & 1) << 5);
        val = (val & ~2048) | (((lights >> 4) & 1) << 11);
        val = (val & ~4096) | (((lights >> 5) & 1) << 12);
        val = (val & ~8192) | (((lights >> 6) & 1) << 13);
        val = (val & ~16384) | (((lights >> 7) & 1) << 14);
        int attn = info[4];
        val = (val & ~0x180) | ((info[3] & -(attn != 0)) << 7);
        val = (val & ~0x200) | (((u32)((2 - attn) | (attn - 2)) >> 31) << 9);
        val = (val & ~0x400) | (((u32)(-attn | attn) >> 31) << 10);
        *out = val;
    } else {
        u8* info = lbl_80301D28;
        u32 val = ((u16)info[0] << 1) | info[1];
        int src = info[5];
        u8 amb = src & ~(~((src - 0xffff) | (0xffff - src)) >> 31);
        val = (val & ~0x40) | (amb << 6);
        u32 lights = info[2];
        val = (val & ~4) | (((lights >> 0) & 1) << 2);
        val = (val & ~8) | (((lights >> 1) & 1) << 3);
        val = (val & ~16) | (((lights >> 2) & 1) << 4);
        val = (val & ~32) | (((lights >> 3) & 1) << 5);
        val = (val & ~2048) | (((lights >> 4) & 1) << 11);
        val = (val & ~4096) | (((lights >> 5) & 1) << 12);
        val = (val & ~8192) | (((lights >> 6) & 1) << 13);
        val = (val & ~16384) | (((lights >> 7) & 1) << 14);
        int attn = info[4];
        val = (val & ~0x180) | ((info[3] & -(attn != 0)) << 7);
        val = (val & ~0x200) | (((u32)((2 - attn) | (attn - 2)) >> 31) << 9);
        val = (val & ~0x400) | (((u32)(-attn | attn) >> 31) << 10);
        *out = val;
    }
}

extern "C" u8 fn_801B4480(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x138 + 3);
    if (v != 0xff) {
        return (*(u8**)(p + 0x18))[v];
    }
    return 0;
}

extern "C" void fn_801B44B8(u32* out, u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0x14;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x1c))[v];
        *(u16*)(out + 1) = *(u8*)((u8*)out + 2);
        return;
    }
    out[0] = lbl_80202574[0];
    *(u16*)(out + 1) = *(u8*)((u8*)out + 2);
}

#pragma dont_inline on
extern "C" void* fn_801B4518(u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0x34;
    void* r = 0;
    if (*(u16*)(e + b * 2) != 0xffff) {
        r = fn_8015A90C(0x94);
        if (r != 0) {
            fn_801A7C90(r, *(u8**)(p + 0x24) + *(u16*)(e + b * 2) * 100);
        }
    }
    return r;
}
#pragma dont_inline reset
extern "C" u32 fn_801B45B0(u8* p, s32 a) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8 v = *(u8*)(*(u8**)(p + 4) + idx * 0x138 + 1);
    if (v != 0xff) {
        return ((u32*)*(u8**)(p + 0x30))[v] & 0xff;
    }
    return 0xff;
}

extern "C" u16 fn_801B45F0(u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0x70;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        return ((u16*)*(u8**)(p + 0x2c))[v];
    }
    return 0xffff;
}

extern "C" void fn_801B4638(u32* out, u8* p, s32 a, s32 b) {
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0xa8;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x34))[v];
        return;
    }
    out[0] = lbl_80301D04;
}

extern "C" void fn_801B4684(u32* out, u8* p, s32 a, s32 b) {
    u32 def[2] = {lbl_80302398, lbl_8030239C};
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0xc8;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        u32* tbl = (u32*)(*(u8**)(p + 0x38) + v * 8);
        u32 x = tbl[0];
        u32 y = tbl[1];
        out[0] = x;
        out[1] = y;
        return;
    }
    out[0] = def[0];
    out[1] = def[1];
}

extern "C" u32 lbl_80301DEC;
extern "C" u32 lbl_80302398;
extern "C" u32 lbl_8030239C;
extern "C" void fn_801B46F4(u32* out, u8* p, s32 a, s32 b) {
    u32 def = lbl_80301DEC;
    u16 idx = ((u16*)*(u8**)(p + 8))[a];
    u8* e = *(u8**)(p + 4) + idx * 0x138 + 0x80;
    u16 v = *(u16*)(e + b * 2);
    if (v != 0xffff) {
        out[0] = ((u32*)*(u8**)(p + 0x3c))[v];
        return;
    }
    out[0] = def;
}

extern "C" u8 fn_801B474C(u8* s, u32 a) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u8 v = (*(u8**)(s + 4))[row * 0x138 + 4];
    if (v != 0xff) {
        return (*(u8**)(s + 0x40))[v];
    }
    return 0xff;
}

extern "C" u8 lbl_80301D20;
extern "C" void* fn_8000F018(void* self);
#pragma dont_inline on
extern "C" void fn_801B4784(u8* p, u8* s, u32 a, u32 b) {
    u8* base = *(u8**)(s + 4);
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16 idx = ((u16*)(base + row * 0x138 + 0xd0))[b];
    if (idx != 0xffff) {
        fn_801B3580(p, *(u8**)(s + 0x44) + idx * 0x14);
    } else {
        fn_8000F018(p);
    }
}
#pragma dont_inline reset
extern "C" void fn_801B47E4(u8* p, u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16 idx = ((u16*)(*(u8**)(s + 4) + row * 0x138 + 0x110))[b];
    if (idx != 0xffff) {
        u8* t = *(u8**)(s + 0x4c) + idx * 4;
        p[0] = ((u8)t[0] << 6) + ((u8)t[1] << 4) + ((u8)t[2] << 2) + (u8)t[3];
    } else {
        u8* t = &lbl_80301D20;
        p[0] = ((u8)t[0] << 6) + ((u8)t[1] << 4) + ((u8)t[2] << 2) + (u8)t[3];
    }
}

extern "C" u8 lbl_80202634[];
#pragma push
#pragma opt_common_subs off
extern "C" NaviFogInfo fn_801B4880(u8* factory, int i) {
    typedef NaviFogInfo Fog;
    Fog fog;
    fn_801A7D78((u8*)&fog, lbl_80202634);
    u16 idx = *(u16*)(*(u8**)(factory + 4) + (*(u16**)(factory + 8))[i] * 0x138 + 0x130);
    if (idx != 0xffff) {
        Fog info = (*(Fog**)(factory + 0x50))[idx];
        fn_801A7D78((u8*)&fog, (u8*)&info);
    }
    return fog;
}
#pragma pop
extern "C" void fn_801B49C0(u16* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u16 value = *(u16*)(data + indices[index] * 0x138 + 0x132);
    if (value != 0xffff) {
        u8* entry = *(u8**)((u8*)ptr + 0x54) + value * 8;
        u8 b2 = entry[2];
        u8 b0 = entry[0];
        u8 b3 = entry[3];
        out[0] = (b0 << 5) + ((b2 << 3) + b3);
        ((u8*)out)[2] = entry[1];
        ((u8*)out)[3] = entry[4];
        return;
    }
    out[0] = 0xffff;
    ((u8*)out)[2] = 0;
    ((u8*)out)[3] = 0;
}

extern "C" void fn_801B4A40(u32* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u16 value = *(u16*)(data + indices[index] * 0x138 + 0x134);
    if (value != 0xffff) {
        u32* table = *(u32**)((u8*)ptr + 0x58);
        *out = table[value];
        return;
    }
    *out = lbl_80301D24;
}

extern "C" void fn_801B4A84(u16* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u8 value = data[indices[index] * 0x138 + 6];
    if (value != 0xff) {
        u8* entry = *(u8**)((u8*)ptr + 0x5c) + value * 4;
        out[0] = (entry[0] << 4) + (entry[1] << 1) + entry[2];
        return;
    }
    out[0] = lbl_80301D34;
}

extern "C" u8 fn_801B4AE4(u8* p, s32 i) {
    u8 idx = (*(u8**)(p + 4))[(*(u16**)(p + 8))[i] * 0x138 + 5];
    if (idx != 0xff) {
        return (*(u8**)(p + 0x60))[idx];
    }
    return 0;
}

extern "C" u8 fn_801B4B1C(u8* self, int idx) {
    u8* t = *(u8**)(self + 4);
    u32 off = (*(u16**)(self + 8))[idx] * 0x138 + 7;
    u8 v = t[off];
    if (v != 0xff) {
        return (*(u8**)(self + 0x64))[v];
    }
    return 1;
}

extern "C" Entry_801B4B54 fn_801B4B54(void* self, int idx) {
    Entry_801B4B54 def = lbl_80202660;
    u16* tbl = *(u16**)((u8*)self + 8);
    u8* base = *(u8**)((u8*)self + 4);
    u16 i = *(u16*)(base + tbl[idx] * 0x138 + 0x136);
    if (i != 0xffff) {
        Entry_801B4B54* e = (Entry_801B4B54*)(*(u8**)((u8*)self + 0x68) + i * 0x10);
        Entry_801B4B54 r;
        r.a = e->a;
        r.b = e->b;
        r.c = e->c;
        r.d = e->d;
        return r;
    }
    return def;
}

extern "C" void* fn_801B4BFC(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B4C14(u32* data) {
    void* fn_801B4CB0(void*);
    void* fn_801B4D28(void*, u32*);
    void* fn_801B4CCC(void*, s16);
    u8 buf[12];
    if (data[0] == 0x4a334431 && data[1] == 0x626c7331) {
        fn_801B4CB0(buf);
        data = (u32*)fn_801B4D28(buf, data);
        fn_801B4CCC(buf, -1);
        return data;
    } else if (data[0] == 0x4a334432 && data[1] == 0x626c7332) {
        return 0;
    }
    return 0;
}

extern "C" void* fn_801B4CCC(void* ptr, s16 param_2) {
    extern void* lbl_8029B960[];
    extern void* lbl_8029B970[];
    void fn_8015AB1C(void*);
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B960;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029B970;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma push
#pragma use_lmw_stmw off
struct DeformCluster {
    f32 maxAngle, minAngle;
    void* keys;
    u8 flags;
    u8 pad[3];
    u16 keyCount, posCount, normalCount, vertexCount;
    void* posDst;
    void* vertices;
    u32* deformer;
};

struct DeformIndex {
    u16 counts[2];
    void* positions;
    void* normals;
};

struct DeformData {
    u16 clusterCount, keyCount, vertexCount;
    DeformCluster* clusters;
    DeformIndex* keys;
    DeformIndex* vertices;
    u16 posCount, normalCount;
    void* positions;
    void* normals;
    void* clusterNames;
    void* keyNames;
};

struct DeformBlock {
    u32 type, size;
    u16 clusterCount, keyCount, vertexCount, posCount, normalCount;
    u32 clusters, keys, vertices, positions, normals, clusterNames, keyNames;
};

extern "C" void* fn_801B4D28(u8* self, u8* data) {
    void* fn_8015A90C(u32);
    void* fn_801AE680(void*);
    void fn_801B4DC4(void*, u8*);
    void* p = fn_8015A90C(0x28);
    if (p != 0) {
        p = fn_801AE680(p);
    }
    *(void**)(self + 4) = p;
    u32 n = *(u32*)(data + 0xc);
    u8* e = data + 0x20;
    for (u32 i = 0; i < n; i++) {
        switch (*(s32*)e) {
        case 0x434c5331:
            fn_801B4DC4(self, e);
            break;
        }
        e += *(u32*)(e + 4);
    }
    return *(void**)(self + 4);
}

extern "C" void* fn_801B5110(void*, u32);
extern "C" void* fn_801B5128(void*, u32);
extern "C" void* fn_801B5140(void*, u32);
#pragma use_lmw_stmw off
extern "C" void fn_801B4DC4(void* self, u8* data) {
    DeformData*& dst = ((DeformData**)self)[1];
    u32 nameOffset = ((DeformBlock*)data)->clusterNames;
    dst->clusterCount = ((DeformBlock*)data)->clusterCount;
    dst->keyCount = ((DeformBlock*)data)->keyCount;
    dst->posCount = ((DeformBlock*)data)->posCount;
    dst->normalCount = ((DeformBlock*)data)->normalCount;
    dst->vertexCount = ((DeformBlock*)data)->vertexCount;
    if (nameOffset) {
        void* names = __nw__FUl(0x10);
        if (names) names = fn_8011939C(names, fn_8018C2C0(data, ((DeformBlock*)data)->clusterNames));
        dst->clusterNames = names;
    } else {
        dst->clusterNames = 0;
    }
    if (((DeformBlock*)data)->keyNames) {
        void* names = __nw__FUl(0x10);
        if (names) names = fn_8011939C(names, fn_8018C2C0(data, ((DeformBlock*)data)->keyNames));
        dst->keyNames = names;
    } else {
        dst->keyNames = 0;
    }
    dst->positions = fn_8018C2F0(data, ((DeformBlock*)data)->positions);
    dst->normals = fn_8018C2F0(data, ((DeformBlock*)data)->normals);
    u32 keys;
    void* copy;
    u32 vertices, size;
    u32 start;
    start = ((DeformBlock*)data)->clusters;
    size = ((DeformBlock*)data)->positions - start;
    keys = ((DeformBlock*)data)->keys - start;
    vertices = ((DeformBlock*)data)->vertices - start;
    copy = fn_8015AA60(size, 32);
    memcpy(copy, fn_801B5140(data, start), size);
    dst->clusters = (DeformCluster*)copy;
    dst->keys = (DeformIndex*)((u8*)copy + keys);
    dst->vertices = (DeformIndex*)((u8*)copy + vertices);
    u8* base = (u8*)copy - start;
    for (int i = 0; i < dst->clusterCount; i++) {
        DeformCluster* cluster = &dst->clusters[i];
        cluster->keys = fn_801B5128(base, (u32)cluster->keys);
        cluster->posDst = fn_80174BA0(data, (u32)cluster->posDst);
        cluster->vertices = fn_801B5110(base, (u32)cluster->vertices);
        u32* d = (u32*)__nw__FUl(0x14);
        if (d) d = fn_801AE7B0(d, (u32)dst);
        if (cluster->normalCount)
            d[3] = (u32)fn_8015AA14(cluster->normalCount * 3 * sizeof(f32));
        else
            d[3] = 0;
        d[4] = cluster->flags;
        d[2] = (u32)fn_8015AA14(cluster->keyCount * sizeof(f32));
        cluster->deformer = d;
    }
    for (int i = 0; i < dst->keyCount; i++) {
        DeformIndex* entry = &dst->keys[i];
        entry->positions = fn_80174BA0(data, (u32)entry->positions);
        entry->normals = fn_80174BA0(data, (u32)entry->normals);
    }
    for (int i = 0; i < dst->vertexCount; i++) {
        DeformIndex* entry = &dst->vertices[i];
        entry->positions = fn_80174BA0(data, (u32)entry->positions);
        entry->normals = fn_80174BA0(data, (u32)entry->normals);
    }
    DCStoreRange(copy, size);
}
#pragma use_lmw_stmw reset

#pragma pop

extern void* lbl_8029B970[];
extern "C" void* fn_801B50C8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B970;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801B5110(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B5128(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B5140(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void fn_801B6818(u8*, u8*);
extern "C" void fn_801B5C30(u32** self, const u16* block, u32 flags);
extern "C" void fn_801B5D98(u32** loader, u32* block);
extern "C" void fn_801B5FD8(void* self, void* src);
extern "C" void fn_801B6070(void* self, void* src);
extern "C" void fn_801B6128(u8* arg0, u8* arg1);
extern "C" void fn_801B66F4(u8* arg0, u8* arg1, u32 arg2);
extern "C" void fn_80159DE0(void*);
extern void* JKRHeap_sCurrentHeap;
extern "C" void* fn_801B5418(void*, const u32*, u32);
extern "C" void* fn_801B5158(const u32* data, u32 flags) {
    extern void* lbl_8029BA14[];
    extern void* lbl_8029B9B0[];
    struct Loader {
        void** volatile vtable;
        void* fields[5];
        u8 flag;
        u16 count;
    };
    if (!data) return 0;
    if (data[0] == 'J3D1' && data[1] == 'bmd1') return 0;
    if (data[0] == 'J3D2' && data[1] == 'bmd2') {
        Loader loader;
        loader.fields[0] = 0;
        loader.vtable = lbl_8029BBBC;
        loader.fields[1] = 0;
        loader.fields[2] = 0;
        loader.fields[3] = 0;
        loader.fields[4] = 0;
        loader.flag = 0;
        loader.count = 0;
        loader.vtable = lbl_8029B9B0;
        void* result = fn_801B5418(&loader, data, flags);
        loader.vtable = lbl_8029B9B0;
        loader.vtable = lbl_8029BBBC;
        return result;
    }
    if (data[0] == 'J3D2' && data[1] == 'bmd3') {
        Loader loader;
        loader.fields[0] = 0;
        loader.vtable = lbl_8029BBBC;
        loader.fields[1] = 0;
        loader.fields[2] = 0;
        loader.fields[3] = 0;
        loader.fields[4] = 0;
        loader.flag = 0;
        loader.count = 0;
        loader.vtable = lbl_8029BA14;
        void* result = fn_801B5418(&loader, data, flags);
        loader.vtable = lbl_8029BA14;
        loader.vtable = lbl_8029BBBC;
        return result;
    }
    return 0;
}

#pragma push
#pragma dont_inline off
#pragma inline_max_size(12)
extern "C" void* fn_801B5418(void* loader, const u32* data, u32 options) {
    fn_80159DE0(JKRHeap_sCurrentHeap);
    u8* model = (u8*)__nw__FUl(0xe4);
    if (model)
        model = fn_801A83C0(model);
    (*(u8**)((u8*)loader + 4)) = model;
    fn_801A83A8((*(u8**)((u8*)loader + 4)));
    u8* header = *(u8**)((u8*)loader + 4);
    const u32& count = data[3];
    *(const void**)(header + 4) = data;
    u8* block = (u8*)(data + 8);
    *(u32*)((*(u8**)((u8*)loader + 4)) + 0x1c) = 0;
    *(u8**)((u8*)loader + 8) = (*(u8**)((u8*)loader + 4)) + 0x58;
    u32 numBlocks = count;
    for (u32 i = 0; i < numBlocks; i++) {
        int flags = (int)options;
        switch (((J3DFileBlockBase*)block)->mBlockType) {
        case 'INF1':
            fn_801B5C30((u32**)loader, (u16*)block, flags);
            break;
        case 'VTX1':
            fn_801B5D98((u32**)loader, (u32*)block);
            break;
        case 'EVP1':
            fn_801B5FD8((u8*)loader, block);
            break;
        case 'DRW1':
            fn_801B6070((u8*)loader, block);
            break;
        case 'JNT1':
            fn_801B6128((u8*)loader, block);
            break;
        case 'MAT3':
            ((VObj_801B75D0*)loader)->vf9(block, flags);
            break;
        case 'MAT2':
            ((VObj_801B75D0*)loader)->vf10(block, flags);
            break;
        case 'SHP1':
            fn_801B66F4((u8*)loader, block, flags);
            break;
        case 'TEX1':
            fn_801B6818((u8*)loader, block);
            break;
        }
        block += ((J3DFileBlockBase*)block)->mSize;
    }
    u16* hierarchy = *(u16**)((*(u8**)((u8*)loader + 4)) + 0x14);
    u8* loaded = (*(u8**)((u8*)loader + 4));
    fn_801A7FD4(loaded + 0x10, 0, &hierarchy, loaded + 0x58, loaded + 0x78);
    fn_801A7E48(loaded + 0x78, (u32)(loaded + 0x44), (u32)(loaded + 0x88));
    fn_801A7EB4((*(u8**)((u8*)loader + 4)) + 0x78);
    fn_801A8138((*(u8**)((u8*)loader + 4)) + 0x10);
    ((VObj_801B75D0*)loader)->vf7();
    u8*& result = *(u8**)((u8*)loader + 4);
    if (*(u32*)(result + 8) & 0x100) {
        for (u16 i = 0; i < *(u16*)(result + 0x7c); i++) {
            u8* shape = (*(u8***)(result + 0x80))[i];
            *(u32*)(shape + 0xc) |= 0x200;
        }
    }
    return (*(u8**)((u8*)loader + 4));
}
#pragma pop
extern "C" void fn_801B6490(NaviJ3DModelLoader* self, u8* block, u32 flags) {
}

extern "C" void fn_801B5ADC(u8* self);
#pragma push
#pragma dont_inline off
extern "C" void* fn_801B56E0(u8* loader, const J3DFileHeader* file) {
    void* table = fn_8015A90C(0x20);
    if (table != 0) {
        table = fn_801AFD70(table);
    }
    *(void**)(loader + 8) = table;
    fn_801AFD48(*(void**)(loader + 8));
    u32 count;
    count = file->getBlockCount();
    const J3DFileBlockBase* block = file->getFirstBlock();
    for (u32 i = 0; i < count; i++) {
        switch (block->mBlockType) {
        case J3DFBT_Material:
            ((VObj_801B75D0*)loader)->vf11((void*)block, 0x51100000);
            break;
        case J3DFBT_MaterialV21:
            ((VObj_801B75D0*)loader)->vf12((void*)block, 0x51100000);
            break;
        case J3DFBT_Texture:
            fn_801B6B7C(loader, (u8*)block);
            break;
        }
        block = block->getNext();
    }
    if (*(void**)(*(u8**)(loader + 8) + 0x14) == 0) {
        u8* texture = (u8*)fn_8015A90C(0xc);
        if (texture != 0) {
            *(void**)(texture + 8) = lbl_8029BBB0;
            *(u16*)texture = 0;
            *(u16*)(texture + 2) = 0;
            *(void**)(texture + 4) = 0;
        }
        *(void**)(*(u8**)(loader + 8) + 0x14) = texture;
    }
    return *(void**)(loader + 8);
}

extern "C" void fn_801B6818(u8*, u8*);
extern "C" void fn_801B5C30(u32** self, const u16* block, u32 flags);
extern "C" void fn_801B5D98(u32** loader, u32* block);
extern "C" void fn_801B5FD8(void* self, void* src);
extern "C" void fn_801B6070(void* self, void* src);
void fn_801B6128(u8* arg0, u8* arg1);
extern "C" void fn_801B66F4(u8* arg0, u8* arg1, u32 arg2);
extern "C" void fn_801B6C48(u8* a, u8* b, void* flags);
extern "C" void fn_801B6D98(u8* self, u8* block, void* flags);
extern "C" void fn_801B6F5C(u8* p, u32 flags);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" void* fn_801B5830(u8* loader, const J3DFileHeader* file, u32 flagsParam) {
    u32 flags = flagsParam;
    u32 mode = flags & 0x3000;
    u32 mask = flags & 0x3000000;
    struct LoaderVObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void finish();
        virtual void v8(); virtual void readMaterial(u8*, u32);
    };
    u8* model = (u8*)__nw__FUl(0xe4);
    if (model)
        model = fn_801A83C0(model);
    (*(u8**)(loader + 4)) = model;
    fn_801A83A8((*(u8**)(loader + 4)));
    *(const void**)((*(u8**)(loader + 4)) + 4) = file;
    u32 count = file->mBlockCount;
    u8* block = (u8*)(file + 1);
    *(u32*)((*(u8**)(loader + 4)) + 0x1c) = 1;
    *(u8**)(loader + 8) = (*(u8**)(loader + 4)) + 0x58;
    for (u32 i = 0; i < count; i++) {
        switch (((J3DFileBlockBase*)block)->mBlockType) {
        case 'INF1':
            fn_801B5C30((u32**)loader, (u16*)block, flags);
            break;
        case 'VTX1':
            fn_801B5D98((u32**)loader, (u32*)block);
            break;
        case 'EVP1':
            fn_801B5FD8(loader, block);
            break;
        case 'DRW1':
            fn_801B6070(loader, block);
            break;
        case 'JNT1':
            fn_801B6128(loader, block);
            break;
        case 'SHP1':
            fn_801B66F4(loader, block, flags);
            break;
        case 'TEX1':
            fn_801B6818(loader, block);
            break;
        case 'MDL3':
            fn_801B6D98(loader, block, (void*)flags);
            fn_801B6F5C(loader, flags);
            break;
        case 'MAT3': {
            u32 options = 0x50100000;
            options |= mask;
            *(u8**)(loader + 0x10) = block;
            if (mode == 0)
                ((LoaderVObj*)loader)->readMaterial(block, options);
            else if (mode == 0x2000)
                fn_801B6C48(loader, block, (void*)options);
            break;
        }
        }
        block += ((J3DFileBlockBase*)block)->mSize;
    }
    u16* hierarchy = *(u16**)((*(u8**)(loader + 4)) + 0x14);
    u8* data = (*(u8**)(loader + 4));
    fn_801A7FD4(data + 0x10, 0, &hierarchy, data + 0x58, data + 0x78);
    fn_801A7E48(data + 0x78, (u32)(data + 0x44), (u32)(data + 0x88));
    fn_801A7EB4((*(u8**)(loader + 4)) + 0x78);
    fn_801A8138((*(u8**)(loader + 4)) + 0x10);
    ((LoaderVObj*)loader)->finish();
    fn_801A8440((*(u8**)(loader + 4)));
    return (*(u8**)(loader + 4));
}
#pragma pop
#pragma pop
extern "C" void fn_801B5ADC(u8* self);

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma auto_inline off
extern "C" void fn_801B5ADC(u8* self) {
    struct Joint {
        u8 pad0[0x16];
        u8 mKind;
        u8 pad17[0x58 - 0x17];
        u8* mMaterial;
        void setMtxType(u8 type) { mKind = (mKind & ~0xF0) | (type << 4); }
        void resetMtxType() { mKind &= 0x0F; }
    };
    struct ModelData {
        u8 pad0[0xe];
        u16 mBillboardFlag;
        u8 pad10[0x18];
        Joint** mJoints;
        u16 mJointNum;
        u16 getJointNum() const { return mJointNum; }
        Joint* getJointNodePointer(u16 idx) const { return mJoints[idx]; }
    };
    struct Loader {
        u8 pad0[4];
        ModelData* mModelData;
        u8 pad8[4];
        u8* mShapeBlock;
    };

    Loader* loader = (Loader*)self;
    for (u16 i = 0; i < loader->mModelData->getJointNum(); i++) {
        u8* material = loader->mModelData->getJointNodePointer(i)->mMaterial;
        if (material != nullptr) {
            u16 id = *(u16*)(*(u8**)(material + 8) + 8);
            u16* idxMap = JSUConvertOffsetToPtr<u16>(loader->mShapeBlock, *(u32*)(loader->mShapeBlock + 0x10));
            u8* initData = (u8*)fn_801B73A8(loader->mShapeBlock, *(u32*)(loader->mShapeBlock + 0xc));
            Joint* joint;
            switch (initData[idxMap[id] * 0x28]) {
            case 0:
                joint = loader->mModelData->getJointNodePointer(i);
                joint->resetMtxType();
                break;
            case 1:
                joint = loader->mModelData->getJointNodePointer(i);
                joint->setMtxType(1);
                loader->mModelData->mBillboardFlag = 1;
                break;
            case 2:
                joint = loader->mModelData->getJointNodePointer(i);
                joint->setMtxType(2);
                loader->mModelData->mBillboardFlag = 1;
                break;
            case 3:
                joint = loader->mModelData->getJointNodePointer(i);
                joint->resetMtxType();
                break;
            }
        }
    }
}

extern "C" void fn_801B5C30(u32** self, const u16* block, u32 flags) {
    u32 vtxNum;
    u32 packetNum;
    u32 hierOff;
    void* calc = nullptr;
    self[1][2] = flags | block[4];
    self[1][6] = self[1][2];
    switch (self[1][2] & 0xF) {
    case 0: {
        void* p = __nw__FUl(4);
        if (p != nullptr) {
            *(void**)p = lbl_80204948;
            *(void**)p = lbl_8020474C;
            *(void**)p = lbl_8029BB78;
        }
        calc = p;
        break;
    }
    case 1: {
        void* p = __nw__FUl(4);
        if (p != nullptr) {
            *(void**)p = lbl_80204948;
            *(void**)p = lbl_8020474C;
            *(void**)p = lbl_8029BAEC;
        }
        calc = p;
        break;
    }
    case 2: {
        void* p = __nw__FUl(4);
        if (p != nullptr) {
            *(void**)p = lbl_80204948;
            *(void**)p = lbl_8020474C;
            *(void**)p = lbl_80204720;
        }
        calc = p;
        break;
    }
    }
    const u32* b32 = (const u32*)block;
    u32* md = self[1];
    packetNum = b32[3];
    ((void**)md)[9] = calc;
    u32* md2 = self[1];
    vtxNum = b32[4];
    hierOff = b32[5];
    md2[0x26] = packetNum;
    self[1][0x22] = vtxNum;
    ((void**)self[1])[5] = fn_801B7390((void*)block, hierOff);
}

extern "C" void* fn_801B7360(void*, u32);
extern "C" void* fn_801B7378(void*, u32);
extern "C" void fn_801B5D98(u32** loader, u32* block) {
    u32* data = loader[1] + 34;
    data[5] = (u32)fn_801B7378(block, block[2]);
    data[6] = (u32)fn_801B7360(block, block[3]);
    data[7] = (u32)fn_801B7360(block, block[4]);
    data[8] = (u32)fn_801B7360(block, block[5]);
    for (int i = 0; i < 2; i++)
        data[9+i] = (u32)fn_801B7360(block, block[6+i]);
    for (int i = 0; i < 8; i++)
        data[11+i] = (u32)fn_801B7360(block, block[8+i]);

    int* attr = (int*)data[5];
    int type;
    for (; attr[0] != 255; attr += 4) {
        if (attr[0] == 10) {
            type = attr[2];
            goto found;
        }
    }
    type = 4;
found:
    u32 stride = 6;
    if (type == 4) stride = 12;
    u32 end = 0;
    if (data[8]) end = data[8];
    else if (data[9]) end = data[9];
    else if (data[11]) end = data[11];
    if (!data[7]) data[1] = 0;
    else if (end) data[1] = (end - data[7]) / stride + 1;
    else data[1] = (block[1] - block[4]) / stride + 1;

    end = 0;
    if (data[10]) end = data[10];
    else if (data[11]) end = data[11];
    if (!data[9]) data[2] = 0;
    else if (end) data[2] = (end - data[9]) / 4 + 1;
    else data[2] = (block[1] - block[6]) / 4 + 1;
    if (!data[11]) data[3] = 0;
    else data[3] = (block[1] - block[8]) / 8 + 1;
}

#pragma pop

extern "C" void fn_801B5FD8(void* self, void* src) {
    u8* s = (u8*)src;
    u8* d = *(u8**)((u8*)self + 4);
    *(s16*)(d + 0x2e) = *(s16*)(s + 8);
    d = *(u8**)((u8*)self + 4);
    *(void**)(d + 0x30) = fn_80174B40(src, *(u32*)(s + 0xc));
    d = *(u8**)((u8*)self + 4);
    *(void**)(d + 0x34) = fn_80174BA0(src, *(u32*)(s + 0x10));
    d = *(u8**)((u8*)self + 4);
    *(void**)(d + 0x38) = fn_8018C2F0(src, *(u32*)(s + 0x14));
    d = *(u8**)((u8*)self + 4);
    *(void**)(d + 0x3c) = fn_801B7348(src, *(u32*)(s + 0x18));
}

extern "C" void fn_801B6070(void* self, void* src) {
    u8* s = (u8*)src;
    u8* d = *(u8**)((u8*)self + 4);
    u16 a = *(u16*)(s + 8);
    *(u16*)(d + 0x44) = a - *(u16*)(d + 0x2e);
    *(void**)(d + 0x48) = fn_80174B40(src, *(u32*)(s + 0xc));
    *(void**)(d + 0x4c) = fn_80174BA0(src, *(u32*)(s + 0x10));
    u16 i;
    for (i = 0; i < *(u16*)(d + 0x44); i++) {
        if (*(u8*)(*(u8**)(d + 0x48) + i) == 1) break;
    }
    *(u16*)(d + 0x46) = i;
    *(void**)(*(u8**)((u8*)self + 4) + 0x40) = fn_8015AA14(*(u16*)(d + 0x44) << 1);
}

extern "C" void fn_801B6490(NaviJ3DModelLoader* self, u8* block, u32 flags);
// J3DModelLoader::readJoint
void fn_801B6128(u8* arg0, u8* arg1) {
    void* sp8[3];
    u16 i;
    void* t;
    fn_801B7D90((void**)sp8, arg1);
    *(u16*)(*(u8**)(arg0 + 4) + 0x2c) = *(u16*)(arg1 + 8);
    if (*(u32*)(arg1 + 0x14) != 0) {
        t = fn_8015A90C(0x10);
        if (t != 0) {
            t = fn_8011939C(t, fn_8018C2C0(arg1, *(u32*)(arg1 + 0x14)));
        }
        *(void**)(*(u8**)(arg0 + 4) + 0x54) = t;
    } else {
        *(u32*)(*(u8**)(arg0 + 4) + 0x54) = 0;
    }
    *(void**)(*(u8**)(arg0 + 4) + 0x28) = fn_8015AA14(*(u16*)(*(u8**)(arg0 + 4) + 0x2c) * 4);
    for (i = 0; i < *(u16*)(*(u8**)(arg0 + 4) + 0x2c); i++) {
        ((void**)*(u8**)(*(u8**)(arg0 + 4) + 0x28))[i] = fn_801B7DE8((void**)sp8, i);
    }
}

#pragma push
#pragma dont_inline off
extern "C" void fn_801B66F4(u8* arg0, u8* arg1, u32 arg2) {
    u8* factory[8];
    void* names;
    int num;
    *(u8**)(arg0 + 0xc) = arg1;
    u8* table = *(u8**)(arg0 + 4);
    fn_801B7F68(factory, arg1);
    num = *(u16*)(arg1 + 8);
    names = *(void**)(arg1 + 0x14);
    *(u16*)(table + 0x7c) = num;
    if (names != nullptr) {
        names = fn_8015A90C(0x10);
        if (names != 0) {
            names = fn_8011939C(names, fn_8018C2C0(arg1, *(u32*)(arg1 + 0x14)));
        }
        *(void**)(table + 0x84) = names;
    } else {
        *(void**)(table + 0x84) = 0;
    }
    *(void**)(table + 0x80) = fn_8015AA14(*(u16*)(table + 0x7c) * 4);
    fn_801B84AC((u8*)factory, *(u16*)(table + 0x7c));
    u8* prev = 0;
    for (u16* node = *(u16**)(*(u8**)(arg0 + 4) + 0x14); *node != 0; node += 2) {
        if (*node == 0x12) {
            (*(void***)(table + 0x80))[node[1]] = fn_801B8018((J3DShapeFactory*)factory, node[1], arg2, prev);
            struct Init { u32 m0; struct { u16 m4; u16 pad[0x13]; } e[1]; };
            prev = factory[2] + ((Init*)factory[0])->e[((u16*)factory[1])[node[1]]].m4;
        }
    }
}
#pragma pop

extern "C" void fn_801B6818(u8* a, u8* b);

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_801B6818(u8* a, u8* b) {
    void* fn_8015A90C(u32);
    void* fn_801B7330(void*, u32);
    void* fn_8018C2C0(void*, u32);
    void* fn_8011939C(void*, void*);
    extern void* lbl_8029BBB0[];
    void* p;
    u16 h = *(u16*)(b + 8);
    void* q = fn_801B7330(b, *(u32*)(b + 0xc));
    if (*(u32*)(b + 0x10) != 0) {
        p = fn_8015A90C(0x10);
        if (p != 0) {
            p = fn_8011939C(p, fn_8018C2C0(b, *(u32*)(b + 0x10)));
        }
        *(void**)(*(u8**)(a + 8) + 0x18) = p;
    } else {
        *(void**)(*(u8**)(a + 8) + 0x18) = 0;
    }
    void* blk = fn_8015A90C(0xc);
    if (blk != 0) {
        *(void**)((u8*)blk + 8) = lbl_8029BBB0;
        *(u16*)blk = h;
        *(u16*)((u8*)blk + 2) = 0;
        *(void**)((u8*)blk + 4) = q;
    }
    *(void**)(*(u8**)(a + 8) + 0x14) = blk;
}

extern "C" void fn_801B68E4(u8* a, u8* b, void* flags) {
    void* factory[34];
    u16 i;
    ((void* (*)(void*, void*))fn_801B075C)(factory, b);
    u32 offset = *(u32*)(b + 0x14);
    u16 count = *(u16*)(b + 8);
    *(u16*)(*(u8**)(a + 8) + 4) = count;
    if (offset) {
        void* p = fn_8015A90C(0x10);
        if (p) {
            p = fn_8011939C(p, fn_8018C2C0(b, *(u32*)(b + 0x14)));
        }
        *(void**)(*(u8**)(a + 8) + 12) = p;
    } else {
        *(void**)(*(u8**)(a + 8) + 12) = 0;
    }
    *(void**)(*(u8**)(a + 8) + 8) = fn_8015AA14(*(u16*)(*(u8**)(a + 8) + 4) * 4);
    for (i = 0; i < *(u16*)(*(u8**)(a + 8) + 4); i++) {
        (*(void***)(*(u8**)(a + 8) + 8))[i] = fn_801B0A74(factory, 0, 0, (void*)(int)i, flags);
    }
    for (i = 0; i < *(u16*)(*(u8**)(a + 8) + 4); i++) {
        u8** materials = *(u8***)(*(u8**)(a + 8) + 8);
        *(u32*)(materials[i] + 0x20) = (u32)materials + ((u16*)factory[2])[i];
    }
}

extern "C" void* fn_801B37F0(void**, u32*);
extern "C" void* fn_801B3A1C(void*, void*, int, void*);
extern "C" void fn_801B6A30(u8* a, u8* b, void* flags) {
    void* factory[30];
    u16 i;
    fn_801B37F0(factory, (u32*)b);
    unsigned int offset = *(u32*)(b + 0x14);
    u16 count = *(u16*)(b + 8);
    *(u16*)(*(u8**)(a + 8) + 4) = count;
    if (offset) {
        void* p = fn_8015A90C(0x10);
        if (p) {
            p = fn_8011939C(p, fn_8018C2C0(b, *(u32*)(b + 0x14)));
        }
        *(void**)(*(u8**)(a + 8) + 12) = p;
    } else {
        *(void**)(*(u8**)(a + 8) + 12) = 0;
    }
    *(void**)(*(u8**)(a + 8) + 8) = fn_8015AA14(*(u16*)(*(u8**)(a + 8) + 4) * 4);
    for (i = 0; i < *(u16*)(*(u8**)(a + 8) + 4); i++) {
        (*(void***)(*(u8**)(a + 8) + 8))[i] = fn_801B3A1C(factory, 0, i, flags);
    }
    for (i = 0; i < *(u16*)(*(u8**)(a + 8) + 4); i++) {
        *(u32*)((*(u8***)(*(u8**)(a + 8) + 8))[i] + 0x20) = ((u32)(*(u8***)(*(u8**)(a + 8) + 8)) >> 4) + ((u16*)factory[2])[i];
    }
}

extern "C" void fn_801B6B7C(u8* a, u8* b) {
    void* fn_8015A90C(u32);
    void* fn_801B7330(void*, u32);
    void* fn_8018C2C0(void*, u32);
    void* fn_8011939C(void*, void*);
    extern void* lbl_8029BBB0[];
    void* p;
    u16 h = *(u16*)(b + 8);
    void* q = fn_801B7330(b, *(u32*)(b + 0xc));
    if (*(u32*)(b + 0x10) != 0) {
        p = fn_8015A90C(0x10);
        if (p != 0) {
            p = fn_8011939C(p, fn_8018C2C0(b, *(u32*)(b + 0x10)));
        }
        *(void**)(*(u8**)(a + 8) + 0x18) = p;
    } else {
        *(void**)(*(u8**)(a + 8) + 0x18) = 0;
    }
    void* blk = fn_8015A90C(0xc);
    if (blk != 0) {
        *(void**)((u8*)blk + 8) = lbl_8029BBB0;
        *(u16*)blk = h;
        *(u16*)((u8*)blk + 2) = 0;
        *(void**)((u8*)blk + 4) = q;
    }
    *(void**)(*(u8**)(a + 8) + 0x14) = blk;
}

extern "C" void fn_801B6C48(u8* a, u8* b, void* flags) {
    void* factory[34];
    u16 i;
    void* p;
    ((void* (*)(void*, void*))fn_801B075C)(factory, b);
    *(u16*)(*(u8**)(a + 8) + 4) = *(u16*)(b + 8);
    u16 count = fn_801B0A2C(factory);
    u32 offset = *(u32*)(b + 0x14);
    *(u16*)(*(u8**)(a + 8) + 6) = count;
    if (offset) {
        p = fn_8015A90C(0x10);
        if (p) {
            p = fn_8011939C(p, fn_8018C2C0(b, *(u32*)(b + 0x14)));
        }
        *(void**)(*(u8**)(a + 8) + 12) = p;
    } else {
        *(void**)(*(u8**)(a + 8) + 12) = 0;
    }
    *(void**)(*(u8**)(a + 8) + 8) = fn_8015AA14(*(u16*)(*(u8**)(a + 8) + 4) * 4);
    *(u32*)(*(u8**)(a + 8) + 16) = 0;
    for (i = 0; i < *(u16*)(*(u8**)(a + 8) + 4); i++) {
        (*(void***)(*(u8**)(a + 8) + 8))[i] = fn_801B0A74(factory, 0, 2, (void*)(int)i, flags);
        *(u32*)((*(u8***)(*(u8**)(a + 8) + 8))[i] + 0x20) = ((u32)(*(u8***)(*(u8**)(a + 8) + 8)) >> 4) + ((u16*)factory[2])[(int)i];
    }
}

#pragma push
#pragma dont_inline on
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801B6D98(u8* self, u8* block, void* flags) {
    void* factory[34];
    u32 offset;
    u16 one;
    u8* tbl;
    u16 count;
    fn_801B09A4(factory, block);
    tbl = *(u8**)(self + 8);
    if (*(u16*)(tbl + 4) == 0) {
        one = 1;
        offset = *(u32*)(block + 0x20);
        *(u16*)(tbl + 0x1c) = one;
        count = *(u16*)(block + 8);
        *(u16*)(*(u8**)(self + 8) + 4) = count;
        *(u16*)(*(u8**)(self + 8) + 6) = count;
        if (offset != 0) {
            void* p = __nw__FUl(0x10);
            if (p != 0) {
                p = fn_8011939C(p, fn_8018C2C0(block, *(u32*)(block + 0x20)));
            }
            *(void**)(*(u8**)(self + 8) + 0xc) = p;
        } else {
            *(void**)(*(u8**)(self + 8) + 0xc) = 0;
        }
        *(void**)(*(u8**)(self + 8) + 8) = fn_8015AA14(*(u16*)(*(u8**)(self + 8) + 4) * 4);
        *(u32*)(*(u8**)(self + 8) + 0x10) = 0;
        void* f1 = flags;
        for (u16 i = 0; i < *(u16*)(*(u8**)(self + 8) + 4); i++) {
            (*(void***)(*(u8**)(self + 8) + 8))[i] = fn_801B0A74(factory, 0, 1, (void*)(int)i, f1);
        }
        for (u16 i = 0; i < *(u16*)(*(u8**)(self + 8) + 4); i++) {
            *(u32*)((*(u8***)(*(u8**)(self + 8) + 8))[i] + 0x20) = 0xc0000000;
        }
        return;
    }
    void* f2 = flags;
    for (u16 i = 0; i < *(u16*)(*(u8**)(self + 8) + 4); i++) {
        (*(void***)(*(u8**)(self + 8) + 8))[i] = fn_801B0A74(factory, (*(void***)(*(u8**)(self + 8) + 8))[i], 1, (void*)(int)i, f2);
    }
}
#pragma pop

#pragma pop

extern "C" void fn_801B6F5C(u8* p, u32 flags) {
    u8 buf[0x88];
    u16 i;
    if (flags & 0x2000) {
        ((void (*)(void*, void*))fn_801B075C)(buf, *(void**)(p + 0x10));
        for (i = 0; i < *(u16*)(*(u8**)(p + 8) + 4); i++) {
            fn_801B1E30(buf, ((void**)(*(u8**)(p + 8) + 8))[i], i);
        }
    }
}

extern void* lbl_8029BA14[];
extern "C" void* fn_801B6FD8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BA14;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029BBBC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029B9B0[];
extern "C" void* fn_801B7034(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029B9B0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029BBBC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029BBBC[];
extern "C" void* fn_801B7090(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BBBC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801B70D8(void) {
    return;
}

extern "C" void fn_801B70DC(void) {
    return;
}

extern "C" void fn_801B70E0(void) {
}

extern "C" void fn_80197AFC(void* param_1);
extern "C" void fn_801C5D74(void* p, void* q);
extern "C" void fn_801B70E4(void) {
}

extern "C" int fn_801B70E8()
{
	return 0;
}

extern "C" int fn_801B70F0()
{
	return 0;
}

extern void* lbl_80204948[];
extern "C" void* lbl_8029BAEC[];
extern "C" void* lbl_8020474C[];
extern "C" void* fn_801B70F8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BAEC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8020474C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80204948;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801B7164(void* unused, f32* param_2, void* param_3) {
    extern f32 lbl_802EE5BC[];
    extern u8 lbl_802EE58C[];
    f32 a = param_2[0];
    f32 b = param_2[1];
    f32 c = param_2[2];
    lbl_802EE5BC[0] = a;
    lbl_802EE5BC[1] = b;
    lbl_802EE5BC[2] = c;
    fn_801C5D74(param_3, lbl_802EE58C);
}

extern "C" void fn_801AF5D4(void*);
extern "C" char* lbl_802FF704;
extern "C" void fn_801B71B0(void) {
    fn_801AF5D4(lbl_802FF704 + 0x18);
}

extern "C" void* lbl_8029BB78[];
extern "C" void* fn_801B71D8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BB78;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8020474C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80204948;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801AF3A4(void*, void*);
extern "C" void fn_801B7244(void* self, void* a, void* b) {
    fn_801AF3A4(a, b);
}

extern "C" void fn_801AF4B4(void*);
extern "C" char* lbl_802FF704;
extern "C" void fn_801B726C(void) {
    fn_801AF4B4(lbl_802FF704 + 0x18);
}

extern "C" void* fn_801B7294(void* param_1) {
    extern void* lbl_80299F4C[];
    *(void**)param_1 = lbl_80299F4C;
    *(u32*)((u8*)param_1 + 0x40) = 0x3CF3CF00;
    *(u32*)((u8*)param_1 + 0x44) = 0x00F3CF3C;
    fn_80197AFC(param_1);
    return param_1;
}

extern "C" void* fn_801B72E8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((u8*)ptr + 8) = lbl_8029BBB0;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801B7330(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B7348(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B7360(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B7378(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B7390(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B73A8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

template u16* JSUConvertOffsetToPtr<u16>(const void*, u32);

extern "C" u16 fn_801B73D8(void* unused, u8* param_2) {
    u32 n = *(u32*)(param_2 + 0xc);
    u8* p = param_2 + 0x20;
    while (n != 0) {
        if (*(u32*)p == 0x4D415433) {
            return *(u16*)(p + 8);
        }
        p += *(u32*)(p + 4);
        n--;
    }
    return 0;
}

extern "C" int fn_801B78C0(u8* param_1, u8* param_2, s32 param_3);
extern "C" int fn_801B7950(void* param_1, u8* param_2);
extern "C" int fn_801B797C(u8* param_1, u8* param_2);
extern "C" int fn_801B798C(u8* param_1, u8* param_2);
extern "C" int fn_801B7A8C(u8* param_1, u8* param_2, void* param_3);
extern "C" int fn_801B7B40(void* param_1, u8* param_2);
extern "C" int fn_801B7418(u8* loader, const J3DFileHeader* header, s32 options) {
    s32 flags = options;
    u32 count = header->mBlockCount;
    int size;
    
    const J3DFileBlockBase* block = (const J3DFileBlockBase*)(header + 1);
    u32 i;
    
    i = 0;
    size = 0xE4;
    for (; i < count; i++, block = (const J3DFileBlockBase*)((const u8*)block + block->mSize)) {
        u8* data = (u8*)block;
        typedef int (*CalcSize)(u8*, u8*, s32);
        switch ((int)block->mBlockType) {
        case 'INF1':
            size += fn_801B78C0(loader, data, flags);
            break;
        case 'JNT1':
            size += fn_801B7950(loader, data);
            break;
        case 'MAT3':
            size += (*(CalcSize*)(*(u8**)loader + 0x3C))(loader, data, flags);
            break;
        case 'SHP1':
            size += fn_801B7A8C(loader, data, (void*)flags);
            break;
        case 'TEX1':
            size += fn_801B7B40(loader, data);
            break;
        case 'EVP1':
            size += fn_801B797C(loader, data);
            break;
        case 'DRW1':
            size += fn_801B798C(loader, data);
            break;
        case 'MAT2':
        case 'VTX1':
            break;
        }
    }
    return size;
}

extern "C" int fn_801B7BFC(void* param_1, u8* param_2);
extern "C" s32 fn_801B75D0(VObj_801B75D0* param_1, u8* param_2) {
    u32 count = *(u32*)(param_2 + 0xc);
    s32 total = 0x20;
    u8* p = param_2 + 0x20;
    u8 flag = 0;
    u32 i = 0;
    while (i < count) {
        switch (*(u32*)p) {
        case 0x4D415433:
            total += param_1->vf14(p, 0x51100000);
            break;
        case 0x54455831:
            total += fn_801B7BFC(param_1, p);
            flag = 1;
            break;
        }
        i++;
        p += *(u32*)(p + 4);
    }
    if (flag == 0) {
        total += 0xC;
    }
    return total;
}

#pragma use_lmw_stmw off
extern "C" int fn_801B7C18(void* param_1, u8* param_2, void* param_3);
extern "C" int fn_801B7CB8(void* arg0, void* arg1, void* arg2);
#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" int fn_801B76A4(u8* loaderParam, const J3DFileHeader* header, u32 flagsParam) {
    struct LoaderVObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12();
        virtual int calcSizeMaterial(const void*, u32);
    };
    u32 flags1;
    u32 size = 0;
    const J3DFileBlockBase* nextBlock;
    u32 i;
    u32 flags = flagsParam;
    u8* loader = loaderParam;
    u32 count = header->mBlockCount;

    flags1 = flags;
    nextBlock = (const J3DFileBlockBase*)(header + 1);
    size += 0xE4;

    for (i = 0; i < count; i++) {
        u32 mask1 = flags & 0x03000000;
        u32 mask2 = flags & 0x3000;
        switch (nextBlock->mBlockType) {
        case 'INF1':
            size += fn_801B78C0(loader, (u8*)nextBlock, flags1);
            break;
        case 'JNT1':
            size += fn_801B7950(loader, (u8*)nextBlock);
            break;
        case 'SHP1':
            size += fn_801B7A8C(loader, (u8*)nextBlock, (void*)flags1);
            break;
        case 'TEX1':
            size += fn_801B7B40(loader, (u8*)nextBlock);
            break;
        case 'MDL3':
            size += fn_801B7CB8(loader, (u8*)nextBlock, (void*)flags);
            break;
        case 'MAT2':
            break;
        case 'MAT3': {
            u32 flags2 = 0x50100000;
            flags2 |= mask1;
            *(const void**)(loader + 0x10) = nextBlock;
            if (mask2 == 0) {
                loader[0x18] = 1;
                size += ((LoaderVObj*)loader)->calcSizeMaterial(nextBlock, flags2);
            } else if (mask2 == 0x2000) {
                loader[0x18] = 1;
                size += fn_801B7C18(loader, (u8*)nextBlock, (void*)flags2);
            }
            break;
        }
        case 'EVP1':
            size += fn_801B797C(loader, (u8*)nextBlock);
            break;
        case 'DRW1':
            size += fn_801B798C(loader, (u8*)nextBlock);
            break;
        case 'VTX1':
            break;
        default:
            break;
        }
        nextBlock = (const J3DFileBlockBase*)((const u8*)nextBlock + nextBlock->mSize);
    }
    return size;
}
#pragma pop

extern "C" void* fn_801B7390(void* base, u32 offset);
#pragma dont_inline on
extern "C" int fn_801B78C0(u8* param_1, u8* param_2, s32 param_3) {
    s32 ret = 0;
    s32 flags = (param_3 | *(u16*)(param_2 + 8)) & 0xf;
    switch (flags) {
    case 0:
        ret = 4;
        break;
    case 1:
        ret = 4;
        break;
    case 2:
        ret = 4;
        break;
    }
    *(void**)(param_1 + 0x14) = fn_801B7390(param_2, *(u32*)(param_2 + 0x14));
    return ret;
}
#pragma dont_inline reset
extern "C" int fn_801B7950(void* param_1, u8* param_2) {
    s32 total = 0;
    if (*(void**)(param_2 + 0x14) != nullptr) {
        total = 0x10;
    }
    u32 count = *(u16*)(param_2 + 8);
    total += count * 4;
    total += count * 0x5c;
    return total;
}

#pragma dont_inline reset

extern "C" int fn_801B797C(u8* param_1, u8* param_2) {
    *(u16*)(param_1 + 0x1a) = *(u16*)(param_2 + 8);
    return 0;
}

extern "C" int fn_801B798C(u8* param_1, u8* param_2) {
    return (*(u16*)(param_2 + 8) - *(u16*)(param_1 + 0x1a)) * 2;
}

#pragma use_lmw_stmw off
s32 fn_801B79A0(void* a, u8* arg1, u32 arg2) {
    u8 sp8[0x90];
    s32 total;
    u32 i;
    u16 count;
    u16 n;
    ((void* (*)(void*, void*))fn_801B075C)(sp8, arg1);
    n = *(u16*)(arg1 + 8);
    count = fn_801B0A2C(sp8);
    total = 0;
    if (*(u32*)(arg1 + 0x14) != 0) {
        total = 0x10;
    }
    total += n * 4;
    if (arg2 & 0x200000) {
        total += ((count * 0x4C) + 0x1F) & ~0x1F;
        for (i = 0; i < count; i++) {
            total += fn_801B2254(sp8, 0, 0, (u16)i, (void*)arg2);
        }
    }
    for (i = 0; i < n; i++) {
        total += fn_801B2254(sp8, 0, 0, (u16)i, (void*)arg2);
    }
    return total;
}
#pragma use_lmw_stmw reset

extern "C" void* fn_801B7F68(void* param_1, void* param_2);
extern "C" int fn_801B7A8C(u8* param_1, u8* param_2, void* param_3) {
    register s32 total = 0;
    u8 buf[0x28];
    fn_801B7F68(buf, param_2);
    void* names = *(void**)(param_2 + 0x14);
    u32 count = *(u16*)(param_2 + 8);
    if (names != nullptr) {
        total = 0x10;
    }
    total += count * 4;
    total += fn_801B864C(buf);
    for (u16* psVar4 = *(u16**)(param_1 + 0x14); *psVar4 != 0; psVar4 += 2) {
        if (*psVar4 == 0x12) {
            total += fn_801B85B8(buf, psVar4[1], param_3);
        }
    }
    return total;
}

extern "C" int fn_801B2254(void* param_1, s32 param_2, s32 param_3, u16 param_4, void* param_5);
extern "C" int fn_801B864C(void* param_1);
extern "C" int fn_801B85B8(void* param_1, u16 param_2, void* param_3);
extern "C" int fn_801B7B40(void* param_1, u8* param_2) {
    s32 size = 0;
    if (*(void**)(param_2 + 0x10) != nullptr) {
        size = 0x10;
    }
    return size + 0xc;
}

extern "C" int fn_801B7B5C(void* param_1, u8* param_2, void* param_3) {
    u8 buf[0x88];
    s32 total = 0;
    u32 count = *(u16*)(param_2 + 8);
    ((void* (*)(void*, void*))fn_801B075C)(buf, param_2);
    if (*(void**)(param_2 + 0x14) != nullptr) {
        total = 0x10;
    }
    total += count * 4;
    for (s32 i = 0; (u16)i < count; i++) {
        total += fn_801B2254(buf, 0, 0, i, param_3);
    }
    return total;
}

extern "C" int fn_801B7BFC(void* param_1, u8* param_2) {
    s32 size = 0;
    if (*(void**)(param_2 + 0x10) != nullptr) {
        size = 0x10;
    }
    return size + 0xc;
}

extern "C" int fn_801B7C18(void* param_1, u8* param_2, void* param_3) {
    u8 buf[0x88];
    s32 total = 0;
    u32 count = *(u16*)(param_2 + 8);
    ((void* (*)(void*, void*))fn_801B075C)(buf, param_2);
    if (*(void**)(param_2 + 0x14) != nullptr) {
        total = 0x10;
    }
    total += count * 4;
    for (s32 i = 0; (u16)i < count; i++) {
        total += fn_801B2254(buf, 0, 2, i, param_3);
    }
    return total;
}

#pragma dont_inline on
extern "C" int fn_801B7CB8(void* arg0, void* arg1, void* arg2) {
    u8 sp8[0x90];
    int total = 0;
    u16 n;
    u16 i;

    fn_801B09A4(sp8, arg1);
    if (*((u8*)arg0 + 0x18) == 0) {
        n = *(u16*)((u8*)arg1 + 8);
        if (*(u32*)((u8*)arg1 + 0x20) != 0) {
            total = 0x10 + n * 4;
        }
        for (i = 0; i < n; i++) {
            total += fn_801B2254(sp8, 0, 1, i, arg2);
        }
    } else {
        n = *(u16*)((u8*)arg1 + 8);
        for (i = 0; i < n; i++) {
            total += fn_801B2254(sp8, (int)arg0, 1, i, arg2);
        }
    }
    return total;
}
#pragma dont_inline reset

extern "C" void* fn_801B7F50(void* base, u32 offset);
#pragma dont_inline on
extern "C" void* fn_801B7D90(void** param_1, u8* param_2) {
    param_1[0] = fn_801B7F50(param_2, *(u32*)(param_2 + 0xc));
    param_1[1] = JSUConvertOffsetToPtr<u16>(param_2, *(u32*)(param_2 + 0x10));
    return param_1;
}
#pragma dont_inline reset
extern "C" void* fn_801B7F50(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8015A90C(u32 size);
extern "C" void* fn_80196344(void* self, void* a, s32 b);
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma use_lmw_stmw off
extern "C" J3DShape* fn_801B8018(J3DShapeFactory* self, int id, u32 flags, void* vtxDescList) {
    J3DShape* shape = new J3DShape();
    shape->mMtxGroupNum = self->getMtxGroupNum(id);
    shape->mRadius = self->getRadius(id);
    shape->mVtxDesc = self->getVtxDescList(id);
    shape->mShapeMtx = (J3DShapeMtx**)fn_8015AA14(shape->mMtxGroupNum * 4);
    shape->mShapeDraw = (J3DShapeDraw**)fn_8015AA14(shape->mMtxGroupNum * 4);
    JGeometry::TVec3f& min = self->getMin(id);
    shape->mMin.x = min.x;
    shape->mMin.y = min.y;
    shape->mMin.z = min.z;
    JGeometry::TVec3f& max = self->getMax(id);
    shape->mMax.x = max.x;
    shape->mMax.y = max.y;
    shape->mMax.z = max.z;
    shape->mVcdVatCmd = self->mVcdVatCmdBuffer + id * 0xC0;

    for (int i = 0; i < shape->mMtxGroupNum; i++) {
        shape->mShapeMtx[i] = (J3DShapeMtx*)fn_801B81D4(self, flags, id, i);
        shape->mShapeDraw[i] = (J3DShapeDraw*)fn_801B8420((u8*)self, id, i);
    }

    shape->mId = id;
    return shape;
}

extern void* lbl_80299CF8[];
extern void* lbl_80299D50[];
extern void* lbl_80299DA8[];
extern void* lbl_80299DF0[];
extern void* lbl_80299E10[];
extern void* lbl_80299E38[];
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma use_lmw_stmw off
extern "C" void* fn_801B81D4(void* factory, u32 flags, int shapeID, int mtxIndex) {
    const J3DShapeFactory* self = (const J3DShapeFactory*)factory;
    NaviShapeMtx* shapeMtx = nullptr;
    const J3DShapeInitData& shapeData = self->mInitData[self->mInitDataIndices[shapeID]];
    const J3DShapeMtxInitData& mtxData = (&self->mMtxInitData[shapeData.mShapeMtxInitDataIndex])[mtxIndex];
    switch (flags & 0x10) {
    case 0x10:
        switch (shapeData.mShapeMtxType) {
        case J3DShapeMtx_Base:
            shapeMtx = new NaviShapeMtxConcatView(mtxData.mUseMtxIndex);
            break;
        case J3DShapeMtx_BBoard:
            shapeMtx = new NaviShapeMtxBBoardConcatView(mtxData.mUseMtxIndex);
            break;
        case J3DShapeMtx_Y_BBoard:
            shapeMtx = new NaviShapeMtxYBBoardConcatView(mtxData.mUseMtxIndex);
            break;
        case J3DShapeMtx_Multi:
            shapeMtx = new NaviShapeMtxMultiConcatView(&self->mMtxTable[mtxData.mFirstUseMtxIndex], mtxData.mUseMtxIndex, mtxData.mUseMtxCount);
            break;
        }
        break;
    case 0:
    default:
        switch (shapeData.mShapeMtxType) {
        case J3DShapeMtx_Base:
        case J3DShapeMtx_BBoard:
        case J3DShapeMtx_Y_BBoard:
            shapeMtx = new NaviShapeMtx(mtxData.mUseMtxIndex);
            break;
        case J3DShapeMtx_Multi:
            shapeMtx = new NaviShapeMtxMulti(&self->mMtxTable[mtxData.mFirstUseMtxIndex], mtxData.mUseMtxIndex, mtxData.mUseMtxCount);
            break;
        }
        break;
    }
    return shapeMtx;
}
#pragma pop

#pragma pop

extern "C" void* fn_801B8420(u8* param_1, int param_2, int param_3) {
    u8* base = *(u8**)param_1;
    u8* table = *(u8**)(param_1 + 4);
    u8* p = *(u8**)(param_1 + 0x18) + *(u16*)(base + *(u16*)(table + param_2 * 2) * 0x28 + 8) * 8 + param_3 * 8;
    void* r = fn_8015A90C(0xc);
    if (r != nullptr) {
        r = fn_80196344(r, *(u8**)(param_1 + 0x10) + ((u32*)p)[1], ((s32*)p)[0]);
    }
    return r;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_801B84AC(u8* self, u32 count) {
    u32 size = 0xc0 * count;
    *(void**)(self + 0x1c) = fn_8015AA60(size, 0x20);
    for (u32 i = 0; i < size / 4; i++) {
        (*(u32**)(self + 0x1c))[i] = 0;
    }
}
#pragma pop

extern "C" int fn_801B865C(unsigned char** self, unsigned int flags, int idx)
{
    unsigned char* base = self[0];
    int off = ((unsigned short*)self[1])[idx] * 0x28;
    int result = 0;
    switch (flags & 0x10) {
    case 0x10:
        switch (base[off]) {
        case 0:
            result = 8;
            break;
        case 1:
            result = 8;
            break;
        case 2:
            result = 8;
            break;
        case 3:
            result = 0x10;
            break;
        }
        break;
    case 0:
    default:
        switch (base[off]) {
        case 0:
        case 1:
        case 2:
            result = 8;
            break;
        case 3:
            result = 0x10;
            break;
        }
        break;
    }
    return result;
}

extern "C" void* fn_801B8704(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B871C(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B8734(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B874C(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801B9068(void*);
extern "C" void* fn_801B9084(void*, s16);
extern "C" void* fn_801B90E0(void*);
extern "C" void* fn_801B90FC(void*, s16);
extern "C" void fn_801B9288(void*, void*, u8*);
extern "C" void fn_801B9A4C(void*, void*, u8*);
extern "C" void fn_801B8D48(NaviClusterAnimation* anim, u8* data) {
    if (data && *(u32*)data == 'J3D1') {
        switch (*(int*)(data + 4)) {
        case 'bck1': {
            u32 loader[2];
            fn_801B90E0(loader);
            fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'bpk1': {
            u32 loader[2];
            fn_801B90E0(loader);
            fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'blk1': {
            u32 loader[2];
            fn_801B90E0(loader);
            fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'btk1': {
            u32 loader[2];
            fn_801B90E0(loader);
            fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'brk1': {
            u32 loader[2];
            fn_801B90E0(loader);
            if (anim->getKind() == 5) fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'bxk1': {
            u32 loader[2];
            fn_801B90E0(loader);
            fn_801B9A4C(loader, anim, data);
            fn_801B90FC(loader, -1);
            break;
        }
        case 'bca1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        case 'bpa1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        case 'btp1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        case 'bla1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        case 'bxa1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        case 'bva1': {
            u32 loader[2];
            fn_801B9068(loader);
            fn_801B9288(loader, anim, data);
            fn_801B9084(loader, -1);
            break;
        }
        }
    }
}

extern "C" void* fn_801B9084(void* ptr, s16 param_2) {
    extern void* lbl_8029BC68[];
    extern void* lbl_8029BC7C[];
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BC68;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029BC7C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801B90FC(void* ptr, s16 param_2) {
    extern void* lbl_8029BC30[];
    extern void* lbl_8029BC7C[];
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BC30;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029BC7C;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801B93D0(void*, void*);
extern "C" void fn_801B948C(void*, void*);
extern "C" void fn_801B9580(void*, void*);
extern "C" void fn_801B96F0(void*, void*);
extern "C" void fn_801B964C(void*, void*);
extern "C" void fn_801B9784(void*, void*);
extern "C" void* fn_801B9158(void* self, u8* data) {
    u32 count = *(u32*)(data + 0xc);
    u8* block = data + 0x20;
    u32 i = 0;
    while (i < count) {
        switch (*(s32*)block) {
        case 'ANF1':
            fn_801B93D0(self, block);
            break;
        case 'PAF1':
            fn_801B948C(self, block);
            break;
        case 'TPT1':
            fn_801B9580(self, block);
            break;
        case 'CLF1':
            fn_801B96F0(self, block);
            break;
        case 'VAF1':
            fn_801B964C(self, block);
            break;
        case 'VCF1':
            fn_801B9784(self, block);
            break;
        }
        i++;
        block += *(u32*)(block + 4);
    }
    return ((void**)self)[1];
}

extern "C" void fn_801B93F8(void* unused, void* dest, void* src);
extern "C" void* fn_8018C260(void* base, u32 offset);
extern "C" void* fn_8018C2D8(void* base, u32 offset);
extern "C" void* fn_8018C2F0(void* base, u32 offset);
extern "C" void fn_801B93D0(void* self, void* src) {
    fn_801B93F8(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_801B93F8(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u8* dst = (u8*)dest;
    u8* s = (u8*)src;
    f32 f = lbl_80301DF0;
    u16 a = *(u16*)(s + 0xc);
    s16 b = *(s16*)(s + 0xa);
    *(u16*)(dst + 0x1e) = a;
    u8 c = *(u8*)(s + 8);
    *(s16*)(dst + 6) = b;
    u32 d = *(u32*)(s + 0x14);
    *(u8*)(dst + 4) = c;
    *(f32*)(dst + 8) = f;
    *(void**)(dst + 0x20) = fn_8018C260(s, d);
    *(void**)(dst + 0xc) = fn_8018C2F0(s, *(u32*)(s + 0x18));
    *(void**)(dst + 0x10) = fn_8018C2D8(s, *(u32*)(s + 0x1c));
    *(void**)(dst + 0x14) = fn_8018C2F0(s, *(u32*)(s + 0x20));
}

extern "C" void fn_801B94B4(void* unused, void* dest, void* src);
extern "C" void fn_801B948C(void* self, void* src) {
    fn_801B94B4(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_801B94B4(void* unused, void* dest, void* src) {
    void* fn_8018C248(void*, u32);
    void* fn_80174B40(void*, u32);
    void* fn_80174BA0(void*, u32);
    void* fn_8018C2C0(void*, u32);
    void fn_801193D8(void*, void*);
    extern f32 lbl_80301DF0;
    u8* d = (u8*)dest;
    u8* s = (u8*)src;
    f32 f = lbl_80301DF0;
    u8 b = s[8];
    *(s16*)(d + 6) = *(s16*)(s + 0xc);
    u32 w = *(u32*)(s + 0x18);
    d[4] = b;
    u16 h = *(u16*)(s + 0xe);
    *(f32*)(d + 8) = f;
    *(u16*)(d + 0x14) = h;
    *(void**)(d + 0x3c) = fn_8018C248(s, w);
    *(void**)(d + 0x2c) = fn_80174B40(s, *(u32*)(s + 0x24));
    *(void**)(d + 0x30) = fn_80174B40(s, *(u32*)(s + 0x28));
    *(void**)(d + 0x34) = fn_80174B40(s, *(u32*)(s + 0x2c));
    *(void**)(d + 0x38) = fn_80174B40(s, *(u32*)(s + 0x30));
    *(void**)(d + 0x18) = fn_80174BA0(s, *(u32*)(s + 0x1c));
    fn_801193D8(d + 0x1c, fn_8018C2C0(s, *(u32*)(s + 0x20)));
}

extern "C" void fn_801B95A8(void* unused, void* dest, void* src);
extern "C" void fn_801B9580(void* self, void* src) {
    fn_801B95A8(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C230(void* base, u32 offset);
extern "C" void* fn_80174BA0(void* base, u32 offset);
extern "C" void* fn_8018C2C0(void* base, u32 offset);
extern "C" void fn_801193D8(void* dst, void* src);
extern "C" void fn_801B95A8(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u8* dst = (u8*)dest;
    u8* s = (u8*)src;
    u8 b = s[8];
    *(s16*)(dst + 6) = *(s16*)(s + 0xa);
    u16 h1 = *(u16*)(s + 0xc);
    dst[4] = b;
    u16 h2 = *(u16*)(s + 0xe);
    *(f32*)(dst + 8) = lbl_80301DF0;
    *(u16*)(dst + 0x16) = h1;
    *(u16*)(dst + 0x14) = h2;
    *(void**)(dst + 0x10) = fn_8018C230(s, *(u32*)(s + 0x10));
    *(void**)(dst + 0xc) = fn_80174BA0(s, *(u32*)(s + 0x14));
    *(void**)(dst + 0x18) = fn_80174BA0(s, *(u32*)(s + 0x18));
    fn_801193D8(dst + 0x1c, fn_8018C2C0(s, *(u32*)(s + 0x1c)));
}

extern "C" void fn_801B9674(void* unused, void* dest, void* src);
extern "C" void fn_801B964C(void* self, void* src) {
    fn_801B9674(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C1E8(void* base, u32 offset);
extern "C" void* fn_80174B40(void* base, u32 offset);
extern "C" void fn_801B9674(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u8* dst = (u8*)dest;
    u8* s = (u8*)src;
    f32 f = lbl_80301DF0;
    u8 c = *(u8*)(s + 8);
    s16 b = *(s16*)(s + 0xa);
    *(s16*)(dst + 6) = b;
    u16 a = *(u16*)(s + 0xc);
    *(u8*)(dst + 4) = c;
    u16 e = *(u16*)(s + 0xe);
    *(f32*)(dst + 8) = f;
    *(u16*)(dst + 0xc) = a;
    u32 d = *(u32*)(s + 0x10);
    *(u16*)(dst + 0xe) = e;
    *(void**)(dst + 0x10) = fn_8018C1E8(s, d);
    *(void**)(dst + 0x14) = fn_80174B40(s, *(u32*)(s + 0x14));
}

extern "C" void fn_801B9718(void* unused, void* dest, void* src);
extern "C" void fn_801B96F0(void* self, void* src) {
    fn_801B9718(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_801BA410(void* base, u32 offset);
extern "C" u16 lbl_80301D34;
extern "C" u32 lbl_80301D24;
extern "C" void fn_801B9718(void* unused, void* dest, void* src) {
    u8* d = (u8*)dest;
    u8* s = (u8*)src;
    *(s16*)(d + 6) = *(s16*)(s + 0xa);
    d[4] = s[8];
    *(f32*)(d + 8) = 0.0f;
    *(void**)(d + 0x10) = fn_801BA410(s, *(u32*)(s + 0x10));
    *(void**)(d + 0xc) = fn_8018C2F0(s, *(u32*)(s + 0x14));
}

extern "C" void fn_801B97AC(void* unused, void* dest, void* src);
extern "C" void fn_801B9784(void* self, void* src) {
    fn_801B97AC(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C248(void* base, u32 offset);
extern "C" void* fn_8018C278(void* base, u32 offset);
extern "C" void fn_801B97AC(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u32 v1;
    u32 v2;
    s32 i;
    s32 j;
    u8* s = (u8*)src;
    u8 c = *(u8*)(s + 8);
    s16 b = *(s16*)(s + 0xa);
    u8* dst = (u8*)dest;
    f32 f = lbl_80301DF0;
    *(s16*)(dst + 6) = b;
    u16 a = *(u16*)(s + 0xc);
    *(u8*)(dst + 4) = c;
    u16 e = *(u16*)(s + 0xe);
    *(f32*)(dst + 8) = f;
    *(u16*)(dst + 0xc) = a;
    u32 d = *(u32*)(s + 0x18);
    *(u16*)(dst + 0xe) = e;
    *(void**)(dst + 0x18) = fn_8018C248(s, d);
    *(void**)(dst + 0x1c) = fn_8018C248(s, *(u32*)(s + 0x1c));
    *(void**)(dst + 0x10) = fn_8018C278(s, *(u32*)(s + 0x20));
    *(void**)(dst + 0x14) = fn_8018C278(s, *(u32*)(s + 0x24));
    v1 = (u32)fn_80174BA0(s, *(u32*)(s + 0x28));
    v2 = (u32)fn_80174BA0(s, *(u32*)(s + 0x2c));
    for (i = 0; i < *(u16*)(dst + 0xc); i++) {
        (*(u32**)(dst + 0x10))[i * 2 + 1] = v1 + (*(u32**)(dst + 0x10))[i * 2 + 1] * 2;
    }
    for (j = 0; j < *(u16*)(dst + 0xe); j++) {
        (*(u32**)(dst + 0x14))[j * 2 + 1] = v2 + (*(u32**)(dst + 0x14))[j * 2 + 1] * 2;
    }
    *(void**)(dst + 0x20) = fn_80174B40(s, *(u32*)(s + 0x30));
    *(void**)(dst + 0x24) = fn_80174B40(s, *(u32*)(s + 0x34));
    *(void**)(dst + 0x28) = fn_80174B40(s, *(u32*)(s + 0x38));
    *(void**)(dst + 0x2c) = fn_80174B40(s, *(u32*)(s + 0x3c));
}

extern "C" void fn_801B9B94(void*, void*);
extern "C" void fn_801B9C58(void*, void*);
extern "C" void fn_801B9E58(void*, void*);
extern "C" void fn_801B9F6C(void*, void*);
extern "C" void fn_801BA000(void*, void*);
extern "C" void fn_801BA1B4(void*, void*);
extern "C" void* fn_801B991C(u8* self, u8* data) {
    u32 count = *(u32*)(data + 0xC);
    u8* block = data + 0x20;
    for (s32 i = 0; i < count; ++i) {
        switch (*(s32*)block) {
        case 0x414E4B31:
            fn_801B9B94(self, block);
            break;
        case 0x50414B31:
            fn_801B9E58(self, block);
            break;
        case 0x434C4B31:
            fn_801B9F6C(self, block);
            break;
        case 0x54544B31:
            fn_801B9C58(self, block);
            break;
        case 0x54524B31:
            fn_801BA000(self, block);
            break;
        case 0x56434B31:
            fn_801BA1B4(self, block);
            break;
        }
        block += *(u32*)(block + 4);
    }
    return *(void**)(self + 4);
}

extern "C" void fn_801B9BBC(void*, void*, void*);
extern "C" void fn_801B9E80(void*, void*, void*);
extern "C" void fn_801B9F94(void*, void*, void*);
extern "C" void fn_801B9C80(void*, void*, void*);
extern "C" void fn_801BA028(void*, void*, void*);
extern "C" void fn_801BA1DC(void*, void*, void*);
extern "C" void fn_801B9A4C(void* self, void* dest, u8* data) {
    u32 count = *(u32*)(data + 0xc);
    u8* block = data + 0x20;
    for (u32 i = 0; i < count; i++) {
        switch (*(s32*)block) {
        case 'ANK1':
            fn_801B9BBC(self, dest, block);
            break;
        case 'PAK1':
            fn_801B9E80(self, dest, block);
            break;
        case 'CLK1':
            fn_801B9F94(self, dest, block);
            break;
        case 'TTK1':
            fn_801B9C80(self, dest, block);
            break;
        case 'TRK1':
            fn_801BA028(self, dest, block);
            break;
        case 'VCK1':
            fn_801BA1DC(self, dest, block);
            break;
        }
        block += *(u32*)(block + 4);
    }
}

extern "C" void fn_801B9BBC(void* unused, void* dest, void* src);
extern "C" void fn_801B9B94(void* self, void* src) {
    fn_801B9BBC(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C308(void* base, u32 offset);
extern "C" void fn_801B9BBC(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u8* dst = (u8*)dest;
    u8* s = (u8*)src;
    f32 f = lbl_80301DF0;
    u16 a = *(u16*)(s + 0xc);
    s16 b = *(s16*)(s + 0xa);
    *(u16*)(dst + 0x1e) = a;
    u8 c = *(u8*)(s + 8);
    *(s16*)(dst + 6) = b;
    u8 e = *(u8*)(s + 9);
    *(u8*)(dst + 4) = c;
    u32 d = *(u32*)(s + 0x14);
    *(u32*)(dst + 0x20) = e;
    *(f32*)(dst + 8) = f;
    *(void**)(dst + 0x24) = fn_8018C308(s, d);
    *(void**)(dst + 0xc) = fn_8018C2F0(s, *(u32*)(s + 0x18));
    *(void**)(dst + 0x10) = fn_8018C2D8(s, *(u32*)(s + 0x1c));
    *(void**)(dst + 0x14) = fn_8018C2F0(s, *(u32*)(s + 0x20));
}

extern "C" void fn_801B9C80(void* unused, void* dest, void* src);
extern "C" void fn_801B9C58(void* self, void* src) {
    fn_801B9C80(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C2A8(void* base, u32 offset);
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801B9C80(void* unused, void* dest, void* src) {
    extern f32 lbl_80301DF0;
    u8* dst = (u8*)dest;
    u8* s = (u8*)src;
    f32 frame = lbl_80301DF0;
    u16 count = *(u16*)(s + 0xc);
    s16 length = *(s16*)(s + 0xa);
    *(u16*)(dst + 0x14) = count;
    u8 attr = s[8];
    *(s16*)(dst + 6) = length;
    u8 shift = s[9];
    dst[4] = attr;
    u16 scale = *(u16*)(s + 0xe);
    *(u32*)(dst + 0xc) = shift;
    u16 rot = *(u16*)(s + 0x10);
    *(f32*)(dst + 8) = frame;
    u16 trans = *(u16*)(s + 0x12);
    *(u16*)(dst + 0x14) = count;
    *(u16*)(dst + 0x16) = scale;
    u32 table = *(u32*)(s + 0x14);
    *(u16*)(dst + 0x18) = rot;
    *(u16*)(dst + 0x1a) = trans;
    *(void**)(dst + 0x10) = fn_8018C308(s, table);
    *(void**)(dst + 0x2c) = fn_80174BA0(s, *(u32*)(s + 0x18));
    fn_801193D8(dst + 0x30, fn_8018C2C0(s, *(u32*)(s + 0x1c)));
    *(void**)(dst + 0x28) = fn_80174B40(s, *(u32*)(s + 0x20));
    *(void**)(dst + 0x40) = fn_8018C2A8(s, *(u32*)(s + 0x24));
    *(void**)(dst + 0x1c) = fn_8018C2F0(s, *(u32*)(s + 0x28));
    *(void**)(dst + 0x20) = fn_8018C2D8(s, *(u32*)(s + 0x2c));
    void* translation = fn_8018C2F0(s, *(u32*)(s + 0x30));
    u32 names = *(u32*)(s + 0x44);
    *(void**)(dst + 0x24) = translation;
    if (names) {
        fn_801193D8(dst + 0x64, fn_8018C2C0(s, names));
    }
    u16 postCount = *(u16*)(s + 0x34);
    u16 postScale = *(u16*)(s + 0x36);
    *(u16*)(dst + 0x4a) = postCount;
    u16 postRot = *(u16*)(s + 0x38);
    *(u16*)(dst + 0x44) = postScale;
    u16 postTrans = *(u16*)(s + 0x3a);
    *(u16*)(dst + 0x46) = postRot;
    u32 postTable = *(u32*)(s + 0x3c);
    *(u16*)(dst + 0x48) = postTrans;
    *(void**)(dst + 0x58) = fn_8018C308(s, postTable);
    *(void**)(dst + 0x60) = fn_80174BA0(s, *(u32*)(s + 0x40));
    *(void**)(dst + 0x5c) = fn_80174B40(s, *(u32*)(s + 0x48));
    *(void**)(dst + 0x74) = fn_8018C2A8(s, *(u32*)(s + 0x4c));
    *(void**)(dst + 0x4c) = fn_8018C2F0(s, *(u32*)(s + 0x50));
    *(void**)(dst + 0x50) = fn_8018C2D8(s, *(u32*)(s + 0x54));
    void* postTranslation = fn_8018C2F0(s, *(u32*)(s + 0x58));
    int mode = *(int*)(s + 0x5c);
    *(void**)(dst + 0x54) = postTranslation;
    switch (mode) {
    case 0:
    case 1:
        *(int*)(dst + 0x78) = mode;
        break;
    default:
        *(int*)(dst + 0x78) = 0;
    }
}
#pragma pop
extern "C" void fn_801B9E80(void* unused, void* dest, void* src);
extern "C" void fn_801B9E58(void* self, void* src) {
    fn_801B9E80(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_801B9F94(void* unused, void* dest, void* src);
extern "C" void fn_801B9F6C(void* self, void* src) {
    fn_801B9F94(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_801BA028(void* unused, void* dest, void* src);
extern "C" void fn_801BA000(void* self, void* src) {
    fn_801BA028(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C218(void* base, u32 offset);
extern "C" void* fn_8018C200(void* base, u32 offset);
extern "C" void fn_801BA028(void* unused, void* dest, void* src) {
    const J3DAnmTevRegKeyData* data = (const J3DAnmTevRegKeyData*)src;
    J3DAnmTevRegKey* dst = (J3DAnmTevRegKey*)dest;
    int t1;
    int t0;
    t1 = data->mAttribute;
    t0 = data->mTotalFrameCount;
    dst->mMaxFrame = t0;
    u32 off0 = data->mCRegTableOffset;
    dst->mAttribute = t1;
    u16 cnum = data->mCRegUpdateMaterialNum;
    dst->mCurrentFrame = 0.0f;
    dst->mCRegUpdateMaterialNum = cnum;
    dst->mCRegKeyTable = (J3DAnmCRegKeyTable*)fn_8018C218((void*)data, off0);
    dst->mCRegUpdateMaterialID = (u16*)fn_80174BA0((void*)data, data->mCRegUpdateMaterialIDOffset);
    fn_801193D8(&dst->mCRegNameTable, fn_8018C2C0((void*)data, data->mCRegNameTabOffset));
    dst->mKRegUpdateMaterialNum = data->mKRegUpdateMaterialNum;
    dst->mKRegKeyTable = (J3DAnmKRegKeyTable*)fn_8018C200((void*)data, data->mKRegTableOffset);
    dst->mKRegUpdateMaterialID = (u16*)fn_80174BA0((void*)data, data->mKRegUpdateMaterialIDOffset);
    fn_801193D8(&dst->mKRegNameTable, fn_8018C2C0((void*)data, data->mKRegNameTabOffset));
    t0 = data->_10;
    t1 = data->_12;
    dst->_10 = t0;
    t0 = data->_14;
    dst->_12 = t1;
    t1 = data->_16;
    dst->_14 = t0;
    u32 off2 = data->mCRValuesOffset;
    dst->_16 = t1;
    dst->mCRedVals = (s16*)fn_8018C2D8((void*)data, off2);
    dst->mCGreenVals = (s16*)fn_8018C2D8((void*)data, data->mCGValuesOffset);
    dst->mCBlueVals = (s16*)fn_8018C2D8((void*)data, data->mCBValuesOffset);
    dst->mCAlphaVals = (s16*)fn_8018C2D8((void*)data, data->mCAValuesOffset);
    t0 = data->_18;
    t1 = data->_1A;
    dst->_18 = t0;
    t0 = data->_1C;
    dst->_1A = t1;
    t1 = data->_1E;
    dst->_1C = t0;
    u32 off3 = data->mKRValuesOffset;
    dst->_1E = t1;
    dst->mKRedVals = (s16*)fn_8018C2D8((void*)data, off3);
    dst->mKGreenVals = (s16*)fn_8018C2D8((void*)data, data->mKGValuesOffset);
    dst->mKBlueVals = (s16*)fn_8018C2D8((void*)data, data->mKBValuesOffset);
    dst->mKAlphaVals = (s16*)fn_8018C2D8((void*)data, data->mKAValuesOffset);
}

extern "C" void fn_801BA1DC(void* unused, void* dest, void* src);
extern "C" void fn_801BA1B4(void* self, void* src) {
    fn_801BA1DC(self, *(void**)((u8*)self + 4), src);
}

extern void* lbl_8029BCC0[];
extern "C" void* fn_801BA34C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BCC0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801BA3A8(void) {
    return 6;
}

extern void* lbl_8029BC7C[];
extern "C" void* fn_801BA3B0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029BC7C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801BA3F8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_801BA410(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" u8 lbl_802F0BC0[];
#pragma fp_contract off
extern "C" void fn_801BA428(s16 arg0, s16 arg1, s16 arg2, f32* out) {
    u8* px = lbl_802F0BC0;
    u8* py = px + 4;
    u32 a = ((u16)(arg0 / 2) >> 5) * 8;
    u32 b = ((u16)(arg1 / 2) >> 5) * 8;
    u32 c = ((arg2 / 2) >> 2) & 0x3FF8;
    f32 ya = *(f32*)(py + a);
    f32 yb = *(f32*)(py + b);
    f32 xb = *(f32*)(px + b);
    f32 yc = *(f32*)(py + c);
    f32 xc = *(f32*)(px + c);
    f32 xa = *(f32*)(px + a);
    out[3] = ya * (yb * yc) + xa * (xb * xc);
    out[0] = xa * (yb * yc) - ya * (xb * xc);
    out[1] = yc * (ya * xb) + xc * (xa * yb);
    out[2] = xc * (ya * yb) - yc * (xa * xb);
}

extern "C" f32 __psq_l(void* p, int off, int w, int gqr);
extern "C" f32 __ps_mul(f32 a, f32 b);
extern "C" f32 __ps_madd(f32 a, f32 b, f32 c);
extern "C" f32 __ps_sum0(f32 a, f32 b, f32 c);
extern "C" void fn_801BA4F4(f32* a, f32* b, f32* out, f32 t) {
    f32 p = __ps_mul(__psq_l(a, 0, 0, 0), __psq_l(b, 0, 0, 0));
    p = __ps_madd(__psq_l(a, 8, 0, 0), __psq_l(b, 8, 0, 0), p);
    p = __ps_sum0(p, p, p);
    if (p < 0.0) {
        out[0] = a[0] + (-t) * (a[0] + b[0]);
        out[1] = a[1] + (-t) * (a[1] + b[1]);
        out[2] = a[2] + (-t) * (a[2] + b[2]);
        out[3] = a[3] + (-t) * (a[3] + b[3]);
        return;
    }
    out[0] = a[0] + (-t) * (a[0] - b[0]);
    out[1] = a[1] + (-t) * (a[1] - b[1]);
    out[2] = a[2] + (-t) * (a[2] - b[2]);
    out[3] = a[3] + (-t) * (a[3] - b[3]);
}

#pragma fp_contract reset
