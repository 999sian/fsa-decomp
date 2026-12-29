#include "types.h"
#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "Navi/JSystem/J3DGD.h"

extern u8 lbl_802F0B08[][3];

inline void NaviJ3DGDSetBlendMode(GXBlendMode mode, GXBlendFactor srcFactor, GXBlendFactor dstFactor, GXLogicOp logicOp, u8 ditherEnable) {
    NaviGDWriteBPCmd(0xFE00FFE7);
    NaviGDWriteBPCmd(
        u32(mode == GX_BM_BLEND || mode == GX_BM_SUBTRACT) << 0 |
        (mode == GX_BM_LOGIC) << 1 |
        ditherEnable << 2 |
        dstFactor << 5 |
        srcFactor << 8 |
        (mode == GX_BM_SUBTRACT) << 11 |
        logicOp << 12 |
        0x41 << 24);
}

inline void NaviJ3DGDSetZMode(u8 compareEnable, GXCompare func, u8 writeEnable) {
    NaviGDWriteBPCmd(compareEnable | func << 1 | writeEnable << 4 | 0x40 << 24);
}

struct NaviJ3DBlend {
    u8 mBlendMode;
    u8 mSrcFactor;
    u8 mDstFactor;
    u8 mLogicOp;

    GXBlendMode getBlendMode() const { return (GXBlendMode)mBlendMode; }
    GXBlendFactor getSrcFactor() const { return (GXBlendFactor)mSrcFactor; }
    GXBlendFactor getDstFactor() const { return (GXBlendFactor)mDstFactor; }
    GXLogicOp getLogicOp() const { return (GXLogicOp)mLogicOp; }

    void load(u8 ditherEnable) const {
        NaviJ3DGDSetBlendMode(getBlendMode(), getSrcFactor(), getDstFactor(), getLogicOp(), ditherEnable);
    }
};

struct NaviJ3DZMode {
    u16 mZModeID;

    u8 getCompareEnable() const { return lbl_802F0B08[mZModeID][0]; }
    u8 getFunc() const { return lbl_802F0B08[mZModeID][1]; }
    u8 getUpdateEnable() const { return lbl_802F0B08[mZModeID][2]; }

    void load() const {
        NaviJ3DGDSetZMode(getCompareEnable(), (GXCompare)getFunc(), getUpdateEnable());
    }
};

struct NaviJ3DPEBlockFogOff {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 alphaComp[4];
    /* 0x08 */ NaviJ3DBlend blend;
    /* 0x0C */ NaviJ3DZMode zMode;
    /* 0x0E */ u8 zCompLoc;
    /* 0x0F */ u8 dither;
};
extern "C" void fn_80190AB8(int, void*, int);
extern "C" void fn_80190D98(int, u8, u8, u8, u8);
extern "C" void fn_80190E90(u32, int, int, int, int, int, int, int, int);
struct VertexData_8019662C {
    u8 pad[0x14];
    GXVtxAttrFmtList* formats;
    void* pos;
    void* normal;
    void* nbt;
    void* colors[2];
    void* texCoords[8];
    u8 posFrac;
    GXCompType posType;
    u8 normalFrac;
    GXCompType normalType;
};

extern "C" void fn_80193CE0(void*);
extern "C" void fn_80193D40(void*);
extern "C" void fn_8018EFA8(u32, u32, u32, u32, u32);
struct MaterialBlock_80198330 {
    virtual void v2();
    virtual void v3(u32);
    virtual void v4(u32);
    virtual void v5(u32);
    virtual void v6();
    virtual void v7(u32);
    virtual u32 v8();
    virtual void v9(u32);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual u32 v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual u32 v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual u32 v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual u32 v38();
};
#define GX_WGPIPE_VOLATILE
#include "dolphin/gx/GXVert.h"
extern "C" void fn_801A7D54(s32, s32);
struct VObj_801A2C70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual u8 v6();
    virtual void v7();
    virtual void v8();
    virtual u32* v9(u32);
    virtual void v10();
    virtual void v11();
    virtual s32 v12(u32);
    virtual void v13();
    virtual void v14();
    virtual u32* v15(u32);
};
extern "C" void fn_80191388(int, void*);
extern "C" void fn_80191220(int, void*);
extern "C" void* lbl_8029AA18[];
extern void* lbl_8029A0D4[];
extern "C" void* lbl_8029A9AC[];
extern "C" void* lbl_8029A91C[];
extern "C" void fn_8000F25C();
extern "C" void fn_80199200(void*);
extern "C" void fn_80199230(void*);
extern "C" void fn_80199250(void*);
struct NBTScaleInfo_80197254 {
    u8 hasScale;
    f32 x, y, z;
};
extern NBTScaleInfo_80197254 lbl_80202660;
extern u32 lbl_80301CF8;

extern "C" void* lbl_8029AF34[];
extern void* lbl_8029A150[];
extern void* lbl_8029AAB8[];
extern "C" void* lbl_8029AB90[];
extern "C" void fn_8000F328();
extern "C" void fn_8000F274();
extern "C" void fn_80199010(void*);
extern "C" void fn_80199078(void*);
extern "C" void fn_8019912C(u8*);
extern void* lbl_8029AE58[];
extern void* lbl_8029A6E8[];
extern void* lbl_8029A5F0[];
extern void* lbl_8029A4F8[];
extern void* lbl_8029A400[];
extern "C" void fn_8000EF1C();
extern "C" void fn_8000EF28();
extern "C" void fn_8000EF34();
extern "C" void fn_8000F018();
extern "C" void fn_8000F258();
extern "C" void fn_80199450(u8*);
extern "C" void fn_80199478(void*);
extern "C" void fn_80199598(void*);
extern "C" void fn_80199710(void*);
extern "C" void fn_801A605C(int, void*);
extern "C" void fn_801BC250(int, int);
extern "C" void fn_80191090(int, u8, u8, u8, int, int, int);
extern "C" void fn_8019019C(u8, u16, int, int, u16, int, int);
extern u16 lbl_802EE5D4[][4];
extern "C" void* fn_8015A90C(u32);
extern "C" void fn_801E0DB8(void*, void*, void*, u32, u32);
extern "C" void fn_8000EF10();
extern "C" void fn_8000EED8();
extern "C" void fn_8000EE4C();
extern "C" void fn_8000EECC();
extern "C" void fn_8000EE0C();
extern "C" void fn_80199984(void*);
extern void* lbl_8029A078[];
extern void* lbl_8029AE0C[];
extern void* lbl_8029A02C[];
struct RGB_801A3A24 { u8 r, g, b; };
struct Ent_801A3A24 { u8 b0; RGB_801A3A24 c1; u8 b4; RGB_801A3A24 c5; };
struct VObj_801A2D78 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); 
    virtual s32 v7();
    virtual void v8(); virtual void v9();
    virtual void* v10(); virtual void v11(); virtual void v12();
    virtual u8* v13();
    virtual void v14(); virtual void v15();
    virtual u32* v16();
    virtual void v17(); virtual void v18();
    virtual u16* v20();
    virtual void v21(); virtual void v22();
    virtual u8 v26();
};
extern "C" void DCStoreRange(void*, u32);
extern "C" void* memcpy(void*, const void*, unsigned long);

struct VObj_801A1C80 {
    virtual void v0();
    virtual void v1();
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
    virtual u32 v14();
    virtual void v15();
    virtual u32* v16(u32);
    virtual void v17();
    virtual void* v18(u32);
    virtual void v19();
    virtual void v20();
    virtual void* v21();
};

struct VObj_801A18F4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual u8* v12(int);
    virtual void v13(); virtual void v14(); virtual u8* v15(int); virtual void v16(); virtual void v17();
    virtual u8 v18();
    virtual void v19(); virtual void v20();
    virtual u16* v21(int);
};
struct VObj_801A219C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual s16 v18(int);
    virtual void v19(); virtual void v20();
    virtual u32* v21(int);
    virtual void v22(); virtual void v23(); virtual s16* v24(int); virtual void v25(); virtual void v26();
    virtual u8* v27(int); virtual void v28(); virtual void v29(); virtual u8 v30(int); virtual void v31();
    virtual void v32(); virtual u8 v33(int); virtual void v34(); virtual void v35(); virtual u8 v36();
    virtual void v37(); virtual void v38();
    virtual u8* v39(int);
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual u8* v44(int);
    virtual void v45(); virtual void v46();
    virtual u32* v47(int);
};
struct VObj_801988C0 {
    virtual void v0(u32);
    virtual void v1(u32);
};
struct Bytes4_801A3D94 { u8 b[4]; };
extern "C" f32 lbl_80202504[3][4]; // identity matrix
extern "C" void fn_801A5CD4(void* p, f32 (*mtx)[4]);
extern "C" u32 fn_801C5E74(const f32 src[3][4], f32 inv[3][4]); // PSMTXInverse

struct Rect16 {
    s16 x, y, w, h;
    void set(const Rect16& r) { x = r.x; y = r.y; w = r.w; h = r.h; }
};
struct Bits_801A3EF8 { u8 pad[0x28]; u8 hi : 4; u8 b1 : 2; u8 b0 : 2; u8 pad2[7]; };
struct Bits_801A4338 { u8 pad[0x3c]; u8 hi : 4; u8 b1 : 2; u8 b0 : 2; u8 pad2[3]; };

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80196344-0x801a537c (574 functions). split_file divides it into the game's real files.
extern "C" u8 fn_801A602C(u32 p);
extern "C" u16 fn_801A6050(u32 p);
extern "C" void fn_801915BC(u8 a, void* b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_80191924(u8 a, u16 b, void* c);
extern "C" void fn_801E012C(void);

extern "C" void fn_801A7E24(int);
namespace TexGenBlock {
    extern "C" void fn_801A7E24(void*, void*);
}
extern "C" void fn_801A7D78(void* p, void* src);
struct NaviSrc4 { u16 a; u8 b, c; };
struct NaviRect16 { s16 x, y, w, h; };
struct NaviColor8 { u8 r, g, b, a; };
struct NaviColorArr_801A4C9C { u32 unk0; NaviColor8 colors[1]; };
struct NaviBytes4 { u8 b[4]; };
struct NaviBits2x2 { u8 hi : 4; u8 a : 2; u8 b : 2; u8 pad[7]; };
extern u8 g_j3dSys[];
extern "C" void fn_80193CB4(void* p);
extern "C" void fn_801A6238(void);
extern "C" void fn_80193D9C(u32* p);
extern "C" void fn_80193DFC(u32* p);
extern "C" void fn_80198620(u8* p);
extern "C" void fn_80198608(u8* p);
inline void NaviRect16_Set(NaviRect16* d, s16 x, s16 y, s16 w, s16 h) {
    d->x = x;
    d->y = y;
    d->w = w;
    d->h = h;
}
struct NaviRectHolder98 {
    u8 unk_0x0[0x98];
    NaviRect16 rects[4];
};
struct NaviRectHolder {
    u8 unk_0x0[0xda];
    NaviRect16 rects[4];
    NaviColor8 colors[4];
};
// GDSetCurrOffset / GDGetCurrPointer.
inline void NaviGDSetCurrOffset(s32 offset) {
    extern int* __GDCurrentDL;
    __GDCurrentDL[2] = __GDCurrentDL[0] + offset;
}
inline u8* NaviGDGetCurrPointer() {
    extern int* __GDCurrentDL;
    return (u8*)__GDCurrentDL[2];
}
// J3DTevOrderInfo / J3DTexCoordScaleInfo and the display list loads J3D inlines for them.
struct NaviTevOrder { u8 texCoord, texMap, colorChan, pad; };
struct NaviTexCoordScale { u16 scaleS, scaleT, biasS, biasT; };
// A tev block seen from one of its stages (block + stage * 4): 4- and 8-stage blocks, 16-stage block.
struct NaviTevStage8 { u8 pad[0x10]; NaviTevOrder order; };
struct NaviTevStage16 { u8 pad[0x18]; NaviTevOrder order; };
template <class T>
inline void NaviLoadTevOrder(u32 stage, const T& cur, const T& next) {
    fn_80191090(stage, cur.order.texCoord, cur.order.texMap, cur.order.colorChan,
                next.order.texCoord, next.order.texMap, next.order.colorChan);
}
inline void NaviLoadTexCoordScale(u8 coord, const NaviTexCoordScale& scale) {
    fn_8019019C(coord, scale.scaleS, scale.biasS == 1, 0, scale.scaleT, scale.biasT == 1, 0);
}
extern void* lbl_80299E68[];
extern "C" void fn_801DF0BC(void*, s32);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80196344(void* self, void* a, s32 b) {
    *(void**)self = lbl_80299E68;
    *(void**)((u8*)self + 8) = a;
    *(s32*)((u8*)self + 4) = b;
}

extern "C" void GXCallDisplayList(void* list, u32 nbytes);

// J3DShapeDraw::draw. The original has J3DShape in another file, so it's never inlined there.
#pragma push
#pragma dont_inline on
extern "C" void fn_8019635C(void** self) {
    GXCallDisplayList(self[2], (u32)self[1]);
}
#pragma pop

// Writes a CP register through the GX FIFO.
static inline void J3DLoadCPCmd(u8 cmd, u32 param) {
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = cmd;
    GXWGFifo.u32 = param;
}

// Sets the base address of a vertex array (cmd 0xa0 position, 0xa1 normal, 0xa2 colour).
static inline void J3DLoadArrayBasePtr(u8 cmd, const u32& data) {
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = cmd;
    GXWGFifo.u32 = data & 0x7FFFFFFF;
}

struct NaviJ3DShape {
    /* 0x00 */ void** vtbl;
    /* 0x04 */ void* material;
    /* 0x08 */ u16 index;
    /* 0x0a */ u16 mtxGroupNum;
    /* 0x0c */ u32 flags;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 min[3];
    /* 0x20 */ f32 max[3];
    /* 0x2c */ u8* vcdVatCmd;
    /* 0x30 */ void* vtxDesc;
    /* 0x34 */ u8 hasNBT;
    /* 0x38 */ void** shapeMtx;
    /* 0x3c */ void*** shapeDraw;
    /* 0x40 */ u32 currentMtx[2];
    /* 0x48 */ u8 hasPNMTXIdx;
};

static inline void J3DLoadCurrentMtx(const u32* mtxIdxReg) {
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = 0x30;
    u32 mtxIdxRegA = mtxIdxReg[0];
    GXWGFifo.u32 = mtxIdxRegA;
    u32 mtxIdxRegB = mtxIdxReg[1];
    J3DLoadCPCmd(0x40, mtxIdxRegB);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 1;
    GXWGFifo.u16 = 0x1018;
    GXWGFifo.u32 = mtxIdxRegA;
    GXWGFifo.u32 = mtxIdxRegB;
}

// J3DCurrentMtx::load: the matrix indices, to the CP and the XF.

extern "C" void* fn_80196388(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299E68;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void initialize__8J3DShapeFv(void* self) {
    extern f32 lbl_80301CD8;
    extern u32 lbl_802FF6A8;
    u8* p = (u8*)self;
    *(u32*)(p + 0x4) = 0;
    f32 zero = lbl_80301CD8;
    *(u16*)(p + 0x8) = 0xffff;
    *(u16*)(p + 0xa) = 0;
    *(u32*)(p + 0xc) = 0;
    *(f32*)(p + 0x10) = zero;
    *(f32*)(p + 0x14) = zero;
    *(f32*)(p + 0x18) = zero;
    *(f32*)(p + 0x1c) = zero;
    *(f32*)(p + 0x20) = zero;
    *(f32*)(p + 0x24) = zero;
    *(f32*)(p + 0x28) = zero;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3c) = 0;
    *(u32*)(p + 0x4c) = 0;
    *(u32*)(p + 0x50) = 0;
    *(u32*)(p + 0x54) = 0;
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x5c) = 0;
    *(u32*)(p + 0x60) = (u32)&lbl_802FF6A8;
    *(u8*)(p + 0x34) = 0;
    *(u8*)(p + 0x48) = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80196440(void* self, void* a, void* b, void* c) {
    u16 i;
    for (i = 0; i < *(u16*)((u8*)self + 0xa); i++) {
        void* obj = (*(void***)((u8*)self + 0x38))[i];
        ((void (*)(void*, void*, void*, void*))((*(void***)obj)[7]))(obj, a, b, c);
    }
}

#pragma pop

extern "C" s32 fn_801964C0(void* self) {
    s32 sum = 0;
    u16 i;
    for (i = 0; i < *(u16*)((u8*)self + 0xa); i++) {
        void* obj = (*(void***)((u8*)self + 0x38))[i];
        sum += ((s32 (*)(void*))((*(void***)obj)[4]))(obj);
    }
    return sum;
}

extern "C" BOOL fn_80196540(u8* self, u8* other) {
    u8* p = *(u8**)(other + 0x2c);
    u8* q = *(u8**)(self + 0x2c);
    u32 n = 0;
    int i;
    for (i = 0x18; i > 0; i--) {
        if (p[0] != q[0]) {
            return 0;
        }
        if (p[1] != q[1]) {
            return 0;
        }
        if (p[2] != q[2]) {
            return 0;
        }
        if (p[3] != q[3]) {
            return 0;
        }
        if (p[4] != q[4]) {
            return 0;
        }
        if (p[5] != q[5]) {
            return 0;
        }
        if (p[6] != q[6]) {
            return 0;
        }
        if (p[7] != q[7]) {
            return 0;
        }
        n += 7;
        p += 8;
        q += 8;
    }
    return 1;
}

extern "C" void GDSetArray(GXAttr, void*, u8);
extern "C" void GDSetArrayRaw(GXAttr, u32, u8);
extern "C" void fn_8019662C(void* self) {
    u8* p = (u8*)self;
    VertexData_8019662C*& data = *(VertexData_8019662C**)(p + 0x4C);
    GXVtxAttrFmtList* fmt = data->formats;
    void* base[12];
    u8 stride[12];
    for (u32 i = 0; i < 12; i++) {
        stride[i] = 0;
        base[i] = NULL;
    }
    for (; fmt->attr != GX_VA_NULL; fmt++) {
        switch (fmt->attr) {
        case GX_VA_POS:
            if (fmt->type == GX_F32)
                stride[fmt->attr - GX_VA_POS] = 12;
            else
                stride[fmt->attr - GX_VA_POS] = 6;
            base[fmt->attr - GX_VA_POS] = data->pos;
            data->posFrac = fmt->frac;
            data->posType = fmt->type;
            break;
        case GX_VA_NRM:
            if (fmt->type == GX_F32)
                stride[fmt->attr - GX_VA_POS] = 12;
            else
                stride[fmt->attr - GX_VA_POS] = 6;
            base[fmt->attr - GX_VA_POS] = data->normal;
            data->normalFrac = fmt->frac;
            data->normalType = fmt->type;
            break;
        case GX_VA_CLR0:
        case GX_VA_CLR1:
            stride[fmt->attr - GX_VA_POS] = 4;
            base[fmt->attr - GX_VA_POS] = data->colors[(u8)(fmt->attr - GX_VA_CLR0)];
            break;
        case GX_VA_TEX0:
        case GX_VA_TEX1:
        case GX_VA_TEX2:
        case GX_VA_TEX3:
        case GX_VA_TEX4:
        case GX_VA_TEX5:
        case GX_VA_TEX6:
        case GX_VA_TEX7:
            if (fmt->type == GX_F32)
                stride[fmt->attr - GX_VA_POS] = 8;
            else
                stride[fmt->attr - GX_VA_POS] = 4;
            base[fmt->attr - GX_VA_POS] = data->texCoords[(u8)(fmt->attr - GX_VA_TEX0)];
            break;
        }
    }
    GXVtxDescList* desc = *(GXVtxDescList**)(p + 0x30);
    p[0x48] = 0;
    for (; desc->attr != GX_VA_NULL; desc++) {
        if (desc->attr == GX_VA_NBT && desc->type != GX_NONE) {
            p[0x34] = 1;
            stride[1] *= 3;
            base[1] = data->nbt;
        } else if (desc->attr == GX_VA_PNMTXIDX && desc->type != GX_NONE) {
            p[0x48] = 1;
        }
    }
    for (u32 i = 0; i < 12; i++) {
        if (base[i])
            GDSetArray((GXAttr)(GX_VA_POS + i), base[i], stride[i]);
        else
            GDSetArrayRaw((GXAttr)(GX_VA_POS + i), 0, stride[i]);
    }
}

extern "C" void fn_801DFFF0(void* p, u32 a, u32 b);
extern "C" void fn_801E015C(u32 a);
extern "C" void fn_8019662C(void* self);
extern "C" void fn_8018FA7C(u32 a, u32 b, u8 c);
extern "C" void fn_801E0034(void);
extern "C" void fn_801E0008(void);
extern "C" void OSEnableScheduler(void);
extern "C" void OSDisableScheduler(void);
extern "C" void OSRestoreInterrupts(u32 level);
extern "C" u32 OSDisableInterrupts(void);
extern "C" void fn_80196928(void* self) {
    extern s8 lbl_802FF6DC;
    extern u32 lbl_802FF6D8;
    extern u32 lbl_802FFA80;
    u8 buf[16];
    u8* p = (u8*)self;
    if (lbl_802FF6DC == 0) {
        lbl_802FF6D8 = OSDisableInterrupts();
        lbl_802FF6DC = 1;
    }
    OSDisableScheduler();
    fn_801DFFF0(buf, *(u32*)(p + 0x2c), 0xc0);
    lbl_802FFA80 = (u32)buf;
    fn_801E015C(*(u32*)(p + 0x30));
    fn_8019662C(self);
    fn_8018FA7C(0, *(u32*)(*(u32*)(p + 0x4c) + 0x14), *(u8*)(p + 0x34));
    fn_801E0034();
    fn_801E0008();
    lbl_802FFA80 = 0;
    OSEnableScheduler();
    OSRestoreInterrupts(lbl_802FF6D8);
}

extern "C" void fn_801969C8(void* self) {
    extern u32 lbl_802FF6E0;
    u8* p = (u8*)self;
    u32 a;
    u32 b;
    if (lbl_802FF6E0 != *(u32*)(p + 0x2c)) {
        fn_801DF0BC((void*)*(u32*)(p + 0x2c), 0xc0);
        lbl_802FF6E0 = *(u32*)(p + 0x2c);
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0x30;
    a = *(u32*)(p + 0x40);
    *(volatile u32*)0xCC008000 = a;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0x40;
    b = *(u32*)(p + 0x44);
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 1;
    *(volatile u16*)0xCC008000 = 0x1018;
    *(volatile u32*)0xCC008000 = a;
    *(volatile u32*)0xCC008000 = b;
}

extern "C" void fn_80194A2C();
extern "C" void GXSetArray(int, const void*, u8);
extern "C" void fn_80191A60(void*, int);
extern "C" void fn_80191AE0(void*, int);
#pragma use_lmw_stmw off
extern "C" void fn_80196A60(NaviJ3DShape* self) {
    extern u8* lbl_802FF6E0;
    extern u8 lbl_802FF6E4, lbl_802FF6C0, lbl_802FF6C1;
    extern u32 lbl_802FF6B8, lbl_802FF6BC, lbl_802FF6C4;
    u8* p = (u8*)self;
    if (lbl_802FF6E0 != self->vcdVatCmd) {
        GXCallDisplayList(self->vcdVatCmd, 192);
        lbl_802FF6E0 = self->vcdVatCmd;
    }
    if (lbl_802FF6E4 && !p[0x48]) {
        GXWGFifo.u8 = 8;
        u32 a = self->currentMtx[0];
        GXWGFifo.u8 = 0x30;
        u32 b = self->currentMtx[1];
        GXWGFifo.u32 = a;
        J3DLoadCPCmd(0x40, b);
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u16 = 1;
        GXWGFifo.u16 = 0x1018;
        GXWGFifo.u32 = a;
        GXWGFifo.u32 = b;
    }
    lbl_802FF6B8 = (self->flags >> 2) & 7;
    J3DLoadArrayBasePtr(0xa0, *(u32*)(g_j3dSys+0x10c));
    if (!self->hasNBT) J3DLoadArrayBasePtr(0xa1, *(u32*)(g_j3dSys+0x110));
    J3DLoadArrayBasePtr(0xa2, *(u32*)(g_j3dSys+0x114));
    *(void**)(g_j3dSys+0x104) = (*(void***)(p+0x58))[**(u32**)(p+0x60)];
    GXSetArray(21, *(void**)(g_j3dSys+0x104), 48);
    *(void**)(g_j3dSys+0x108) = (*(void***)(p+0x5c))[**(u32**)(p+0x60)];
    GXSetArray(22, *(void**)(g_j3dSys+0x108), 36);
    u32 flags = self->flags;
    lbl_802FF6BC = *(u32*)(p+0x54);
    lbl_802FF6C0 = p[0x34];
    lbl_802FF6E4 = p[0x48];
    lbl_802FF6C4 = flags & 0xf000;
    if (!(flags & 0x200)) {
        if (lbl_802FF6C1) fn_80194A2C();
        u16 count = self->mtxGroupNum;
        void** mtx = *(void***)(p+0x38);
        void*** draw = self->shapeDraw;
        for (u16 i=0; i<count; i++) {
            if (mtx[i]) (*(void (***)(void*))mtx[i])[6](mtx[i]);
            if (draw[i]) fn_8019635C(draw[i]);
        }
    } else {
        fn_80191A60(*(void**)(*(u8**)(g_j3dSys+0x40)+0x30), 0);
        fn_80191AE0(*(void**)(*(u8**)(g_j3dSys+0x40)+0x30), 0);
        u16 count = self->mtxGroupNum;
        void*** draw = self->shapeDraw;
        for (u16 i=0; i<count; i++) {
            if (draw[i]) fn_8019635C(draw[i]);
        }
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_80196CDC(void* self) {
    extern u32 lbl_802FF6E0;
    u8* p = (u8*)self;
    u32 a;
    u32 b;
    u32 c;
    c = *(u32*)(p + 0x2c);
    lbl_802FF6E0 = 0;
    if (c != 0) {
        fn_801DF0BC((void*)c, 0xc0);
        lbl_802FF6E0 = *(u32*)(p + 0x2c);
    }
    *(volatile u8*)0xCC008000 = 8;
    a = *(volatile u32*)(p + 0x40);
    *(volatile u8*)0xCC008000 = 0x30;
    b = *(volatile u32*)(p + 0x44);
    *(volatile u32*)0xCC008000 = a;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0x40;
    *(volatile u32*)0xCC008000 = b;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 1;
    *(volatile u16*)0xCC008000 = 0x1018;
    *(volatile u32*)0xCC008000 = a;
    *(volatile u32*)0xCC008000 = b;
    ((void (*)(void*))((*(void***)self)[3]))(self);
}

extern "C" void fn_80196D8C(const NaviJ3DShape* self) {
    extern u8* lbl_802FF6E0;
    extern u32 lbl_802FF6B8;
    u8* cmd = self->vcdVatCmd;
    lbl_802FF6E0 = NULL;
    if (cmd != NULL) {
        GXCallDisplayList(cmd, 0xc0);
        lbl_802FF6E0 = self->vcdVatCmd;
    }
    GXWGFifo.u8 = 8;
    u32 flags = self->flags;
    GXWGFifo.u8 = 0x30;
    u32 mtxIdxRegA = self->currentMtx[0];
    u8 hasNBT = self->hasNBT;
    GXWGFifo.u32 = mtxIdxRegA;
    u32 mtxIdxRegB = self->currentMtx[1];
    J3DLoadCPCmd(0x40, mtxIdxRegB);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u16 = 1;
    GXWGFifo.u16 = 0x1018;
    GXWGFifo.u32 = mtxIdxRegA;
    GXWGFifo.u32 = mtxIdxRegB;
    lbl_802FF6B8 = (flags >> 2) & 7;
    J3DLoadArrayBasePtr(0xa0, *(u32*)(g_j3dSys + 0x10c));
    if (!hasNBT) {
        J3DLoadArrayBasePtr(0xa1, *(u32*)(g_j3dSys + 0x110));
    }
    GXWGFifo.u8 = 8;
    u16 n = self->mtxGroupNum;
    GXWGFifo.u8 = 0xa2;
    void*** draws = self->shapeDraw;
    GXWGFifo.u32 = *(u32*)(g_j3dSys + 0x114) & 0x7FFFFFFF;

    for (u16 i = 0; i < n; i++) {
        if (draws[i] != NULL) {
            fn_8019635C(draws[i]);
        }
    }
}

extern "C" void GXCallDisplayList(void*, u32);
#pragma push
#pragma dont_inline on
extern "C" void fn_80196EE8(void* self) {
    extern u32 lbl_802FF6E0;
    u8* p = (u8*)self;
    u32 a;
    u32 b;
    u32 dl = *(u32*)(p + 0x2c);
    if (dl != lbl_802FF6E0) {
        GXCallDisplayList((void*)*(u32*)(p + 0x2c), 0xc0);
        lbl_802FF6E0 = *(u32*)(p + 0x2c);
    }
    extern u8 lbl_802FF6E4;
    if (lbl_802FF6E4 && !p[0x48]) {
        *(volatile u8*)0xCC008000 = 8;
        *(volatile u8*)0xCC008000 = 0x30;
        a = *(u32*)(p + 0x40);
        b = *(u32*)(p + 0x44);
        *(volatile u32*)0xCC008000 = a;
        *(volatile u8*)0xCC008000 = 8;
        *(volatile u8*)0xCC008000 = 0x40;
        *(volatile u32*)0xCC008000 = b;
        *(volatile u8*)0xCC008000 = 0x10;
        *(volatile u16*)0xCC008000 = 1;
        *(volatile u16*)0xCC008000 = 0x1018;
        *(volatile u32*)0xCC008000 = a;
        *(volatile u32*)0xCC008000 = b;
    }
    *(volatile u8*)0xCC008000 = 8;
    u8 nbt = p[0x34];
    *(volatile u8*)0xCC008000 = 0xA0;
    *(volatile u32*)0xCC008000 = *(u32*)(g_j3dSys + 268) & 0x7fffffff;
    if (!nbt) {
        *(volatile u8*)0xCC008000 = 8;
        *(volatile u8*)0xCC008000 = 0xA1;
        *(volatile u32*)0xCC008000 = *(u32*)(g_j3dSys + 272) & 0x7fffffff;
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0xA2;
    *(volatile u32*)0xCC008000 = *(u32*)(g_j3dSys + 276) & 0x7fffffff;
    u16 count = *(u16*)(p + 0xa);
    void*** list = *(void****)(p + 0x3c);
    for (u16 i = 0; i < count; i++) {
        if (list[i]) fn_8019635C(list[i]);
    }
}

extern "C" void* fn_80197054(u32 flag) {
    struct ColorBlockBase {
        void* vtbl;
        ColorBlockBase() { vtbl = lbl_8029A150; }
        ~ColorBlockBase() { vtbl = lbl_8029A150; }
    };
    struct ColorBlockLightOff : ColorBlockBase {
        u8 pad[0x1c];
        ColorBlockLightOff() {
            vtbl = lbl_8029AF34;
            fn_801E0DB8((u8*)this + 4, (void*)&fn_8000F328, 0, 4, 2);
            fn_801E0DB8((u8*)this + 0xe, (void*)&fn_8000F274, 0, 2, 4);
            fn_80199010(this);
        }
        ~ColorBlockLightOff() { vtbl = lbl_8029AF34; }
    };
    struct ColorBlockLightOn : ColorBlockBase {
        u8 pad[0x48];
        ColorBlockLightOn() {
            vtbl = lbl_8029AAB8;
            fn_801E0DB8((u8*)this + 4, (void*)&fn_8000F328, 0, 4, 2);
            fn_801E0DB8((u8*)this + 0xc, (void*)&fn_8000F328, 0, 4, 2);
            fn_801E0DB8((u8*)this + 0x16, (void*)&fn_8000F274, 0, 2, 4);
            fn_8019912C((u8*)this);
        }
        ~ColorBlockLightOn() { vtbl = lbl_8029AAB8; }
    };
    struct ColorBlockAmbientOn : ColorBlockLightOff {
        u8 pad2[8];
        ColorBlockAmbientOn() {
            vtbl = lbl_8029AB90;
            fn_801E0DB8((u8*)this + 0x20, (void*)&fn_8000F328, 0, 4, 2);
            fn_80199078(this);
        }
        ~ColorBlockAmbientOn() { vtbl = lbl_8029AB90; }
    };

    void* result = 0;
    switch (flag) {
    case 0:
        result = new ColorBlockLightOff();
        break;
    case 0x40000000:
        result = new ColorBlockLightOn();
        break;
    case 0x80000000:
        result = new ColorBlockAmbientOn();
        break;
    }
    return result;
}

extern "C" void* fn_80197254(u32 flag) {
    struct TexGenBase {
        void* vtbl;
        TexGenBase() { vtbl = lbl_8029A0D4; }
        ~TexGenBase() { vtbl = lbl_8029A0D4; }
    };
    struct Base : TexGenBase {
        u8 pad[0x58];
        Base() {
            vtbl = lbl_8029AA18;
            fn_801E0DB8((u8*)this + 8, (void*)&fn_8000F25C, 0, 6, 8);
            fn_80199200(this);
        }
        ~Base() { vtbl = lbl_8029AA18; }
    };
    struct Derived4 : Base {
        NBTScaleInfo_80197254 nbt;
        Derived4() {
            vtbl = lbl_8029A9AC;
            nbt.hasScale = lbl_80202660.hasScale;
            nbt.x = lbl_80202660.x;
            nbt.y = lbl_80202660.y;
            nbt.z = lbl_80202660.z;
            fn_80199230(this);
        }
        ~Derived4() { vtbl = lbl_8029A9AC; }
    };
    struct DerivedBasic : Base {
        NBTScaleInfo_80197254 nbt;
        DerivedBasic() {
            vtbl = lbl_8029A91C;
            nbt.hasScale = lbl_80202660.hasScale;
            nbt.x = lbl_80202660.x;
            nbt.y = lbl_80202660.y;
            nbt.z = lbl_80202660.z;
            fn_80199250(this);
        }
        ~DerivedBasic() { vtbl = lbl_8029A91C; }
    };

    switch (flag) {
    case 0x08000000:
        return new Derived4();
    case 0:
    default:
        return new DerivedBasic();
    }
}

extern "C" void* fn_801973B8(int stageCount) {
    struct TevBlockBase {
        void* vtbl;
        TevBlockBase() { vtbl = lbl_8029AE58; }
        ~TevBlockBase() { vtbl = lbl_8029AE58; }
    };
    struct TevBlock1 : TevBlockBase {
        u8 pad[0x18];
        TevBlock1() {
            vtbl = lbl_8029A6E8;
            fn_801E0DB8((u8*)this + 0xa, (void*)&fn_8000EF28, 0, 4, 1);
            fn_801E0DB8((u8*)this + 0xe, (void*)&fn_8000F018, 0, 8, 1);
            fn_801E0DB8((u8*)this + 0x18, (void*)&fn_8000EF34, 0, 4, 1);
            fn_80199450((u8*)this);
        }
        ~TevBlock1() { vtbl = lbl_8029A6E8; }
    };
    struct TevBlock2 : TevBlockBase {
        u8 pad[0x68];
        TevBlock2() {
            vtbl = lbl_8029A5F0;
            fn_801E0DB8((u8*)this + 0xc, (void*)&fn_8000EF28, 0, 4, 2);
            fn_801E0DB8((u8*)this + 0x14, (void*)&fn_8000F258, 0, 8, 4);
            fn_801E0DB8((u8*)this + 0x35, (void*)&fn_8000F018, 0, 8, 2);
            fn_801E0DB8((u8*)this + 0x45, (void*)&fn_8000F328, 0, 4, 4);
            fn_801E0DB8((u8*)this + 0x59, (void*)&fn_8000EF1C, 0, 1, 4);
            fn_801E0DB8((u8*)this + 0x60, (void*)&fn_8000EF34, 0, 4, 2);
            fn_80199478(this);
        }
        ~TevBlock2() { vtbl = lbl_8029A5F0; }
    };
    struct TevBlock4 : TevBlockBase {
        u8 pad[0x90];
        TevBlock4() {
            vtbl = lbl_8029A4F8;
            fn_801E0DB8((u8*)this + 0x10, (void*)&fn_8000EF28, 0, 4, 4);
            fn_801E0DB8((u8*)this + 0x21, (void*)&fn_8000F018, 0, 8, 4);
            fn_801E0DB8((u8*)this + 0x42, (void*)&fn_8000F258, 0, 8, 4);
            fn_801E0DB8((u8*)this + 0x62, (void*)&fn_8000F328, 0, 4, 4);
            fn_801E0DB8((u8*)this + 0x7a, (void*)&fn_8000EF1C, 0, 1, 4);
            fn_801E0DB8((u8*)this + 0x80, (void*)&fn_8000EF34, 0, 4, 4);
            fn_80199598(this);
        }
        ~TevBlock4() { vtbl = lbl_8029A4F8; }
    };
    struct TevBlock16 : TevBlockBase {
        u8 pad[0x170];
        TevBlock16() {
            vtbl = lbl_8029A400;
            fn_801E0DB8((u8*)this + 0x18, (void*)&fn_8000EF28, 0, 4, 0x10);
            fn_801E0DB8((u8*)this + 0x59, (void*)&fn_8000F018, 0, 8, 0x10);
            fn_801E0DB8((u8*)this + 0xda, (void*)&fn_8000F258, 0, 8, 4);
            fn_801E0DB8((u8*)this + 0xfa, (void*)&fn_8000F328, 0, 4, 4);
            fn_801E0DB8((u8*)this + 0x12a, (void*)&fn_8000EF1C, 0, 1, 4);
            fn_801E0DB8((u8*)this + 0x130, (void*)&fn_8000EF34, 0, 4, 0x10);
            fn_80199710(this);
        }
        ~TevBlock16() { vtbl = lbl_8029A400; }
    };

    void* block = 0;
    if (stageCount <= 1) {
        block = new TevBlock1();
    } else if (stageCount == 2) {
        block = new TevBlock2();
    } else if (stageCount <= 4) {
        block = new TevBlock4();
    } else if (stageCount <= 16) {
        block = new TevBlock16();
    }
    return block;
}

#pragma pop
extern "C" void* fn_8019772C(int param_1) {
    struct IndBlockBase {
        void* vtbl;
        IndBlockBase() { vtbl = lbl_8029A078; }
        ~IndBlockBase() { vtbl = lbl_8029A078; }
    };
    struct IndBlockFull : IndBlockBase {
        u8 pad[0x78];
        IndBlockFull() {
            vtbl = lbl_8029AE0C;
            fn_801E0DB8((u8*)this + 5, (void*)&fn_8000EF10, 0, 4, 4);
            fn_801E0DB8((u8*)this + 0x18, (void*)&fn_8000EED8, (void*)&fn_8000EE4C, 0x1c, 3);
            fn_801E0DB8((u8*)this + 0x6c, (void*)&fn_8000EECC, (void*)&fn_8000EE0C, 4, 4);
            fn_80199984(this);
        }
        ~IndBlockFull() { vtbl = lbl_8029AE0C; }
    };
    struct IndBlockNull : IndBlockBase {
        IndBlockNull() { vtbl = lbl_8029A02C; }
        ~IndBlockNull() { vtbl = lbl_8029A02C; }
    };

    if (param_1 != 0) {
        return new IndBlockFull();
    }
    return new IndBlockNull();
}

extern "C" void* lbl_80299F88[];
extern "C" void* lbl_8029AD68[];
extern "C" void* lbl_8029ACD0[];
extern "C" void* lbl_8029AC34[];
extern "C" void* lbl_8029A2C0[];
extern "C" void* lbl_8029A35C[];
extern u8 lbl_80202634[];
extern const u16 lbl_80301D32;
extern const u16 lbl_80301D34;
extern u32 lbl_80301D24;
extern "C" void fn_80199990(u8*);
extern "C" void fn_801999B4(u8*);
extern "C" void* fn_80197814(u32 type, u32 flags) {
    struct PEBlockBase {
        void* vtbl;
        PEBlockBase() { vtbl = lbl_80299F88; }
        ~PEBlockBase() { vtbl = lbl_80299F88; }
    };
    struct PEBlockOpa : PEBlockBase {
        PEBlockOpa() { vtbl = lbl_8029AD68; }
        ~PEBlockOpa() { vtbl = lbl_8029AD68; }
    };
    struct PEBlockTexEdge : PEBlockBase {
        PEBlockTexEdge() { vtbl = lbl_8029ACD0; }
        ~PEBlockTexEdge() { vtbl = lbl_8029ACD0; }
    };
    struct PEBlockXlu : PEBlockBase {
        PEBlockXlu() { vtbl = lbl_8029AC34; }
        ~PEBlockXlu() { vtbl = lbl_8029AC34; }
    };
    struct PEBlockFull : PEBlockBase {
        u8 pad[0x3c];
        PEBlockFull() {
            vtbl = lbl_8029A2C0;
            fn_801A7D78((u8*)this + 4, lbl_80202634);
            *(u16*)((u8*)this + 0x30) = lbl_80301D32;
            ((u8*)this)[0x32] = 0;
            ((u8*)this)[0x33] = 0;
            *(u32*)((u8*)this + 0x34) = lbl_80301D24;
            *(u16*)((u8*)this + 0x38) = lbl_80301D34;
            fn_801999B4((u8*)this);
        }
        ~PEBlockFull() { vtbl = lbl_8029A2C0; }
    };
    struct PEBlockFogOff : PEBlockBase {
        u8 pad[0xc];
        PEBlockFogOff() {
            vtbl = lbl_8029A35C;
            *(u16*)((u8*)this + 4) = lbl_80301D32;
            ((u8*)this)[6] = 0;
            ((u8*)this)[7] = 0;
            *(u32*)((u8*)this + 8) = lbl_80301D24;
            *(u16*)((u8*)this + 0xc) = lbl_80301D34;
            fn_80199990((u8*)this);
        }
        ~PEBlockFogOff() { vtbl = lbl_8029A35C; }
    };

    void* result = 0;
    if (type == 0) {
        if (flags & 1) {
            return new PEBlockOpa();
        } else if (flags & 2) {
            return new PEBlockTexEdge();
        } else if (flags & 4) {
            return new PEBlockXlu();
        }
    }
    if (type == 0x10000000) {
        result = new PEBlockFull();
    } else if (type == 0x20000000) {
        result = new PEBlockFogOff();
    }
    return result;
}

extern "C" int fn_801979BC(int param_1) {
    int size = 0;
    switch (param_1) {
    case 0:
        size = 0x20;
        break;
    case 0x40000000:
        size = 0x4c;
        break;
    case (int)0x80000000:
        size = 0x28;
        break;
    }
    return size;
}

extern "C" int fn_80197A0C(int param_1) {
    int size = 0x6c;
    switch (param_1) {
    case 0:
        break;
    case 0x8000000:
        return 0x6c;
    }
    return size;
}

extern "C" int fn_80197A38(int param_1) {
    int size = 0;
    if (param_1 <= 1) {
        size = 0x1c;
    } else if (param_1 == 2) {
        size = 0x6c;
    } else if (param_1 <= 4) {
        size = 0x94;
    } else if (param_1 <= 0x10) {
        size = 0x174;
    }
    return size;
}

extern "C" u32 fn_80197A80(int param_1) {
    if (param_1 != 0) {
        return 0x7c;
    }
    return 4;
}

extern "C" u32 fn_80197A94(u32 param_1, u32 param_2) {
    u32 r5 = 0;
    if (param_1 == 0) {
        if (param_2 & 1) {
            r5 = 4;
        } else if (param_2 & 2) {
            r5 = 4;
        } else if (param_2 & 4) {
            r5 = 4;
        }
    } else if (param_1 == 0x10000000) {
        r5 = 0x40;
    } else if (param_1 == 0x20000000) {
        r5 = 0x10;
    }
    return r5;
}

extern "C" void fn_80197AFC(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x8) = 0;
    *(u32*)(p + 0x4) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 1;
    *(u16*)(p + 0x14) = 0xffff;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3c) = 0;
    *(u32*)(p + 0x48) = 0;
}

typedef u32 (*NaviVFunc)(void*);
struct NaviVObj {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual u32 vf3(void);
    virtual void vf4(void);
    virtual u32 vf5(void);
    virtual u32 vf6(void);
    virtual void vf7(void);
    virtual u32 vf8(void);
    virtual void vf9(void);
    virtual u32 vf10(void);
    virtual void vf11(void);
    virtual u32 vf12(void);
    virtual void vf13(void);
    virtual void vf14(void);
    virtual u32 vf15(void);
    virtual void vf16(void);
          virtual u32 vf17(void);
      virtual void vf18(void);
      virtual void vf19(void);
      virtual void vf20(void);
      virtual void vf21(void);
    };
extern "C" u32 fn_80197B4C(void* param_1) {
    u8* p = (u8*)param_1;
    u32 b;
    u32 a;
    u32 c;
    b = ((NaviVObj*)*(void**)(p + 0x28))->vf10();
    a = ((NaviVObj*)*(void**)(p + 0x24))->vf8();
    a += ((NaviVObj*)*(void**)(p + 0x2c))->vf15();
    a += ((NaviVObj*)*(void**)(p + 0x30))->vf3();
    c = ((NaviVObj*)*(void**)(p + 0x34))->vf6();
    return (a + (b + c + 0x1f)) & ~0x1f;
}

#pragma use_lmw_stmw off
extern "C" void fn_80197C08(MaterialBlock_80198330** mat) {
    extern int* __GDCurrentDL;
    u8* packet = *(u8**)(g_j3dSys + 0x3C);
    if (*(u32*)(packet + 0x10) & 1)
        return;
    *(u32*)(packet + 0x34) = *(u32*)&mat[8];
    void* list = *(void**)(*(u8**)(g_j3dSys + 0x3C) + 0x20);
    fn_80193CE0(list);
    ((VObj_801A1C80*)mat[11])->v1();
    ((VObj_801A1C80*)mat[12])->v2();
    ((VObj_801A1C80*)mat[13])->v1();
    fn_8018EFA8((u8)mat[10]->v16(), mat[9]->v20(), mat[11]->v38(), mat[12]->v8(), (u8)mat[9]->v28());
    ((VObj_801A1C80*)mat[10])->v5();
    ((VObj_801A1C80*)mat[9])->v0();
    u8 num = mat[9]->v20();
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 9;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = num;
    num = mat[10]->v16();
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = num;
    fn_80193D40(list);
}
#pragma use_lmw_stmw reset

extern "C" void fn_80193CE0(void*);
extern "C" void fn_80193D40(void*);
extern "C" void fn_8018EFA8(u32, u32, u32, u32, u32);
#pragma use_lmw_stmw off
extern "C" void fn_80197F08(MaterialBlock_80198330** mat) {
    extern int* __GDCurrentDL;
    void* list = mat[18];
    fn_80193CE0(list);
    ((VObj_801A1C80*)mat[11])->v1();
    ((VObj_801A1C80*)mat[12])->v2();
    ((VObj_801A1C80*)mat[13])->v1();
    fn_8018EFA8((u8)mat[10]->v16(), mat[9]->v20(), mat[11]->v38(), mat[12]->v8(), (u8)mat[9]->v28());
    ((VObj_801A1C80*)mat[10])->v5();
    ((VObj_801A1C80*)mat[9])->v0();
    u8 num = mat[9]->v20();
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 9;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = num;
    num = mat[10]->v16();
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = num;
    fn_80193D40(list);
}
#pragma use_lmw_stmw reset
extern "C" void fn_801981E4(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (!(*(volatile u32*)(g_j3dSys + 0x34) & 2)) {
        ((NaviVObj*)*(void**)((u8*)param_1 + 0x28))->vf21();
        fn_801A6238();
    }
}

extern "C" void fn_80198234(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (!(*(volatile u32*)(g_j3dSys + 0x34) & 2)) {
        fn_80193CB4(*(void**)((u8*)param_1 + 0x48));
        ((NaviVObj*)*(void**)((u8*)param_1 + 0x28))->vf21();
        fn_801A6238();
    }
}

extern "C" void fn_80198298(u8* param_1) {
    *(u32*)(*(u8**)(g_j3dSys + 0x3c) + 0x34) = *(u32*)(param_1 + 0x20);
    fn_80193D9C((u32*)*(u32*)(*(u8**)(g_j3dSys + 0x3c) + 0x20));
    ((NaviVObj*)*(void**)(param_1 + 0x2c))->vf8();
    ((NaviVObj*)*(void**)(param_1 + 0x24))->vf2();
    ((NaviVObj*)*(void**)(param_1 + 0x28))->vf6();
    fn_80193DFC((u32*)*(u32*)(*(u8**)(g_j3dSys + 0x3c) + 0x20));
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80194110(void*);
extern "C" void fn_80194174(void*);
extern "C" void fn_8018F120(u8, u32, u32);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80198330(MaterialBlock_80198330** mat, u32 flags) {
    extern int* __GDCurrentDL;
    u8* packet = *(u8**)(g_j3dSys + 0x3c);
    if (*(u32*)(*(u8**)(packet + 0x28) + 0x20)) {
        fn_80194110(packet);
        mat[11]->v4(flags);
        mat[12]->v3(flags);
        mat[13]->v5(flags);
        if (flags & 0x02000000) {
            fn_8018F120(mat[10]->v16(), mat[11]->v38(), mat[12]->v8());
            u8 num = mat[10]->v16();
            *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
            *(*(u8**)&__GDCurrentDL[2])++ = 0;
            *(*(u8**)&__GDCurrentDL[2])++ = 0;
            *(*(u8**)&__GDCurrentDL[2])++ = 0x10;
            *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
            *(*(u8**)&__GDCurrentDL[2])++ = 0;
            *(*(u8**)&__GDCurrentDL[2])++ = 0;
            *(*(u8**)&__GDCurrentDL[2])++ = 0;
            *(*(u8**)&__GDCurrentDL[2])++ = num;
        }
        mat[10]->v9(flags);
        mat[9]->v7(flags);
        fn_80194174(*(void**)(g_j3dSys + 0x3c));
    }
}
#pragma pop

extern "C" void fn_80198534(u8* param_1) {
    if (*(volatile u32*)(g_j3dSys + 0x34) & 0x40000000) {
        ((NaviVObj*)*(void**)(param_1 + 0x28))->vf3();
    } else {
        ((NaviVObj*)*(void**)(param_1 + 0x28))->vf1();
    }
    fn_80198620(param_1);
    fn_80198608(param_1);
}

extern "C" void fn_801985AC(u8* param_1) {
    u32* flags = (u32*)(g_j3dSys + 0x34);
    if (*flags & 0x40000000) {
        ((NaviVObj*)*(void**)(param_1 + 0x28))->vf4();
    } else {
        ((NaviVObj*)*(void**)(param_1 + 0x28))->vf2();
    }
}

extern "C" void fn_80198608(u8* param_1) {
    u8* p = *(u8**)(param_1 + 8);
    *(u32*)(p + 0x40) = *(u32*)(param_1 + 0x40);
    *(u32*)(p + 0x44) = *(u32*)(param_1 + 0x44);
}

extern "C" void fn_80198620(u8* p) {
    if (!(*(u32*)(g_j3dSys + 0x34) & 0x40000000)) {
        u8 m6, m5, m4, m3, m2, m1, m0, m7;
        m7 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(7))[2];
        m6 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(6))[2];
        m5 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(5))[2];
        m4 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(4))[2];
        m3 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(3))[2];
        m2 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(2))[2];
        m1 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(1))[2];
        m0 = (u8)((u8*)(*(VObj_801A1C80**)(p + 0x28))->v16(0))[2];
        *(u32*)(p + 0x40) = (m3 << 24) | ((m2 << 18) | (((m0 & 0xff) << 6) | (m1 << 12)));
        *(u32*)(p + 0x44) = (m7 << 18) | ((m6 << 12) | (m4 | (m5 << 6)));
    } else {
        u8 m6, m5, m4, m3, m2, m1, m0, m7;
        m7 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(7))[2];
        m6 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(6))[2];
        m5 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(5))[2];
        m4 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(4))[2];
        m3 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(3))[2];
        m2 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(2))[2];
        m1 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(1))[2];
        m0 = (u8)((u16*)(*(VObj_801A1C80**)(p + 0x28))->v16(0))[2];
        *(u32*)(p + 0x40) = (m3 << 24) | ((m2 << 18) | ((m0 << 6) | (m1 << 12)));
        *(u32*)(p + 0x44) = (m7 << 18) | ((m6 << 12) | (m4 | (m5 << 6)));
    }
}

extern "C" void fn_801988C0(u8* p) {
    u8* src;
    if ((~*(u32*)(p + 0x20) & 0x80000000) == 0) {
        *(u32*)(p + 0x20) &= 0x7fffffff;
        *(u32*)(p + 0x10) = *(u32*)(*(u8**)(p + 0x38) + 0x10);
        *(u32*)(p + 0x18) = *(u32*)(*(u8**)(p + 0x38) + 0x18);
        *(u32*)(p + 0x3c) = 0;
        src = *(u8**)(p + 0x38);
        (*(VObj_801988C0**)(p + 0x24))->v1(*(u32*)(src + 0x24));
        (*(VObj_801988C0**)(p + 0x28))->v0(*(u32*)(src + 0x28));
        (*(VObj_801988C0**)(p + 0x2c))->v0(*(u32*)(src + 0x2c));
        (*(VObj_801988C0**)(p + 0x30))->v0(*(u32*)(src + 0x30));
        (*(VObj_801988C0**)(p + 0x34))->v0(*(u32*)(src + 0x34));
    }
}

extern "C" void fn_801989A4(u8* param_1) {
    if ((*(u32*)(param_1 + 0x20) & 0xC0000000) != 0) {
        return;
    }
    *(u32*)(param_1 + 0x20) |= 0x80000000;
    *(u32*)(param_1 + 0x3C) = 0;
}

extern "C" void* fn_8015A90C(u32 size);
extern "C" int fn_80193B74(void* p, u32 v);
extern "C" int fn_801989C4(u8* param_1, u32 param_2) {
    u8* p;
    int r;
    if (*(u32*)(param_1 + 0x48) == 0) {
        p = (u8*)fn_8015A90C(0x10);
        if (p != 0) {
            *(u32*)(p + 0x0) = 0;
            *(u32*)(p + 0x4) = 0;
            *(u32*)(p + 0x8) = 0;
            *(u32*)(p + 0xc) = 0;
        }
        *(u8**)(param_1 + 0x48) = p;
        if (*(u32*)(param_1 + 0x48) == 0) {
            return 4;
        }
        r = fn_80193B74(*(u8**)(param_1 + 0x48), param_2);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

extern "C" int fn_80193BD4(void* p, u32 v);
extern "C" int fn_80198A58(u8* param_1, u32 param_2) {
    u8* p;
    int r;
    if (*(u32*)(param_1 + 0x48) == 0) {
        p = (u8*)fn_8015A90C(0x10);
        if (p != 0) {
            *(u32*)(p + 0x0) = 0;
            *(u32*)(p + 0x4) = 0;
            *(u32*)(p + 0x8) = 0;
            *(u32*)(p + 0xc) = 0;
        }
        *(u8**)(param_1 + 0x48) = p;
        if (*(u32*)(param_1 + 0x48) == 0) {
            return 4;
        }
        r = fn_80193BD4(*(u8**)(param_1 + 0x48), param_2);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

extern "C" void fn_80198AEC(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x8) = 0;
    *(u32*)(p + 0x4) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 1;
    *(u16*)(p + 0x14) = 0xffff;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3c) = 0;
    *(u32*)(p + 0x48) = 0;
}

extern "C" void fn_80198B3C(void) {
}

extern "C" void fn_80198B40(void) {
}

extern u8 g_j3dSys[];
extern "C" void fn_80193CB4(void* param_1);
extern "C" void fn_80198B44(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (*(volatile u32*)(g_j3dSys + 0x34) & 2) {
        return;
    }
}

extern "C" void fn_80198B60(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (!(*(volatile u32*)(g_j3dSys + 0x34) & 2)) {
        fn_80193CB4(*(void**)((u8*)param_1 + 0x48));
    }
}

extern "C" void fn_80198BA0(void) {
}

extern "C" void fn_80198BA4(void) {
}

extern "C" void fn_80198BA8(void* param_1) {
    u8* p = (u8*)param_1;
    *(u32*)(p + 0x8) = 0;
    *(u32*)(p + 0x4) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 1;
    *(u16*)(p + 0x14) = 0xffff;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3c) = 0;
    *(u32*)(p + 0x48) = 0;
}

extern "C" void fn_80198BF8(void) {
}

extern "C" void fn_80198BFC(void) {
}

extern "C" void fn_80198C00(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (*(volatile u32*)(g_j3dSys + 0x34) & 2) {
        return;
    }
}

extern "C" void fn_80198C1C(void* param_1) {
    *(u32*)(g_j3dSys + 0x54) = *(u32*)((u8*)param_1 + 0x10);
    if (!(*(volatile u32*)(g_j3dSys + 0x34) & 2)) {
        fn_80193CB4(*(void**)((u8*)param_1 + 0x48));
    }
}

extern "C" void fn_80198C5C(void) {}

extern "C" void fn_80198C60(void) {}

extern "C" void fn_80198C64(void) {}

extern "C" void fn_80198C68(void) {
}

extern "C" void fn_80198C6C(void) {
}

extern "C" void* fn_80198C70(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AF34;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A150;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029A150[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_80198CCC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A150;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80198D14(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AA18;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A0D4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029A0D4[];
extern "C" void* fn_80198D70(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A0D4;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029AE58[];
extern "C" void* fn_80198DB8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AE58;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8029A078[];
extern "C" void* fn_80198E00(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A078;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80299F88[];
extern "C" void* fn_80198E48(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299F88;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80198E90()
{
	return 0;
}

extern "C" int fn_80198E98()
{
	return 0;
}

extern "C" int fn_80198EA0()
{
	return 0;
}

extern "C" int fn_80198EA8()
{
	return 0;
}

extern "C" int fn_80198EB0()
{
	return 0;
}

extern "C" void fn_80198EB8()
{
}

extern "C" u32 fn_80198EBC(void) {
    return 2;
}

extern "C" void fn_80198EC4()
{
}

extern "C" int fn_80198EC8()
{
	return 0;
}

extern "C" void fn_80198ED0()
{
}

extern "C" void fn_80198ED4(void) {
}

extern "C" void fn_80198ED8(void) {
}

extern "C" void fn_80198EDC(void) {
}

extern "C" void fn_80198EE0(void) {
}

extern "C" void fn_80198EE4(void) {}

extern "C" void fn_80198EE8(void) {}

extern "C" void fn_80198EEC(void) {}

extern "C" void fn_80198EF0(void) {
    return;
}

extern "C" void fn_80198EF4(void) {
    return;
}

extern "C" void fn_80198EF8(void) {
    return;
}

extern "C" void fn_80198EFC(void) {}

extern "C" void fn_80198F00(void) {}

extern "C" void fn_80198F04(void) {}

extern "C" void fn_80198F08(void) {}

extern "C" void fn_80198F0C()
{
}

extern "C" void fn_80198F10()
{
}

extern "C" void fn_80198F14()
{
}

extern "C" int fn_80198F18()
{
	return 0;
}

extern "C" int fn_80198F20()
{
	return 0;
}

extern "C" void fn_80198F28(void) {}

extern "C" void fn_80198F2C(void) {}

extern "C" void fn_80198F30(void) {}

extern "C" void fn_80198F34(void) {}

extern "C" u32 fn_80198F38(void) {
    return 0x49424C4E;
}

extern void* lbl_8029A02C[];
extern "C" void* fn_80198F44(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A02C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A078;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80198FA0(void) {}

extern "C" void fn_80198FA4(void) {}

extern "C" void fn_80198FA8(void) {}

extern "C" void fn_80198FAC(void) {}

extern "C" void fn_80198FB0(void) {}

extern "C" void fn_80198FB4(void) {}

extern "C" void fn_80198FB8(void) {}

extern "C" void fn_80198FBC(void) {}

extern "C" int fn_80198FC0()
{
	return 0;
}

extern "C" void fn_80198FC8(void) {}

extern "C" void fn_80198FCC(void) {}

extern "C" void fn_80198FD0(void) {}

extern "C" void fn_80198FD4(void) {}

extern "C" void fn_80198FD8(void) {}

extern "C" void fn_80198FDC(void) {}

extern "C" void fn_80198FE0(void) {}

extern "C" void fn_80198FE4(void) {}

extern "C" void fn_80198FE8(void) {
}

extern "C" int fn_80198FEC()
{
	return 0;
}

extern "C" void fn_80198FF4(void)
{
}

extern "C" int fn_80198FF8()
{
	return 0;
}

extern "C" int fn_80199000()
{
	return 0;
}

extern "C" void fn_80199008(void)
{
}

extern "C" void fn_8019900C(void)
{
}

extern "C" void fn_80199010(void* param_1) {
    u8* p = (u8*)param_1;
    u32 a = lbl_80301CF8;
    u32 zero = 0;
    u32 tmp = a;
    u8* t = (u8*)&tmp;
    p[0xc] = zero;
    p[4] = t[0];
    p[5] = t[1];
    p[6] = t[2];
    p[7] = t[3];
    tmp = a;
    p[8] = t[0];
    p[9] = t[1];
    p[0xa] = t[2];
    p[0xb] = t[3];
    *(u32*)(p + 0x18) = zero;
    *(u32*)(p + 0x1c) = zero;
}

extern u32 lbl_80301CF8;
extern u32 lbl_80301CFC;
extern "C" void fn_80199078(void* param_1) {
    u8* p = (u8*)param_1;
    u32 a = lbl_80301CF8;
    u32 b = lbl_80301CFC;
    u32 tmp = a;
    u8* t = (u8*)&tmp;
    p[0xc] = 0;
    p[4] = t[0];
    p[5] = t[1];
    p[6] = t[2];
    p[7] = t[3];
    tmp = a;
    p[8] = t[0];
    p[9] = t[1];
    p[0xa] = t[2];
    p[0xb] = t[3];
    tmp = b;
    p[0x20] = t[0];
    p[0x21] = t[1];
    p[0x22] = t[2];
    p[0x23] = t[3];
    tmp = b;
    p[0x24] = t[0];
    p[0x25] = t[1];
    p[0x26] = t[2];
    p[0x27] = t[3];
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1c) = 0;
}

extern "C" void fn_8019912C(u8* self) {
    extern u32 lbl_80301CFC;
    NaviBytes4 ta;
    NaviBytes4 tb;
    u32 zero = 0;
    u32 b = lbl_80301CFC;
    u32 a = lbl_80301CF8;
    self[0x14] = 0;
    *(u32*)&ta = a;
    self[4] = ta.b[0];
    self[5] = ta.b[1];
    self[6] = ta.b[2];
    self[7] = ta.b[3];
    *(u32*)&ta = a;
    self[8] = ta.b[0];
    self[9] = ta.b[1];
    self[10] = ta.b[2];
    self[11] = ta.b[3];
    *(u32*)&tb = b;
    self[12] = tb.b[0];
    self[13] = tb.b[1];
    self[14] = tb.b[2];
    self[15] = tb.b[3];
    *(u32*)&tb = b;
    self[16] = tb.b[0];
    self[17] = tb.b[1];
    self[18] = tb.b[2];
    self[19] = tb.b[3];
    *(u32*)(self + 0x20) = zero;
    *(u32*)(self + 0x24) = zero;
    *(u32*)(self + 0x28) = zero;
    *(u32*)(self + 0x2c) = zero;
    *(u32*)(self + 0x30) = zero;
    *(u32*)(self + 0x34) = zero;
    *(u32*)(self + 0x38) = zero;
    *(u32*)(self + 0x3c) = zero;
    *(u32*)(self + 0x44) = zero;
    *(u32*)(self + 0x48) = zero;
}

extern "C" void fn_80199200(void* param_1) {
    s32* p = (s32*)param_1;
    p[1] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 0;
    p[22] = 0;
}

extern "C" void fn_80199230(void* param_1) {
    s32* p = (s32*)param_1;
    p[1] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[22] = 0;
}

extern "C" void fn_80199250(void* param_1) {
    s32* p = (s32*)param_1;
    p[1] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 0;
    p[22] = 0;
}

extern const GXColorS10 lbl_80301D0C;
extern const GXColor lbl_80301D18;

extern "C" void fn_80199280(void* param_1) {
    s32* p = (s32*)param_1;
    p[1] = 0;
}

#pragma use_lmw_stmw off
extern "C" void fn_8019928C(void* self) {
    struct Stage {
        u8 b0, b1, b2, b3;
        u8 b4, b5, b6, b7;
    };
    struct ColorS10 {
        u32 hi;
        u32 lo;
    };
    struct TevColor : public GXColor {
        TevColor& operator=(GXColor tmp) {
            r = tmp.r;
            g = tmp.g;
            b = tmp.b;
            a = tmp.a;
            return *this;
        }
    };
    struct TevBlockPatched {
        void* vtbl;
        u32 texNoOffset;
        u16 texNo[8];
        u8 unk18[0x20];
        Stage stages[8];
        u8 unk78[0x20];
        ColorS10 colors[4];
        TevColor kColors[4];
        u8 kColorSels[8];
        u8 stageNum;
        u8 padD1[3];
        u32 regOffset;
    };
    TevBlockPatched* p = (TevBlockPatched*)self;
    for (int i = 0; i < 8; i++) {
        p->texNo[i] = 0xFFFF;
    }
    for (int i = 0; i < 8; i++) {
        p->stages[i].b0 = 0xC0 + i * 2;
        p->stages[i].b4 = 0xC1 + i * 2;
    }
    for (int i = 0; i < 3; i++) {
        *(ColorS10*)((u8*)p + 0x98 + i * 8) = *(const ColorS10*)&lbl_80301D0C;
    }
    for (int i = 0; i < 4; i++) {
        p->kColors[i] = lbl_80301D18;
    }
    for (int i = 0; i < 8; i++) {
        p->kColorSels[i] = 0x0C;
    }
    p->stageNum = 1;
    p->texNoOffset = 0;
    p->regOffset = 0;
}
#pragma use_lmw_stmw reset
extern "C" void fn_80199450(u8* p) {
    *(u16*)(p + 0x8) = 0xffff;
    p[0xe] = 0xc0;
    p[0x12] = 0xc1;
    *(u32*)(p + 0x4) = 0;
}

extern "C" void fn_80199478(void* self) {
    struct Stage {
        u8 b0, b1, b2, b3;
        u8 b4, b5, b6, b7;
    };
    struct ColorS10 {
        u32 hi;
        u32 lo;
    };
    struct TevColor : public GXColor {
        TevColor& operator=(const GXColor& o) {
            GXColor tmp = o;
            r = tmp.r;
            g = tmp.g;
            b = tmp.b;
            a = tmp.a;
            return *this;
        }
    };
    struct TevBlock2 {
        void* vtbl;
        u32 texNoOffset;
        u16 texNo[2];
        u8 orders[8];
        ColorS10 colors[4];
        u8 stageNum;
        Stage stages[2];
        TevColor kColors[4];
        u8 kColorSels[2];
        u8 kAlphaSels[2];
        u8 swapTables[4];
        u8 pad5d[3];
        u8 indStages[8];
        u32 regOffset;
    };
    TevBlock2* p = (TevBlock2*)self;
    for (int i = 0; i < 2; i++) {
        p->texNo[i] = 0xFFFF;
    }
    p->stageNum = 1;
    for (int i = 0; i < 2; i++) {
        p->stages[i].b0 = 0xC0 + i * 2;
        p->stages[i].b4 = 0xC1 + i * 2;
    }
    for (int i = 0; i < 2; i++) {
        p->kColorSels[i] = 0x0C;
    }
    for (int i = 0; i < 2; i++) {
        p->kAlphaSels[i] = 0x1C;
    }
    for (int i = 0; i < 3; i++) {
        p->colors[i] = *(const ColorS10*)&lbl_80301D0C;
    }
    for (int i = 0; i < 4; i++) {
        p->kColors[i] = lbl_80301D18;
    }
    p->texNoOffset = 0;
    p->regOffset = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80199598(void* self) {
    struct Stage {
        u8 b0, b1, b2, b3;
        u8 b4, b5, b6, b7;
    };
    struct ColorS10 {
        u32 hi;
        u32 lo;
    };
    struct TevColor : public GXColor {
        TevColor& operator=(const GXColor& o) {
            GXColor tmp = o;
            r = tmp.r;
            g = tmp.g;
            b = tmp.b;
            a = tmp.a;
            return *this;
        }
    };
    struct TevBlock4 {
        void* vtbl;
        u32 texNoOffset;
        u16 texNo[4];
        u8 orders[16];
        u8 stageNum;
        Stage stages[4];
        u8 pad41;
        u8 colors[32];
        TevColor kColors[4];
        u8 kColorSels[4];
        u8 kAlphaSels[4];
        u8 swapTables[4];
        u8 pad7e[2];
        u8 indStages[16];
        u32 regOffset;
    };
    TevBlock4* p = (TevBlock4*)self;
    for (int i = 0; i < 4; i++) {
        p->texNo[i] = 0xFFFF;
    }
    p->stageNum = 1;
    for (int i = 0; i < 4; i++) {
        p->stages[i].b0 = 0xC0 + i * 2;
        p->stages[i].b4 = 0xC1 + i * 2;
    }
    for (int i = 0; i < 4; i++) {
        p->kColorSels[i] = 0x0C;
    }
    for (int i = 0; i < 4; i++) {
        p->kAlphaSels[i] = 0x1C;
    }
    for (int i = 0; i < 3; i++) {
        *(ColorS10*)(p->colors + i * 8) = *(const ColorS10*)&lbl_80301D0C;
    }
    for (int i = 0; i < 4; i++) {
        p->kColors[i] = lbl_80301D18;
    }
    p->texNoOffset = 0;
    p->regOffset = 0;
}

#pragma push
#pragma opt_lifetimes off
extern "C" void fn_80199710(void* self) {
    struct Stage {
        u8 b0, b1, b2, b3;
        u8 b4, b5, b6, b7;
    };
    struct ColorS10 {
        u32 hi;
        u32 lo;
    };
    struct TevColor : public GXColor {
        TevColor& operator=(const GXColor& o) {
            GXColor tmp = o;
            r = tmp.r;
            g = tmp.g;
            b = tmp.b;
            a = tmp.a;
            return *this;
        }
    };
    struct TevBlock16 {
        void* vtbl;
        u32 texNoOffset;
        u16 texNo[8];
        u8 orders[0x40];
        u8 stageNum;
        Stage stages[16];
        u8 padD9;
        u8 colors[32];
        TevColor kColors[4];
        u8 kColorSels[16];
        u8 kAlphaSels[16];
        u8 swapTables[4];
        u8 pad12E[2];
        u8 indStages[0x40];
        u32 regOffset;
    };
    TevBlock16* p = (TevBlock16*)self;
    for (int i = 0; i < 8; i++) {
        p->texNo[i] = 0xFFFF;
    }
    p->stageNum = 1;
    for (int i = 0; i < 3; i++) {
        *(ColorS10*)(p->colors + i * 8) = *(const ColorS10*)&lbl_80301D0C;
    }
    for (int i = 0; i < 4; i++) {
        p->kColors[i] = lbl_80301D18;
    }
    for (int i = 0; i < 16; i++) {
        p->kColorSels[i] = 0x0C;
    }
    for (int i = 0; i < 16; i++) {
        p->kAlphaSels[i] = 0x1C;
    }
    for (int i = 0; i < 16; i++) {
        p->stages[i].b0 = 0xC0 + i * 2;
        p->stages[i].b4 = 0xC1 + i * 2;
    }
    p->texNoOffset = 0;
    p->regOffset = 0;
}
#pragma pop
extern "C" void fn_80199984(void* param_1) {
    *(u8*)((char*)param_1 + 4) = 0;
}

extern "C" void fn_80199990(u8 *p)
{
	*(u16 *)(p + 0x4) = 0xffff;
	*(u16 *)(p + 0xc) = 0xffff;
	p[0xe] = 0xff;
	p[0xf] = 1;
}

extern "C" void fn_801999B4(u8 *p)
{
	*(u16 *)(p + 0x30) = 0xffff;
	*(u16 *)(p + 0x38) = 0xffff;
	p[0x3a] = 0xff;
	p[0x3b] = 1;
	*(u32 *)(p + 0x3c) = 0;
}

extern "C" int fn_801999E0(void)
{
	return 0x22;
}

extern "C" s32 fn_801999E8(void) {
    return 0x2f;
}

extern "C" s32 fn_801999F0(void) {
    return 0x26f;
}

extern "C" s32 fn_801999F8(void) {
    return 0x1a8;
}

extern "C" u32 fn_80199A00(void) {
    return 0xfe;
}

extern "C" u32 fn_80199A08(void) {
    return 0x1f2;
}

extern "C" u32 fn_80199A10(void) {
    return 0x230;
}

extern "C" int fn_80199A18(void)
{
	return 0x69;
}

extern "C" int fn_80199A20(void)
{
	return 0x14f;
}

extern "C" int fn_80199A28() {
    return 0x244;
}

extern "C" int fn_80199A30() {
    return 0x3e8;
}

extern "C" int fn_80199A38() {
    return 0x8c;
}

extern "C" int fn_80199A40() {
    return 0x1e;
}

extern "C" int fn_80199A48() {
    return 0x1e;
}

extern "C" int fn_80199A50() {
    return 0x1e;
}

extern "C" int fn_80199A58() {
    return 0x1e;
}

extern "C" s32 fn_80199A60(void) {
    return 0x55;
}

extern "C" void fn_8019ACF0(NaviVObj* p) {
    p->vf3();
    p->vf4();
}

extern "C" void GDOverflowed(void);
extern "C" void fn_8019AD3C(int param_1)
{
	extern int* __GDCurrentDL;
	extern int lbl_802FE708;

	u32 w;
	NaviGDSetCurrOffset(*(s32*)(param_1 + 0x18));
	u8* start = (u8*)__GDCurrentDL[2];

	if ((u32)(start + lbl_802FE708) > (u32)__GDCurrentDL[3]) {
		GDOverflowed();
	}
	*(*(u8**)&__GDCurrentDL[2])++ = 0x10;
	*(*(u8**)&__GDCurrentDL[2])++ = 0;
	*(*(u8**)&__GDCurrentDL[2])++ = 1;
	*(*(u8**)&__GDCurrentDL[2])++ = 0x10;
	*(*(u8**)&__GDCurrentDL[2])++ = 0xc;

	w = *(u32*)(param_1 + 4);
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;

	w = *(u32*)(param_1 + 8);
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;
	DCStoreRange(start, NaviGDGetCurrPointer() - start);
}

extern "C" void fn_8019B320(NaviVObj* p) {
    p->vf3();
    p->vf4();
}

extern "C" void fn_8019B36C(int param_1)
{
	extern int* __GDCurrentDL;
	extern int lbl_802FE708;

	u32 w;
	NaviGDSetCurrOffset(*(s32*)(param_1 + 0x44));
	u8* start = (u8*)__GDCurrentDL[2];

	if ((u32)(start + lbl_802FE708) > (u32)__GDCurrentDL[3]) {
		GDOverflowed();
	}
	*(*(u8**)&__GDCurrentDL[2])++ = 0x10;
	*(*(u8**)&__GDCurrentDL[2])++ = 0;
	*(*(u8**)&__GDCurrentDL[2])++ = 1;
	*(*(u8**)&__GDCurrentDL[2])++ = 0x10;
	*(*(u8**)&__GDCurrentDL[2])++ = 0xc;

	w = *(u32*)(param_1 + 4);
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;

	w = *(u32*)(param_1 + 8);
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;
	DCStoreRange(start, NaviGDGetCurrPointer() - start);
}

extern "C" void fn_8019B97C(NaviVObj* p, u32 flags) {
    if (flags & 1) {
        p->vf6();
    }
    if (flags & 2) {
        p->vf7();
    }
}

extern "C" void fn_8019B9E4(int param_1)
{
	extern int* lbl_802FFA80;
	extern int lbl_802FE708;
	extern void fn_801E012C(void);
	u32 w;

	if ((u32)(lbl_802FFA80[2] + lbl_802FE708) > (u32)lbl_802FFA80[3]) {
		fn_801E012C();
	}
	*(*(u8**)&lbl_802FFA80[2])++ = 0x10;
	*(*(u8**)&lbl_802FFA80[2])++ = 0;
	*(*(u8**)&lbl_802FFA80[2])++ = 1;
	*(*(u8**)&lbl_802FFA80[2])++ = 0x10;
	*(*(u8**)&lbl_802FFA80[2])++ = 0xc;

	w = *(u32*)(param_1 + 4);
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;

	w = *(u32*)(param_1 + 8);
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" void fn_8019BF64(NaviVObj* p, u32 flags) {
    if (flags & 1) {
        p->vf6();
    }
    if ((flags & 2) || ((flags >> 4) & 0xf)) {
        p->vf7();
    }
}

extern "C" void fn_8019BFD4(int param_1)
{
	extern int* lbl_802FFA80;
	extern int lbl_802FE708;
	extern void fn_801E012C(void);
	u32 w;

	if ((u32)(lbl_802FFA80[2] + lbl_802FE708) > (u32)lbl_802FFA80[3]) {
		fn_801E012C();
	}
	*(*(u8**)&lbl_802FFA80[2])++ = 0x10;
	*(*(u8**)&lbl_802FFA80[2])++ = 0;
	*(*(u8**)&lbl_802FFA80[2])++ = 1;
	*(*(u8**)&lbl_802FFA80[2])++ = 0x10;
	*(*(u8**)&lbl_802FFA80[2])++ = 0xc;

	w = *(u32*)(param_1 + 4);
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;

	w = *(u32*)(param_1 + 8);
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" void fn_8019C584(int param_1)
{
	extern int* lbl_802FFA80;
	extern void fn_801A598C(u32, u32);
	extern void fn_801A5454(u32, void*);
	*(int *)(param_1 + 0x58) = lbl_802FFA80[2] - lbl_802FFA80[0];

	int p = param_1;
	int q = param_1;
	unsigned int i = 0;
	do {
		if (*(u32 *)(p + 0x38) != 0 && *(unsigned char *)(q + 10) != 0x3c) {
			fn_801A598C(*(u32 *)(p + 0x38), i);
		}
		i++;
		p += 4;
		q += 6;
	} while (i < 4);

	if (*(u32 *)(param_1 + 4) != 0) {
		fn_801A5454(*(u32 *)(param_1 + 4), (void *)(param_1 + 8));
	}
}

extern "C" void fn_8019C62C(int param_1)
{
	extern int* lbl_802FFA80;
	extern void fn_801A598C(u32, u32);
	extern void fn_801A5454(u32, void*);
	*(int *)(param_1 + 0x58) = lbl_802FFA80[2] - lbl_802FFA80[0];

	int p = param_1;
	int q = param_1;
	unsigned int i = 0;
	do {
		if (*(u32 *)(p + 0x38) != 0 && *(unsigned char *)(q + 10) != 0x3c) {
			fn_801A598C(*(u32 *)(p + 0x38), i);
		}
		i++;
		p += 4;
		q += 6;
	} while (i < 8);

	if (*(u32 *)(param_1 + 4) != 0) {
		fn_801A5454(*(u32 *)(param_1 + 4), (void *)(param_1 + 8));
	}
}

extern "C" void fn_8019C6D4(int param_1)
{
	extern int* lbl_802FFA80;
	extern void fn_801A598C(u32, u32);
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 0x58);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];

	int p = param_1;
	unsigned int i = 0;
	do {
		if (*(u32 *)(p + 0x38) != 0) {
			fn_801A598C(*(u32 *)(p + 0x38), i);
		}
		i++;
		p += 4;
	} while (i < 8);

	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019C764(int param_1)
{
	extern int* lbl_802FFA80;
	extern void fn_801A598C(u32, u32);
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 0x58);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];

	int p = param_1;
	int q = param_1;
	unsigned int i = 0;
	do {
		if (*(u32 *)(p + 0x38) != 0 && *(unsigned char *)(q + 10) != 0x3c) {
			fn_801A598C(*(u32 *)(p + 0x38), i);
		}
		i++;
		p += 4;
		q += 6;
	} while (i < 4);

	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019C810(int param_1)
{
	extern int* lbl_802FFA80;
	extern void fn_801A598C(u32, u32);
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 0x58);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];

	int p = param_1;
	int q = param_1;
	unsigned int i = 0;
	do {
		if (*(u32 *)(p + 0x38) != 0 && *(unsigned char *)(q + 10) != 0x3c) {
			fn_801A598C(*(u32 *)(p + 0x38), i);
		}
		i++;
		p += 4;
		q += 6;
	} while (i < 8);

	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019C8BC(NaviVObj* p, u32 flags) {
    if ((flags >> 8) & 0xf) {
        p->vf8();
        if (flags & 0x1000) {
            p->vf9();
        }
    }
}

extern "C" void fn_801A598C(u32, u32);
extern "C" void fn_8019C924(int param_1) {
    u8* p = (u8*)param_1;
    u32 i = 0;
    do {
        if (*(u32*)(p + 0x38) != 0) {
            fn_801A598C(*(u32*)(p + 0x38), i);
        }
        i++;
        p += 4;
    } while (i < 8);
}

extern "C" void fn_801A5454(u32, void*);
extern "C" void fn_8019C97C(int param_1) {
    u8* p = (u8*)param_1;
    if (*(u32*)(p + 4) != 0) {
        fn_801A5454(*(u32*)(p + 4), p + 8);
    }
}

extern "C" void fn_8019C9B0(int param_1)
{
	extern int* __GDCurrentDL;
	u32 w;

	*(int*)(param_1 + 4) = __GDCurrentDL[2] - __GDCurrentDL[0];
	if ((u32)(__GDCurrentDL[2] + 0x69) > (u32)__GDCurrentDL[3]) {
		GDOverflowed();
	}
	if (*(u16*)(param_1 + 8) != 0xffff) {
		fn_801A605C(0, (void*)(param_1 + 8));
	}
	fn_80191090(0, *(u8*)(param_1 + 0xa), *(u8*)(param_1 + 0xb), *(u8*)(param_1 + 0xc), 0xff, 0xff, 0xff);
	u16* e = lbl_802EE5D4[*(u8*)(param_1 + 0xb) & 7];
	fn_8019019C(*(u8*)(param_1 + 0xa), e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);

	w = *(u32*)(param_1 + 0xe);
	*(*(u8**)&__GDCurrentDL[2])++ = 0x61;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;

	w = *(u32*)(param_1 + 0x12);
	*(*(u8**)&__GDCurrentDL[2])++ = 0x61;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;

	w = *(u32*)(param_1 + 0x18) | 0x10000000;
	*(*(u8**)&__GDCurrentDL[2])++ = 0x61;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
	*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
	*(*(u8**)&__GDCurrentDL[2])++ = w;
}

extern "C" void fn_8019DB60(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];
	
	int ptr = param_1;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			fn_801A605C((int)i, (void *)(ptr + 8));
		}
		i++;
		ptr += 2;
	} while (i < 8);
	
	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019DBF4(int param_1) {
    extern int* lbl_802FFA80;
    int pair[2];
    int single;
    int* p;
    int* base;
    u32 i;

    lbl_802FFA80[2] = lbl_802FFA80[0] + *(int*)(param_1 + 0xd4);
    base = (int*)lbl_802FFA80[2];
    p = (int*)param_1;
    for (i = 0; i < 3; i++) {
        pair[0] = *(int*)((char*)p + 0x98);
        pair[1] = *(int*)((char*)p + 0x9c);
        fn_80191388(i + 1, pair);
        p = (int*)((char*)p + 8);
    }
    p = (int*)param_1;
    for (i = 0; i < 4; i++) {
        single = *(int*)((char*)p + 0xb8);
        fn_80191220(i, &single);
        p = (int*)((char*)p + 4);
    }
    fn_801BC250((int)base, lbl_802FFA80[2] - (int)base);
}

#pragma use_lmw_stmw off
extern "C" void fn_8019DCC4(u8* p)
{
    NaviGDSetCurrOffset(*(s32*)(p + 4));
    u8* start = NaviGDGetCurrPointer();
    u32 stageNum = p[0xd0];
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(p + 8 + i * 2) != 0xffff) {
            fn_801A605C(i, p + 8 + i * 2);
        }
    }
    for (u32 i = 0; i < stageNum; i += 2) {
        NaviLoadTevOrder(i, *(NaviTevStage16*)(p + i * 4), *(NaviTevStage16*)(p + (i + 1) * 4));
        NaviLoadTexCoordScale(((NaviTevStage16*)(p + i * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage16*)(p + i * 4))->order.texMap & 7]);
        NaviLoadTexCoordScale(((NaviTevStage16*)(p + (i + 1) * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage16*)(p + (i + 1) * 4))->order.texMap & 7]);
    }
    DCStoreRange(start, NaviGDGetCurrPointer() - start);
}
#pragma use_lmw_stmw reset
extern "C" void fn_8019DE38(NaviVObj* p) {
    p->vf9();
    p->vf10();
}

extern "C" void fn_8019DE84(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	unsigned short check = *(unsigned short *)(param_1 + 8);
	int saved = lbl_802FFA80[2];
	
	if (check != 0xffff) {
		fn_801A605C(0, (void *)(param_1 + 8));
	}
	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_801A605C(int, void*);
extern "C" void fn_801BC250(int, int);
extern "C" void fn_8019DEF0(void)
{
	return;
}

extern "C" void fn_8019DEF4(int param_1)
{
	extern int* lbl_802FFA80;
	lbl_802FFA80[2] = lbl_802FFA80[0] + *(int *)(param_1 + 4);
	int saved = lbl_802FFA80[2];
	if (*(unsigned short *)(param_1 + 8) != 0xffff) {
		fn_801A605C(0, (void *)(param_1 + 8));
	}
	fn_80191090(0, *(u8*)(param_1 + 0xa), *(u8*)(param_1 + 0xb), *(u8*)(param_1 + 0xc), 0xff, 0xff, 0xff);
	u16* e = lbl_802EE5D4[*(u8*)(param_1 + 0xb) & 7];
	fn_8019019C(*(u8*)(param_1 + 0xa), e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
	fn_801BC250(saved, lbl_802FFA80[2] - saved);
}

extern "C" void fn_8019DFD8(void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14();
    };
    ((Obj*)p)->v9();
}

extern "C" void fn_8019E004(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];
	
	int ptr = param_1;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			fn_801A605C((int)i, (void *)(ptr + 8));
		}
		i++;
		ptr += 2;
	} while (i < 2);
	
	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019E098(int param_1) {
    extern int* lbl_802FFA80;
    int* base;
    int* p;
    int pair[2];
    int single;
    u32 i;

    lbl_802FFA80[2] = lbl_802FFA80[0] + *(int*)(param_1 + 0x68);
    base = (int*)lbl_802FFA80[2];
    p = (int*)param_1;
    for (i = 0; i < 3; i++) {
        int a = *(int*)((char*)p + 0x14);
        int b = *(int*)((char*)p + 0x18);
        pair[0] = a;
        pair[1] = b;
        fn_80191388(i + 1, pair);
        p = (int*)((char*)p + 8);
    }
    p = (int*)param_1;
    for (i = 0; i < 4; i++) {
        single = *(int*)((char*)p + 0x45);
        fn_80191220(i, &single);
        p = (int*)((char*)p + 4);
    }
    fn_801BC250((int)base, lbl_802FFA80[2] - (int)base);
}

extern "C" void fn_8019E168(u8* p)
{
    extern int* __GDCurrentDL;
    __GDCurrentDL[2] = __GDCurrentDL[0] + *(int*)(p + 4);
    int saved = __GDCurrentDL[2];
    for (u32 i = 0; i < 2; i++) {
        if (*(u16*)(p + 8 + i * 2) != 0xffff) {
            fn_801A605C(i, p + 8 + i * 2);
        }
    }
    fn_80191090(0, p[0xc], p[0xd], p[0xe], p[0x10], p[0x11], p[0x12]);
    u16* e = lbl_802EE5D4[p[0xd] & 7];
    fn_8019019C(p[0xc], e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    e = lbl_802EE5D4[p[0x11] & 7];
    fn_8019019C(p[0x10] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    DCStoreRange((void*)saved, __GDCurrentDL[2] - saved);
}

extern "C" void fn_8019E2C4(NaviVObj* p) {
    p->vf9();
    p->vf10();
}

extern "C" void fn_8019E310(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];
	
	int ptr = param_1;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			fn_801A605C((int)i, (void *)(ptr + 8));
		}
		i++;
		ptr += 2;
	} while (i < 4);
	
	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019E3A4(int param_1) {
    extern int* lbl_802FFA80;
    struct Pair { int a, b; };
    int* base;
    int* p;
    u32 i;
    Pair pair;
    int single;

    lbl_802FFA80[2] = lbl_802FFA80[0] + *(int*)(param_1 + 0x90);
    base = (int*)lbl_802FFA80[2];
    p = (int*)param_1;
    i = 0;
    for (; i < 3; i++) {
        pair = *(Pair*)((char*)p + 0x42);
        fn_80191388(i + 1, &pair);
        p = (int*)((char*)p + 8);
    }
    p = (int*)param_1;
    i = 0;
    for (; i < 4; i++) {
        single = *(int*)((char*)p + 0x62);
        fn_80191220(i, &single);
        p = (int*)((char*)p + 4);
    }
    fn_801BC250((int)base, lbl_802FFA80[2] - (int)base);
}

#pragma use_lmw_stmw off
extern "C" void fn_8019E474(u8* p)
{
    NaviGDSetCurrOffset(*(s32*)(p + 4));
    u8* start = NaviGDGetCurrPointer();
    u32 stageNum = p[0x20];
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(p + 8 + i * 2) != 0xffff) {
            fn_801A605C(i, p + 8 + i * 2);
        }
    }
    for (u32 i = 0; i < stageNum; i += 2) {
        NaviLoadTevOrder(i, *(NaviTevStage8*)(p + i * 4), *(NaviTevStage8*)(p + (i + 1) * 4));
        NaviLoadTexCoordScale(((NaviTevStage8*)(p + i * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage8*)(p + i * 4))->order.texMap & 7]);
        NaviLoadTexCoordScale(((NaviTevStage8*)(p + (i + 1) * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage8*)(p + (i + 1) * 4))->order.texMap & 7]);
    }
    DCStoreRange(start, NaviGDGetCurrPointer() - start);
}
#pragma use_lmw_stmw reset
extern "C" void fn_8019E5E8(NaviVObj* p) {
    p->vf9();
    p->vf10();
}

extern "C" void fn_8019E634(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];
	
	int ptr = param_1;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			fn_801A605C((int)i, (void *)(ptr + 8));
		}
		i++;
		ptr += 2;
	} while (i < 8);
	
	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019E6C8(int param_1) {
    extern int* lbl_802FFA80;
    struct Pair { int a, b; };
    int* base;
    int* p;
    u32 i;
    Pair pair;
    int single;

    lbl_802FFA80[2] = lbl_802FFA80[0] + *(int*)(param_1 + 0x170);
    base = (int*)lbl_802FFA80[2];
    p = (int*)param_1;
    for (i = 0; i < 3; i++) {
        pair = *(Pair*)((char*)p + 0xda);
        fn_80191388(i + 1, &pair);
        p = (int*)((char*)p + 8);
    }
    p = (int*)param_1;
    for (i = 0; i < 4; i++) {
        single = *(int*)((char*)p + 0xfa);
        fn_80191220(i, &single);
        p = (int*)((char*)p + 4);
    }
    fn_801BC250((int)base, lbl_802FFA80[2] - (int)base);
}

#pragma use_lmw_stmw off
extern "C" void fn_8019E798(u8* p)
{
    NaviGDSetCurrOffset(*(s32*)(p + 4));
    u8* start = NaviGDGetCurrPointer();
    u32 stageNum = p[0x58];
    for (u32 i = 0; i < 8; i++) {
        if (*(u16*)(p + 8 + i * 2) != 0xffff) {
            fn_801A605C(i, p + 8 + i * 2);
        }
    }
    for (u32 i = 0; i < stageNum; i += 2) {
        NaviLoadTevOrder(i, *(NaviTevStage16*)(p + i * 4), *(NaviTevStage16*)(p + (i + 1) * 4));
        NaviLoadTexCoordScale(((NaviTevStage16*)(p + i * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage16*)(p + i * 4))->order.texMap & 7]);
        NaviLoadTexCoordScale(((NaviTevStage16*)(p + (i + 1) * 4))->order.texCoord & 7,
                              *(NaviTexCoordScale*)lbl_802EE5D4[((NaviTevStage16*)(p + (i + 1) * 4))->order.texMap & 7]);
    }
    DCStoreRange(start, NaviGDGetCurrPointer() - start);
}
#pragma use_lmw_stmw reset

extern "C" void fn_8019E90C(NaviVObj* p) {
    p->vf9();
    p->vf10();
}

extern "C" void fn_8019EA14(int param_1) {
    u8* p = (u8*)param_1;
    u32 i = 0;
    do {
        if (*(u16*)(p + 8) != 0xffff) {
            fn_801A605C(i, p + 8);
        }
        i++;
        p += 2;
    } while (i < 8);
}

extern "C" void fn_8019EA70(u8* p) {
    extern int* __GDCurrentDL;
    u8 n = p[0xd0];
    for (u32 i = 0; i < n; i++) {
        u32 w = *(u32*)(p + i * 8 + 0x38);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;

        w = *(u32*)(p + i * 8 + 0x3c);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;
    }
}

extern "C" void fn_8019EB78(int param_1) {
    extern int* lbl_802FFA80;
    u32 i;
    u32 n = *(u8*)(param_1 + 0xd0);
    for (i = 0; i < n; i++) {
        u32 w = *(u32*)(param_1 + 0x78) | ((u8)(i + 0x10) << 24);
        u8* out;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = 0x61;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 24;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 16;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 8;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w;
        param_1 += 4;
    }
}

extern "C" void fn_8019EC20(int param_1) {
    struct NaviPair8 {
        u32 a;
        u32 b;
    };
    NaviPair8 pair;
    u32 i;
    u8* p;
    u32 val;
    u32 b;
    u32 a;

    p = (u8*)param_1;
    for (i = 0; i < 3; i++) {
        a = *(u32*)(p + 0x98);
        b = *(u32*)(p + 0x9c);
        pair.a = a;
        pair.b = b;
        fn_80191388(i + 1, &pair);
        p += 8;
    }
    i = 0;
    p = (u8*)param_1;
    for (; i < 4; i++) {
        val = *(u32*)(p + 0xb8);
        fn_80191220(i, &val);
        p += 4;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_8019ECB8(int param_1) {
    u8* p = (u8*)param_1;
    u32 count = *(u8*)(param_1 + 0xd0);
    u32 i;
    for (i = 0; i < count; i += 2) {
        u16* e = lbl_802EE5D4[p[0x19] & 7];
        fn_8019019C(p[0x18] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        u8* q = (u8*)(param_1 + (i + 1) * 4);
        e = lbl_802EE5D4[q[0x19] & 7];
        fn_8019019C(q[0x18] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        p += 8;
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_8019EDAC(int param_1)
{
	if (*(unsigned short *)(param_1 + 8) != 0xffff) {
		fn_801A605C(0, (void *)(param_1 + 8));
	}
}

extern "C" void fn_8019EDE0(void) {
}

extern "C" void fn_8019EDE4(int param_1)
{
	extern int* lbl_802FFA80;
	u32 w;

	w = *(u32*)(param_1 + 0xe);
	*(*(u8**)&lbl_802FFA80[2])++ = 0x61;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;

	w = *(u32*)(param_1 + 0x12);
	*(*(u8**)&lbl_802FFA80[2])++ = 0x61;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
	*(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
	*(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" void fn_8019EED4(int param_1) {
    extern int* lbl_802FFA80;
    u32 w = *(u32*)(param_1 + 0x18) | 0x10000000;
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" u16 lbl_802EE5D4[][4];
extern "C" void fn_8019EF54(int param_1) {
    u16* e = lbl_802EE5D4[*(u8*)(param_1 + 0xb) & 7];
    fn_8019019C(*(u8*)(param_1 + 0xa), e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
}

extern "C" void fn_8019EFBC(int param_1) {
    u8* p = (u8*)param_1;
    u32 i = 0;
    for (i = 0; i < 2; i++) {
        if (*(u16*)(p + 8) != 0xffff) {
            fn_801A605C(i, p + 8);
        }
        p += 2;
    }
}

extern "C" void fn_8019F018(int param_1) {
    struct NaviPair8 {
        u32 a;
        u32 b;
    };
    NaviPair8 pair;
    u32 i;
    u8* p;
    u32 val;
    u32 b;
    u32 a;

    p = (u8*)param_1;
    for (i = 0; i < 3; i++) {
        a = *(u32*)(p + 0x14);
        b = *(u32*)(p + 0x18);
        pair.a = a;
        pair.b = b;
        fn_80191388(i + 1, &pair);
        p += 8;
    }
    i = 0;
    p = (u8*)param_1;
    for (; i < 4; i++) {
        val = *(u32*)(p + 0x45);
        fn_80191220(i, &val);
        p += 4;
    }
}

extern "C" void fn_8019F0B0(u8* p) {
    extern int* __GDCurrentDL;
    u8 n = p[0x34];
    for (u32 i = 0; i < n; i++) {
        u32 w = *(u32*)(p + i * 8 + 0x35);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;

        w = *(u32*)(p + i * 8 + 0x39);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;
    }
}

extern "C" void fn_8019F1B8(int param_1) {
    extern int* lbl_802FFA80;
    u8 n = *(u8*)(param_1 + 0x34);
    u32 i;
    u8* p = (u8*)param_1;
    for (i = 0; i < n; i++) {
        u32 w = *(u32*)(p + 0x60) | ((i + 0x10) << 24);
        u8* out;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = 0x61;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 24;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 16;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 8;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w;
        p += 4;
    }
}

extern "C" void fn_8019F260(int param_1) {
    u16* e = lbl_802EE5D4[*(u8*)(param_1 + 0xd) & 7];
    fn_8019019C(*(u8*)(param_1 + 0xc), e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    e = lbl_802EE5D4[*(u8*)(param_1 + 0x11) & 7];
    fn_8019019C(*(u8*)(param_1 + 0x10) & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
}

extern "C" void fn_8019F324(int param_1) {
    u8* p = (u8*)param_1;
    u32 i = 0;
    do {
        if (*(u16*)(p + 8) != 0xffff) {
            fn_801A605C(i, p + 8);
        }
        i++;
        p += 2;
    } while (i < 4);
}

extern "C" void fn_8019F380(int param_1) {
    struct Pair { u32 a, b; };
    u32 i;
    u8* p;
    u32 word;
    for (i = 0, p = (u8*)param_1; i < 3; i++, p += 8) {
        Pair pair = *(Pair*)(p + 0x42);
        fn_80191388(i + 1, (u32*)&pair);
    }
    for (i = 0, p = (u8*)param_1; i < 4; i++, p += 4) {
        word = *(u32*)(p + 0x62);
        fn_80191220(i, &word);
    }
}

extern "C" void fn_8019F418(int param_1)
{
	extern int* __GDCurrentDL;
	u32 w;

	u32 count = *(u8*)(param_1 + 0x20);
	for (u32 i = 0; i < count; i++) {
		w = *(u32*)(param_1 + 0x21);
		*(*(u8**)&__GDCurrentDL[2])++ = 0x61;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
		*(*(u8**)&__GDCurrentDL[2])++ = w;

		w = *(u32*)(param_1 + 0x25);
		*(*(u8**)&__GDCurrentDL[2])++ = 0x61;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
		*(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
		*(*(u8**)&__GDCurrentDL[2])++ = w;
		param_1 += 8;
	}
}

extern "C" void fn_8019F520(int param_1) {
    extern int* lbl_802FFA80;
    u8 n = *(u8*)(param_1 + 0x20);
    u32 i;
    u8* p = (u8*)param_1;
    for (i = 0; i < n; i++) {
        u32 w = *(u32*)(p + 0x80);
        w |= (i + 0x10) << 24;
        u8* out;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = 0x61;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 24;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 16;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 8;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w;
        p += 4;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_8019F5C8(int param_1) {
    u8* p = (u8*)param_1;
    u32 count = *(u8*)(param_1 + 0x20);
    u32 i;
    for (i = 0; i < count; i += 2) {
        u16* e = lbl_802EE5D4[p[0x11] & 7];
        fn_8019019C(p[0x10] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        u8* q = (u8*)(param_1 + (i + 1) * 4);
        e = lbl_802EE5D4[q[0x11] & 7];
        fn_8019019C(q[0x10] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        p += 8;
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_8019F6BC(int param_1) {
    u8* p = (u8*)param_1;
    u32 i = 0;
    do {
        if (*(u16*)(p + 8) != 0xffff) {
            fn_801A605C(i, p + 8);
        }
        i++;
        p += 2;
    } while (i < 8);
}

extern "C" void fn_8019F718(int param_1) {
    u32 pair[2];
    u32 word;
    u32 i = 0;
    u8* p = (u8*)param_1;
    do {
        u32 a = *(u32*)(p + 0xda);
        u32 b = *(u32*)(p + 0xde);
        pair[0] = a;
        pair[1] = b;
        fn_80191388(i + 1, pair);
        i++;
        p += 8;
    } while (i < 3);
    i = 0;
    p = (u8*)param_1;
    do {
        word = *(u32*)(p + 0xfa);
        fn_80191220(i, &word);
        i++;
        p += 4;
    } while (i < 4);
}

extern "C" void fn_8019F7B0(u8* p) {
    extern int* __GDCurrentDL;
    u8 n = p[0x58];
    for (u32 i = 0; i < n; i++) {
        u32 w = *(u32*)(p + i * 8 + 0x59);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;

        w = *(u32*)(p + i * 8 + 0x5d);
        *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
        *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
        *(*(u8**)&__GDCurrentDL[2])++ = w;
    }
}

extern "C" void fn_8019F8B8(int param_1) {
    extern int* lbl_802FFA80;
    u32 i = 0;
    u8 n = *(u8*)(param_1 + 0x58);
    u8* p = (u8*)param_1;
    for (i = 0; i < n; i++) {
        u32 w = *(u32*)(p + 0x130) | ((i + 0x10) << 24);
        u8* out;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = 0x61;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 24;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 16;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w >> 8;
        out = (u8*)lbl_802FFA80[2];
        lbl_802FFA80[2] = (int)(out + 1);
        *out = w;
        p += 4;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_8019F960(int param_1) {
    u8* p = (u8*)param_1;
    u32 count = *(u8*)(param_1 + 0x58);
    u32 i;
    for (i = 0; i < count; i += 2) {
        u16* e = lbl_802EE5D4[p[0x19] & 7];
        fn_8019019C(p[0x18] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        u8* q = (u8*)(param_1 + (i + 1) * 4);
        e = lbl_802EE5D4[q[0x19] & 7];
        fn_8019019C(q[0x18] & 7, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
        p += 8;
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_801A6214(int, void*);
#pragma use_lmw_stmw off
extern "C" void fn_8019FA54(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];

	int ptr = param_1;
	int off = 0;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			lbl_802FFA80[2] = *(int *)(param_1 + 4) + off + lbl_802FFA80[0];
			fn_801A6214((int)i, (void *)(ptr + 8));
			off += 0x14;
			if (*(u8*)(*(u8**)(*(u8**)(g_j3dSys + 0x58) + 4) + *(unsigned short *)(ptr + 8) * 0x20 + 8) == 1) {
				off += 0x23;
			}
		}
		i++;
		ptr += 2;
	} while (i < 8);

	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019FB30(int param_1)
{
	extern int* lbl_802FFA80;
	int base = lbl_802FFA80[0];
	int sum = base + *(int *)(param_1 + 4);
	lbl_802FFA80[2] = sum;
	int saved = lbl_802FFA80[2];

	int ptr = param_1;
	int off = 0;
	unsigned int i = 0;
	do {
		unsigned short check = *(unsigned short *)(ptr + 8);
		if (check != 0xffff) {
			lbl_802FFA80[2] = *(int *)(param_1 + 4) + off + lbl_802FFA80[0];
			fn_801A6214((int)i, (void *)(ptr + 8));
			off += 0x14;
			if (*(u8*)(*(u8**)(*(u8**)(g_j3dSys + 0x58) + 4) + *(unsigned short *)(ptr + 8) * 0x20 + 8) == 1) {
				off += 0x23;
			}
		}
		i++;
		ptr += 2;
	} while (i < 8);

	int final = lbl_802FFA80[2];
	fn_801BC250(saved, final - saved);
}

extern "C" void fn_8019FC0C(void* param_1, s32 param_2) {
    extern u32* lbl_802FFA80;
    u32 start;
    u32 cur;
    s32 i = 0;
    u16 val;
    lbl_802FFA80[2] = lbl_802FFA80[0] + param_2;
    start = lbl_802FFA80[2];
    cur = *(volatile u32*)&lbl_802FFA80[2];
    while (true) {
        if (!fn_801A602C(cur)) {
            break;
        }
        val = fn_801A6050(cur);
        fn_801A605C(i, &val);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" void fn_8019FCA8(void* self)
{
    u8* p = (u8*)self;
    u8 count = p[4];
    for (u32 i = 0; i < count; ++i) {
        fn_80190AB8(i + 1, p + 0x18 + i * 0x1c, (s8)p[0x30 + i * 0x1c]);
    }
    for (u32 i = 0; i < count; i += 2) {
        fn_80190D98(i, p[0x6c + 4*i], p[0x6d + 4*i], p[0x70 + 4*i], p[0x71 + 4*i]);
    }
    {
        u32 coord = p[5];
        u16* e = lbl_802EE5D4[p[6] & 7];
        fn_8019019C(coord, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    }
    {
        u32 coord = p[9];
        u16* e = lbl_802EE5D4[p[10] & 7];
        fn_8019019C(coord, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    }
    {
        u32 coord = p[13];
        u16* e = lbl_802EE5D4[p[14] & 7];
        fn_8019019C(coord, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    }
    {
        u32 coord = p[17];
        u16* e = lbl_802EE5D4[p[18] & 7];
        fn_8019019C(coord, e[0], e[2] == 1, 0, e[1], e[3] == 1, 0);
    }
    fn_80190E90(count, p[5], p[6], p[9], p[10], p[0xd], p[0xe], p[0x11], p[0x12]);
}

extern "C" void fn_8019FEAC(void* self, u32 flags) {
    if (flags & 0x8000000) {
        u8* p = (u8*)self;
        int count = p[4];
        int stageNum = count;
        s8 bias = p[0x30];
        fn_80190AB8(1, p + 0x18, bias);
        fn_80190D98(0, p[0x6c], p[0x6d], p[0x70], p[0x71]);
        const NaviTevOrder* order = (NaviTevOrder*)(p + 5);
        u32 coord = order->texCoord;
        const NaviTexCoordScale& e = *(NaviTexCoordScale*)lbl_802EE5D4[order->texMap & 7];
        fn_8019019C(coord, e.scaleS, e.biasS == 1, 0, e.scaleT, e.biasT == 1, 0);
        fn_80190E90(stageNum, p[5], p[6], p[9], p[10], p[0xd], p[0xe], p[0x11], p[0x12]);
    }
}

extern "C" void fn_8019FF8C(void) {
    extern int* __GDCurrentDL;
    if ((u8*)__GDCurrentDL[2] + 30 > (u8*)__GDCurrentDL[3]) {
        GDOverflowed();
    }
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xf3;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xff;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xe3;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x41;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x31;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x17;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x43;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x00;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;
}

extern "C" void fn_801A0254(void) {
    extern int* __GDCurrentDL;
    if ((u8*)__GDCurrentDL[2] + 30 > (u8*)__GDCurrentDL[3]) {
        GDOverflowed();
    }
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xf3;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x1e;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xff;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x80;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xff;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xe3;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x41;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x31;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x17;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x43;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
}

extern "C" void fn_801A0528(void) {
    extern int* __GDCurrentDL;
    if ((u8*)__GDCurrentDL[2] + 30 > (u8*)__GDCurrentDL[3]) {
        GDOverflowed();
    }
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xf3;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xff;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xe3;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x41;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x34;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xa1;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x7;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;

    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x43;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x40;
}

extern "C" void fn_801A0C94(NaviJ3DPEBlockFogOff* self) {
    NaviGDOverflowCheck(0xf);
    self->blend.load(self->dither);
    self->zMode.load();
}

extern "C" void fn_801A146C(u8* param_1) {
    extern u32* lbl_802FFA80;
    u32 start;
    u32 local;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 0x3c);
    if ((lbl_802FFA80[2] + 0x37) > lbl_802FFA80[3]) {
        fn_801E012C();
    }
    start = lbl_802FFA80[2];
    local = *(u32*)(param_1 + 0x18);
    fn_801915BC(param_1[4], &local, *(f32*)(param_1 + 0x8), *(f32*)(param_1 + 0xc), *(f32*)(param_1 + 0x10), *(f32*)(param_1 + 0x14));
    fn_80191924(param_1[5], *(u16*)(param_1 + 6), param_1 + 0x1c);
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" void fn_801A151C(u8* param_1) {
    extern u32* lbl_802FFA80;
    u32 local;
    if ((lbl_802FFA80[2] + 0x37) > lbl_802FFA80[3]) {
        fn_801E012C();
    }
    local = *(u32*)(param_1 + 0x18);
    fn_801915BC(param_1[4], &local, *(f32*)(param_1 + 0x8), *(f32*)(param_1 + 0xc), *(f32*)(param_1 + 0x10), *(f32*)(param_1 + 0x14));
    fn_80191924(param_1[5], *(u16*)(param_1 + 6), param_1 + 0x1c);
}

extern u8 lbl_802F0B08[][3];
extern "C" void fn_801A1594(u8* p) {
    extern int* __GDCurrentDL;
    if ((u8*)__GDCurrentDL[2] + 15 > (u8*)__GDCurrentDL[3])
        GDOverflowed();
    int mode = p[0x34], src = p[0x35], dst = p[0x36], op = p[0x37];
    u8 dither = p[0x3b];
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xff;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xe7;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = (0x41000000u | ((op << 12) | (((mode == 3) << 11) | ((src << 8) | ((dst << 5) | ((dither << 2) | (((mode == 2) << 1) | (u32)(mode == 1 || mode == 3)))))))) >> 24;
    *(*(u8**)&__GDCurrentDL[2])++ = (0x41000000u | ((op << 12) | (((mode == 3) << 11) | ((src << 8) | ((dst << 5) | ((dither << 2) | (((mode == 2) << 1) | (u32)(mode == 1 || mode == 3)))))))) >> 16;
    *(*(u8**)&__GDCurrentDL[2])++ = (0x41000000u | ((op << 12) | (((mode == 3) << 11) | ((src << 8) | ((dst << 5) | ((dither << 2) | (((mode == 2) << 1) | (u32)(mode == 1 || mode == 3)))))))) >> 8;
    *(*(u8**)&__GDCurrentDL[2])++ = (0x41000000u | ((op << 12) | (((mode == 3) << 11) | ((src << 8) | ((dst << 5) | ((dither << 2) | (((mode == 2) << 1) | (u32)(mode == 1 || mode == 3))))))));
    u32 idx = *(u16*)(p + 0x38);
    u8 enable = lbl_802F0B08[idx][0], update = lbl_802F0B08[idx][2];
    int func = lbl_802F0B08[idx][1];
    u32 value = 0x40000000 | (((update & 255) << 4) | (enable | (func << 1)));
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = value >> 24;
    *(*(u8**)&__GDCurrentDL[2])++ = value >> 16;
    *(*(u8**)&__GDCurrentDL[2])++ = value >> 8;
    *(*(u8**)&__GDCurrentDL[2])++ = value >> 0;
}

extern "C" void fn_801A188C(NaviVObj* p, u32 flags) {
    if (flags & 0x10000000) {
        p->vf4();
    }
    if (flags & 0x20000000) {
        p->vf5();
    }
}

extern "C" void fn_801A18F4(u8* p, VObj_801A18F4* o) {
    u32 i;
    u8* d;
    p[0xc] = o->v18();
    d = p;
    for (i = 0; i < 2; i++) {
        u8* b = o->v12(i);
        d[4] = b[0];
        d[5] = b[1];
        d[6] = b[2];
        d[7] = b[3];
        d += 4;
    }
    i = 0;
    d = p;
    do {
        *(u16*)(d + 0xe) = *o->v21(i);
        i++;
        d += 2;
    } while (i < 4);
}

extern "C" void fn_801A19D8(u8* p, VObj_801A18F4* o) {
    u32 i;
    u8* d;
    p[0xc] = o->v18();
    d = p;
    for (i = 0; i < 2; i++) {
        u8* b = o->v12(i);
        d[4] = b[0];
        d[5] = b[1];
        d[6] = b[2];
        d[7] = b[3];
        d += 4;
    }
    i = 0;
    d = p;
    do {
        *(u16*)(d + 0xe) = *o->v21(i);
        i++;
        d += 2;
    } while (i < 4);
    i = 0;
    d = p;
    do {
        if (o->v15(i)) {
            u8* b = o->v15(i);
            d[0x20] = b[0];
            d[0x21] = b[1];
            d[0x22] = b[2];
            d[0x23] = b[3];
        }
        i++;
        d += 4;
    } while (i < 2);
}

extern "C" void fn_801A1B2C(u8* p, void* o_raw) {
    struct VObj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11();
        virtual u8* v12(u32);
        virtual void v13(); virtual void v14();
        virtual u8* v15(u32);
        virtual void v16(); virtual void v17();
        virtual u8 v18();
        virtual void v19(); virtual void v20();
        virtual u16* v21(u32);
    };
    VObj* o = (VObj*)o_raw;
    u32 i;
    u8* d;
    p[0x14] = o->v18();
    d = p;
    for (i = 0; i < 2; i++) {
        u8* b = o->v12(i);
        d[4] = b[0];
        d[5] = b[1];
        d[6] = b[2];
        d[7] = b[3];
        d += 4;
    }
    i = 0;
    d = p;
    do {
        *(u16*)(d + 0x16) = *o->v21(i);
        i++;
        d += 2;
    } while (i < 4);
    i = 0;
    d = p;
    do {
        if (o->v15(i)) {
            u8* b = o->v15(i);
            d[0xc] = b[0];
            d[0xd] = b[1];
            d[0xe] = b[2];
            d[0xf] = b[3];
        }
        i++;
        d += 4;
    } while (i < 2);
}

extern "C" void fn_801A1C80(u8* p, VObj_801A1C80* o) {
    u32 i;
    u8* d;
    *(u32*)(p + 4) = o->v14();
    d = p;
    for (i = 0; i < 8; i++) {
        *(u32*)(d + 8) = *o->v16(i);
        d += 6;
    }
    i = 0;
    d = p;
    do {
        if (o->v18(i) && *(void**)(d + 0x38)) {
            memcpy(*(void**)(d + 0x38), o->v18(i), 0x94);
            DCStoreRange(*(void**)(d + 0x38), 0x94);
        }
        i++;
        d += 4;
    } while (i < 8);
}

extern "C" void fn_801A1D8C(u8* p, VObj_801A1C80* o) {
    u32 i;
    u8* d;
    *(u32*)(p + 4) = o->v14();
    d = p;
    for (i = 0; i < 4; i++) {
        *(u32*)(d + 8) = *o->v16(i);
        d += 6;
    }
    i = 0;
    d = p;
    do {
        if (o->v18(i) && *(void**)(d + 0x38)) {
            memcpy(*(void**)(d + 0x38), o->v18(i), 0x94);
            DCStoreRange(*(void**)(d + 0x38), 0x94);
        }
        i++;
        d += 4;
    } while (i < 4);
    TexGenBlock::fn_801A7E24(p + 0x5c, o->v21());
}

extern "C" void fn_801A1EB8(u8* p, VObj_801A1C80* o) {
    u32 i;
    u8* d;
    *(u32*)(p + 4) = o->v14();
    d = p;
    for (i = 0; i < 8; i++) {
        *(u32*)(d + 8) = *o->v16(i);
        d += 6;
    }
    i = 0;
    d = p;
    do {
        if (o->v18(i) && *(void**)(d + 0x38)) {
            memcpy(*(void**)(d + 0x38), o->v18(i), 0x94);
            DCStoreRange(*(void**)(d + 0x38), 0x94);
        }
        i++;
        d += 4;
    } while (i < 8);
    TexGenBlock::fn_801A7E24(p + 0x5c, o->v21());
}

extern "C" void fn_801A1FE4(u8* p, VObj_801A219C* o) {
    u32 i;
    u8* d;
    p[0xd0] = o->v36();
    d = p;
    for (i = 0; i < 8; i++, d += 2) {
        *(s16*)(d + 8) = o->v18(i);
    }
    i = 0;
    d = p;
    do {
        s16* c = o->v24(i);
        for (int j = 0; j < 4; j++)
            ((s16*)(d + 0x98))[j] = c[j];
        i++;
        d += 8;
    } while (i < 4);
    i = 0;
    d = p;
    do {
        u8* c = o->v27(i);
        for (int j = 0; j < 4; j++)
            d[0xb8 + j] = c[j];
        i++;
        d += 4;
    } while (i < 4);
    d = p;
    u8* ind = p;
    for (u32 i = 0; i < 8; i++, d += 8, ind += 4) {
        u8* stage = o->v39(i);
        u8* dst = d + 0x38;
        dst[1] = stage[1];
        dst[2] = stage[2];
        dst[3] = stage[3];
        dst[5] = stage[5];
        dst[6] = stage[6];
        dst[7] = stage[7];
        *(u32*)(ind + 0x78) = *o->v47(i);
    }
}

extern "C" void fn_801A219C(u8* p, VObj_801A219C* o) {
    u8* b;
    *(s16*)(p + 0x8) = o->v18(0);
    *(u32*)(p + 0xa) = *o->v21(0);
    b = o->v39(0);
    p[0xf] = b[1];
    p[0x10] = b[2];
    p[0x11] = b[3];
    p[0x13] = b[5];
    p[0x14] = b[6];
    p[0x15] = b[7];
    *(u32*)(p + 0x18) = *o->v47(0);
}

extern "C" void fn_801A2274(u8* p, VObj_801A219C* o) {
    p[0x34] = o->v36();
    *(s16*)(p + 8) = o->v18(0);
    *(s16*)(p + 10) = o->v18(1);
    {
        u8* stage = o->v39(0);
        u8* dst = p + 0x35;
        dst[1] = stage[1];
        dst[2] = stage[2];
        dst[3] = stage[3];
        dst[5] = stage[5];
        dst[6] = stage[6];
        dst[7] = stage[7];
    }
    {
        u8* stage = o->v39(1);
        u8* dst = p + 0x3d;
        dst[1] = stage[1];
        dst[2] = stage[2];
        dst[3] = stage[3];
        dst[5] = stage[5];
        dst[6] = stage[6];
        dst[7] = stage[7];
    }
    *(u32*)(p + 0x60) = *o->v47(0);
    *(u32*)(p + 0x64) = *o->v47(1);
    *(u32*)(p + 0xc) = *o->v21(0);
    *(u32*)(p + 0x10) = *o->v21(1);
    p[0x55] = o->v30(0);
    p[0x56] = o->v30(1);
    p[0x57] = o->v33(0);
    p[0x58] = o->v33(1);
    u8* ind;
    u32 k = 0;
    ind = p;
    do {
        s16* c = o->v24(k);
        for (int j = 0; j < 4; j++)
            ((s16*)(ind + 0x14))[j] = c[j];
        k++;
        ind += 8;
    } while (k < 4);
    u32 m = 0;
    ind = p;
    do {
        u8* c = o->v27(m);
        for (int j = 0; j < 4; j++)
            ind[0x45 + j] = c[j];
        m++;
        ind += 4;
    } while (m < 4);
    for (u32 k = 0; k < 4; k++)
        p[0x59 + k] = *o->v44(k);
}

extern "C" void fn_801A29FC(u8* p, VObj_801A219C* o) {
    u32 i;
    u8* d;
    p[0x58] = o->v36();
    d = p;
    for (i = 0; i < 8; i++, d += 2) {
        *(s16*)(d + 8) = o->v18(i);
    }
    i = 0;
    d = p;
    do {
        *(u32*)(d + 0x18) = *o->v21(i);
        i++;
        d += 4;
    } while (i < 16);
    d = p;
    u8* ind = p;
    u32 jStage;
    for (jStage = 0; jStage < 16; jStage++, d += 8, ind += 4) {
        u8* stage = o->v39(jStage);
        u8* dst = d + 0x59;
        dst[1] = stage[1];
        dst[2] = stage[2];
        dst[3] = stage[3];
        dst[5] = stage[5];
        dst[6] = stage[6];
        dst[7] = stage[7];
        *(u32*)(ind + 0x130) = *o->v47(jStage);
    }
    u32 k = 0;
    ind = p;
    do {
        s16* c = o->v24(k);
        for (int j = 0; j < 4; j++)
            ((s16*)(ind + 0xda))[j] = c[j];
        k++;
        ind += 8;
    } while (k < 4);
    u32 m = 0;
    ind = p;
    do {
        u8* c = o->v27(m);
        for (int j = 0; j < 4; j++)
            ind[0xfa + j] = c[j];
        m++;
        ind += 4;
    } while (m < 4);
    for (u32 k = 0; k < 16; k++)
        p[0x10a + k] = o->v30(k);
    for (u32 k = 0; k < 16; k++)
        p[0x11a + k] = o->v33(k);
    for (u32 k = 0; k < 4; k++)
        p[0x12a + k] = *o->v44(k);
}

extern "C" void fn_801A2C70(u8* p, VObj_801A2C70* o) {
    u32 i;
    u8* d;
    p[4] = o->v6();
    d = p;
    for (i = 0; i < 4; i++) {
        *(u32*)(d + 5) = *o->v9(i);
        d += 4;
    }
    i = 0;
    d = p;
    do {
        fn_801A7D54((s32)(d + 0x18), o->v12(i));
        i++;
        d += 0x1c;
    } while (i < 3);
    i = 0;
    d = p;
    do {
        *(u32*)(d + 0x6c) = *o->v15(i);
        i++;
        d += 4;
    } while (i < 4);
}

extern "C" void fn_801A2D78(u8* p, VObj_801A2D78* o) {
    u8* q;
    switch (o->v7()) {
    case 0x5045464c:
    case 0x50454647:
        q = o->v13();
        *(u16*)(p + 4) = *(u16*)q;
        p[6] = q[2];
        p[7] = q[3];
        *(u32*)(p + 8) = *o->v16();
        *(u16*)(p + 0xc) = *o->v20();
        p[0xe] = o->v26();
        break;
    }
}

extern "C" void fn_801A2E60(u8* p, VObj_801A2D78* o) {
    u8* q;
    if (o->v10()) {
        fn_801A7D78(p + 4, o->v10());
    }
    switch (o->v7()) {
    case 0x5045464c:
    case 0x50454647:
        q = o->v13();
        *(u16*)(p + 0x30) = *(u16*)q;
        p[0x32] = q[2];
        p[0x33] = q[3];
        *(u32*)(p + 0x34) = *o->v16();
        *(u16*)(p + 0x38) = *o->v20();
        p[0x3a] = o->v26();
        break;
    }
}

extern "C" void fn_801C5D74(f32 src[][4], f32 dst[][4]);
extern "C" void fn_801A59C8(void*, f32 (*)[4]);
extern "C" void fn_801C5DA8(void*, void*, void*);
extern "C" void fn_801A2F84(u8* self, f32 (*mtx)[4]) {
    f32 tmp[3][4];
    for (int i = 0; i < 8; i++) {
        u8* texMtx = *(u8**)(self + 0x38 + i * 4);
        if (texMtx != NULL) {
            u32 mode = texMtx[1] & 0x3f;
            *(u16*)(self + 0xc + i * 6) = *(u8*)(self + 0xa + i * 6);
            switch (mode) {
            case 1:
            case 6:
            case 7:
                if (!(*(u32*)(g_j3dSys + 0x34) & 8)) {
                    fn_801C5DA8(g_j3dSys, mtx, tmp);
                } else {
                    fn_801C5D74((f32 (*)[4])g_j3dSys, tmp);
                }
                tmp[2][3] = tmp[1][3] = tmp[0][3] = 0.0f;
                fn_801A59C8(*(u8**)(self + 0x38 + i * 4), tmp);
                break;
            case 2:
            case 8:
                if (!(*(u32*)(g_j3dSys + 0x34) & 4)) {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), mtx);
                } else {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                }
                break;
            case 3:
            case 9:
                if (!(*(u32*)(g_j3dSys + 0x34) & 4)) {
                    fn_801C5DA8(g_j3dSys, mtx, tmp);
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), tmp);
                } else {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), (f32 (*)[4])g_j3dSys);
                }
                break;
            case 5:
            case 10:
            case 11:
                if (!(*(u32*)(g_j3dSys + 0x34) & 8)) {
                    fn_801C5D74(mtx, tmp);
                    tmp[2][3] = tmp[1][3] = tmp[0][3] = 0.0f;
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), tmp);
                } else {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                }
                break;
            default:
                fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            }
        }
    }
}

extern "C" void fn_801C5D74(f32 (*)[4], f32 (*)[4]);
extern "C" void fn_801A59C8(void* p, f32 (*mtx)[4]);
extern "C" void fn_801A313C(u8* self, f32 (*mtx)[4]) {
    for (int i = 0; i < 8; i++) {
        u8* texMtx = *(u8**)(self + 0x38 + i * 4);
        if (texMtx != NULL) {
            u32 mode = texMtx[1] & 0x3f;
            *(u16*)(self + 0xc + i * 6) = *(u8*)(self + 0xa + i * 6);
            switch (mode) {
            case 1:
            case 6:
            case 7:
                fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 2:
            case 8:
                if (!(*(u32*)(g_j3dSys + 0x34) & 4)) {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), mtx);
                } else {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                }
                break;
            case 3:
            case 9:
                fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 5:
            case 10:
            case 11:
                if (!(*(u32*)(g_j3dSys + 0x34) & 8)) {
                    f32 tmp[3][4];
                    fn_801C5D74(mtx, tmp);
                    tmp[2][3] = tmp[1][3] = tmp[0][3] = 0.0f;
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), tmp);
                } else {
                    fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                }
                break;
            default:
                fn_801A59C8(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            }
        }
    }
}

extern "C" void fn_801A3284(u8* self) {
    for (int i = 0; i < 8; i++) {
        u8* texMtx = *(u8**)(self + 0x38 + i * 4);
        if (texMtx != NULL) {
            u32 mode = texMtx[1] & 0x3f;
            *(u16*)(self + 0xc + i * 6) = *(u8*)(self + 0xa + i * 6);
            switch (mode) {
            case 1:
            case 6:
            case 7:
                *(u16*)(self + 0xc + i * 6) = 30;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 2:
            case 8: {
                f32 mtx[3][4];
                fn_801C5E74((f32(*)[4])g_j3dSys, mtx);
                *(u16*)(self + 0xc + i * 6) = 0;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), mtx);
                break;
            }
            case 3:
            case 9:
                *(u16*)(self + 0xc + i * 6) = 0;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 5:
            case 10:
            case 11: {
                f32 mtx[3][4];
                fn_801C5E74((f32(*)[4])g_j3dSys, mtx);
                mtx[0][3] = 0.0f;
                mtx[1][3] = 0.0f;
                mtx[2][3] = 0.0f;
                *(u16*)(self + 0xc + i * 6) = 30;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), mtx);
                break;
            }
            default:
                *(u16*)(self + 0xc + i * 6) = 60;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            }
        }
    }
}

extern "C" f32 lbl_80202504[3][4];
extern "C" void fn_801A5CD4(void* p, f32 (*mtx)[4]);
extern "C" void fn_801A33C4(u8* self) {
    for (int i = 0; i < 8; i++) {
        u8* texMtx = *(u8**)(self + 0x38 + i * 4);
        if (texMtx != NULL) {
            u32 mode = texMtx[1] & 0x3f;
            *(u16*)(self + 0xc + i * 6) = *(u8*)(self + 0xa + i * 6);
            switch (mode) {
            case 1:
            case 6:
            case 7:
                *(u16*)(self + 0xc + i * 6) = 30;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 2:
            case 8:
                *(u16*)(self + 0xc + i * 6) = 0;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 3:
            case 9:
                *(u16*)(self + 0xc + i * 6) = 0;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            case 5:
            case 10:
            case 11:
                *(u16*)(self + 0xc + i * 6) = 30;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            default:
                *(u16*)(self + 0xc + i * 6) = 60;
                fn_801A5CD4(*(u8**)(self + 0x38 + i * 4), lbl_80202504);
                break;
            }
        }
    }
}

extern "C" void fn_801A34DC(void) {
}

extern "C" void fn_801A34E0(void) {
}

extern "C" void fn_801A34E4(void) {
}

extern "C" void fn_801A34E8(void) {
}

extern "C" void fn_801A34EC(void) {
}

extern "C" u32 fn_801A34F0(void) {
    return 0x5045464c;
}

extern "C" void fn_801A34FC(void* param_1, void* src) {
    fn_801A7D78((u8*)param_1 + 4, src);
}

extern "C" void fn_801A3520(void* param_1, void* src) {
    fn_801A7D78((u8*)param_1 + 4, src);
}

extern "C" int fn_801A3544(int p) { return p + 4; }

extern "C" void fn_801A354C(u8* param_1, struct NaviSrc4* param_2) {
    struct NaviSrc4* dst = (struct NaviSrc4*)(param_1 + 0x30);
    u16 a = *(volatile u16*)&param_2->a;
    u8 b = *(volatile u8*)&param_2->b;
    dst->a = a;
    u8 c = *(volatile u8*)&param_2->c;
    dst->b = b;
    dst->c = c;
}

extern "C" void fn_801A3568(u8* param_1, struct NaviSrc4* param_2) {
    struct NaviSrc4* dst = (struct NaviSrc4*)(param_1 + 0x30);
    u16 a = *(volatile u16*)&param_2->a;
    u8 b = *(volatile u8*)&param_2->b;
    dst->a = a;
    u8 c = *(volatile u8*)&param_2->c;
    dst->b = b;
    dst->c = c;
}

extern "C" void* fn_801A3584(void* param_1) {
    return (u8*)param_1 + 0x30;
}

extern "C" void fn_801A358C(void* param_1, u32* param_2) {
    *(u32*)((u8*)param_1 + 0x34) = *param_2;
}

extern "C" void fn_801A3598(void* param_1, u32* param_2) {
    *(u32*)((u8*)param_1 + 0x34) = *param_2;
}

extern "C" void* fn_801A35A4(void* param_1) {
    return (u8*)param_1 + 0x34;
}

extern "C" void fn_801A35AC(void* param_1, u16* param_2) {
    *(u16*)((u8*)param_1 + 0x38) = *param_2;
}

extern "C" void fn_801A35B8(void* param_1, u16* param_2) {
    *(u16*)((u8*)param_1 + 0x38) = *param_2;
}

extern "C" void* fn_801A35C4(void* param_1) {
    return (u8*)param_1 + 0x38;
}

extern "C" void fn_801A35CC(void* param_1, u8 param_2) {
    *(u8*)((u8*)param_1 + 0x3a) = param_2;
}

extern "C" void fn_801A35D4(void* param_1, u8* param_2) {
    *(u8*)((u8*)param_1 + 0x3a) = *param_2;
}

extern "C" u8 fn_801A35E0(void* param_1) {
    return *(u8*)((u8*)param_1 + 0x3a);
}

extern "C" void fn_801A35E8(u8* param_1, u8 param_2) {
    param_1[0x3b] = param_2;
}

extern "C" void fn_801A35F0(u8* param_1, u8* param_2) {
    param_1[0x3b] = *param_2;
}

extern "C" u8 fn_801A35FC(int param_1) {
    return *(u8*)(param_1 + 0x3b);
}

extern "C" u32 fn_801A3604(void* param_1) {
    return *(u32*)((u8*)param_1 + 0x3c);
}

extern "C" void fn_801A360C(int param_1, u32 param_2) {
    *(u32*)(param_1 + 0x3c) = param_2;
}

extern void* lbl_8029A2C0[];
extern "C" void* fn_801A3614(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A2C0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A3670(int* param_1, u32 param_2) {
    if (param_2 & 0x20000000) {
        void (*pfVar1)(int*) = ((void (**)(int*))(*(void**)param_1))[7];
        pfVar1(param_1);
    }
}

extern "C" u32 fn_801A36A4(void) {
    return 0x50454647;
}

extern u32* lbl_802FFA80;
extern "C" u8 fn_801A602C(u32 p);
extern "C" u16 fn_801A6050(u32 p);
extern "C" void fn_801A36B0(int param_1, u8* param_2) {
    u16 h = *(volatile u16*)param_2;
    u8 t = *(volatile u8*)(param_2 + 2);
    *(u16*)(param_1 + 4) = h;
    u8 b = *(volatile u8*)(param_2 + 3);
    *(u8*)(param_1 + 6) = t;
    *(u8*)(param_1 + 7) = b;
}

extern "C" void fn_801A36CC(int param_1, u8* param_2) {
    u16 h = *(volatile u16*)param_2;
    u8 t = *(volatile u8*)(param_2 + 2);
    *(u16*)(param_1 + 4) = h;
    u8 b = *(volatile u8*)(param_2 + 3);
    *(u8*)(param_1 + 6) = t;
    *(u8*)(param_1 + 7) = b;
}

extern "C" int fn_801A36E8(int p) { return p + 4; }

extern "C" void fn_801A36F0(int param_1, u32* param_2) {
    *(u32*)(param_1 + 8) = *param_2;
}

extern "C" void fn_801A36FC(int param_1, u32* param_2) {
    *(u32*)(param_1 + 8) = *param_2;
}

extern "C" int fn_801A3708(int param_1) {
    return param_1 + 8;
}

extern "C" void fn_801A3710(int param_1, u16* param_2) {
    *(u16*)(param_1 + 0xc) = *param_2;
}

extern "C" void fn_801A371C(int param_1, u16* param_2) {
    *(u16*)(param_1 + 0xc) = *param_2;
}

extern "C" int fn_801A3728(int param_1) {
    return param_1 + 0xc;
}

extern "C" void fn_801A3730(int param_1, u8 param_2) {
    *(u8*)(param_1 + 0xe) = param_2;
}

extern "C" void fn_801A3738(int param_1, u8* param_2) {
    *(u8*)(param_1 + 0xe) = *param_2;
}

extern "C" u8 fn_801A3744(int param_1) {
    return *(u8*)(param_1 + 0xe);
}

extern "C" void fn_801A374C(int param_1, u8 param_2) {
    *(u8*)(param_1 + 0xf) = param_2;
}

extern "C" void fn_801A3754(int param_1, u8* param_2) {
    *(u8*)(param_1 + 0xf) = *param_2;
}

extern "C" u8 fn_801A3760(u8* param_1) {
    return param_1[0xf];
}

extern void* lbl_8029A35C[];
extern "C" void* fn_801A3768(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A35C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A37C4(int param_1) {
    u16 tmp;
    int i = 0;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 4);
    u32 start = lbl_802FFA80[2];
    while (true) {
        u32 p = (*(int* volatile*)&lbl_802FFA80)[2];
        if (!fn_801A602C(p)) {
            break;
        }
        tmp = fn_801A6050(p);
        fn_801A605C(i, &tmp);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" u32 fn_801A3864(void) { return 0x54563136; }

extern "C" void fn_801A3870(u8* p, s32 i, u16 v) {
    ((u16*)(p + 8))[i] = v;
}

extern "C" void fn_801A3880(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 8))[i] = *pv;
}

extern "C" u16 fn_801A3894(u8* p, s32 i) {
    return ((u16*)(p + 8))[i];
}

extern "C" void fn_801A38A4(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x18)) = *pv;
}

extern "C" void fn_801A38B8(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x18)) = *pv;
}

extern "C" u8* fn_801A38CC(u8* p, s32 i) {
    return p + 0x18 + i * 4;
}

extern "C" void fn_801A38E0(u8* p, s32 i, s16* src) {
    s32 off = i << 3;
    *(s16*)(p + off + 0xda) = src[0];
    *(s16*)(p + off + 0xdc) = src[1];
    *(s16*)(p + off + 0xde) = src[2];
    *(s16*)(p + off + 0xe0) = src[3];
}

extern "C" u8* fn_801A3938(u8* p, s32 i) {
    return p + 0xda + i * 8;
}

extern "C" void fn_801A394C(u8* p, s32 i, u8* src) {
    u8 a = src[0];
    u8* base = p + i * 4;
    base[0xfa] = a;
    a = src[1];
    base[0xfb] = a;
    a = src[2];
    base[0xfc] = a;
    a = src[3];
    base[0xfd] = a;
}

extern "C" s32 fn_801A39A4(s32 param_1, s32 param_2) {
    return param_1 + param_2 * 4 + 0xfa;
}

extern "C" void fn_801A39B8(u8* param_1, int param_2, u8 param_3) {
    param_1 += param_2;
    param_1[0x10a] = param_3;
}

extern "C" void fn_801A39C4(u8* param_1, int param_2, u8* param_3) {
    u8 v = *param_3;
    *(param_1 + param_2 + 0x10a) = v;
}

extern "C" u8 fn_801A39D4(u8* param_1, int param_2) {
    return *(param_1 + param_2 + 0x10a);
}

extern "C" void fn_801A39E0(u8* p1, int p2, u8 p3) {
    p1[p2 + 0x11a] = p3;
}

extern "C" void fn_801A39EC(u8* p1, int p2, u8* p3) {
    p1[p2 + 0x11a] = *p3;
}

extern "C" u8 fn_801A39FC(u8* p1, int p2) {
    return p1[p2 + 0x11a];
}

extern "C" void fn_801A3A08(u8* param_1, u8 param_2) {
    param_1[0x58] = param_2;
}

extern "C" void fn_801A3A10(u8* p, u8* src) {
    p[0x58] = src[0];
}

extern "C" u8 fn_801A3A1C(u8* p) {
    return p[0x58];
}

extern "C" void fn_801A3A24(u8* p, s32 i, u8* src) {
    u8* d = p + i * 8;
    u8 a, b, c;
    a = src[1];
    b = src[2];
    d[0x5a] = a;
    c = src[3];
    d[0x5b] = b;
    a = src[5];
    d[0x5c] = c;
    b = src[6];
    d[0x5e] = a;
    c = src[7];
    d[0x5f] = b;
    d[0x60] = c;
}

extern "C" s32 fn_801A3A9C(s32 param_1, s32 param_2) {
    return param_1 + param_2 * 8 + 0x59;
}

extern "C" void fn_801A3AB0(s32 param_1, s32 param_2, u8* param_3) {
    u8 b1 = param_3[1];
    u8 b0 = param_3[0];
    u8* p = (u8*)(param_1 + param_2 * 8);
    u8 x = p[0x60];
    p[0x60] = (x & ~0x0C) | ((b1 & 0xFF) << 2);
    p[0x60] = (p[0x60] & ~0x03) | b0;
}

extern "C" void fn_801A3B20(u8* param_1, int param_2, u8* param_3) {
    param_1[param_2 + 0x12a] = *param_3;
}

extern "C" void fn_801A3B30(u8* param_1, int param_2, u8* param_3) {
    param_1[param_2 + 0x12a] = *param_3;
}

extern "C" u8* fn_801A3B40(u8* param_1, int param_2) {
    return (param_1 + 0x12a) + param_2;
}

extern "C" void fn_801A3B50(u8* param_1, int param_2, u32* param_3) {
    ((u32*)(param_1 + 0x130))[param_2] = *param_3;
}

extern "C" void fn_801A3B64(u8* param_1, int param_2, u32* param_3) {
    ((u32*)(param_1 + 0x130))[param_2] = *param_3;
}

extern "C" s32 fn_801A3B78(s32 param_1, s32 param_2) {
    return param_1 + param_2 * 4 + 0x130;
}

extern "C" void* fn_801A3B8C(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" u32 fn_801A3B94(u8* p) {
    return *(u32*)(p + 0x170);
}

extern "C" void fn_801A3B9C(u8* p, u32 v) {
    *(u32*)(p + 0x170) = v;
}

extern void* lbl_8029A400[];
extern "C" void* fn_801A3BA4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A400;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A3C00(void* ptr, u32 value) {
    *(u32*)((char*)ptr + 4) = value;
}

extern "C" void fn_801A3C08(void) {
}

extern "C" void fn_801A3C0C(int param_1) {
    u16 tmp;
    int i = 0;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 4);
    u32 start = lbl_802FFA80[2];
    while (true) {
        u32 p = (*(int* volatile*)&lbl_802FFA80)[2];
        if (!fn_801A602C(p)) {
            break;
        }
        tmp = fn_801A6050(p);
        fn_801A605C(i, &tmp);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" s32 fn_801A3CAC(void) {
    return 0x54564234;
}

extern "C" void fn_801A3CB8(u8* p, s32 i, u16 v) {
    ((u16*)(p + 8))[i] = v;
}

extern "C" void fn_801A3CC8(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 8))[i] = *pv;
}

extern "C" u16 fn_801A3CDC(u8* p, s32 i) {
    return ((u16*)(p + 8))[i];
}

extern "C" void fn_801A3CEC(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x10)) = *pv;
}

extern "C" void fn_801A3D00(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x10)) = *pv;
}

extern "C" s32 fn_801A3D14(s32 p, s32 i) {
    return p + i * 4 + 0x10;
}

extern "C" void fn_801A3D28(u8* p, s32 i, s16* src) {
    s16* d = (s16*)(p + 0x42) + i * 4;
    s16 a = src[0];
    s16 b = src[1];
    d[0] = a;
    a = src[2];
    d[1] = b;
    b = src[3];
    d[2] = a;
    d[3] = b;
}

extern "C" s32 fn_801A3D80(s32 p, s32 i) {
    return p + i * 8 + 0x42;
}

extern "C" void fn_801A3D94(s32 p, u32 i, u8* src) {
    typedef struct { u8 r, g, b, a; } Col;
    ((Col*)(p + 0x62))[i] = *(Col*)src;
}

#pragma scheduling off
#pragma opt_propagation off
extern "C" void fn_801A3DC0(u8* block, u32 index, const u8* color) {
    u32 offset = index * 4;
    u8 r = color[0];
    u8* dst = block + offset;
    u32 g = color[1];
    dst[0x62] = r;
    u8 b = color[2];
    dst[0x63] = g;
    u8 a = color[3];
    dst[0x64] = b;
    dst[0x65] = a;
}
#pragma opt_propagation reset
#pragma scheduling reset

extern "C" int fn_801A3DEC(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 0x62;
}

extern "C" void fn_801A3E00(u8* p, s32 i, u8 v) {
    p[i + 0x72] = v;
}

extern "C" void fn_801A3E0C(u8* p1, int p2, u8* p3) {
    p1[p2 + 0x72] = *p3;
}

extern "C" u8 fn_801A3E1C(u8* p1, int p2) {
    return p1[p2 + 0x72];
}

extern "C" void fn_801A3E28(u8* p1, int p2, u8 p3) {
    p1[p2 + 0x76] = p3;
}

extern "C" void fn_801A3E34(u8* p, s32 i, u8* src) {
    p[i + 0x76] = *src;
}

extern "C" u8 fn_801A3E44(u8* p, s32 i) {
    return p[i + 0x76];
}

extern "C" void fn_801A3E50(u8* p, u8 v) {
    p[0x20] = v;
}

extern "C" void fn_801A3E58(u8* p, u8* src) {
    p[0x20] = *src;
}

extern "C" u8 fn_801A3E64(u8* p) {
    return p[0x20];
}

extern "C" void fn_80191388(int, void*);
extern "C" void fn_80191220(int, void*);
extern "C" void fn_801A3E6C(u8* p, s32 i, u8* src) {
    u8 a = src[1];
    u8* d = p;
    d += i * 8;
    d[0x22] = a;
    u8 b = src[2];
    u8 c = src[3];
    d[0x23] = b;
    b = src[5];
    d[0x24] = c;
    c = src[6];
    d[0x26] = b;
    b = src[7];
    d[0x27] = c;
    d[0x28] = b;
}

extern "C" int fn_801A3EE4(int param_1, int param_2) {
    return param_1 + param_2 * 8 + 0x21;
}

extern "C" void fn_801A3EF8(u8* param_1, s32 param_2, u8* param_3) {
    u8 b1 = param_3[1];
    u8 b0 = param_3[0];
    param_1[param_2 * 8 + 0x28] = (param_1[param_2 * 8 + 0x28] & ~0x0c) | ((b1 & 0xff) << 2);
    param_1[param_2 * 8 + 0x28] = (param_1[param_2 * 8 + 0x28] & ~0x03) | b0;
}

extern "C" void fn_801A3F68(int param_1, int param_2, u8* param_3) {
    param_1 += param_2;
    *(u8*)(param_1 + 0x7a) = *param_3;
}

extern "C" void fn_801A3F78(int param_1, int param_2, u8* param_3) {
    param_1 += param_2;
    *(u8*)(param_1 + 0x7a) = *param_3;
}

extern "C" s32 fn_801A3F88(s32 p, s32 i) {
    return p + i + 0x7a;
}

extern "C" void fn_801A3E64_unused_placeholder(void);
extern "C" void fn_801A3F98(u32* p, s32 i, u32* pv) {
    p[i + 0x20] = *pv;
}

extern "C" void fn_801A3FAC(u32* p, s32 i, u32* pv) {
    p[i + 0x20] = *pv;
}

extern "C" s32 fn_801A3FC0(s32 p, s32 i) {
    return p + i * 4 + 0x80;
}

extern "C" void* fn_801A3FD4(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" u32 fn_801A3FDC(u8* p) { return *(u32*)(p + 0x90); }

extern "C" void fn_801A3FE4(int param_1, u32 param_2) {
    *(u32*)(param_1 + 0x90) = param_2;
}

extern void* lbl_8029A4F8[];
extern "C" void* fn_801A3FEC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A4F8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A4048(void) {
}

extern "C" void fn_801A404C(int param_1) {
    u16 tmp;
    int i = 0;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 4);
    u32 start = lbl_802FFA80[2];
    while (true) {
        u32 p = (*(int* volatile*)&lbl_802FFA80)[2];
        if (!fn_801A602C(p)) {
            break;
        }
        tmp = fn_801A6050(p);
        fn_801A605C(i, &tmp);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" u32 fn_801A40EC(void) { return 0x54564232; }

extern "C" void fn_801A40F8(u8* p, s32 i, u16 v) {
    ((u16*)(p + 8))[i] = v;
}

extern "C" void fn_801A4108(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 8))[i] = *pv;
}

extern "C" u16 fn_801A411C(u8* p, s32 i) {
    return ((u16*)(p + 8))[i];
}

extern "C" void fn_801A412C(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0xc)) = *pv;
}

extern "C" void fn_801A4140(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0xc)) = *pv;
}

extern "C" int fn_801A4154(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 0xc;
}

extern "C" void fn_801A4168(u8* p, s32 i, NaviRect16* src) {
    ((NaviRect16*)(p + 0x14))[i] = *src;
}

extern "C" s32 fn_801A41C0(s32 p, s32 i) {
    return p + i * 8 + 0x14;
}

extern "C" void fn_801A41D4(u8* p, s32 i, u8* src) {
    typedef struct { u8 r, g, b, a; } Color;
    typedef struct { u8 pad[0x45]; Color c[4]; } S;
    ((S*)p)->c[i] = *(Color*)src;
}

extern "C" int fn_801A422C(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 0x45;
}

extern "C" void fn_801A4240(u8* p, s32 i, u8 v) {
    *(p + i + 0x55) = v;
}

extern "C" void fn_801A424C(u8* param_1, int param_2, u8* param_3) {
    param_1[param_2 + 0x55] = *param_3;
}

extern "C" u8 fn_801A425C(u8* param_1, int param_2) {
    return param_1[param_2 + 0x55];
}

extern "C" void fn_801A4268(u8* param_1, int param_2, u8 param_3) {
    param_1[param_2 + 0x57] = param_3;
}

extern "C" void fn_801A4274(u8* p, s32 i, u8* src) {
    p[i + 0x57] = *src;
}

extern "C" u8 fn_801A4284(s32 p, s32 i) {
    s32 q = p + i;
    return *(u8*)(q + 0x57);
}

extern "C" void fn_801A4290(s32 p, u8 v) {
    *(u8*)(p + 0x34) = v;
}

extern "C" void fn_801A4298(u8* p, u8* src) {
    p[0x34] = *src;
}

extern "C" u8 fn_801A42A4(int p1) { return *(u8*)(p1 + 0x34); }

extern "C" void fn_801A42AC(u8* p, s32 i, u8* src) {
    u8* d = p + i * 8;
    u8 a = src[1];
    u8 b = src[2];
    d[0x36] = a;
    u8 c = src[3];
    d[0x37] = b;
    b = src[5];
    d[0x38] = c;
    c = src[6];
    d[0x3a] = b;
    b = src[7];
    d[0x3b] = c;
    d[0x3c] = b;
}

extern "C" int fn_801A4324(int p1, int p2) {
    return p1 + p2 * 8 + 0x35;
}

extern "C" void fn_801A4338(u8* param_1, s32 param_2, u8* param_3) {
    u8 b1 = param_3[1];
    u8 b0 = param_3[0];
    u8* p = &param_1[param_2 * 8];
    p[0x3c] = (p[0x3c] & ~0x0c) | ((b1 & 0xff) << 2);
    p[0x3c] = (p[0x3c] & ~0x03) | b0;
}

extern "C" void fn_801A43A8(u8* p1, int p2, u8* p3) {
    p1[p2 + 0x59] = *p3;
}

extern "C" void fn_801A43B8(u8* p1, int p2, u8* p3) {
    p1[p2 + 0x59] = *p3;
}

extern "C" s32 fn_801A43C8(s32 p, s32 i) {
    return p + i + 0x59;
}

extern "C" void fn_801A43D8(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x60))[p2] = *p3; }

extern "C" void fn_801A43EC(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x60))[p2] = *p3; }

extern "C" s32 fn_801A4400(s32 param_1, s32 param_2) {
    return param_1 + param_2 * 4 + 0x60;
}

extern "C" void* fn_801A4414(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" u32 fn_801A441C(u8* p1) {
    return *(u32*)(p1 + 0x68);
}

extern "C" void fn_801A4424(u8* p1, u32 p2) {
    *(u32*)(p1 + 0x68) = p2;
}

extern void* lbl_8029A5F0[];
extern "C" void* fn_801A442C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A5F0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A4488(void) {}

extern "C" void fn_801A448C(int param_1) {
    u16 tmp;
    int i = 0;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 4);
    u32 start = lbl_802FFA80[2];
    while (true) {
        u32 p = (*(int* volatile*)&lbl_802FFA80)[2];
        if (!fn_801A602C(p)) {
            break;
        }
        tmp = fn_801A6050(p);
        fn_801A605C(i, &tmp);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" unsigned int fn_801A452C(void) {
    return 0x54564231;
}

extern "C" void fn_801A4538(u8* p, s32 i, u16 v) {
    ((u16*)(p + 8))[i] = v;
}

extern "C" void fn_801A4548(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 8))[i] = *pv;
}

extern "C" u16 fn_801A455C(u8* p, s32 i) {
    return ((u16*)(p + 8))[i];
}

extern "C" void fn_801A456C(u8* p1, s32 i, u32* pv) {
    *((u32*)(p1 + (i << 2) + 0xa)) = *pv;
}

extern "C" void fn_801A4580(u8* p1, s32 i, u32* pv) {
    *((u32*)(p1 + (i << 2) + 0xa)) = *pv;
}

extern "C" u8* fn_801A4594(u8* p, s32 i) { return p + i * 4 + 10; }

extern "C" void fn_801A45A8(void) {
}

extern "C" void fn_801A45AC(void) {
}

extern "C" BOOL fn_801A45B0(void);
extern "C" BOOL fn_801A45B0(void)
{
    return TRUE;
}

extern "C" void fn_801A45B8(u8* p, s32 i, u8* src) {
    u8* d = p + i * 8;
    d[0xf] = src[1];
    {
        u8 b = src[2];
        u8 c = src[3];
        d[0x10] = b;
        b = src[5];
        d[0x11] = c;
        c = src[6];
        d[0x13] = b;
        b = src[7];
        d[0x14] = c;
        d[0x15] = b;
    }
}

extern "C" s32 fn_801A4630(s32 p, s32 i) {
    return p + i * 8 + 0xe;
}

extern "C" void fn_801A4644(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x18))[p2] = *p3; }

extern "C" void fn_801A4658(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x18))[p2] = *p3; }

extern "C" u8* fn_801A466C(u8* p, s32 i) {
    return p + 0x18 + i * 4;
}

extern "C" void* fn_801A4680(void* p) {
    return *(void**)((char*)p + 4);
}

extern void* lbl_8029A6E8[];
extern "C" void* fn_801A4688(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A6E8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A46E4(void) {
}

extern "C" void fn_801A46E8(void) {
}

extern "C" void fn_801A46EC(void) {
}

extern "C" void fn_801A46F0(void) {
}

extern "C" void fn_801A46F4(void) {
}

extern "C" int fn_801A46F8()
{
	return 0;
}

extern "C" void fn_801A4700(void) { }

extern "C" void fn_801A4704(void) { }

extern "C" void fn_801A4708(int param_1) {
    u16 tmp;
    int i = 0;
    lbl_802FFA80[2] = lbl_802FFA80[0] + *(u32*)(param_1 + 4);
    u32 start = lbl_802FFA80[2];
    while (true) {
        u32 p = (*(int* volatile*)&lbl_802FFA80)[2];
        if (!fn_801A602C(p)) {
            break;
        }
        tmp = fn_801A6050(p);
        fn_801A605C(i, &tmp);
        i++;
    }
    fn_801BC250(start, lbl_802FFA80[2] - start);
}

extern "C" u32 fn_801A47A8(void) { return 0x54565054; }

extern "C" void fn_801A47B4(u8* p, u8 v) {
    p[0xd0] = v;
}

extern "C" void fn_801A47BC(u8* p, const u8* src) {
    p[0xd0] = src[0];
}

extern "C" u8 fn_801A47C8(u8* p) {
    return p[0xd0];
}

extern "C" void fn_801A47D0(u8* p, s32 i, u16 v) {
    ((u16*)(p + 8))[i] = v;
}

extern "C" void fn_801A47E0(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 8))[i] = *pv;
}

extern "C" u16 fn_801A47F4(u8* p, s32 i) {
    return ((u16*)(p + 8))[i];
}

extern "C" void fn_801A4804(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x18)) = *pv;
}

extern "C" void fn_801A4818(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x18)) = *pv;
}

extern "C" u8* fn_801A482C(u8* p, s32 i) {
    return p + 0x18 + i * 4;
}

struct S801A4840 { u8 b0, b1, b2, b3, b4, b5, b6, b7; };
struct T801A4840 { u8 pad[0x38]; S801A4840 e[1]; };
struct C801A4840 { u8 r, g, b; };
struct Q801A4840 { u8 b0; C801A4840 c1; u8 b4; C801A4840 c5; };
struct R801A4840 { u8 pad[0x38]; Q801A4840 e[1]; };
extern "C" void fn_801A4840(u8* p1, int p2, const u8* p3) {
    u8 a = p3[1];
    u8* p = p1 + (p2 << 3);
    p[0x39] = a;
    p[0x3a] = p3[2];
    p[0x3b] = p3[3];
    p[0x3d] = p3[5];
    p[0x3e] = p3[6];
    p[0x3f] = p3[7];
}

extern "C" s32 fn_801A48B8(s32 p, s32 i) {
    return p + i * 8 + 0x38;
}

extern "C" void fn_801A48CC(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x78))[p2] = *p3; }

extern "C" void fn_801A48E0(u8* p1, int p2, u32* p3) { ((u32*)(p1 + 0x78))[p2] = *p3; }

extern "C" s32 fn_801A48F4(s32 p, s32 i) {
    return p + i * 4 + 0x78;
}

extern "C" void fn_801A4908(u8* p, int i, NaviRect16* src) {
    ((NaviRect16*)(p + 0x98))[i] = *src;
}

extern "C" int fn_801A4960(int param_1, int param_2) {
    return param_1 + param_2 * 8 + 0x98;
}

extern "C" void fn_80193D9C(u32* p);
extern "C" void fn_80193DFC(u32* p);
extern "C" void fn_80198620(u8* p);
extern "C" void fn_801A4974(u8* p1, int p2, const u8* p3) {
    u8* d = p1 + p2 * 4;
    u8 a = p3[0];
    d[0xb8] = a;
    a = p3[1];
    d[0xb9] = a;
    a = p3[2];
    d[0xba] = a;
    a = p3[3];
    d[0xbb] = a;
}

extern "C" s32 fn_801A49CC(s32 p, s32 i) {
    return p + i * 4 + 0xb8;
}

extern "C" void fn_801A49E0(u8* p, s32 i, u8 v) {
    p[i + 0xc8] = v;
}

extern "C" void fn_801A49EC(u8* p, s32 i, u8* src) {
    p[i + 0xc8] = *src;
}

extern "C" u8 fn_801A49FC(u8* p, s32 i) {
    return p[i + 0xc8];
}

extern "C" void* fn_801A4A08(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" s32 fn_801A4A10(u8* p) {
    return *(s32*)(p + 0xd4);
}

extern "C" void fn_801A4A18(int param_1, int param_2) {
    *(int*)(param_1 + 0xd4) = param_2;
}

extern void* lbl_8029A7E4[];
extern "C" void* fn_801A4A20(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A7E4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AE58;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801A4A7C(void) {
    return 0x54474243;
}

extern "C" void fn_801A4A88(int param_1) {
    fn_801A7E24(param_1 + 0x5c);
}

extern "C" void fn_801A4AAC(int param_1) {
    fn_801A7E24(param_1 + 0x5c);
}

extern "C" int fn_801A4AD0(int param_1) {
    return param_1 + 0x5c;
}

extern "C" void* lbl_8029A91C[];
extern "C" void* lbl_8029AA18[];
extern "C" void* fn_801A4AD8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A91C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AA18;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8029A0D4;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A4B44(void* ptr, u32 value) {
    *(u32*)((char*)ptr + 4) = value;
}

extern "C" void fn_801A4B4C(u8* p, u32* src) {
    *(u32*)(p + 4) = *src;
}

extern "C" void* fn_801A4B58(void* p) {
    return *(void**)((char*)p + 4);
}

extern "C" void fn_801A4B60(u8* p, s32 i, u32* src) {
    *(u32*)(p + i * 6 + 8) = *src;
}

extern "C" s32 fn_801A4B74(s32 p, s32 i) {
    return p + i * 6 + 8;
}

extern "C" void fn_801A4B88(u8* p1, int p2, u32 p3) {
    ((u32*)(p1 + 0x38))[p2] = p3;
}

extern "C" u32 fn_801A4B98(u8* p1, int p2) {
    return ((u32*)(p1 + 0x38))[p2];
}

extern "C" u32 fn_801A4BA8(void* param_1) {
    return *(u32*)((u8*)param_1 + 0x58);
}

extern "C" void fn_801A4BB0(u8* p, u32 v) {
    *(u32*)(p + 0x58) = v;
}

extern "C" u32 fn_801A4BB8(void) {
    return 0x54474234;
}

extern "C" void fn_801A4BC4(int param_1) {
    fn_801A7E24(param_1 + 0x5c);
}

extern "C" void fn_801A4BE8(int param_1) {
    fn_801A7E24(param_1 + 0x5c);
}

extern "C" int fn_801A4C0C(int param_1) {
    return param_1 + 0x5c;
}

extern "C" void* lbl_8029A9AC[];
extern "C" void* fn_801A4C14(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029A9AC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AA18;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8029A0D4;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801A4C80(void) {
}

extern "C" u32 fn_801A4C84(void) {
    return 0x54475054;
}

extern "C" u32 fn_801A4C90(void) {
    return 0x434c4f4e;
}

extern "C" void fn_801A4C9C(u8* param_1, s32 param_2, NaviColor8* param_3) {
    ((NaviColor8*)(param_1 + 4))[param_2] = *param_3;
}

#pragma scheduling off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801A4CC8(u8* block, u32 index, const u8* color) {
    u8* dst;
    u32 r;
    u32 offset;
    u8 g;
    u8 b;
    u8 a;

    offset = index * 4;
    r = color[0];
    dst = block + offset;
    g = color[1];
    dst[4] = r;
    b = color[2];
    dst[5] = g;
    a = color[3];
    dst[6] = b;
    dst[7] = a;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma scheduling reset
extern "C" int fn_801A4CF4(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 4;
}

extern "C" void fn_801DF0BC(void*, s32);
extern "C" void fn_801A4D08(u8* param_1, u32 param_2, u8* param_3) {
    struct C4 {
        u8 r, g, b, a;
        void set(const u8* s) { r = s[0]; g = s[1]; b = s[2]; a = s[3]; }
    };
    ((C4*)(param_1 + 0xc))[param_2].set(param_3);
}

extern "C" int fn_801A4D60(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 0xc;
}

extern "C" void fn_801A4D74(u8* param_1, u8* param_2) {
    param_1[0x14] = param_2[0];
}

extern "C" void fn_801A4D80(u8* param_1, u8 param_2) {
    param_1[0x14] = param_2;
}

extern "C" u8 fn_801A4D88(u8* p) {
    return p[0x14];
}

extern "C" void fn_801A4D90(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 0x16))[i] = *pv;
}

extern "C" void fn_801A4DA4(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 0x16))[i] = *pv;
}

extern "C" s32 fn_801A4DB8(s32 p, s32 i) {
    return p + i * 2 + 0x16;
}

extern "C" void fn_801A4DCC(u8* param_1, s32 param_2, u32 param_3) {
    ((u32*)(param_1 + 0x20))[param_2] = param_3;
}

extern "C" u32 fn_801A4DDC(u8* param_1, s32 param_2) {
    return ((u32*)(param_1 + 0x20))[param_2];
}

extern "C" void fn_801A4DEC(u8* param_1, u8 param_2) {
    param_1[0x40] = param_2;
}

extern "C" void fn_801A4DF4(int param_1, u8* param_2) {
    *(u8*)(param_1 + 0x40) = *param_2;
}

extern "C" u8 fn_801A4E00(int param_1) {
    return *(u8*)(param_1 + 0x40);
}

extern "C" u32 fn_801A4E08(int param_1) {
    return *(u32*)(param_1 + 0x44);
}

extern "C" void* fn_801A4E10(u8* p) {
    return *(void**)(p + 0x48);
}

extern "C" void fn_801A4E18(void* p, s32 v) {
    *(s32*)((u8*)p + 0x44) = v;
}

extern "C" void fn_801A4E20(u8* p, u32 v) {
    *(u32*)(p + 0x48) = v;
}

extern void* lbl_8029AAB8[];
extern "C" void* fn_801A4E28(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AAB8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029A150;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801A4E84(void) {
    return 0x434C4142;
}

#pragma scheduling off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801A4E90(u8* block, u32 index, const u8* color) {
    u8* dst;
    u32 r;
    u32 offset;
    u8 g;
    u8 b;
    u8 a;

    offset = index * 4;
    r = color[0];
    dst = block + offset;
    g = color[1];
    dst[0x20] = r;
    b = color[2];
    dst[0x21] = g;
    a = color[3];
    dst[0x22] = b;
    dst[0x23] = a;
}

extern "C" void fn_801A4EBC(u8* block, u32 index, const u8* color) {
    u8* dst;
    u32 r;
    u32 offset;
    u8 g;
    u8 b;
    u8 a;

    offset = index * 4;
    r = color[0];
    dst = block + offset;
    g = color[1];
    dst[0x20] = r;
    b = color[2];
    dst[0x21] = g;
    a = color[3];
    dst[0x22] = b;
    dst[0x23] = a;
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma scheduling reset
extern "C" u8* fn_801A4EE8(u8* p, s32 i) {
    return p + i * 4 + 0x20;
}

extern "C" void* lbl_8029AB90[];
extern "C" void* lbl_8029AF34[];
extern "C" void* fn_801A4EFC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AB90;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029AF34;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8029A150;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma scheduling off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_801A4F68(u8* block, u32 index, const u8* color) {
    u8* dst;
    u32 r;
    u32 offset;
    u8 g;
    u8 b;
    u8 a;

    offset = index * 4;
    r = color[0];
    dst = block + offset;
    g = color[1];
    dst[4] = r;
    b = color[2];
    dst[5] = g;
    a = color[3];
    dst[6] = b;
    dst[7] = a;
}
extern "C" void fn_801A4F94(u8* block, u32 index, const u8* color) {
    u8* dst;
    u32 r;
    u32 offset;
    u8 g;
    u8 b;
    u8 a;

    offset = index * 4;
    r = color[0];
    dst = block + offset;
    g = color[1];
    dst[4] = r;
    b = color[2];
    dst[5] = g;
    a = color[3];
    dst[6] = b;
    dst[7] = a;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma scheduling reset
extern "C" int fn_801A4FC0(int param_1, int param_2) {
    return param_1 + param_2 * 4 + 4;
}

extern "C" void fn_801A4FD4(void* p, u8* src) {
    *((u8*)p + 0xc) = *src;
}

extern "C" void fn_801A4FE0(void* p, u8 v) {
    *((u8*)p + 0xc) = v;
}

extern "C" u8 fn_801A4FE8(u8* param_1) {
    return param_1[0xc];
}

extern "C" void fn_801A4FF0(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 0xe))[i] = *pv;
}

extern "C" void fn_801A5004(u8* p, s32 i, u16* pv) {
    ((u16*)(p + 0xe))[i] = *pv;
}

extern "C" s32 fn_801A5018(s32 p, s32 i) {
    return p + i * 2 + 0xe;
}

extern "C" void fn_801A502C(u8* p, u8 v) {
    p[0x16] = v;
}

extern "C" void fn_801A5034(u8* p, u8* pv) {
    p[0x16] = *pv;
}

extern "C" u8 fn_801A5040(int param_1)
{
    return *(u8*)(param_1 + 0x16);
}

extern "C" u32 fn_801A5048(int param_1)
{
    return *(u32*)(param_1 + 0x18);
}

extern "C" u32 fn_801A5050(int param_1)
{
    return *(u32*)(param_1 + 0x1c);
}

extern "C" void fn_801A5058(int param_1, u32 param_2)
{
    *(u32*)(param_1 + 0x18) = param_2;
}

extern "C" void fn_801A5060(u8* p, u32 v) {
    *((u32*)(p + 0x1c)) = v;
}

extern "C" u32 fn_801A5068(void) {
    return 0x5045584c;
}

extern void* lbl_8029AC34[];
extern "C" void* fn_801A5074(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AC34;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801A50D0(void) {
    return 0x50454544;
}

extern void* lbl_8029ACD0[];
extern "C" void* fn_801A50DC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029ACD0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801E0D40(void*, void*, int, int);
extern void* lbl_8029AE0C[];
extern "C" void fn_8000EE0C(void);
extern "C" void fn_8000EE4C(void);
extern "C" u32 fn_801A5138(void) {
    return 0x50454f50;
}

extern void* lbl_8029AD68[];
extern "C" void* fn_801A5144(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029AD68;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299F88;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_801A51A0(void)
{
    return 0x49424c46;
}

extern "C" void fn_801A51AC(int param_1, u8 param_2)
{
    *(u8*)(param_1 + 4) = param_2;
}

extern "C" u8 fn_801A51B4(int param_1)
{
    return *(u8*)(param_1 + 4);
}

extern "C" void fn_801A51BC(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x5)) = *pv;
}

extern "C" void fn_801A51D0(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x5)) = *pv;
}

extern "C" void fn_801A7D54(s32, s32);
extern "C" s32 fn_801A51E4(s32 p, s32 i) {
    return p + i * 4 + 5;
}

extern "C" void fn_801A51F8(s32 p, s32 i, s32 v) {
    fn_801A7D54(p + i * 0x1c + 0x18, v);
}

extern "C" void fn_801A522C(s32 p, s32 i, s32 v) {
    fn_801A7D54(p + i * 0x1c + 0x18, v);
}

extern "C" s32 fn_801A5260(s32 p, s32 i) {
    return p + i * 0x1c + 0x18;
}

extern "C" void fn_801A5274(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x6c)) = *pv;
}

extern "C" void fn_801A5288(u8* p, s32 i, u32* pv) {
    *((u32*)(p + (i << 2) + 0x6c)) = *pv;
}

extern "C" s32 fn_801A529C(s32 p, s32 i) {
    return p + i * 4 + 0x6c;
}

extern "C" void* fn_801A52B0(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_8029AE0C;
        fn_801E0D40((u8*)param_1 + 0x6c, &fn_8000EE0C, 4, 4);
        fn_801E0D40((u8*)param_1 + 0x18, &fn_8000EE4C, 0x1c, 3);
        if (param_1 != nullptr) {
            *(void**)param_1 = lbl_8029A078;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_801A534C(void) {}

extern "C" void fn_801A5350(void) {}

extern "C" void fn_801A5354(void) {}

extern "C" void fn_801A5358(void) {
}

extern "C" void fn_801A535C(void) {
}

extern "C" void fn_801A5360(void) {
}

extern "C" void fn_801A5364(void) {
}

extern "C" int fn_801A5368()
{
	return 0;
}

extern "C" u32 fn_801A5370(void) {
    return 0x434c4f46;
}

struct B4_801A4974 { u8 c[4]; };
struct B3_801A4840 { u8 c[3]; };
struct E_801A4840 { u8 x; B3_801A4840 rgb; };