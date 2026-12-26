#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/ItemBase.h"
#include "Game/ActorDrawRec.h"
#include "Game/SpriteRenderer.h"
#include "Game/SpriteDrawParam.h"
// One byte of a BG scroll register pair: high nibble, then a single bit.
struct ScrollByte802F {
    u8 hi : 4;
    u8 bit : 1;
    u8 lo : 3;
};

struct SpriteOam802F {
    u8 y;
    u8 affine : 2;
    u8 mode : 2;
    u8 mosaic : 1;
    u8 color : 1;
    u8 shape : 2;
    u16 x : 9;
    u16 rotation : 3;
    u16 flipX : 1;
    u16 flipY : 1;
    u16 size : 2;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
    u16 pad;
};
struct SpriteTables802F {
    u8 pad[0x1620];
    u32 maps[8];
    u32 tluts[16];
    s32 sizes[4][4][2];
};
extern "C" void fn_802F8F0C(void*, u8*);
extern "C" void fn_802F91AC(void*, f32*, u8*, u8*, f32);
extern "C" u8 lbl_8046F940[];
extern "C" f32 lbl_80541548;
extern "C" const f32 lbl_8054154C;
extern "C" const f32 lbl_80541550;
#include "JSystem/JKernel/JKRDecomp.h"
#include <dolphin/mtx.h>
#include "JSystem/JMath/Inline.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JUtility/JUTTexture.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" s32 checkCompressed__9JKRDecompFPUc(u8*);
extern "C" void decode__9JKRDecompFPUcPUcUlUl(u8*, u8*, u32, u32);

extern "C" void __dt__10JUTTextureFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" void __dla__FPv(void*);
extern "C" u8 lbl_804AA858[];
extern "C" void* GetAreaManager();
extern "C" void load__10JUTTextureF11_GXTexMapID(void*,s32);
extern "C" void fn_803004C0(void);
struct Tu802F5040ResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getResource(u32 type, const char* name);
};
extern "C" void fn_803003AC(void* p);
extern "C" void fn_803003A8(void);
extern "C" void fn_8030029C(u8* p);

extern "C" f32 lbl_805414F8;
extern "C" f32 lbl_80541500;
extern "C" f32 lbl_805414FC;
extern "C" f64 lbl_80541508;
extern "C" f64 lbl_80541558;
extern "C" f32 lbl_8054152C;
extern "C" f32 lbl_80541534;
extern "C" const f32 lbl_80541520;
extern "C" f32 lbl_80541598;
extern "C" const f32 lbl_80541510;
extern "C" f32 lbl_80541514;
extern "C" f32 lbl_80541518;

extern void* lbl_8053AB10;
extern "C" void fn_8013B3CC(void* mgr, void* mtx);
extern "C" void fn_8013B3F0(void* mgr);
extern void* sManager__8JUTVideo;
extern "C" void fn_802FC80C(u8* this_);
static inline void WarpMatrixSet802F(MtxPtr m, f32 xx, f32 yx, f32 zx, f32 tx, f32 xy, f32 yy, f32 zy, f32 ty, f32 xz, f32 yz, f32 zz, f32 tz) {
    m[0][0]=xx; m[0][1]=yx; m[0][2]=zx; m[0][3]=tx;
    m[1][0]=xy; m[1][1]=yy; m[1][2]=zy; m[1][3]=ty;
    m[2][0]=xz; m[2][1]=yz; m[2][2]=zz; m[2][3]=tz;
}
extern "C" u8 fn_802F58A8(u8* this_, f32* src, MtxPtr mtx);

extern "C" GXColor lbl_805414F0;
extern "C" GXColor lbl_80543F50;
extern "C" u32 lbl_8046FA30[16];
extern "C" const f32 lbl_8054157C;
extern "C" const f32 lbl_80541580;
extern "C" const f32 lbl_80541584;
static inline GXColor TileShade802F(u8 shade,u8 alpha) {
    JUtility::TColor color(*(u32*)&lbl_80543F50);
    color.r=shade;color.g=shade;color.b=shade;color.a=alpha;
    return color;
}
static inline void PlainTileQuad802F(u16 tile, f32 x, f32 y) {
    u16 index=tile&0xfff;
    GXWGFifo.f32=x;GXWGFifo.f32=y;GXWGFifo.f32=0.0f;GXWGFifo.u16=index;
    GXWGFifo.f32=8.0f+x;GXWGFifo.f32=y;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0x400;
    GXWGFifo.f32=8.0f+x;GXWGFifo.f32=8.0f+y;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0xc00;
    GXWGFifo.f32=x;GXWGFifo.f32=8.0f+y;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0x800;
}

extern "C" f32 lbl_80541574;
extern "C" u8* lbl_8053AEC8;
static inline u8 RendererFadeAlpha802F() {
    return lbl_8053AEC8 ? lbl_8053AEC8[0x5c] : 0;
}
static inline void ScreenMaskQuad802F(const s32* r) {
    s32 left=r[0],top=r[1],right=r[0]+r[2],bottom=r[1]+r[3];
    GXPosition3f32((f32)left,(f32)top,0.0f);
    GXTexCoord2f32(-1.0f,-1.0f);
    GXPosition3f32((f32)right,(f32)top,0.0f);
    GXTexCoord2f32(1.0f,-1.0f);
    GXPosition3f32((f32)right,(f32)bottom,0.0f);
    GXTexCoord2f32(1.0f,1.0f);
    GXPosition3f32((f32)left,(f32)bottom,0.0f);
    GXTexCoord2f32(-1.0f,1.0f);
}

extern void* lbl_8053AAF8;
static inline u8 RendererStage11_802F() {
    return *(s32*)((u8*)lbl_8053AAF8+0x4c)==11;
}

static inline f32 TileTexCoord(f32 coordinate, f32 scale, f32 offset) { return coordinate * scale + offset; }
#include "sdk/stl/math.h"
static inline void DrawTileQuad(u16 t, s32 px, s32 py, f32 ox, f32 oy, f32 oz) {
f32 vx=(f32)px+ox;
f32 vy=(f32)py+oy;
f32 u=(f32)(int)(t&15);
f32 v=(f32)(int)((t>>4)&63);
u=8.0f*u+0.501f;
v=8.0f*v+0.501f;
u*=0.0078125f;
v*=0.001953125f;
f32 su=__fmadds((f32)px,0.0078125f,0.0f);
f32 sv=__fmadds((f32)py,0.0078125f,0.0f);
f32 eu=0.0625f+su;
f32 ev=0.0625f+sv;
f32 u2,v2;
if(t&0x400) {u2=u;u+=6.98f/128.0f;} else u2=u+6.98f/128.0f;
if(t&0x800) {v2=v;v+=6.98f/512.0f;} else v2=v+6.98f/512.0f;
GXWGFifo.f32=vx; GXWGFifo.f32=vy; GXWGFifo.f32=oz;
GXWGFifo.f32=u; GXWGFifo.f32=v; GXWGFifo.f32=su; GXWGFifo.f32=sv;
GXWGFifo.f32=vx+8.0f; GXWGFifo.f32=vy; GXWGFifo.f32=oz;
GXWGFifo.f32=u2; GXWGFifo.f32=v; GXWGFifo.f32=eu; GXWGFifo.f32=sv;
GXWGFifo.f32=vx+8.0f; GXWGFifo.f32=vy+8.0f; GXWGFifo.f32=oz;
GXWGFifo.f32=u2; GXWGFifo.f32=v2; GXWGFifo.f32=eu; GXWGFifo.f32=ev;
GXWGFifo.f32=vx; GXWGFifo.f32=vy+8.0f; GXWGFifo.f32=oz;
GXWGFifo.f32=u; GXWGFifo.f32=v2; GXWGFifo.f32=su; GXWGFifo.f32=ev;
}
struct Tu802F5040Ids { u8 ids[16]; };

struct Tu802F5040Rect {
    s32 m00;
    s32 m04;
    s32 m08;
    s32 m0c;
};

struct Tu802F5040Mtx {
    f32 v[12];
};

struct Tu802F5040Effect {
    s32 type;
    JGeometry::TVec3<f32> pos;
    s32 timer;
    f32 a;
    f32 b;
    JGeometry::TVec3<f32> direction;
};
struct Tu802F5040Effects {
    u8 pad[0xbf9c];
    Tu802F5040Effect entries[16];
};
struct Tu802F5040Tbl {
    u8 pad0[4];
    u8* m_image;
    u8 pad8[0x10];
    u8* m_palettes;
    u8 pad1c[8];
    u16* m_tileParts;
    u8* m_tbl[8];
};

extern "C" void fn_802FA3FC(void* mgr);
extern "C" void SpriteMgr_Reset(void* mgr);
extern "C" void fn_8013B438(void* mgr);
extern "C" void* GetStageTypeName(void*);
extern "C" void storeTIMG__10JUTTextureFPC7ResTIMGUc(char* self, const void* timg, u8 palette);
extern "C" f32 lbl_80541560;
extern "C" void fn_80432750(void* obj, BOOL showData, f32 left, f32 top, f32 width, f32 height);
extern "C" void fn_80432638(void* obj);
extern "C" u8 fn_80301D30(s32 i);
extern "C" s32 fn_8030AAF4(s32 i);
extern "C" u8 AnimTable_IsField0xe0LessThan3(void* table, s32 slot);

extern void* lbl_8053AD30;
extern u8 gPlayerFadeLevel[4];
extern u8 lbl_80506D88[];
extern u8 lbl_80506D98[];
extern void* lbl_8053AAF8;
extern "C" f32 lbl_80541514;
extern "C" f32 lbl_80541518;
extern "C" f32 fn_802F5FF4(f32 x);
static inline f32 SpriteDepthScale802F(f32 x) {
    f32 a = lbl_805414FC;
    f32 v = (x >= lbl_80541500) ? lbl_80541500 : x;
    return a / (a - v);
}
static inline u8 SpriteDepthEnabled802F(u8* ent) {
    u8 flag = *(u8*)(*(u8**)((u8*)lbl_8053AB10 + 0x20) + 0xe461);
    if (flag) flag = ent[0x20];
    return flag;
}
static inline f32 SpriteDepthOffset802F(f32* pos, u8* ent) {
    s32 a, b;
    u8 flag = SpriteDepthEnabled802F(ent);
    if (flag) flag = pos[2] > lbl_805414F8;
    a = ((s8*)ent)[0x1c];
    b = ((s8*)ent)[0x1d];
    if (flag && a < 1) {
        a++;
        b--;
    }
    return (f32)((a << 10) + (b << 7));
}
extern "C" void fn_8013B1E8(void* mgr);
static inline int Tu802F93F4_c5(int v) {
    f32 f = __fmadds((f32)v, lbl_80541518, lbl_805414F8);
    int r = (int)f;
    if (r < 0) {
        r = 0;
    } else if (r > 0x1f) {
        r = 0x1f;
    }
    return r;
}

// Set up the sprite transform and GX draw state, and return the drawing origin.
extern "C" void fn_802F5040(f32* __restrict position, u8* drawParams, f32* origin) {
    SpriteDrawParam* params = (SpriteDrawParam*)drawParams;
    f32 depthOffset;
    Mtx modelMatrix;
    f32 depthScale;

    if(drawParams) depthOffset = SpriteDepthOffset802F(position, drawParams);
    else depthOffset = lbl_805414F8;

    if (!(drawParams && (void*)params->mMatrix && params->field_25) &&
        ((drawParams && (void*)params->mMatrix) || (lbl_805414F8 != position[2] && (!drawParams || params->field_1F)))) {
        if (drawParams != NULL && (void*)params->mMatrix != NULL) {
            JMath::gekko_ps_copy12(modelMatrix, (void*)params->mMatrix);
        } else {
            PSMTXIdentity(modelMatrix);
        }
        if (lbl_805414F8 != position[2] && (drawParams == NULL || params->field_1F != 0)) {
            depthScale = SpriteDepthScale802F(position[2]);
            modelMatrix[0][0] *= depthScale; modelMatrix[1][0] *= depthScale; modelMatrix[2][0] *= depthScale;
            modelMatrix[0][1] *= depthScale; modelMatrix[1][1] *= depthScale; modelMatrix[2][1] *= depthScale;
            modelMatrix[0][2] *= depthScale; modelMatrix[1][2] *= depthScale; modelMatrix[2][2] *= depthScale;
            modelMatrix[0][3] *= depthScale; modelMatrix[1][3] *= depthScale; modelMatrix[2][3] *= depthScale;
        }
        modelMatrix[0][3] += position[0];
        modelMatrix[1][3] += position[1] + depthOffset;
        modelMatrix[2][3] += position[2] + depthOffset;
        fn_8013B3CC(lbl_8053AB10, modelMatrix);
        origin[0] = origin[1] = origin[2] = lbl_805414F8;
    } else {
        fn_8013B3F0(lbl_8053AB10);
        f32 x=position[0];
        f32 y=position[1];
        f32 z=position[2];
        origin[0]=x;
        origin[1]=y+depthOffset;
        origin[2]=z+depthOffset;
    }
    fn_8013B1E8(lbl_8053AB10);

    if (drawParams != NULL && (s32)params->mBlendMode == 1) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if (drawParams != NULL && (s32)params->mBlendMode == 2) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTALPHA, GX_BL_INVDSTALPHA, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    if (drawParams != NULL) {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)&params->mColor0);
        GXSetTevColor(GX_TEVREG1, *(GXColor*)&params->mColor1);
        GXSetZMode(params->mZCompare, GX_LEQUAL, params->mZUpdate);
    }
    if (drawParams != NULL && params->mAlphaUpdate != 0) {
        GXSetAlphaUpdate(GX_TRUE);
    }
}

extern "C" void fn_803068D0(void* hdr);
extern "C" s32 fn_8022EA0C(s32 idx);
extern "C" void fn_802F53F4(u8* this_, s32 idx, u8* data);
extern u8 lbl_80506DA8[];
extern u8 lbl_80506DB8[];
extern u8 lbl_80506DC8[];
extern u8 lbl_80506DD8[];
extern "C" void fn_802F53F4(u8* this_, s32 idx, u8* data) {
    struct Blk { u32 w[26]; };
    struct Obj {
        u8 pad[0x11c];
        Blk* blk[4];
        u8 b12c[4];
        u8 b130[4];
        u8 b134[4];
    };
    struct Hdr {
        u8 pad0[2];
        u8 mode : 2;
        u8 pad2 : 1;
        u8 cnt : 3;
        u8 pad2b : 2;
        u8 kind : 4;
        u8 pad3 : 4;
        u8 pad4 : 1;
        u8 v4 : 2;
        u8 pad4b : 5;
        u8 v5 : 1;
        u8 pad5 : 7;
        u8 b6;
        u8 hi : 4;
        u8 lo : 4;
    };
    Obj* o = (Obj*)this_;
    Hdr* h = (Hdr*)data;
    int n = idx;
    if (h->cnt != 0) {
        if (h->kind == 5 || h->kind == 0xe) {
            *o->blk[n] = *(Blk*)h;
            if (h->mode == 2) {
                o->b134[n] = h->v5;
            } else if (h->mode == 3) {
                o->b130[n] = h->v4;
            }
            if (h->mode & 1) {
                for (s32 i = 0; i < 4; i++) {
                    u8 a = h->b6;
                    a = (a >> (i * 2)) & 3;
                    u8 b = (h->hi >> i) & 1;
                    u8 c = (h->lo >> i) & 1;
                    (lbl_80506DA8 + ((s32)n << 2))[i] = (u8)a;
                    (lbl_80506DB8 + ((s32)n << 2))[i] = b;
                    (lbl_80506DC8 + ((s32)n << 2))[i] = c;
                    *(s32*)(lbl_80506DD8 + ((s32)n << 2)) = fn_8022EA0C(n);
                }
            }
        }
        o->b12c[n] = 1;
        fn_803068D0(o->blk[n]);
    }
}

#pragma push
#pragma opt_common_subs on
#pragma opt_propagation off
extern "C" void fn_802F5570(u8* this_, f32* __restrict src, u8* ent, f32* outPos, u8** outEnt, MtxPtr mtx, u8* dst) {
    if (ent == NULL || *(s32*)(ent + 0x38) == 2) {
        if (fn_802F58A8(this_, src, mtx) != 0) {
            if (ent != NULL) {
            *(Tu802F5040Ids*)dst=*(Tu802F5040Ids*)ent;
            dst[0x10] = ent[0x10];
            dst[0x11] = ent[0x11];
            dst[0x12] = ent[0x12];
            dst[0x13] = ent[0x13];
            dst[0x14] = ent[0x14];
            dst[0x15] = ent[0x15];
            dst[0x16] = ent[0x16];
            dst[0x17] = ent[0x17];
            *(u32*)(dst + 0x18) = *(u32*)(ent + 0x18);
            dst[0x1c] = ent[0x1c];
            dst[0x1d] = ent[0x1d];
            dst[0x1e] = ent[0x1e];
            dst[0x1f] = ent[0x1f];
            dst[0x20] = ent[0x20];
            dst[0x21] = ent[0x21];
            dst[0x22] = ent[0x22];
            dst[0x23] = ent[0x23];
            dst[0x24] = ent[0x24];
            dst[0x25] = ent[0x25];
            dst[0x26] = ent[0x26];
            *(u32*)(dst + 0x28) = *(u32*)(ent + 0x28);
            dst[0x2c] = ent[0x2c];
            dst[0x2d] = ent[0x2d];
            dst[0x2e] = ent[0x2e];
            *(u32*)(dst + 0x30) = *(u32*)(ent + 0x30);
            *(u32*)(dst + 0x34) = *(u32*)(ent + 0x34);
            *(u32*)(dst + 0x38) = *(u32*)(ent + 0x38);
            if (*(MtxPtr*)(dst + 0x18) != NULL) {
                PSMTXConcat(*(MtxPtr*)(dst + 0x18), mtx, mtx);
                *(MtxPtr*)(dst + 0x18) = mtx;
            }
            }
            *outEnt = dst;
        } else {
            *outEnt = ent;
        }
        f32 x=src[0]; f32 y=src[1]; outPos[0]=x; f32 z=src[2]; outPos[1]=y; outPos[2]=z;
    } else if (*(s32*)(ent + 0x38) == 1) {
        f32 z = src[2];
        f32 height = z;
        if (*(s32*)(this_ + 0xc21c) > 0) {
            f32 loX; f32 x;
            x = src[0]; loX = *(f32*)(this_ + 0x2368);
            if (x >= loX && x < 8.0f * (f32)*(s32*)(this_ + 0x2380) + loX) {
                f32 loY; f32 y;
                y = src[1]; loY = *(f32*)(this_ + 0x236c);
                if (y >= loY && y < 8.0f * (f32)*(s32*)(this_ + 0x2384) + loY) {
                    int ix; int iy;
                    f32 dy; f32 dx;
                    dx = x - loX;
                    dy = y - loY;
                    ix = (s32)(0.125f * dx);
                    iy = (s32)(0.125f * dy);
                    f32 fx = 0.125f * (dx - 8.0f * (f32)ix);
                    f32 fy = 0.125f * (dy - 8.0f * (f32)iy);
                    u8* table = this_;
                    table += *(s32*)(this_ + 0x2388) * 4;
                    u8* cell = (u8*)&(*(Vec(**)[65])(table + 0x100))[iy][ix];
                    height += (1.0f - fy) * (*(f32*)(cell + 8) * (1.0f - fx) + *(f32*)(cell + 0x14) * fx) + fy * ((1.0f - fx) * *(f32*)(cell + 0x314) + fx * *(f32*)(cell + 0x320));
                }
            }
        }
        f32 x = src[0];
        f32 y = src[1];
        z += height;
        outPos[0] = x;
        outPos[1] = y;
        outPos[2] = z;
        *outEnt = ent;
    } else {
        f32 x=src[0]; f32 y=src[1]; outPos[0]=x; f32 z=src[2]; outPos[1]=y; outPos[2]=z;
        *outEnt = ent;
    }
}
#pragma pop
// Interpolate the warp grid position and orientation for a point inside the sprite area.
extern "C" u8 fn_802F58A8(u8* spriteSystem, f32* point, MtxPtr outMatrix) {
    typedef JGeometry::TVec3<f32> V3;
    bool inBounds = false;
    if (*(s32*)(spriteSystem + 0xc21c) > 0) {
        f32 originX;
                f32 x;
        x = point[0];
                originX = *(f32*)(spriteSystem + 0x2368);
        if (x >= originX && x < lbl_80541510 * (f32)*(s32*)(spriteSystem + 0x2380) + originX) {
            f32 originY;
                f32 y;
            y = point[1];
                originY = *(f32*)(spriteSystem + 0x236c);
            if (y >= originY && y < lbl_80541510 * (f32)*(s32*)(spriteSystem + 0x2384) + originY) {
                f32 dx = x - originX;
                f32 dy = y - originY;
                int column;
                int row;
                column = (s32)(0.125f * dx);
                row = (s32)(0.125f * dy);
                f32 weightX = 0.125f * (dx - lbl_80541510 * (f32)column);
                f32 weightY = 0.125f * (dy - lbl_80541510 * (f32)row);
                u8* gridSlot = spriteSystem;
                gridSlot += *(s32*)(spriteSystem + 0x2388) * 4;
                V3* cell = &(*(V3(**)[65])(gridSlot + 0x100))[row][column];
                f32 invWeightX = 1.0f - weightX;
                f32 invWeightY = 1.0f - weightY;
                V3 scratch, topRow, warpedPos, axisX, normal;
                scratch.set(cell[0]);
                scratch.scale(invWeightX);
                topRow.set(cell[1]);
                topRow.scale(weightX);
                topRow.add(scratch);
                topRow.scale(invWeightY);
                scratch.set(cell[65]);
                scratch.scale(invWeightX);
                warpedPos.set(cell[66]);
                warpedPos.scale(weightX);
                warpedPos.add(scratch);
                warpedPos.scale(weightY);
                warpedPos.add(topRow);
                scratch.sub(cell[1], cell[0]);
                axisX.cross(scratch, V3(0.0f, 1.0f, 0.0f));
                axisX.normalize();
                axisX.scale(invWeightY);
                scratch.sub(cell[66], cell[65]);
                normal.cross(scratch, V3(0.0f, 1.0f, 0.0f));
                normal.normalize();
                normal.scale(weightY);
                normal.add(axisX);
                normal.y = 0.0f;
                normal.normalize();
                axisX.cross(V3(0.0f, 1.0f, 0.0f), normal);
                WarpMatrixSet802F(outMatrix, axisX.x, 0.0f, normal.x, warpedPos.x - dx,
                                  axisX.y, 1.0f, normal.y, warpedPos.y - dy,
                                  axisX.z, 0.0f, normal.z, warpedPos.z);
                inBounds = true;
            }
        }
    }
    return (u8)inBounds;
}

#pragma opt_propagation off
extern "C" f32 fn_802F5E9C(u8* this_, const f32* src) {
    f32 z = src[2];
    if (*(s32*)(this_ + 0xc21c) > 0) {
        f32 loX; f32 x;
        f32 size;
        f32 one;
        f32 scale;
        x = src[0]; loX = *(f32*)(this_ + 0x2368);
        if (x >= loX && x < (size = 8.0f) * (f32)*(s32*)(this_ + 0x2380) + loX) {
            f32 loY; f32 y;
            y = src[1]; loY = *(f32*)(this_ + 0x236c);
            if (y >= loY && y < size * (f32)*(s32*)(this_ + 0x2384) + loY) {
                f32 oneY;
                scale = 0.125f;
                f32 dx = x - loX;
                f32 dy = y - loY;
                int ix; int iy;
                ix = (s32)(scale * dx);
                iy = (s32)(scale * dy);
                one = 1.0f;
                f32 fx = scale * (dx - size * (f32)ix);
                scale *= dy - size * (f32)iy;
                u8* table = this_;
                table += *(s32*)(this_ + 0x2388) * 4;
                Vec* cell = &(*(Vec(**)[65])(table + 0x100))[iy][ix];
                f32 oneX = one - fx;
                oneY = one - scale;
                f32 blend = oneY * (cell[0].z * oneX + cell[1].z * fx) + scale * (oneX * cell[65].z + fx * cell[66].z);
                z = z + blend;
            }
        }
    }
    return z;
}
#pragma opt_propagation reset
extern "C" f32 fn_802F5FF4(f32 x) {
    f32 a = lbl_805414FC;
    f32 v = (x >= lbl_80541500) ? lbl_80541500 : x;
    return a / (a - v);
}

#include "JSystem/JMath/JMath.h"
extern f64 __frsqrte(f64);

static inline f32 Tu802F5040_invSqrt(const f32 x) {
    if (x <= 0.0f) return x;
    f32 y = __frsqrte(x);
    const f32 result = 0.5f * y * (3.0f - x * (y * y));
    return result;
}
static inline f32 Tu802F5040_invSqrtStep(f32 x) {
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - x * (y * y));
    return y;
}
static inline void Tu802F5040_setVec(f32* dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
#pragma opt_propagation on
extern "C" void fn_802F601C(Tu802F5040Effects* this_, f32* src, s32 type, f32* __restrict src2, f32 f1, f32 f2) {
    f32 scale;
    f32 z;
    f32 y;
    f32 x;
    u8* p;
    s32 best;
    s32 bestIdx;
    s32 slot;
    s32 i;
    Tu802F5040Effect* e;
    u8* q;
    p = (u8*)this_;
    best = -1;
    bestIdx = 0;
    slot = -1;
    for (i=0; i<16; i++) {
        q=p+0x10000;
        if (*(s32*)(q-0x4064)==0) { slot=i; break; }
        if (best < 0 || best > *(s32*)(q-0x4054)) {
            best=*(s32*)(q-0x4054);
            bestIdx=i;
        }
        p+=0x28;
    }
    if (slot<0) slot=bestIdx;
    x=src[0];
    y=src[1];
    z=src[2];
    e=&this_->entries[slot];
    e->type=type;
    e->pos.set(x,y,z);
    e->a=f1;
    e->b=f2;
    switch(type) {
    case 2: e->timer=60; break;
    case 1: e->timer=5; break;
    case 3: {
        e->timer=18;
        e->direction.set(*(JGeometry::TVec3<f32>*)src2);
        f32 squared = e->direction.squared();
        if (squared <= JGeometry::TUtilf::epsilon()) return;
        if (squared <= 0.0f) {
            scale = squared;
        } else {
            scale = Tu802F5040_invSqrtStep(squared);
        }
        e->direction.scale(scale);
        break;
    }
    case 4: e->type=5; e->a=-e->a; e->timer=1; break;
    case 5: e->timer=1; break;
    case 6: e->timer=300; break;
    }
}
#pragma opt_propagation reset
// Queues a sprite draw for later (draw records with b22 set): stores the position, the four draw arguments
// and a copy of the DrawRec (or a default one) in the next of 32 0x88-byte slots at +0xD324; a record's
// matrix (w18) is copied into the slot. Returns TRUE if queued, FALSE if the queue is full.
extern "C" u8 fn_802F6298(u8* self, Vec* __restrict pos, s32 arg0, s32 arg1, s32 texture, s32 arg3, u8* rec) {
    struct Quad {
        s32 v[4];
    };
    BOOL queued = FALSE;
    s32 count = *(s32*)(self + 0xe424);
    if (count < 0x20) {
        u8* slot = self + count * 0x88 + 0xd324;
        u8 i;
        *(Vec*)slot = *pos;
        *(s32*)(slot + 0xc) = arg0;
        *(s32*)(slot + 0x10) = arg1;
        *(s32*)(slot + 0x14) = texture;
        *(s32*)(slot + 0x18) = arg3;
        if (rec != NULL) {
            // copy the 0x3C-byte DrawRec to slot+0x1C
            *(Quad*)(slot + 0x1c) = *(Quad*)rec;
            slot[0x2c] = rec[0x10];
            slot[0x2d] = rec[0x11];
            slot[0x2e] = rec[0x12];
            slot[0x2f] = rec[0x13];
            slot[0x30] = rec[0x14];
            slot[0x31] = rec[0x15];
            slot[0x32] = rec[0x16];
            slot[0x33] = rec[0x17];
            *(s32*)(slot + 0x34) = *(s32*)(rec + 0x18);
            slot[0x38] = rec[0x1c];
            slot[0x39] = rec[0x1d];
            slot[0x3a] = rec[0x1e];
            slot[0x3b] = rec[0x1f];
            slot[0x3c] = rec[0x20];
            slot[0x3d] = rec[0x21];
            slot[0x3e] = rec[0x22];
            slot[0x3f] = rec[0x23];
            slot[0x40] = rec[0x24];
            slot[0x41] = rec[0x25];
            slot[0x42] = rec[0x26];
            *(s32*)(slot + 0x44) = *(s32*)(rec + 0x28);
            slot[0x48] = rec[0x2c];
            slot[0x49] = rec[0x2d];
            slot[0x4a] = rec[0x2e];
            *(s32*)(slot + 0x4c) = *(s32*)(rec + 0x30);
            *(s32*)(slot + 0x50) = *(s32*)(rec + 0x34);
            *(s32*)(slot + 0x54) = *(s32*)(rec + 0x38);
            slot[0x3e] = 0; // the queued copy draws directly (clear b22)
            if (*(u8**)(rec + 0x18) != NULL) {
                // keep the record's matrix in the slot itself
                JMath::gekko_ps_copy12(slot + 0x58, *(u8**)(rec + 0x18));
                *(u8**)(slot + 0x34) = slot + 0x58;
            }
        } else {
            // default DrawRec (as DrawRec::reset)
            for (i = 0; i < 0x10; i++) {
                slot[i + 0x1c] = i;
            }
            *(s32*)(slot + 0x2c) = -1;
            *(s32*)(slot + 0x30) = 0;
            *(s32*)(slot + 0x34) = 0;
            slot[0x38] = 0;
            slot[0x39] = 0;
            slot[0x3a] = 0;
            slot[0x3b] = 1;
            slot[0x3c] = 1;
            slot[0x3d] = 0;
            slot[0x3e] = 0;
            slot[0x3f] = 0;
            slot[0x40] = 0;
            slot[0x41] = 0;
            slot[0x42] = 1;
            *(s32*)(slot + 0x44) = 3;
            slot[0x48] = 1;
            slot[0x49] = 0;
            slot[0x4a] = 0;
            *(s32*)(slot + 0x4c) = -1;
            *(s32*)(slot + 0x50) = 0;
            *(s32*)(slot + 0x54) = 2;
        }
        queued = TRUE;
        *(s32*)(self + 0xe424) = *(s32*)(self + 0xe424) + 1;
    }
    return queued;
}

// Queues a sprite draw for later (draw records with b21 set): stores the position, the four draw arguments
// and a copy of the DrawRec (or a default one) in the next of 32 0x88-byte slots at +0xC220; a record's
// matrix (w18) is copied into the slot. Returns TRUE if queued, FALSE if the queue is full.
// Same as fn_802F6298, which serves the b22 queue.
extern "C" u8 fn_802F654C(u8* self, f32* __restrict pos, s32 arg0, s32 arg1, s32 texture, s32 arg3, u8* rec) {
    struct Quad {
        s32 v[4];
    };
    BOOL queued = FALSE;
    s32 count = *(s32*)(self + 0xd320);
    if (count < 0x20) {
        u8* slot = self + count * 0x88 + 0xc220;
        u8 i;
        *(Vec*)slot = *(Vec*)pos;
        *(s32*)(slot + 0xc) = arg0;
        *(s32*)(slot + 0x10) = arg1;
        *(s32*)(slot + 0x14) = texture;
        *(s32*)(slot + 0x18) = arg3;
        if (rec != NULL) {
            // copy the 0x3C-byte DrawRec to slot+0x1C
            *(Quad*)(slot + 0x1c) = *(Quad*)rec;
            slot[0x2c] = rec[0x10];
            slot[0x2d] = rec[0x11];
            slot[0x2e] = rec[0x12];
            slot[0x2f] = rec[0x13];
            slot[0x30] = rec[0x14];
            slot[0x31] = rec[0x15];
            slot[0x32] = rec[0x16];
            slot[0x33] = rec[0x17];
            *(s32*)(slot + 0x34) = *(s32*)(rec + 0x18);
            slot[0x38] = rec[0x1c];
            slot[0x39] = rec[0x1d];
            slot[0x3a] = rec[0x1e];
            slot[0x3b] = rec[0x1f];
            slot[0x3c] = rec[0x20];
            slot[0x3d] = rec[0x21];
            slot[0x3e] = rec[0x22];
            slot[0x3f] = rec[0x23];
            slot[0x40] = rec[0x24];
            slot[0x41] = rec[0x25];
            slot[0x42] = rec[0x26];
            *(s32*)(slot + 0x44) = *(s32*)(rec + 0x28);
            slot[0x48] = rec[0x2c];
            slot[0x49] = rec[0x2d];
            slot[0x4a] = rec[0x2e];
            *(s32*)(slot + 0x4c) = *(s32*)(rec + 0x30);
            *(s32*)(slot + 0x50) = *(s32*)(rec + 0x34);
            *(s32*)(slot + 0x54) = *(s32*)(rec + 0x38);
            slot[0x3d] = 0; // the queued copy draws directly (clear b21)
            if (*(u8**)(rec + 0x18) != NULL) {
                // keep the record's matrix in the slot itself
                JMath::gekko_ps_copy12(slot + 0x58, *(u8**)(rec + 0x18));
                *(u8**)(slot + 0x34) = slot + 0x58;
            }
        } else {
            // default DrawRec (as DrawRec::reset)
            for (i = 0; i < 0x10; i++) {
                slot[i + 0x1c] = i;
            }
            *(s32*)(slot + 0x2c) = -1;
            *(s32*)(slot + 0x30) = 0;
            *(s32*)(slot + 0x34) = 0;
            slot[0x38] = 0;
            slot[0x39] = 0;
            slot[0x3a] = 0;
            slot[0x3b] = 1;
            slot[0x3c] = 1;
            slot[0x3d] = 0;
            slot[0x3e] = 0;
            slot[0x3f] = 0;
            slot[0x40] = 0;
            slot[0x41] = 0;
            slot[0x42] = 1;
            *(s32*)(slot + 0x44) = 3;
            slot[0x48] = 1;
            slot[0x49] = 0;
            slot[0x4a] = 0;
            *(s32*)(slot + 0x4c) = -1;
            *(s32*)(slot + 0x50) = 0;
            *(s32*)(slot + 0x54) = 2;
        }
        queued = TRUE;
        *(s32*)(self + 0xd320) = *(s32*)(self + 0xd320) + 1;
    }
    return queued;
}

extern "C" u8 lbl_8046F940[];
extern "C" void* lbl_8053AAF8;
// TODO: scrollTables802F only holds the place of the 0x1620 bytes before the sprite tables: its values are not
// written yet.
extern const u8 scrollTables802F[0x1620] = {1};   // 0x0000 PLACEHOLDER
// Sprites: the texture map by palette parity and priority, the TLUT by palette, the size in tiles by shape and size.
// TODO: these values are worked out from how they are used, not checked against the original's bytes.
extern const u32 spriteTexMaps802F[8] = {         // 0x1620
    0, 1, 2, 3, 4, 5, 6, 7,
};
extern const u32 spriteTluts802F[16] = {          // 0x1640
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
extern const s32 spriteSizes802F[3][4][2] = {     // 0x1680
    { { 1, 1 }, { 2, 2 }, { 4, 4 }, { 8, 8 } },
    { { 2, 1 }, { 4, 1 }, { 4, 2 }, { 8, 4 } },
    { { 1, 2 }, { 1, 4 }, { 2, 4 }, { 4, 8 } },
};
extern const u32 scrollTluts802F[16] = {          // 0x16e0
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
// Sprite trails, by trail kind: colour factor, colour to add, how long one lasts, its scale and how often one is left.
extern const u8 trailMulColor802F[18][4] = {      // 0x1720
    { 255, 255, 255, 191 }, { 255, 255, 255, 191 }, { 255, 255, 255, 191 },
    { 255, 255, 255, 191 }, { 255, 255, 255, 191 }, { 255, 255, 255, 191 },
    { 255, 255, 255, 191 }, { 255, 255, 255, 191 }, { 255, 255, 255, 191 },
    { 255, 255, 255, 255 }, { 255, 255, 255, 120 }, { 255, 255, 255, 127 },
    { 255, 255, 255, 191 }, { 255, 255, 255, 191 }, { 0, 0, 0, 191 },
    { 150, 150, 150, 255 }, { 255, 127, 0, 255 }, { 255, 255, 255, 191 },
};
extern const u8 trailAddColor802F[18][4] = {      // 0x1768
    { 63, 159, 63, 0 }, { 159, 63, 63, 0 }, { 63, 63, 159, 0 }, { 143, 47, 143, 0 },
    { 63, 159, 63, 0 }, { 159, 63, 63, 0 }, { 63, 63, 159, 0 }, { 143, 47, 143, 0 },
    { 159, 127, 127, 0 }, { 0, 127, 255, 0 }, { 50, 50, 50, 0 }, { 127, 127, 127, 0 },
    { 127, 127, 127, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 100, 100, 70, 0 },
    { 255, 39, 0, 0 }, { 127, 127, 127, 0 },
};
extern const s32 trailTime802F[18] = {            // 0x17b0
    20, 20, 20, 20, 45, 45, 45, 45, 20, 30, 20, 20, 35, 45, 20, 10, 30, 20,
};
extern const f32 trailScale802F[18] = {           // 0x17f8
    1.0f, 1.0f, 1.0f, 1.0f, 2.2f, 2.2f, 2.2f, 2.2f, 1.0f,
    0.7f, 1.0f, 1.0f, 0.1f, 2.5f, 1.0f, 1.0f, 1.3f, 1.0f,
};
extern const s32 trailInterval802F[18] = {        // 0x1840
    4, 4, 4, 4, 4, 4, 4, 4, 4, 8, 4, 4, 4, 4, 4, 1, 4, 4,
};
// The caller's draw record, copied field by field.
struct TrailDrawRec802F {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0c;
    u8 mulR, mulG, mulB, mulA;
    u8 addR, addG, addB, addA;
    f32 (*mtx)[4];
    u8 b1c, b1d, b1e, b1f;
    u8 b20, b21, b22, b23;
    u8 b24, b25, b26;
    u32 w28;
    u8 b2c, b2d, b2e;
    s32 trail;
    u32 w34;
    u32 w38;
    TrailDrawRec802F& operator=(const TrailDrawRec802F& o) {
        w00 = o.w00;
        w04 = o.w04;
        w08 = o.w08;
        w0c = o.w0c;
        mulR = o.mulR;
        mulG = o.mulG;
        mulB = o.mulB;
        mulA = o.mulA;
        addR = o.addR;
        addG = o.addG;
        addB = o.addB;
        addA = o.addA;
        mtx = o.mtx;
        b1c = o.b1c;
        b1d = o.b1d;
        b1e = o.b1e;
        b1f = o.b1f;
        b20 = o.b20;
        b21 = o.b21;
        b22 = o.b22;
        b23 = o.b23;
        b24 = o.b24;
        b25 = o.b25;
        b26 = o.b26;
        w28 = o.w28;
        b2c = o.b2c;
        b2d = o.b2d;
        b2e = o.b2e;
        trail = o.trail;
        w34 = o.w34;
        w38 = o.w38;
        return *this;
    }
};
struct SpriteTrail802F {
    s32 timer;
    s32 time;
    f32 scale;
    f32 x, y, z;
    s32 data;
    s32 frame;
    s32 timg;
    s32 tiles;
    TrailDrawRec802F rec;
    f32 mtx[3][4];
    JUtility::TColor mulColor;
    JUtility::TColor addColor;
};
struct SpriteTrails802F {
    u8 pad0[0x2398];
    SpriteTrail802F trails[0x100];
    u8 enabled;
};
static inline u8 TrailClampColor802F(s32 v) {
    s32 c = 0xff;
    if (v < 0xff) {
        c = v;
    }
    return c;
}
static inline s32 TrailMin802F(s32 a, s32 b) {
    return a < b ? a : b;
}
#pragma opt_common_subs on
extern "C" u8 fn_802F6800(u8* this_, f32* src, s32 param_3, s32 param_4, s32 param_5, s32 param_6, u8* __restrict param_7) {
    SpriteTrails802F* self = (SpriteTrails802F*)this_;
    const TrailDrawRec802F* rec = (const TrailDrawRec802F*)param_7;
    BOOL done = FALSE;
    s32 kind = rec->trail;
    s32 interval = trailInterval802F[kind];

    if (self->enabled && (u32)(param_3 + param_5 + param_6) % interval == *(s32*)((u8*)lbl_8053AAF8 + 0x5c) % interval) {
        for (s32 i = 0; i < 0x100; i++) {
            SpriteTrail802F* trail = &self->trails[i];
            if (trail->timer == 0) {
                trail->timer = trailTime802F[kind];
                trail->scale = trailScale802F[rec->trail];
                const u8* mul = trailMulColor802F[kind];
                const u8* add = trailAddColor802F[kind];
                s32 a = rec->mulA * mul[3] / 255;
                s32 g = rec->mulG * mul[1] / 255;
                s32 b = rec->mulB * mul[2] / 255;
                s32 r = rec->mulR * mul[0] / 255;
                trail->time = trail->timer;
                trail->x = src[0];
                trail->y = src[1];
                trail->z = src[2];
                trail->data = param_3;
                trail->frame = param_4;
                trail->timg = param_5;
                trail->tiles = param_6;
                trail->mulColor.set(r, g, b, a);
                trail->addColor.set(TrailMin802F(rec->addR + add[0], 0xff), TrailMin802F(rec->addG + add[1], 0xff),
                                    TrailMin802F(rec->addB + add[2], 0xff), TrailClampColor802F(rec->addA + add[3]));
                void* matrix = *(void**)(param_7 + 0x18);
                trail->rec = *rec;
                trail->rec.b2c = 0;
                trail->rec.b2d = 1;
                trail->rec.b2e = 0;
                trail->rec.trail = -1;
                trail->rec.w38 = 0;
                trail->rec.b1c = rec->b1c;
                trail->rec.b1d = rec->b1d - 1;
                if (matrix != 0) {
                    JMath::gekko_ps_copy12(trail->mtx, matrix);
                    trail->rec.mtx = trail->mtx;
                } else if (lbl_80541518 != trail->scale) {
                    PSMTXIdentity(trail->mtx);
                    trail->rec.mtx = trail->mtx;
                }
                done = TRUE;
                break;
            }
        }
    }
    return done;
}
#pragma opt_common_subs on
extern "C" void fn_802F6BBC(Tu802F5040Tbl* base, s32 src, s32 dst) {
    u16* s;
    u16* d;
    if (src >= 0 && src < 4) {
        s = (u16*)base->m_tbl[src];
    } else if (src >= 4 && src < 8) {
        s = (u16*)base->m_tbl[src];
    } else {
        s = (u16*)base->m_tbl[src];
    }
    if (dst >= 0 && dst < 4) {
        d = (u16*)base->m_tbl[dst];
    } else if (dst >= 4 && dst < 8) {
        d = (u16*)base->m_tbl[dst];
    } else {
        d = (u16*)base->m_tbl[dst];
    }
    for (int i = 0; i < 0x1000; i++) {
        d[i] = s[i];
    }
}
#pragma opt_unroll_loops reset
extern "C" u32 lbl_80471020[];
extern "C" f32 lbl_80541528, lbl_80541530, lbl_80541538, lbl_8054153C;
extern "C" void fn_802F6CF4(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr) {
f32 origin[3];
GXTexObj texObj;
int counts[16];
GXTlutObj tlut[16];
int i,row,col,y,x;
u8* mgr;
bool flag;
s32 idx;
if(((u8*)base)[0x2364]) {
if(ptr && ((u8*)ptr)[0x21]) {if(fn_802F654C((u8*)base,(f32*)elem,0,0,0,a,(u8*)ptr)) return;}
if(ptr && ((u8*)ptr)[0x22]) {if(fn_802F6298((u8*)base,(Vec*)elem,0,0,0,a,(u8*)ptr)) return;}
fn_8013B1E8(lbl_8053AB10);
fn_802F5040((f32*)elem,(u8*)ptr,origin);
GXClearVtxDesc();
GXSetVtxDesc((GXAttr)9,(GXAttrType)1);
GXSetVtxDesc((GXAttr)13,(GXAttrType)1);
GXSetVtxDesc((GXAttr)14,(GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)9,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)13,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)14,(GXCompCnt)1,(GXCompType)4,0);
GXSetTexCoordGen2((GXTexCoordID)1,(GXTexGenType)1,(GXTexGenSrc)5,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);
GXSetNumTexGens(2);
    if (((u8*)base)[0xe450] != 0) {
        mgr = (u8*)lbl_8053AAF8;
        if (mgr[0x7f] != 0) {
            flag = (*(s32*)(mgr + 0x4c) == 0x7 || *(s32*)(mgr + 0x4c) == 0x8 || *(s32*)(mgr + 0x4c) == 0x9 || *(s32*)(mgr + 0x4c) == 0x16 || *(s32*)(mgr + 0x4c) == 0xa || *(s32*)(mgr + 0x4c) == 0xb) ? true : false;
        } else {
            flag = (*(s32*)(mgr + 0x4c) == 0x7 || *(s32*)(mgr + 0x4c) == 0x8 || *(s32*)(mgr + 0x4c) == 0x9 || *(s32*)(mgr + 0x4c) == 0x16 || *(s32*)(mgr + 0x4c) == 0xa || *(s32*)(mgr + 0x4c) == 0xb || *(s32*)(mgr + 0x4c) == 0xc) ? true : false;
        }
        if (flag && *(void**)(mgr + 0x4) != NULL) {
            idx = *(s32*)((u8*)GetAreaManager() + 0x50);
        } else {
            idx = 0;
        }
        load__10JUTTextureF11_GXTexMapID(((void**)((u8*)base + 0xE428))[idx], 1);
        GXSetTevOrder((GXTevStageID)1, (GXTexCoordID)1, (GXTexMapID)1, (GXChannelID)0xff);
        GXSetTevColorIn((GXTevStageID)1, (GXTevColorArg)0xf, (GXTevColorArg)0, (GXTevColorArg)8, (GXTevColorArg)0xf);
        GXSetTevAlphaIn((GXTevStageID)1, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)0);
        GXSetTevColorOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevAlphaOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevSwapMode((GXTevStageID)1, (GXTevSwapSel)0, (GXTevSwapSel)0);
        GXSetTevDirect((GXTevStageID)1);

GXSetNumTevStages(2);
}
for(i=0;i<16;i++) {
GXInitTlutObj(&tlut[i],base->m_palettes+i*0x20,(GXTlutFmt)2,16);
GXLoadTlut(&tlut[i],lbl_80471020[i]);
}
for(int n=0;n<16;n++) counts[n]=0;
for(int countRow=0;countRow<16;countRow++) {
for(int countCol=0;countCol<16;countCol++) {
int index=countRow*16+countCol;
u16 tile=((u8*)a)[index*2]|((u8*)a)[index*2+1]<<8;
if(tile) {
for(int dy=0;dy<2;dy++) { for(int dx=0;dx<2;dx++) {
u16 t=base->m_tileParts[tile*4+dy*2+dx];
counts[(t>>12)&15]++;
} }
}
}
}
for(i=0;i<16;i++) {
if(counts[i]>0) {
GXInitTexObjCI(&texObj,base->m_image,128,512,(GXCITexFmt)8,(GXTexWrapMode)0,(GXTexWrapMode)0,0,lbl_80471020[i]);
GXLoadTexObj(&texObj,(GXTexMapID)0);
GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,counts[i]*4);
f32 oz=origin[2];
f32 ox=origin[0];
f32 oy=origin[1];
for(row=0;row<16;row++) {
for(col=0;col<16;col++) {
u16 tile=((u8*)a)[(row*16+col)*2]|((u8*)a)[(row*16+col)*2+1]<<8;
if(tile) {
for(y=0;y<2;y++) {
for(x=0;x<2;x++) {
u16 t=base->m_tileParts[tile*4+y*2+x];
if(((t>>12)&15)==i) {
int px=(col*2+x)*8;
int py=(row*2+y)*8;
f32 vx=(f32)px;
f32 vy=(f32)py;
vx+=ox;
vy+=oy;
f32 u,v,u2,v2;
u=(8.0f*(f32)(int)(t&15)+0.501f)/128.0f;
v=(8.0f*(f32)(int)((t>>4)&63)+0.501f)/512.0f;
f32 su=__fmadds((f32)px,0.0078125f,0.0f);
f32 sv=__fmadds((f32)py,0.0078125f,0.0f);
f32 eu=0.0625f+su;
f32 ev=0.0625f+sv;
if(t&0x400) {u2=u;u=6.98f/128.0f+u;} else u2=u+6.98f/128.0f;
if(t&0x800) {v2=v;v=6.98f/512.0f+v;} else v2=v+6.98f/512.0f;
GXWGFifo.f32=vx; GXWGFifo.f32=vy; GXWGFifo.f32=oz;
GXWGFifo.f32=u; GXWGFifo.f32=v; GXWGFifo.f32=su; GXWGFifo.f32=sv;
GXWGFifo.f32=vx+8.0f; GXWGFifo.f32=vy; GXWGFifo.f32=oz;
GXWGFifo.f32=u2; GXWGFifo.f32=v; GXWGFifo.f32=eu; GXWGFifo.f32=sv;
GXWGFifo.f32=vx+8.0f; GXWGFifo.f32=vy+8.0f; GXWGFifo.f32=oz;
GXWGFifo.f32=u2; GXWGFifo.f32=v2; GXWGFifo.f32=eu; GXWGFifo.f32=ev;
GXWGFifo.f32=vx; GXWGFifo.f32=vy+8.0f; GXWGFifo.f32=oz;
GXWGFifo.f32=u; GXWGFifo.f32=v2; GXWGFifo.f32=su; GXWGFifo.f32=ev;
}
}
}
}
}
}
}
}
if(ptr && *(s32*)((u8*)ptr+0x30)!=-1) fn_802F6800((u8*)base,(f32*)elem,0,0,0,a,(u8*)ptr);
}
}

static inline void WarpTextureVertex802F(u8* self,s32 index,f32 depth,f32 u,f32 v,f32 s,f32 t) {
    u32 buffer=*(s32*)(self+0x2388);
    f32* vertex=*(f32**)(self+0x100+buffer*4)+index*3;
    u8* color=*(u8**)(self+0x108+buffer*4)+index*4;
    f32 y=vertex[1]+*(f32*)(self+0x236c);
    f32 x=vertex[0]+*(f32*)(self+0x2368);
    f32 z=vertex[2]+depth;
    u8 r=color[0],g=color[1],b=color[2],a=color[3];
    GXWGFifo.f32=x;GXWGFifo.f32=depth+y;GXWGFifo.f32=z;
    GXWGFifo.u8=r;GXWGFifo.u8=g;GXWGFifo.u8=b;GXWGFifo.u8=a;
    GXWGFifo.f32=u;GXWGFifo.f32=v;GXWGFifo.f32=s;GXWGFifo.f32=t;
}
extern "C" u8 fn_802DCD0C(void*);
extern "C" f32 lbl_80541540,lbl_80541544;
static inline void WarpTextureOffsetVertex802F(u8* self,s32 vertexOffset,s32 colorOffset,f32 depth,f32 u,f32 v,f32 s,f32 t) {
    u32 buffer=*(s32*)(self+0x2388);
    f32* vertex=(f32*)(*(u8**)(self+0x100+buffer*4)+vertexOffset);
    u8* color=*(u8**)(self+0x108+buffer*4)+colorOffset;
    f32 y=vertex[1]+*(f32*)(self+0x236c);
    f32 x=vertex[0]+*(f32*)(self+0x2368);
    f32 z=vertex[2]+depth;
    u8 r=color[0],g=color[1],b=color[2],a=color[3];
    GXWGFifo.f32=x;GXWGFifo.f32=depth+y;GXWGFifo.f32=z;
    GXWGFifo.u8=r;GXWGFifo.u8=g;GXWGFifo.u8=b;GXWGFifo.u8=a;
    GXWGFifo.f32=u;GXWGFifo.f32=v;GXWGFifo.f32=s;GXWGFifo.f32=t;
}
extern "C" void fn_802F745C(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr) {
    u8* ent=(u8*)ptr;
    u8* timg=(u8*)a;
    f32* pos=(f32*)elem;
    u8* this_=(u8*)base;
    f32 origin[3];

    u8* img;
    u8 useTex;
    s32 row,col,countX,countY;
    f32 f31,f30,w,h,f27,f26;
    if(!this_[0x2364]) return;
    if(ent && ent[0x21]) {if(fn_802F654C(this_,pos,0,0,(s32)timg,0,ent)) return;}
    if(ent && ent[0x22]) {if(fn_802F6298(this_,(Vec*)pos,0,0,(s32)timg,0,ent)) return;}
    JUTTexture texture((ResTIMG*)timg);

    useTex=0;
    img=(u8*)texture.mTexInfo;
    w=(f32)(s32)*(u16*)(img+2);
    h=(f32)(s32)*(u16*)(img+4);
    u8 requested=useTex;if(ent&&ent[0x24])requested=1;
    if(requested&&this_[0xe450])useTex=1;
    fn_8013B1E8(lbl_8053AB10);
    texture.load((GXTexMapID)0);
    fn_802F5040(pos,ent,origin);
    f30=lbl_80541520*w;
    f31=lbl_80541520*h;
    f27=pos[0]-f30;
    f26=pos[1]-f31;
    if(ent) {
        if(*(void**)(ent+0x18)) {
            f27+=((f32*)*(u8**)(ent+0x18))[3];
            f26+=((f32*)*(u8**)(ent+0x18))[7];
        }
    }
    f27*=lbl_8054152C;
    f26*=lbl_8054152C;

if(ent&&ent[0x23]&&!*(void**)(ent+0x18)&&!fn_802DCD0C(GetAreaManager())) {
f32 x=pos[0],y=pos[1]-pos[2];u8* mgr=(u8*)GetAreaManager();
bool inside=false;if(x>=*(f32*)(mgr+0xcc)&&y>=*(f32*)(mgr+0xd0)&&x<*(f32*)(mgr+0xd4)&&y<*(f32*)(mgr+0xd8))inside=true;
if(inside){
f32 unitU=lbl_80541510/w;
countX=lbl_80541514*w;countY=lbl_80541514*h;
origin[0]-=f30;origin[1]-=f31;
f32 unitV=lbl_80541510/h;
    GXClearVtxDesc();
    GXSetVtxDesc((GXAttr)9,(GXAttrType)1);
    GXSetVtxDesc((GXAttr)11,(GXAttrType)1);
    GXSetVtxDesc((GXAttr)13,(GXAttrType)1);
    GXSetVtxDesc((GXAttr)14,(GXAttrType)1);
    GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)9,(GXCompCnt)1,(GXCompType)4,0);
    GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)11,(GXCompCnt)0,(GXCompType)5,0);
    GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)13,(GXCompCnt)1,(GXCompType)4,0);
    GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)14,(GXCompCnt)1,(GXCompType)4,0);
    GXSetChanCtrl((GXChannelID)4,(GXBool)0,(GXColorSrc)0,(GXColorSrc)1,(GXLightID)0,(GXDiffuseFn)0,(GXAttnFn)2);
    GXSetNumChans(1);
    GXSetTevOrder((GXTevStageID)1,(GXTexCoordID)0xff,(GXTexMapID)0xff,(GXChannelID)4);
    GXSetTevColorIn((GXTevStageID)1,(GXTevColorArg)0xf,(GXTevColorArg)0xc,(GXTevColorArg)0xa,(GXTevColorArg)0);
    GXSetTevAlphaIn((GXTevStageID)1,(GXTevAlphaArg)7,(GXTevAlphaArg)6,(GXTevAlphaArg)5,(GXTevAlphaArg)0);
    GXSetTevColorOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)2,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
    GXSetTevAlphaOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)2,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)1,(GXTevSwapSel)0,(GXTevSwapSel)0);
    GXSetTevDirect((GXTevStageID)1);
    GXSetNumTevStages(2);
if(useTex){GXSetTexCoordGen2((GXTexCoordID)1,(GXTexGenType)1,(GXTexGenSrc)5,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);GXSetNumTexGens(2);
u8* mgr=(u8*)lbl_8053AAF8;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(this_+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)2,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)255);
GXSetTevColorIn((GXTevStageID)2,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)2,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)2,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)2,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)2,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)2);GXSetNumTevStages(3);}
GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,countX*countY*4);
f32 oz=origin[2],oy=origin[1],ox=origin[0];
for(row=0;row<countY;row++){
f32 v=(f32)row*unitV,nextV=v+unitV;
s32 y=lbl_80541514*((((f32)(row*8)+oy)-oz)-*(f32*)(this_+0x236c));
if(y<0)y=0;else if(y>64)y=64;
f32 t=(f32)(row*8)*lbl_8054152C+f26,nextT=lbl_80541534+t;
for(col=0;col<countX;col++){
f32 u=(f32)col*unitU;
s32 x=lbl_80541514*((f32)(col*8)+ox-*(f32*)(this_+0x2368));
if(x<0)x=0;else if(x>64)x=64;
s32 vo=y*65*12+x*12,co=y*65*4+x*4;
f32 ss=(f32)(col*8)*lbl_8054152C+f27;
WarpTextureOffsetVertex802F(this_,vo,co,oz,u,v,ss,t);
f32 nextU=u+unitU,nextS=lbl_80541534+ss;
WarpTextureOffsetVertex802F(this_,vo+12,co+4,oz,nextU,v,nextS,t);
WarpTextureOffsetVertex802F(this_,vo+66*12,co+66*4,oz,nextU,nextV,nextS,nextT);
WarpTextureOffsetVertex802F(this_,vo+65*12,co+65*4,oz,u,nextV,ss,nextT);
}
}
goto finished;
}}
if(ent&&*(void**)(ent+0x18)&&ent[0x25]){
f32 halfY=lbl_80541520*f31;
GXClearVtxDesc();
GXSetVtxDesc((GXAttr)9,(GXAttrType)1);
GXSetVtxDesc((GXAttr)13,(GXAttrType)1);
GXSetVtxDesc((GXAttr)14,(GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)9,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)13,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)14,(GXCompCnt)1,(GXCompType)4,0);
if(useTex){GXSetTexCoordGen2((GXTexCoordID)1,(GXTexGenType)1,(GXTexGenSrc)5,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);GXSetNumTexGens(2);
u8* mgr=(u8*)lbl_8053AAF8;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(this_+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)1,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)255);
GXSetTevColorIn((GXTevStageID)1,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)1,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)1,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)1);GXSetNumTevStages(2);}
Vec corners[4];
Vec a0;a0.x=-f30;a0.y=-halfY;a0.z=halfY;PSMTXMultVecSR((MtxPtr)*(void**)(ent+0x18),&a0,&corners[0]);
Vec a1;a1.x=f30;a1.y=-halfY;a1.z=halfY;PSMTXMultVecSR((MtxPtr)*(void**)(ent+0x18),&a1,&corners[1]);
Vec a2;a2.x=f30;a2.y=halfY;a2.z=-halfY;PSMTXMultVecSR((MtxPtr)*(void**)(ent+0x18),&a2,&corners[2]);
Vec a3;a3.x=-f30;a3.y=halfY;a3.z=-halfY;PSMTXMultVecSR((MtxPtr)*(void**)(ent+0x18),&a3,&corners[3]);
MtxPtr mat=(MtxPtr)*(void**)(ent+0x18);
f32 cx=origin[0]+mat[0][3],cy=origin[1]+mat[1][3];
f32 su=(cx-f30)*lbl_8054152C,sv=(cy-halfY)*lbl_8054152C,eu=(f30+cx)*lbl_8054152C,ev=(halfY+cy)*lbl_8054152C;
Mtx rotation;
rotation[0][3]=rotation[1][3]=rotation[2][3]=lbl_805414F8;
f32 sine=sin(lbl_80541540);f32 cosine=cos(lbl_80541540);
rotation[0][0]=lbl_80541518;rotation[0][1]=rotation[0][2]=lbl_805414F8;
rotation[1][0]=lbl_805414F8;rotation[1][1]=cosine;rotation[1][2]=-sine;
rotation[2][0]=lbl_805414F8;rotation[2][1]=sine;rotation[2][2]=cosine;
for(s32 i=0;i<4;i++){
Vec out;PSMTXMultVecSR(rotation,&corners[i],&out);
f32 divisor=lbl_80541544-out.z;if(divisor<lbl_80541518)divisor=lbl_80541518;
f32 scale=lbl_80541544/divisor;
MtxPtr mat=(MtxPtr)*(void**)(ent+0x18);
corners[i].x=origin[0]+(scale*corners[i].x+mat[0][3]);
corners[i].y=origin[1]+(corners[i].y+mat[1][3]);
corners[i].z=origin[2]+(corners[i].z+mat[2][3]);
}
GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,4);
GXWGFifo.f32=corners[0].x;GXWGFifo.f32=corners[0].y;GXWGFifo.f32=corners[0].z;GXWGFifo.f32=0.0f;GXWGFifo.f32=0.0f;GXWGFifo.f32=su;GXWGFifo.f32=sv;
GXWGFifo.f32=corners[1].x;GXWGFifo.f32=corners[1].y;GXWGFifo.f32=corners[1].z;GXWGFifo.f32=1.0f;GXWGFifo.f32=0.0f;GXWGFifo.f32=eu;GXWGFifo.f32=sv;
GXWGFifo.f32=corners[2].x;GXWGFifo.f32=corners[2].y;GXWGFifo.f32=corners[2].z;GXWGFifo.f32=1.0f;GXWGFifo.f32=1.0f;GXWGFifo.f32=eu;GXWGFifo.f32=ev;
GXWGFifo.f32=corners[3].x;GXWGFifo.f32=corners[3].y;GXWGFifo.f32=corners[3].z;GXWGFifo.f32=0.0f;GXWGFifo.f32=1.0f;GXWGFifo.f32=su;GXWGFifo.f32=ev;
}else{
origin[0]-=f30;origin[2]-=f31;
GXSetClipMode((GXClipMode)0);
if(useTex){GXClearVtxDesc();
GXSetVtxDesc((GXAttr)9,(GXAttrType)1);
GXSetVtxDesc((GXAttr)13,(GXAttrType)1);
GXSetVtxDesc((GXAttr)14,(GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)9,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)13,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)14,(GXCompCnt)1,(GXCompType)4,0);
GXSetTexCoordGen2((GXTexCoordID)0,(GXTexGenType)1,(GXTexGenSrc)4,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);GXSetTexCoordGen2((GXTexCoordID)1,(GXTexGenType)1,(GXTexGenSrc)5,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);GXSetNumTexGens(2);
u8* mgr=(u8*)lbl_8053AAF8;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(this_+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)1,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)4);
GXSetTevColorIn((GXTevStageID)1,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)1,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)1,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)1);GXSetNumTevStages(2);
f32 eu=w*lbl_8054152C+f27,ev=h*lbl_8054152C+f26;
GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,4);
GXWGFifo.f32=origin[0];GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2]+h;GXWGFifo.f32=0.0f;GXWGFifo.f32=0.0f;GXWGFifo.f32=f27;GXWGFifo.f32=f26;
GXWGFifo.f32=origin[0]+w;GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2]+h;GXWGFifo.f32=1.0f;GXWGFifo.f32=0.0f;GXWGFifo.f32=eu;GXWGFifo.f32=f26;
GXWGFifo.f32=origin[0]+w;GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2];GXWGFifo.f32=1.0f;GXWGFifo.f32=1.0f;GXWGFifo.f32=eu;GXWGFifo.f32=ev;
GXWGFifo.f32=origin[0];GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2];GXWGFifo.f32=0.0f;GXWGFifo.f32=1.0f;GXWGFifo.f32=f27;GXWGFifo.f32=ev;
}else{GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,4);GXWGFifo.f32=origin[0];GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2]+h;GXWGFifo.f32=0.0f;GXWGFifo.f32=0.0f;
GXWGFifo.f32=origin[0]+w;GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2]+h;GXWGFifo.f32=1.0f;GXWGFifo.f32=0.0f;
GXWGFifo.f32=origin[0]+w;GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2];GXWGFifo.f32=1.0f;GXWGFifo.f32=1.0f;
GXWGFifo.f32=origin[0];GXWGFifo.f32=origin[1];GXWGFifo.f32=origin[2];GXWGFifo.f32=0.0f;GXWGFifo.f32=1.0f;
}
GXSetClipMode((GXClipMode)1);
}
finished:
if(ent&&*(s32*)(ent+0x30)!=-1)fn_802F6800(this_,pos,0,0,(s32)timg,0,ent);
}

// How deep a sprite is drawn: 1024 units a layer, 128 a sublayer.
static inline f32 SpriteDepth802F(const u8* param, const f32* pos) {
    u8 front = (*(u8**)((u8*)lbl_8053AB10 + 0x20))[0xe461];
    if (!front || (front = param[0x20]) != 0) {
        front = pos[2] > 0.0f;
    }
    s32 layer = (s8)param[0x1c];
    s32 sub = (s8)param[0x1d];
    if (front && layer < 1) {
        layer++;
        sub--;
    }
    return (layer << 10) + (sub << 7);
}
#pragma push
#pragma opt_common_subs on
extern "C" void fn_802F86CC(Tu802F5040Tbl* base, void* elem, s32 a, s32 frame, void* ptr, f32 scaleX, f32 scaleY) {
    Mtx matrix;
    f32 origin[3];
    u8* resolved;
    SpriteOam802F object;
    u8 transformed;
    if (!((u8*)base)[0x2364]) return;
    if (((u8*)ptr) && ((u8*)ptr)[0x21]) {
        if (fn_802F654C(((u8*)base),((f32*)elem),(s32)((u8*)a),frame,0,0,((u8*)ptr))) return;
    }
    if (((u8*)ptr) && ((u8*)ptr)[0x22]) {
        if (fn_802F6298(((u8*)base),(Vec*)((f32*)elem),(s32)((u8*)a),frame,0,0,((u8*)ptr))) return;
    }
    u8* header = ((u8*)a) + frame*2;
    s32 start = header[2] | (header[3]<<8);
    s32 count = ((header[4] | (header[5]<<8))-start)/6;
    DrawRec record;
    s32 lastPalette = -1;
    s32 lastPriority = -1;
    fn_802F5570(((u8*)base),((f32*)elem),((u8*)ptr),origin,&resolved,matrix,(u8*)&record);
    f32 depth;
    if (resolved) {
        depth=SpriteDepth802F(resolved, origin);
    } else depth=0.0f;
    fn_802F91AC(((u8*)base),origin,resolved,&transformed,depth);
    fn_802F8F0C(((u8*)base),resolved);
    u8* source;
    s32 offsetY=4.0f*(1.0f-scaleY);
    s32 offsetX=4.0f*(1.0f-scaleX);
    s32 index = count-1;
    source = (u8*)(a + (start + index*6));
    for (;index>=0;index--,source-=6) {
        object.y=source[0];
        object.affine=source[1]&3;
        object.mode=(source[1]>>2)&3;
        object.mosaic=(source[1]>>4)&1;
        object.color=(source[1]>>5)&1;
        object.shape=(source[1]>>6)&3;
        object.x=source[2] | ((source[2]&0x80)<<1);
        if (index!=0) {
            object.y+=offsetY;
            object.x+=offsetX;
        }
        object.rotation=(source[3]>>1)&7;
        object.flipX=(source[3]>>4)&1;
        object.flipY=(source[3]>>5)&1;
        object.size=(source[3]>>6)&3;
        object.tile=source[4]|((source[5]&3)<<8);
        object.priority=(source[5]>>2)&3;
        if (resolved) object.palette=resolved[(source[5]>>4)&15];
        else object.palette=(source[5]>>4)&15;
        object.pad=0;
        s32 priority=object.priority;
        if (lastPriority!=priority || lastPalette!=object.palette) {
            lastPriority=priority;
            lastPalette=object.palette;
            s32 bank=0;
            if (resolved) bank=resolved[0x1e];
            GXLoadTlut((GXTlutObj*)(((u8*)base)+0x25c+bank*0x300+priority*0xc0+lastPalette*0xc), (GXTlut)spriteTluts802F[lastPalette]);
            u32 map=(((lastPalette&1)<<2)|priority);
            GXLoadTexObj((GXTexObj*)(((u8*)base)+0xb5c+(bank<<11)+(priority<<9)+(lastPalette<<5)), (GXTexMapID)spriteTexMaps802F[map]);
            GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD0,(GXTexMapID)spriteTexMaps802F[map],GX_COLOR_NULL);
        }
        f32 x, z, y, u, v, u2, v2, width, height;
        const s32* size=spriteSizes802F[object.shape][object.size];
        width=size[0]*8;
        height=size[1]*8;
        if (object.x&0x100) x=(s16)(object.x|0xfe00);
        else x=(u8)((*(u16*)((u8*)&object+2)>>7)&0xff);
        z=0.0f;
        y=-(f32)(s8)(*(u8*)&object);
        if (!transformed) {
            x+=origin[0];
            z+=origin[1]+depth;
            y+=origin[2]+depth;
        }
        u=((object.tile&31)*8.0f+0.5f)/256.0f;
        v=((object.tile&0x3e0)*8.0f/32.0f+0.5f)/256.0f;
        if (object.flipX) {u2=u;u+=(width-1.0f)/256.0f;}
        else u2=u+(width-1.0f)/256.0f;
        if (object.flipY) {v2=v;v+=(height-1.0f)/256.0f;}
        else v2=v+(height-1.0f)/256.0f;
        GXBegin(GX_QUADS,GX_VTXFMT0,4);
        GXWGFifo.f32=x; GXWGFifo.f32=z; GXWGFifo.f32=y; GXWGFifo.f32=u; GXWGFifo.f32=v;
        GXWGFifo.f32=x+width*scaleX; GXWGFifo.f32=z; GXWGFifo.f32=y; GXWGFifo.f32=u2; GXWGFifo.f32=v;
        GXWGFifo.f32=x+width*scaleX; GXWGFifo.f32=z; GXWGFifo.f32=y-height*scaleY; GXWGFifo.f32=u2; GXWGFifo.f32=v2;
        GXWGFifo.f32=x; GXWGFifo.f32=z; GXWGFifo.f32=y-height*scaleY; GXWGFifo.f32=u; GXWGFifo.f32=v2;
    }
    if (((u8*)ptr) && *(s32*)(((u8*)ptr)+0x30)!=-1) fn_802F6800(((u8*)base),((f32*)elem),(s32)((u8*)a),frame,0,0,((u8*)ptr));
}
#pragma pop
extern GXColor lbl_805414F4;
extern GXColor lbl_80543F60;
#pragma opt_propagation off
extern "C" void fn_802F8F0C(void*, u8* p) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    if (p != NULL) {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)(p + 0x10));
        GXSetTevColor(GX_TEVREG1, *(GXColor*)(p + 0x14));
    } else {
        GXSetTevColor(GX_TEVREG0, lbl_805414F4);
        GXSetTevColor(GX_TEVREG1, lbl_80543F60);
    }
    GXSetTevColorIn(GX_TEVSTAGE0, (GXTevColorArg)0xf, (GXTevColorArg)8, (GXTevColorArg)2, (GXTevColorArg)4);
    GXSetTevAlphaIn(GX_TEVSTAGE0, (GXTevAlphaArg)7, (GXTevAlphaArg)4, (GXTevAlphaArg)1, (GXTevAlphaArg)2);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    if (p != NULL && *(s32*)(p + 0x34) == 1) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if (p != NULL && *(s32*)(p + 0x34) == 2) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTALPHA, GX_BL_INVDSTALPHA, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    if (p != NULL) {
        u8 enable = p[0x26];
        u8 update = p[0x2c];
        GXCompare compare = *(GXCompare*)(p + 0x28);
        GXSetZMode(enable, compare, update);
    } else {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    }
    GXSetZCompLoc(GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    if (p != NULL) {
        GXSetAlphaUpdate(*(u8*)(p + 0x2d));
        GXSetAlphaCompare(GX_GREATER, *(u8*)(p + 0x2e), GX_AOP_AND, GX_ALWAYS, 0);
    } else {
        GXSetAlphaUpdate(GX_FALSE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }
    GXSetCullMode(GX_CULL_NONE);
}
#pragma opt_propagation reset
extern "C" void fn_802F91AC(void* self, f32* __restrict p, u8* o, u8* out, f32 f) {
    Mtx m;
    *out = 0;
    if ((o && *(void**)(o+0x18)) || (0.0f != p[2] && (!o || o[0x1f]))) {
        if (o && *(void**)(o+0x18)) {
            JMath::gekko_ps_copy12(m, *(void**)(o+0x18));
            if (0.0f == m[0][0] && 0.0f == m[1][1] && 0.0f == m[2][2]) {
                m[0][0] = lbl_80541518;
                m[1][1] = lbl_80541518;
                m[2][2] = lbl_80541518;
            }
        } else PSMTXIdentity(m);
        if (0.0f != p[2] && (!o || o[0x1f])) {
            f32 s = fn_802F5FF4(p[2]);
            m[0][0] *= s; m[1][0] *= s; m[2][0] *= s;
            m[0][1] *= s; m[1][1] *= s; m[2][1] *= s;
            m[0][2] *= s; m[1][2] *= s; m[2][2] *= s;
            m[0][3] *= s; m[1][3] *= s; m[2][3] *= s;
        }
        m[0][3] += p[0];
        m[1][3] += p[1] + f;
        m[2][3] += p[2] + f;
        fn_8013B3CC(lbl_8053AB10,m);
        *out = 1;
    } else fn_8013B3F0(lbl_8053AB10);
}

// Converts a little endian BGR555 palette to RGB5A3. The first color of every row is
// transparent; returns what the very first one would have been.
static inline u16 ConvertPalette802F(u8* dst, u8* src, u32 len) {
    u16 first;
    for (s32 i = 0; (u32)i < len; i += 2) {
        u16 v;
        if (i != 0 && !(i & 0x1f)) {
            v = 0;
        } else {
            u16 w = src[0] | (src[1] << 8);
            v = ((w & 0x1f) << 10) | (w & 0x3e0) | ((w >> 10) & 0x1f) | 0x8000;
            if (i == 0) {
                first = v;
                v = 0;
            }
        }
        dst[i] = v >> 8;
        dst[i + 1] = v;
        src += 2;
    }
    return first;
}
// Unpacks a compressed resource into the renderer's work buffer; others are used in place.
static inline u8* UnpackResource802F(u8* this_, u8* src) {
    u8* data;
    if (JKRDecomp::checkCompressed(src)) {
        JKRDecomp::decode(src, *(u8**)(this_ + 0xf8), 0x8000, 0);
        data = *(u8**)(this_ + 0xf8);
    } else {
        data = src;
    }
    return data;
}
// The same conversion, for palettes whose very first color isn't needed.
static inline void ConvertPaletteColor802F(u8* dst, u8* input, s32 i) {
    u16 v;
    if (i != 0 && !(i & 0x1f)) {
        v = 0;
    } else {
        u8* p = input + i;
        u16 w = p[0] | (p[1] << 8);
        v = ((w & 0x1f) << 10) | (w & 0x3e0) | ((w >> 10) & 0x1f) | 0x8000;
        if (i == 0) v = 0;
    }
    u8* d = dst + i;
    d[0] = v >> 8;
    d[1] = v;
}
static inline void LoadPaletteRows802F(u8* this_, u8* dst, u8* src, u32 srcOff, u32 len) {
    u8* input = UnpackResource802F(this_, src) + srcOff;
    for (s32 i = 0; (u32)i < len; i += 2) {
        ConvertPaletteColor802F(dst, input, i);
    }
}
// Brightens the opaque RGB5A3 colors of a palette, optionally rotating their channels.
static inline void BrightenPalette802F(u8* dst, u8* src, u32 len, u8 swap) {
    for (s32 i = 0; (u32)i < len; i += 2) {
        u16 v = (src[i] << 8) | src[i + 1];
        if (v & 0x8000) {
            u8 a = Tu802F93F4_c5((v >> 10) & 31);
            u8 b = Tu802F93F4_c5((v >> 5) & 31);
            u8 c = Tu802F93F4_c5(v & 31);
            if (swap) v = 0x8000 | (c << 10) | (a << 5) | b;
            else v = 0x8000 | (a << 10) | (b << 5) | c;
        }
        dst[i] = v >> 8;
        dst[i + 1] = v;
    }
    DCFlushRange(dst, len);
}
#pragma opt_lifetimes off
#pragma opt_common_subs on
#pragma opt_propagation off
// Loads a GBA (BGR555) palette resource into palette slot `slot` at byte offset dstOff,
// converting it to RGB5A3, then builds the slot's brightened copy (channels rotated when
// rotateChannels). size 0 means the whole resource (its decompressed size, or 0x200).
extern "C" void SpriteMgr_LoadScl(u8* this_, u8* res, u32 srcOff, s32 slot, u32 dstOff, u32 size, u8 rotateChannels) {
    s32 len;
    if (size == 0) {
        s32 resSize;
        if (JKRDecomp::checkCompressed(res)) {
            resSize = (res[4] << 24) | (res[5] << 16) | (res[6] << 8) | res[7];
        } else {
            resSize = (*(JKRArchive**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResSize(res);
        }
        if (resSize < 0) {
            len = 0x200;
        } else {
            len = resSize;
        }
    } else {
        len = size;
    }
    s32 offset = slot * 4;
    u8* slotEntry = this_ + offset;
    LoadPaletteRows802F(this_, *(u8**)(slotEntry + 0x98) + dstOff, res, srcOff, len);
    u32 length = len;
    u8* brightPalette = ((u8**)(this_ + 0xc8))[slot] + dstOff;
    u8* colors = *(u8**)(slotEntry + 0x98) + dstOff;
    BrightenPalette802F(brightPalette, colors, length, rotateChannels);
}
#pragma opt_propagation on
#pragma opt_lifetimes on
// 4bpp tiles: the GBA stores the left pixel in the low nibble, GX in the high one.
static inline void CopySwapNibbles802F(u8* dst, const u8* src, u32 len) {
    for (u32 i = 0; i < len; i++) {
        u8 v = src[i];
        v = ((u32)v >> 4) | ((v << 4) & 0xf0);
        dst[i] = v;
    }
    DCFlushRange(dst, len);
}
static inline const u8* UnpackResource802F(u8* this_, const u8* src) {
    const u8* data;
    if (JKRDecomp::checkCompressed((u8*)src)) {
        JKRDecomp::decode((u8*)src, *(u8**)(this_ + 0xf8), 0x8000, 0);
        data = *(u8**)(this_ + 0xf8);
    } else {
        data = src;
    }
    return data;
}
static inline void CopySwapNibble802F(u8* dst, const u8* src, u32 i) {
    u8 v = src[i];
    dst[i] = ((v >> 4) & 0xf) | ((v & 0xf) << 4);
}
static inline void LoadTiles802F(u8* this_, u8* dst, const u8* src, u32 srcOff, u32 len) {
    const u8* input = UnpackResource802F(this_, src) + srcOff;
    for (u32 i = 0; i < len; i++) {
        u8 v = input[i];
        v = ((u32)v >> 4) | ((v << 4) & 0xf0);
        dst[i] = v;
    }
    DCFlushRange(dst, len);
}
// Unpacked size of a resource that may be Yaz0/Yay0 compressed.
static inline s32 ResourceSize802F(const u8* src) {
    if (JKRDecomp::checkCompressed((u8*)src)) {
        return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
    }
    return (*(JKRArchive**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResSize(src);
}
extern "C" void SpriteMgr_LoadSch(u8* this_, const u8* src, u32 a, s32 idx, u8* dst, u32 size) {
    int len;
    if (size == 0) {
        int type = JKRDecomp::checkCompressed((u8*)src);
        int r;
        if (type != 0) {
            const u8* header = src + 4;
            u32 packed = (header[0] << 24) | (header[1] << 16) | (header[2] << 8) | header[3];
            r = packed;
        } else {
            JKRArchive* archive = *(JKRArchive**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE);
            u32 found = archive->getResSize(src);
            r = found;
        }
        if (r < 0) {
            len = 0x8000;
        } else {
            len = r;
        }
    } else {
        len = size;
    }
    LoadTiles802F(this_, ((u8**)(this_ + 0x88))[idx] + (u32)dst, src, a, len);
}
extern f32 lbl_80541518;
extern "C" void fn_802F86CC(Tu802F5040Tbl* base, void* elem, s32 a, s32 b, void* ptr, f32 f1, f32 f2);
extern "C" void fn_802F745C(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr);
extern "C" void fn_802F6CF4(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr);
extern "C" void fn_802FEE68(Tu802F5040Tbl* base);
extern "C" u16 MapData_GetTile(Tu802F5040Tbl* base, s32 idx, s32 off) {
    s32 v;
    if (idx >= 0 && idx < 4) {
        v = *(u16*)(base->m_tbl[idx] + off * 2);
    } else if (idx >= 4 && idx < 8) {
        v = *(u16*)(base->m_tbl[idx] + off * 2);
    } else {
        v = *(u16*)(base->m_tbl[idx] + off * 2);
    }
    return (u16)v;
}

extern "C" void MapData_SetTile(Tu802F5040Tbl* base, s32 idx, s32 off, u16 val) {
    if (idx >= 0 && idx < 4) {
        *(u16*)(base->m_tbl[idx] + off * 2) = val;
    } else if (idx >= 4 && idx < 8) {
        *(u16*)(base->m_tbl[idx] + off * 2) = val;
    } else {
        *(u16*)(base->m_tbl[idx] + off * 2) = val;
    }
}

#pragma opt_propagation off
extern "C" void fn_802F99DC(Tu802F5040Tbl* this_, const u8* src, u32 a, s32 idx, u32 dst, u32 size) {
    u16* d;
    const u8* buf;
    const u8* base;
    u32 i;
    u32 len;
    if (size == 0) {
        s32 r;
        if (JKRDecomp::checkCompressed((u8*)src)) {
            r = (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
        } else {
            JKRArchive* obj = *(JKRArchive**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE);
            r = obj->getResSize(src);
        }
        if (r < 0) len = 0x2000;
        else len = r;
    } else len = size;
    if (JKRDecomp::checkCompressed((u8*)src)) {
        JKRDecomp::decode((u8*)src, *(u8**)((u8*)this_ + 0xf8), 0x8000, 0);
        buf = *(u8**)((u8*)this_ + 0xf8);
    } else buf = src;
    base = buf + a;
    if (idx >= 0 && idx < 4) {
        d = (u16*)this_->m_tbl[idx] + dst / 2;
    } else if (idx >= 4 && idx < 8) {
        d = (u16*)this_->m_tbl[idx] + dst / 2;
    } else {
        d = (u16*)this_->m_tbl[idx] + dst / 2;
    }
    for (i = 0; i < len; i += 2) {
        d[i / 2] = base[i] | (base[i+1] << 8);
    }
}
#pragma opt_propagation off
extern "C" void fn_802F9BE8(u8* this_, const u8* src, s32 a, u32 start, u32 size) {
    u32 len;
    const u8* buf;
    const u8* base;
    u32 i;
    if (size == 0) {
        s32 r;
        if (checkCompressed__9JKRDecompFPUc((u8*)src) != 0) {
            r = (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
        } else {
            r = (*(JKRArchive**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResSize(src);
        }
        if (r < 0) len = 0x2000;
        else len = r;
    } else len = size;
    if (checkCompressed__9JKRDecompFPUc((u8*)src) != 0) {
        decode__9JKRDecompFPUcPUcUlUl((u8*)src, *(u8**)(this_ + 0xf8), 0x8000, 0);
        buf = *(u8**)(this_ + 0xf8);
    } else buf = src;
    base = buf + a;
    for (i = start; i < len; i += 2) {
        (*(u16**)(this_ + 0x24))[i >> 1] = base[i] | (base[i + 1] << 8);
    }
}
#pragma opt_propagation reset
// Loads background palette `index` from a GBA palette resource (which may be compressed), and makes the
// brightened copy of it. A size of 0 means the whole resource. Color 0 is kept aside as the backdrop color, and
// colors 0xd8-0xda are made half transparent.
extern "C" void fn_802F9DA8(u8* renderer, u8* resource, u32 srcOffset, s32 index, u32 dstOffset, u32 size, u8 rotateChannels) {
    u8* data;
    s32 len;
    if (size == 0) {
        s32 resourceSize;
        if (JKRDecomp::checkCompressed(resource)) {
            // the unpacked size, from the compressed file's header
            resourceSize = (resource[4] << 24) | (resource[5] << 16) | (resource[6] << 8) | resource[7];
        } else {
            resourceSize = (*(JKRArchive**)((u8*)lbl_8053AAF8+GAME_UI_ARCHIVE))->getResSize(resource);
        }
        if (resourceSize < 0) {
            len = SPRITE_PALETTE_SIZE;
        } else {
            len = resourceSize;
        }
    } else {
        len = size;
    }
    if (JKRDecomp::checkCompressed(resource)) {
        JKRDecomp::decode(resource, *(u8**)(renderer + SPRITE_UNPACK_BUFFER), SPRITE_UNPACK_BUFFER_SIZE, 0);
        data = *(u8**)(renderer + SPRITE_UNPACK_BUFFER);
    } else {
        data = resource;
    }
    s32 pointerOffset = index * 4;
    u8* paletteSlot = renderer + pointerOffset;
    u32 length = len;
    u16 backdrop = ConvertPalette802F(*(u8**)(paletteSlot + SPRITE_BG_PALETTES) + dstOffset, (u8*)(srcOffset + (u32)data), length);
    u8* backdropSlot = renderer + index * 2;
    *(u16*)(backdropSlot + SPRITE_BG_BACKDROP_COLORS) = backdrop;
    // Three colors go from RGB555 to RGB4A3 with an alpha of 4/7 (0x4000).
    {
        u8* palette = *(u8**)(paletteSlot + SPRITE_BG_PALETTES);
        u16 color = (palette[0x1b0] << 8) | palette[0x1b1];
        s32 translucent = (u16)(((color >> 3) & 0xf00) | 0x4000 | ((color >> 2) & 0xf0) | ((color >> 1) & 0xf));
        palette[0x1b0] = (s32)translucent >> 8;
        palette[0x1b1] = translucent;
    }
    {
        u8* palette = *(u8**)(paletteSlot + SPRITE_BG_PALETTES);
        u16 color = (palette[0x1b2] << 8) | palette[0x1b3];
        s32 translucent = (u16)(((color >> 3) & 0xf00) | 0x4000 | ((color >> 2) & 0xf0) | ((color >> 1) & 0xf));
        palette[0x1b2] = translucent >> 8;
        palette[0x1b3] = translucent;
    }
    {
        u8* palette = *(u8**)(paletteSlot + SPRITE_BG_PALETTES);
        u16 color = (palette[0x1b4] << 8) | palette[0x1b5];
        s32 translucent = (u16)(((color >> 3) & 0xf00) | 0x4000 | ((color >> 2) & 0xf0) | ((color >> 1) & 0xf));
        palette[0x1b4] = translucent >> 8;
        palette[0x1b5] = translucent;
    }
    u8* brightPalette = ((u8**)(renderer + SPRITE_BG_BRIGHT_PALETTES))[index] + dstOffset;
    u8* colors = *(u8**)(paletteSlot + SPRITE_BG_PALETTES) + dstOffset;
    BrightenPalette802F(brightPalette, colors, length, rotateChannels);
}
#pragma opt_propagation reset
extern "C" void LoadBgCharData(u8* this_, const u8* src, u32 a, s32 idx, u8* dst, u32 size) {
    u8* out;
    u8* self;
    s32 index;
    self = this_;
    index = idx;
    out = dst;
    s32 len;
    const u8* base;
    if (size == 0) {
        s32 r = ResourceSize802F(src);
        if (r < 0) len = 0x8000;
        else len = r;
    } else len = size;
    out = ((u8**)(self + 4))[index] + (u32)out;
    if (JKRDecomp::checkCompressed((u8*)src)) {
        JKRDecomp::decode((u8*)src, *(u8**)(self + 0xf8), 0x8000, 0);
        base = *(u8**)(self + 0xf8);
    } else base = src;
    base += a;
    CopySwapNibbles802F(out, base, len);
    if (index == 1) {
        u8* p = *(u8**)(self + 8) + 0x200;
        u8* q = *(u8**)(self + 0x238c);
        for (u32 i = 0; i < 0x100; i++) *q++ = *p++;
    }
}
extern "C" f32 lbl_80541524;
extern "C" f32 lbl_80541564;
extern "C" f32 lbl_80541568;
extern "C" f32 lbl_8054156C;
extern "C" f32 lbl_80541570;
extern "C" f32 lbl_80541578;
extern "C" GXColor lbl_80543F54;
extern "C" GXColor lbl_80543F58;
extern "C" GXColor lbl_80543F5C;
struct Tu802FA3FCDecal {
    u16 key;
    u8 pad2[8];
    u8 next;
    u8 alpha;
    f32 x;
    f32 y;
    s32 type;
    f32 ux;
    f32 uy;
    f32 vx;
    f32 vy;
};
static inline u8 DecalAlpha802F(const u8* ent, f32 scale) {
    return (u8)((f32)ent[0xb] * scale);
}

static inline void DecalTevColor802F(GXColor color, u8 alpha) {
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
}
extern "C" void fn_802FA3FC(void* mgr) {
    f32 k, tileSize, offset;
    u8* cur;
    s32 cnt;
    s32 c;
    u16* map;
    s32 row;
    s32 col;
    u16 key;
    s32 j;
    f32 ox;
    f32 oy;
    f32 ex;
    f32 ey;
    f32 px;
    f32 py;
    s32 n;
    s32 a;
    s32 b;
    u8 alpha;
    void* res;
    char tex[0x40];
    u8* p = (u8*)mgr;
    u8* base;

    base = lbl_8046F940;
    tileSize = 16.0f;
    offset = 614.4f;
    k = lbl_80541518;
    c = (s8)*(u8*)GetStageTypeName(GetAreaManager());
    const char* name = (const char*)(base + 0x1888);
    res = ((Tu802F5040ResMgr*)*(void**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResource(0x54494D47, name);
    *(s32*)(tex + 0x28) = 0;
    storeTIMG__10JUTTextureFPC7ResTIMGUc(tex, res, 0);
    tex[0x3b] &= 2;
    switch (c) {
    case 0x63:
        cur = base + 0xba8;
        cnt = 6;
        break;
    case 0x62:
        cur = base + 0x680;
        cnt = 0x21;
        break;
    case 0x65:
        cur = base + 0xc98;
        cnt = 0x25;
        break;
    case 0x66:
        k = lbl_80541560;
        cur = base + 0x130;
        cnt = 0x22;
        break;
    case 0x69:
        cur = base + 0x1260;
        cnt = 0x18;
        break;
    default:
        cur = base + 0x130;
        cnt = 0x22;
        break;
    }
    fn_8013B438(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_RED);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    load__10JUTTextureF11_GXTexMapID(tex, GX_TEXMAP0);
    for (n = 0; n < 2; n++) {
        if (n == 0) {
            ox = *(f32*)(p + 0x2368);
            oy = *(f32*)(p + 0x236c);
            map = *(u16**)(p + 0x28);
        } else {
            ox = *(f32*)(p + 0x2374);
            oy = *(f32*)(p + 0x2378);
            map = *(u16**)(p + 0x38);
        }
        if ((n == 0 && p[0x235c]) || (n == 1 && p[0x2361])) {
            for (a = 0; a < 2; a++) {
                for (b = 0; b < 2; b++) {
                    for (row = 0; row < 16 && a * 16 + row < *(s32*)(p + 0x2384) / 2; row++) {
                        py = offset + (tileSize * (f32)(a * 16 + row) + oy);
                        for (col = 0; col < 16 && b * 16 + col < *(s32*)(p + 0x2380) / 2; col++) {
                            key = map[((a * 2 + b) * 16 + row) * 16 + col];
                            px = tileSize * (f32)(b * 16 + col) + ox;
                            u8* ent = cur;
                            for (j = 0; j < cnt; j++, ent += 0x28) {
                                if (*(u16*)ent != key) {
                                    continue;
                                }
                                ex = px + *(f32*)(ent + 0xc);
                                ey = py + *(f32*)(ent + 0x10);
                                alpha = DecalAlpha802F(ent, k);
                                if (c == 0x62) {
                                    if (*(f32*)(ent + 0xc) < 8.0f) {
                                        ex += 3.0f;
                                    } else {
                                        ex -= 3.0f;
                                    }
                                    if (*(f32*)(ent + 0x10) < 8.0f) {
                                        ey += 3.0f;
                                    } else {
                                        ey -= 3.0f;
                                    }
                                }
                                switch (*(s32*)(ent + 0x14)) {
                                case 0: {
                                    f32 ux = *(f32*)(ent + 0x18) * lbl_80541500;
                                    f32 uy = *(f32*)(ent + 0x1c) * lbl_80541500;
                                    f32 vx = *(f32*)(ent + 0x20) * lbl_80541500;
                                    f32 vy = *(f32*)(ent + 0x24) * lbl_80541500;
                                    DecalTevColor802F(lbl_80543F54, alpha);
                                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                                    GXWGFifo.f32 = ex; GXWGFifo.f32 = ey; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 0.0f;
                                    GXWGFifo.f32 = ex + ux; GXWGFifo.f32 = ey + uy; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = 0.0f;
                                    GXWGFifo.f32 = vx + (ex + ux); GXWGFifo.f32 = vy + (ey + uy); GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = 1.0f;
                                    GXWGFifo.f32 = ex + vx; GXWGFifo.f32 = ey + vy; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 1.0f;
                                    break;
                                }
                                case 1: {
                                    f32 ux = *(f32*)(ent + 0x18) * lbl_8054156C;
                                    f32 uy = *(f32*)(ent + 0x1c) * lbl_8054156C;
                                    f32 hx = *(f32*)(ent + 0x20) * lbl_80541570;
                                    f32 hy = *(f32*)(ent + 0x24) * lbl_80541570;
                                    DecalTevColor802F(lbl_80543F58, alpha);
                                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                                    f32 x0 = ex - hx;
                                    f32 y0 = ey - hy;
                                    f32 x1 = ex + hx;
                                    f32 y1 = ey + hy;
                                    GXWGFifo.f32 = x0; GXWGFifo.f32 = y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = ux + x0; GXWGFifo.f32 = uy + y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = ux + x1; GXWGFifo.f32 = uy + y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = 1.0f;
                                    GXWGFifo.f32 = x1; GXWGFifo.f32 = y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 1.0f;
                                    break;
                                }
                                case 2: {
                                    f32 ux = *(f32*)(ent + 0x18);
                                    f32 uy = *(f32*)(ent + 0x1c);
                                    f32 wx = ux;
                                    f32 wy = uy;
                                    ux *= lbl_8054156C;
                                    uy *= lbl_8054156C;
                                    f32 hx = *(f32*)(ent + 0x20) * lbl_80541570;
                                    f32 hy = *(f32*)(ent + 0x24) * lbl_80541570;
                                    wx *= lbl_80541578;
                                    wy *= lbl_80541578;
                                    DecalTevColor802F(lbl_80543F5C, alpha);
                                    GXBegin(GX_QUADS, GX_VTXFMT0, 8);
                                    f32 x0 = ex - hx;
                                    f32 y0 = ey - hy;
                                    f32 x1 = ex + hx;
                                    f32 y1 = ey + hy;
                                    GXWGFifo.f32 = x0; GXWGFifo.f32 = y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = ux + x0; GXWGFifo.f32 = uy + y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = ux + x1; GXWGFifo.f32 = uy + y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = 1.0f;
                                    GXWGFifo.f32 = x1; GXWGFifo.f32 = y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 1.0f;
                                    GXWGFifo.f32 = x0; GXWGFifo.f32 = y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = wx + x0; GXWGFifo.f32 = wy + y0; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = -1.0f;
                                    GXWGFifo.f32 = wx + x1; GXWGFifo.f32 = wy + y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 1.0f; GXWGFifo.f32 = 1.0f;
                                    GXWGFifo.f32 = x1; GXWGFifo.f32 = y1; GXWGFifo.f32 = 614.4f;
                                    GXWGFifo.f32 = 0.0f; GXWGFifo.f32 = 1.0f;
                                    break;
                                }
                                }
                                if (ent[0xa] == 0) {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    __dt__10JUTTextureFv(tex, -1);
}
#pragma opt_loop_invariants on
extern "C" void fn_802FAC10(u8* self, s32 plane, s32 scrollX, s32 scrollY, s32 paletteFlag, u8 shade, u8 alpha, s32* wave) {
    GXTexObj texture;
    s32 counts[16];
    GXTlutObj tluts[16];
    f32 shifts[3];
    s32 viewX=scrollX;
    s32 viewY=scrollY;
    if (viewX>0x180) viewX-=0x200;
    if (viewY>0x180) viewY-=0x200;
    f32 ox=-viewX;
    f32 oy=-viewY;
    fn_8013B1E8(lbl_8053AB10);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS,GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0,GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_POS,GX_POS_XYZ,GX_F32,0);
    GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_TEX0,GX_TEX_ST,GX_F32,0);
    GXSetArray(GX_VA_TEX0,*(void**)(self+0x110),8);
    if (shade==255 && alpha==255) {
        GXSetTevColor(GX_TEVREG0,lbl_805414F0);
        GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD0,GX_TEXMAP0,GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0,GX_CC_ZERO,GX_CC_ZERO,GX_CC_ZERO,GX_CC_TEXC);
        GXSetTevAlphaIn(GX_TEVSTAGE0,(GXTevAlphaArg)4,(GXTevAlphaArg)1,(GXTevAlphaArg)6,GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0,(GXTevOp)14,GX_TB_ZERO,GX_CS_SCALE_1,GX_TRUE,GX_TEVPREV);
    } else {
        GXSetTevColor(GX_TEVREG0,TileShade802F(shade,alpha));
        GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD0,GX_TEXMAP0,GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0,GX_CC_ZERO,(GXTevColorArg)8,(GXTevColorArg)9,GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0,GX_CA_ZERO,GX_CA_ZERO,GX_CA_ZERO,GX_CA_ZERO);
        GXSetTevOrder(GX_TEVSTAGE1,GX_TEXCOORD_NULL,GX_TEXMAP_NULL,GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE1,GX_CC_ZERO,(GXTevColorArg)0,(GXTevColorArg)2,GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE1,GX_CA_ZERO,GX_CA_ZERO,GX_CA_ZERO,(GXTevAlphaArg)1);
        GXSetTevColorOp(GX_TEVSTAGE1,GX_TEV_ADD,GX_TB_ZERO,GX_CS_SCALE_1,GX_TRUE,GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1,GX_TEV_ADD,GX_TB_ZERO,GX_CS_SCALE_1,GX_TRUE,GX_TEVPREV);
        GXSetTevSwapMode(GX_TEVSTAGE1,GX_TEV_SWAP0,GX_TEV_SWAP0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetNumTevStages(2);
        GXSetBlendMode(GX_BM_BLEND,GX_BL_ONE,GX_BL_SRCALPHA,(GXLogicOp)5);
    }
    GXSetZMode(GX_FALSE,GX_LEQUAL,GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    u16* map=((u16**)(self+0x48))[plane];
    s32 palette;
    if ((plane&7)==0 || paletteFlag) palette=1;
    else palette=2;
    for (int i=0;i<16;i++) {
        GXInitTlutObj(&tluts[i],((u8**)self)[palette+6]+i*0x20,GX_TL_RGB5A3,16);
        GXLoadTlut(&tluts[i],lbl_8046FA30[i]);
    }
    for (int i=0;i<16;i++) counts[i]=0;
    for (int sy=0;sy<2;sy++) {
        for (int sx=0;sx<2;sx++) {
            for (int row=0;row<16;row++) {
                s32 py=(sy*32+row*2)*8-viewY;
                if (py<=-16 || py>=160) continue;
                for (int col=0;col<16;col++) {
                    s32 px=(sx*32+col*2)*8-viewX;
                    if (wave || (px>-16 && px<240)) {
                        u16 tile=map[((sy*2+sx)*16+row)*16+col];
                        if (tile) {
                            for (int dy=0;dy<2;dy++) {
                                for (s32 dx=0;dx<2;dx++) counts[((*(u16**)(self+0x24))[tile*4+dy*2+dx]>>12)&15]++;
                            }
                        }
                    }
                }
            }
        }
    }
    for (int pal=0;pal<16;pal++) {
        if (counts[pal]<=0) continue;
        GXInitTexObjCI(&texture,*(void**)(self+8),128,512,GX_TF_C4,GX_CLAMP,GX_CLAMP,GX_FALSE,lbl_8046FA30[pal]);
        GXLoadTexObj(&texture,GX_TEXMAP0);
        GXBegin(GX_QUADS,GX_VTXFMT0,counts[pal]*4);
        for (int sy=0;sy<2;sy++) {
            for (int sx=0;sx<2;sx++) {
                for (int row=0;row<16;row++) {
                    int py=(sy*32+row*2)*8-viewY;
                    if (py<=-16 || py>=160) continue;
                    if (wave) {
                        for (int j=0;j<3;j++) {
                            shifts[j]=0.0f;
                            for (int n=0;n<8;n++) {
                                int y=py+j*8+n;
                                s32 idx;
                                if (y<0) idx=0;else if (y>159) idx=159;else idx=y;
                                shifts[j]-=wave[idx];
                            }
                            shifts[j]*=0.125f;
                        }
                        for (int col=0;col<16;col++) {
                            u16 tile=map[((sy*2+sx)*16+row)*16+col];
                            if (!tile) continue;
                            f32 x=ox+(f32)((sx*32+col*2)*8);
                            if (x+shifts[0]<-16.0f && x+shifts[1]<-16.0f && x+shifts[2]<-16.0f) x+=512.0f;
                            else if (x+shifts[0]>240.0f && x+shifts[1]>240.0f && x+shifts[2]>240.0f) x-=512.0f;
                            for (int dy=0;dy<2;dy++) {
                                for (int dx=0;dx<2;dx++) {
                                    u16 t=(*(u16**)(self+0x24))[tile*4+dy*2+dx];
                                    if (((t>>12)&15)==pal) {
                                        f32 left=x+(f32)(dx*8);
                                        f32 top=oy+(f32)((sy*32+row*2+dy)*8);
                                        u16 index=t&0xfff;
                                        GXWGFifo.f32=left+shifts[dy];GXWGFifo.f32=top;GXWGFifo.f32=0.0f;GXWGFifo.u16=index;
                                        GXWGFifo.f32=8.0f+left+shifts[dy];GXWGFifo.f32=top;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0x400;
                                        GXWGFifo.f32=8.0f+left+shifts[dy+1];GXWGFifo.f32=8.0f+top;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0xc00;
                                        GXWGFifo.f32=left+shifts[dy+1];GXWGFifo.f32=8.0f+top;GXWGFifo.f32=0.0f;GXWGFifo.u16=index^0x800;
                                    }
                                }
                            }
                        }
                    } else {
                        for (int col=0;col<16;col++) {
                            int px=(sx*32+col*2)*8-viewX;
                            if (px<=-16 || px>=240) continue;
                            u16 tile=map[((sy*2+sx)*16+row)*16+col];
                            if (!tile) continue;
                            for (int dy=0;dy<2;dy++) {
                                for (int dx=0;dx<2;dx++) {
                                    u16 t=(*(u16**)(self+0x24))[tile*4+dy*2+dx];
                                    if (((t>>12)&15)==pal) {
                                        f32 left=ox+(f32)((sx*32+col*2+dx)*8);
                                        f32 top=oy+(f32)((sy*32+row*2+dy)*8);
                                        PlainTileQuad802F(t,left,top);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
extern "C" void fn_8013B414(void*, void*, s32);
extern "C" void fn_8013B004(void*, const GXColor*);
extern "C" void* fn_8022BCD4(s32);
extern "C" s32* fn_8030B1E8(void*, u8, u8, u16);
extern "C" void fn_8030275C(u8*, s32, u8, u8);
extern "C" void fn_803022C4(u8*, s32, u8, u8);
extern "C" GXColor lbl_805414EC;
extern "C" void fn_802FAC10(u8*, s32, s32, s32, s32, u8, u8, s32*);
#pragma opt_loop_invariants reset
#pragma opt_common_subs on
extern "C" const f32 lbl_80541588,lbl_8054158C,lbl_80541590,lbl_80541594;
extern "C" void fn_8030DFE8(void*,s32);
static inline void MaskVertex802F(f32 x, f32 y, f32 u, f32 v) {
    GXWGFifo.f32=x;GXWGFifo.f32=y;GXWGFifo.f32=0.0f;
    GXWGFifo.f32=u;GXWGFifo.f32=v;
}
#pragma opt_strength_reduction off
extern "C" void fn_802FB69C(u8* self, s32 player, s32 registerPtr, u8* rectData, u8* viewportData, bool enabled, s32 effect, u8 opacity) {
    struct BgRegs {
        u8 pad0[2];
        u8 type : 2;
        u8 pad2 : 1;
        u8 plane : 3;
        u8 pad2b : 2;
        u8 pad3[2];
        u8 pad5 : 2;
        u8 blend : 2;
        u8 pad5b : 4;
    };
    u8 pixel[4];
    void* controller;
    s32 x,sampleY,y,step,startX,startY,endX,height,width,top,left;
    s32* wave;
    s32* rect=(s32*)rectData;
    s32* viewport=(s32*)viewportData;
    JGeometry::TBox2<f32> box((f32)rect[0],(f32)rect[1],(f32)(rect[0]+rect[2]),(f32)(rect[1]+rect[3]));
    fn_8013B414(lbl_8053AB10,&box,0);
    GXSetViewport(viewport[0],viewport[1],viewport[2],viewport[3],lbl_805414F8,lbl_80541518);
    GXSetScissor(viewport[0],viewport[1],viewport[2],viewport[3]);
    ScrollByte802F* sb=(ScrollByte802F*)registerPtr;
    startX=(sb[0xb].hi<<5)|(sb[0xb].bit<<4)|sb[0xf].hi;
    startY=(sb[0x13].hi<<5)|(sb[0x13].bit<<4)|sb[0x17].hi;
    wave=NULL;
    controller=fn_8022BCD4(player);
    if (enabled) {
        u8 special=0;
        if (((((((u8*)registerPtr)[2]>>2)&7)-1)&7)==0 || self[0x134+player]!=0) special=1;
        u16 color=((u16*)(self+0x114))[special ? 1 : 2];
        fn_8013B3F0(lbl_8053AB10);
        f32 bgTop,bgLeft,right,bottom;
        bottom=(f32)(rect[1]+rect[3]);
        right=(f32)(rect[0]+rect[2]);
        bgLeft=(f32)rect[0];
        bgTop=(f32)rect[1];
        JGeometry::TBox2<f32> bg;
        JUtility::TColor bgColor(((color&0x7c00)>>7)|((color&0x7c00)>>12),((color&0x3e0)>>2)|((color&0x3e0)>>7),((color&0x1f)<<3)|((color&0x1f)>>2),255);
        bg.set(bgLeft,bgTop,right,bottom);
        fn_8013B004(&bg,&bgColor);
        if ((((u8*)registerPtr)[0x17]>>3)&1) {
            u8* game=(u8*)lbl_8053AAF8;
            if ((!(u8)((u32)__cntlzw(11 - *(s32*)(game + 0x4c)) >> 5) && game[0x88]==0) || RendererFadeAlpha802F()<255) {
                u32 mode=((BgRegs*)registerPtr)->plane;
                u8 selector=6;
                if (mode<=1 || self[0x134+player]) selector=5;
                else if (((BgRegs*)registerPtr)->type==3) selector=(((u8*)registerPtr)[5]>>4)&3;
                if (controller) wave=fn_8030B1E8(controller,mode,selector,(u16)startY);
                fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)-1,startX,startY,self[0x134+player],255,255,wave);
            }
        }
    } else {
        fn_8013B1E8(lbl_8053AB10);
        load__10JUTTextureF11_GXTexMapID(*(void**)(self+0xe454),0);
        GXSetZMode(GX_FALSE,GX_LEQUAL,GX_FALSE);
        GXSetColorUpdate(GX_FALSE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS,0,GX_AOP_AND,GX_ALWAYS,0);
        GXSetBlendMode(GX_BM_BLEND,GX_BL_ONE,GX_BL_ZERO,(GXLogicOp)5);
        GXSetTevColor(GX_TEVREG0,lbl_805414EC);
        GXBegin(GX_QUADS,GX_VTXFMT0,4);
        s32 maskX=rect[0],maskY=rect[1];
        s32 maskRight=maskX+rect[2],maskBottom=maskY+rect[3];
        f32 mx,my;
        my=(f32)maskY;mx=(f32)maskX;
        MaskVertex802F(mx,my,-1.0f,-1.0f);
        my=(f32)maskY;mx=(f32)maskRight;
        MaskVertex802F(mx,my,1.0f,-1.0f);
        my=(f32)maskBottom;mx=(f32)maskRight;
        MaskVertex802F(mx,my,1.0f,1.0f);
        my=(f32)maskBottom;mx=(f32)maskX;
        MaskVertex802F(mx,my,-1.0f,1.0f);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetAlphaCompare(GX_GREATER,0,GX_AOP_AND,GX_ALWAYS,0);
    }
    fn_8030275C((u8*)registerPtr,player,enabled,self[0x134+player]!=0);
    if (enabled) {
        fn_8013B3F0(lbl_8053AB10);
        if ((((u8*)registerPtr)[0x17]>>3)&1) {
            u8* game=(u8*)lbl_8053AAF8;
            if ((!(u8)((u32)__cntlzw(11 - *(s32*)(game + 0x4c)) >> 5) && game[0x88]==0) || RendererFadeAlpha802F()<255) {
                if (self[0x130+player]==1)
                    fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],128,255,wave);
                else if (self[0x130+player]==2)
                    fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],0,192,wave);
                else fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],255,255,wave);
            }
        }
        u8* game=(u8*)lbl_8053AAF8;
        bool fade;
        if (*(s32*)(game+0x4c)==11) fade=true;
        else fade=game[0x88]==2;
        if (fade) {
            fn_8013B3F0(lbl_8053AB10);
            JGeometry::TBox2<f32> overlay((f32)rect[0],(f32)rect[1],(f32)(rect[0]+rect[2]),(f32)(rect[1]+rect[3]));
            fn_8013B004(&overlay,&JUtility::TColor(0,0,0,RendererFadeAlpha802F()));
        }
    }
    fn_803022C4((u8*)registerPtr,player,enabled,self[0x134+player]!=0);
    if (effect) {
        step=effect+1;
        fn_8013B3F0(lbl_8053AB10);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS,GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0,GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_POS,GX_POS_XYZ,GX_F32,0);
        GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_CLR0,(GXCompCnt)0,(GXCompType)5,0);
        GXSetChanCtrl((GXChannelID)4,GX_FALSE,GX_SRC_REG,GX_SRC_VTX,0,GX_DF_NONE,GX_AF_NONE);
        GXSetNumChans(1);
        GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD_NULL,GX_TEXMAP_NULL,(GXChannelID)4);
        GXSetTevColorIn(GX_TEVSTAGE0,GX_CC_ZERO,GX_CC_ZERO,GX_CC_ZERO,(GXTevColorArg)10);
        GXSetTevAlphaIn(GX_TEVSTAGE0,GX_CA_ZERO,GX_CA_ZERO,GX_CA_ZERO,(GXTevAlphaArg)6);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND,GX_BL_ONE,GX_BL_ZERO,(GXLogicOp)5);
        GXSetZMode(GX_FALSE,GX_LEQUAL,GX_FALSE);
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_ALWAYS,0,GX_AOP_AND,GX_ALWAYS,0);
        GXSetColorUpdate(GX_TRUE);GXSetAlphaUpdate(GX_FALSE);GXSetCullMode(GX_CULL_NONE);
        ((void(*)(s32,s32))GXSetPointSize)((s32)((f32)(viewport[2]*step*6)/lbl_80541584),(GXTexOffset)0);
        GXDrawDone();
        GXBegin((GXPrimitive)0xb8,GX_VTXFMT0,
            (s32)(lbl_80541588+lbl_8054158C/(f32)step)*(s32)(lbl_80541588+lbl_80541584/(f32)step));
        startX=step>>1;
        left=viewport[0];top=viewport[1];width=viewport[2];height=viewport[3];
        endX=startX+240;
        startY=startX+160;
        for (y=startX;y<startY;y+=step) {
            sampleY=(s32)(lbl_80541590*(f32)(height*y)+(f32)top);
            for (x=startX;x<endX;x+=step) {
                s32 sampleX=(s32)(lbl_80541594*(f32)(width*x)+(f32)left);
                ((void(*)(s32,s32,u32*))GXPeekARGB)(sampleX,sampleY,(u32*)pixel);
                GXWGFifo.f32=(f32)x;
                GXWGFifo.f32=(f32)y;
                GXWGFifo.f32=0.0f;
                GXWGFifo.u8=pixel[1];GXWGFifo.u8=pixel[2];GXWGFifo.u8=pixel[3];GXWGFifo.u8=pixel[0];
            }
        }
    }
    if (enabled && opacity<255) {
        fn_8013B3F0(lbl_8053AB10);
        f32 shadeTop,shadeLeft,right,bottom;
        bottom=(f32)(rect[1]+rect[3]);
        right=(f32)(rect[0]+rect[2]);
        shadeLeft=(f32)rect[0];
        shadeTop=(f32)rect[1];
        fn_8013B004(&JGeometry::TBox2<f32>(shadeLeft,shadeTop,right,bottom),&JUtility::TColor(0,0,0,255-opacity));
    }
    fn_8030DFE8(*(void**)((u8*)lbl_8053AB10+0x24),1);
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
extern "C" u32 lbl_8046F9F0[];
extern "C" f32 lbl_80541598;
static inline void bgEmitQuad(JGeometry::TVec3<f32>* pos, int px, int py, u16 tile) {
    f32 tx=(pos->x+(f32)(px*8))/128.0f;
    f32 ty=(pos->y+(f32)(py*8))/128.0f;
    u16 flags=tile&0xfff;
    u16 vertex=py*65+px;
    u16 b=vertex+1;
    u16 c=b+65;
    GXWGFifo.u16=vertex; GXWGFifo.u16=vertex; GXWGFifo.u16=flags;
    GXWGFifo.f32=tx; GXWGFifo.f32=ty;
    GXWGFifo.u16=b; GXWGFifo.u16=b; GXWGFifo.u16=flags^0x400;
    GXWGFifo.f32=0.0625f+tx; GXWGFifo.f32=ty;
    GXWGFifo.u16=c; GXWGFifo.u16=c; GXWGFifo.u16=flags^0xc00;
    GXWGFifo.f32=0.0625f+tx; GXWGFifo.f32=0.0625f+ty;
    c--;
    GXWGFifo.u16=c; GXWGFifo.u16=c; GXWGFifo.u16=flags^0x800;
    GXWGFifo.f32=tx; GXWGFifo.f32=0.0625f+ty;
}
static inline void bgDrawTile(u8* self, JGeometry::TVec3<f32>* pos, u16 id, int pal, int px0, int py0) {
    for(int sy=0;sy<2;sy++) {
        for(int sx=0;sx<2;sx++) {
            u16 tile=(*(u16**)(self+0x24))[id*4+sy*2+sx];
            if(((tile>>12)&15)==pal) {
                bgEmitQuad(pos, px0+sx, py0+sy, tile);
            }
        }
    }
}
#pragma opt_lifetimes on
extern "C" void fn_802FC268(u8* self, JGeometry::TVec3<f32>* pos, s32 a, u16* idx) {
    JGeometry::TVec3<f32> trans;
    GXTexObj texObj;
    Mtx m;
    s32 cnt[16];
    GXTlutObj tlut[16];
    trans.set(*pos);
    trans.y+=1024.0f*((f32)a-0.5f);
    trans.z+=1024.0f*((f32)a-0.5f);
    PSMTXTrans(m,trans.x,trans.y,trans.z);
    fn_8013B3CC(lbl_8053AB10,m);
    for(int i=0;i<16;i++) {
        GXInitTlutObj(&tlut[i],*(u8**)(self+0x18)+i*0x20,GX_TL_RGB5A3,16);
        GXLoadTlut(&tlut[i],lbl_8046F9F0[i]);
    }
    for(int i=0;i<16;i++) cnt[i]=0;
    for(int by=0;by<2;by++) {
        for(int bx=0;bx<2;bx++) {
            for(int y=0;y<16 && by*16+y<*(s32*)(self+0x2384)/2;y++) {
                for(int x=0;x<16 && bx*16+x<*(s32*)(self+0x2380)/2;x++) {
                    u16 id=idx[((by*2+bx)*16+y)*16+x];
                    if(id) {
                        for(int sy=0;sy<2;sy++) for(int sx=0;sx<2;sx++) cnt[((*(u16**)(self+0x24))[id*4+sy*2+sx]>>12)&15]++;
                    }
                }
            }
        }
    }
    for(int pal=0;pal<16;pal++) {
        if(cnt[pal]>0) {
            GXInitTexObjCI(&texObj,*(void**)(self+4),0x80,0x200,GX_TF_C4,GX_CLAMP,GX_CLAMP,GX_FALSE,lbl_8046F9F0[pal]);
            GXLoadTexObj(&texObj,GX_TEXMAP0);
            GXBegin(GX_QUADS,GX_VTXFMT0,cnt[pal]*4);
            for(int by=0;by<2;by++) {
                for(int bx=0;bx<2;bx++) {
                    for(int y=0;y<16 && by*16+y<*(s32*)(self+0x2384)/2;y++) {
                        for(int x=0;x<16 && bx*16+x<*(s32*)(self+0x2380)/2;x++) {
                            u16 id=idx[((by*2+bx)*16+y)*16+x];
                            if(id) {
                                bgDrawTile(self, pos, id, pal, bx*32+x*2, by*32+y*2);
                            }
                        }
                    }
                }
            }
        }
    }
}
extern "C" void fn_8013B438(void* mgr);
extern "C" void* GetAreaManager();
extern "C" void load__10JUTTextureF11_GXTexMapID(void* tex, s32 id);
extern "C" u32 lbl_805414E8;
extern "C" void fn_802FC80C(u8* this_) {
    s32 i;
    u8* mgr;
    bool flag;
    s32 idx;

    fn_8013B1E8(lbl_8053AB10);
    fn_8013B438(lbl_8053AB10);
    GXClearVtxDesc();
    GXSetVtxDesc((GXAttr)9, (GXAttrType)3);
    GXSetVtxDesc((GXAttr)0xb, (GXAttrType)3);
    GXSetVtxDesc((GXAttr)0xd, (GXAttrType)3);
    GXSetVtxDesc((GXAttr)0xe, (GXAttrType)1);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)9, (GXCompCnt)1, (GXCompType)4, 0);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)0xb, (GXCompCnt)0, (GXCompType)5, 0);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)0xd, (GXCompCnt)1, (GXCompType)4, 0);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)0xe, (GXCompCnt)1, (GXCompType)4, 0);
    GXSetArray((GXAttr)9, ((void**)(this_ + 0x100))[*(s32*)(this_ + 0x2388)], 0xc);
    GXSetArray((GXAttr)0xb, ((void**)(this_ + 0x108))[*(s32*)(this_ + 0x2388)], 4);
    GXSetArray((GXAttr)0xd, *(void**)(this_ + 0x110), 8);
    GXSetChanCtrl((GXChannelID)4, (GXBool)0, (GXColorSrc)0, (GXColorSrc)1, 0, (GXDiffuseFn)0, (GXAttnFn)2);
    GXSetNumChans(1);
    GXSetTexCoordGen2((GXTexCoordID)1, (GXTexGenType)1, (GXTexGenSrc)5, (GXTexMtx)0x3c, (GXBool)0, (GXPTTexMtx)0x7d);
    GXSetNumTexGens(2);
    GXSetTevOrder((GXTevStageID)0, (GXTexCoordID)0, (GXTexMapID)0, (GXChannelID)4);
    GXSetTevColorIn((GXTevStageID)0, (GXTevColorArg)0xf, (GXTevColorArg)0xc, (GXTevColorArg)0xa, (GXTevColorArg)8);
    GXSetTevAlphaIn((GXTevStageID)0, (GXTevAlphaArg)7, (GXTevAlphaArg)6, (GXTevAlphaArg)5, (GXTevAlphaArg)4);
    GXSetTevColorOp((GXTevStageID)0, (GXTevOp)0, (GXTevBias)2, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevAlphaOp((GXTevStageID)0, (GXTevOp)0, (GXTevBias)2, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)0, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevDirect((GXTevStageID)0);
    if (this_[0xe450] != 0) {
        mgr = (u8*)lbl_8053AAF8;
        if (mgr[0x7f] != 0) {
            flag = (*(s32*)(mgr + 0x4c) == 0x7 || *(s32*)(mgr + 0x4c) == 0x8 || *(s32*)(mgr + 0x4c) == 0x9 || *(s32*)(mgr + 0x4c) == 0x16 || *(s32*)(mgr + 0x4c) == 0xa || *(s32*)(mgr + 0x4c) == 0xb) ? true : false;
        } else {
            flag = (*(s32*)(mgr + 0x4c) == 0x7 || *(s32*)(mgr + 0x4c) == 0x8 || *(s32*)(mgr + 0x4c) == 0x9 || *(s32*)(mgr + 0x4c) == 0x16 || *(s32*)(mgr + 0x4c) == 0xa || *(s32*)(mgr + 0x4c) == 0xb || *(s32*)(mgr + 0x4c) == 0xc) ? true : false;
        }
        if (flag && *(void**)(mgr + 0x4) != NULL) {
            idx = *(s32*)((u8*)GetAreaManager() + 0x50);
        } else {
            idx = 0;
        }
        load__10JUTTextureF11_GXTexMapID(((void**)(this_ + 0xE428))[idx], 1);
        GXSetTevOrder((GXTevStageID)1, (GXTexCoordID)1, (GXTexMapID)1, (GXChannelID)0xff);
        GXSetTevColorIn((GXTevStageID)1, (GXTevColorArg)0xf, (GXTevColorArg)0, (GXTevColorArg)8, (GXTevColorArg)0xf);
        GXSetTevAlphaIn((GXTevStageID)1, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)0);
        GXSetTevColorOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)1);
        GXSetTevAlphaOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevSwapMode((GXTevStageID)1, (GXTevSwapSel)0, (GXTevSwapSel)0);
        GXSetTevDirect((GXTevStageID)1);
        GXSetTevOrder((GXTevStageID)2, (GXTexCoordID)0xff, (GXTexMapID)0xff, (GXChannelID)0xff);
        GXSetTevColorIn((GXTevStageID)2, (GXTevColorArg)0xf, (GXTevColorArg)0xc, (GXTevColorArg)2, (GXTevColorArg)0);
        GXSetTevAlphaIn((GXTevStageID)2, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)0);
        GXSetTevColorOp((GXTevStageID)2, (GXTevOp)1, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevAlphaOp((GXTevStageID)2, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevSwapMode((GXTevStageID)2, (GXTevSwapSel)0, (GXTevSwapSel)0);
        GXSetTevDirect((GXTevStageID)2);
        GXSetTevColor((GXTevRegID)2, *(GXColor*)&lbl_805414E8);
        GXSetTevOrder((GXTevStageID)3, (GXTexCoordID)0xff, (GXTexMapID)0xff, (GXChannelID)0xff);
        GXSetTevColorIn((GXTevStageID)3, (GXTevColorArg)5, (GXTevColorArg)1, (GXTevColorArg)0, (GXTevColorArg)2);
        GXSetTevAlphaIn((GXTevStageID)3, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)0);
        GXSetTevColorOp((GXTevStageID)3, (GXTevOp)8, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevAlphaOp((GXTevStageID)3, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
        GXSetTevSwapMode((GXTevStageID)3, (GXTevSwapSel)0, (GXTevSwapSel)0);
        GXSetTevDirect((GXTevStageID)3);
        GXSetNumTevStages(4);
    } else {
        GXSetNumTevStages(1);
    }
    GXSetNumIndStages(0);
    GXInvalidateVtxCache();
    GXSetCullMode((GXCullMode)0);
    for (i = 0; i <= 8; i++) {
        if (i < 4 && this_[i + 0x235c] != 0) {
            if (i == 0 && this_[0x2365] != 0) {
                GXSetAlphaCompare((GXCompare)2, 0xff, (GXAlphaOp)1, (GXCompare)0, 0);
                GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)1);
            } else {
                GXSetAlphaCompare((GXCompare)4, 0, (GXAlphaOp)0, (GXCompare)7, 0);
                GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)1);
            }
            fn_802FC268(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2368), i, *(u16**)(this_ + i * 4 + 0x28));
        } else if (i >= 4 && i < 8 && this_[i + 0x235c] != 0) {
            GXSetAlphaCompare((GXCompare)4, 0, (GXAlphaOp)0, (GXCompare)7, 0);
            GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)1);
            fn_802FC268(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2374), i - 4, *(u16**)(this_ + i * 4 + 0x28));
        } else if (this_[0x2365] != 0 && i == 8 && this_[0x235c] != 0) {
            GXSetAlphaCompare((GXCompare)1, 0xff, (GXAlphaOp)0, (GXCompare)4, 0);
            GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)0);
            fn_802FC268(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2368), 0, *(u16**)(this_ + 0x28));
        }
    }
}

#pragma dont_inline on
extern "C" s32 fn_8023E10C(s32);
extern "C" Vec* fn_8023E214(s32);
extern "C" Vec* fn_8023E32C(s32);
extern "C" void Camera_ProjectToScreen(void*, Vec*, s32, s32, Vec*);
extern "C" u8 fn_8022C8EC(s32);
extern "C" void fn_80433718(void*);
extern "C" void fn_80432AF8(void*);
extern "C" const f32 sincosTable___5JMath[];
extern "C" void* gSoundMgr;
extern "C" void PlayMenuSound(void*,s32,s32);
extern "C" const f32 lbl_8054159C, lbl_805415A0, lbl_805415A4;
extern "C" f32 lbl_805415A8;
extern "C" f32 lbl_805415AC, lbl_805415B0, lbl_805415B4, lbl_80541530;
#pragma dont_inline reset
static inline void WarpBounds802F(s32* dst, u8* pane, s32 off, s32 tx, s32 ty, f32 x, f32 y, f32 sx, f32 sy, const Vec& pos) {
    s32 w = *(f32*)(pane+off) * sx;
    s32 h = *(f32*)(pane+off+8) * sy;
    s32 cx = ((s32)*(f32*)(pane+off)-w)>>1;
    s32 cy = ((s32)*(f32*)(pane+off+8)-h)>>1;
    u8* point = pane + 0x40 + pane[0xa4]*12 + (off<0x80 ? 0 : 0x18);
    dst[0] = (pos.x+(f32)w*x)*(lbl_80541518-sx) + sx*((f32)tx+((f32)cx+*(f32*)point));
    dst[1] = (pos.y+(f32)h*y)*(lbl_80541518-sy) + sy*((f32)ty+((f32)cy+*(f32*)(point+4)));
    dst[2] = w;
    dst[3] = h;
}

struct HudTimers {
    u8 _pad[0x138];
    s32 timer[4];
};

#pragma dont_inline on
#pragma inline_depth(3)
#pragma inline_max_size(500)
#pragma inline_max_total_size(10000)
extern "C" void fn_802FCE74(u8* p) {
    const u8* table=lbl_8046F940;
    for(int i=0;i<4;i++) {
        s32* timer=(s32*)(p+0x138+i*4);
        if(p[0x12c+i] && !p[0x216] && *(s32*)(p+0x230)==*(s32*)(p+0x22c)) {
            if(*timer<40) {
                ++*timer;
                u32 mode=(*(u8*)((u8*)lbl_8053AAF8+0x83)>>(i*2))&3;
                if(((mode==2 && i==0)||(mode==1 && i==*(s32*)(p+0x230))) && !p[0x215]) {
                    PlayMenuSound(gSoundMgr,0x52,-1);
                    p[0x215]=1;
                }
            }
        } else if(*timer>0) {
            --*timer;
            if(p[0x215]==1) {
                s32 stage=*(s32*)((u8*)lbl_8053AAF8+0x4c);
                if(stage!=10 && stage!=12) PlayMenuSound(gSoundMgr,0x53,-1);
                p[0x215]=0;
            }
        }
        p[0x12c+i]=0;
    }
    p[0x216]=0;
    HudTimers* hud=(HudTimers*)p;
    if(*(s32*)(p+0x230)==-1 && *(s32*)(p+0x22c)!=-1 && (u32)((*(u8*)((u8*)lbl_8053AAF8+0x83)>>(*(s32*)(p+0x22c)*2))&3)==1)
        hud->timer[*(s32*)(p+0x22c)]=0;
    if(*(s32*)(p+0x230)==-1 || hud->timer[*(s32*)(p+0x230)]<=0) {
        s32 next=*(s32*)(p+0x22c);
        if(next==-1 || hud->timer[next]<=0) *(s32*)(p+0x230)=next;
    }
    *(s32*)(p+0x22c)=-1;
    p[0x248]=0;
    p[0x214]=0;
    f32 scale[4],other[4];
    const f32 kAngle=lbl_805415A8, kZero=lbl_805414F8;
    for(int i=0;i<4;i++) {
        f32 t=lbl_8054159C*(f32)(*(s32*)(p+0x138+i*4)-20);
        if(kZero>=t) t=kZero;
        f32 angle=kAngle*t;
        f32 v;
        if(angle<kZero) v=-sincosTable___5JMath[((s32)(lbl_805415A0*angle)&0x7ff)*2];
        else v=sincosTable___5JMath[((s32)(lbl_805415A4*angle)&0x7ff)*2];
        scale[i]=v; other[i]=scale[i];
        p[0x148+i]=0; p[0x14c+i]=0; p[0x210+i]=0;
    }
    if(*(u8*)((u8*)lbl_8053AAF8+0x7e)) {
        s32 width=lbl_80541584, height=lbl_8054158C;
        for(int i=0;i<4;i++) {
            if(*(s32*)(p+0x138+i*4)>0) {
                if(*(s32*)(p+0x230)==i) {
                    s32 actor=fn_8022EA0C(i);
                    Vec out;
                    Vec pos;
                    Vec* src;
                    if(fn_8023E10C(actor)<8) {src=fn_8023E214(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
                    else {src=fn_8023E32C(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
                    Camera_ProjectToScreen(*(void**)((u8*)lbl_8053AB10+0x24),&pos,0,0,&out);
                    f32 x=pos.x-lbl_80541580*(f32)(s32)(lbl_80541530*pos.x)<lbl_805415AC ? lbl_80541574 : lbl_805414F8;
                    f32 y=pos.y-lbl_805415B0*(f32)(s32)(lbl_805415B4*pos.y)<lbl_805414FC ? lbl_80541574 : lbl_805414F8;
                    {
    u8* pane=*(u8**)(p+0xfc);
    s32 w = *(f32*)((pane)+(0x70+pane[0xa4]*4)) * (scale[i]);
    s32 h = *(f32*)((pane)+(0x70+pane[0xa4]*4)+8) * (other[i]);
    p[0x214]=1;
    pane=*(u8**)(p+0xfc);
    s32 tx=((s16*)(table+0x40))[*(s32*)(p+0x234)];
    s32 ty=((s16*)(table+0x54))[*(s32*)(p+0x234)];
    s32 cx = ((s32)*(f32*)((pane)+(0x70+pane[0xa4]*4))-w)>>1;
    s32 cy = ((s32)*(f32*)((pane)+(0x70+pane[0xa4]*4)+8)-h)>>1;
    u8* point = (pane) + 0x40 + (pane)[0xa4]*12;
    ((s32*)(p+0x21c))[0] = ((out).x+(f32)w*(x))*(lbl_80541518-(scale[i])) + (scale[i])*((f32)(tx)+((f32)cx+*(f32*)point));
    ((s32*)(p+0x21c))[1] = ((out).y+(f32)h*(y))*(lbl_80541518-(other[i])) + (other[i])*((f32)(ty)+((f32)cy+*(f32*)(point+4)));
    ((s32*)(p+0x21c))[2] = w;
    ((s32*)(p+0x21c))[3] = h;
}
                    {
    u8* pane=*(u8**)(p+0xfc);
    s32 w = *(f32*)((pane)+(0x80+pane[0xa4]*4)) * (scale[i]);
    s32 h = *(f32*)((pane)+(0x80+pane[0xa4]*4)+8) * (other[i]);
    p[0x148+i]=1;
    *(s32*)(p+0x150+i*16)=0;*(s32*)(p+0x154+i*16)=0;
    *(s32*)(p+0x158+i*16)=width;*(s32*)(p+0x15c+i*16)=height;
    pane=*(u8**)(p+0xfc);
    s32 tx=((s16*)(table+0x40))[*(s32*)(p+0x234)];
    s32 ty=((s16*)(table+0x54))[*(s32*)(p+0x234)];
    s32 cx = ((s32)*(f32*)((pane)+(0x80+pane[0xa4]*4))-w)>>1;
    s32 cy = ((s32)*(f32*)((pane)+(0x80+pane[0xa4]*4)+8)-h)>>1;
    u8* point = (pane) + 0x58 + (pane)[0xa4]*12;
    ((s32*)(p+0x190+i*16))[0] = ((out).x+(f32)w*(x))*(lbl_80541518-(scale[i])) + (scale[i])*((f32)(tx)+((f32)cx+*(f32*)point));
    ((s32*)(p+0x190+i*16))[1] = ((out).y+(f32)h*(y))*(lbl_80541518-(other[i])) + (other[i])*((f32)(ty)+((f32)cy+*(f32*)(point+4)));
    ((s32*)(p+0x190+i*16))[2] = w;
    ((s32*)(p+0x190+i*16))[3] = h;
}
                    p[0x210+i]=1;
                } else if(!p[0x217+i]) {
                    u8* data=*(u8**)(p+0x11c+i*4)+8+((s32*)lbl_80506DD8)[i]*4;
                    s32 x=((s32)data[2]|((data[3]&1)<<8))-24;
                    s32 y=(s32)data[1]-32;
                    x=x>0?x:0;y=y>0?y:0;
                    x+=48;y+=40;
                    x=x>240?240:x;y=y>160?160:y;
                    x-=48;y-=40;
                    s32 h=*(s32*)(p+0x1dc+i*16);
                    s32 w=*(s32*)(p+0x1d8+i*16);
                    s32 sh=(f32)h*other[i],sw=(f32)w*scale[i];
                    p[0x148+i]=1;p[0x14c+i]=1;
                    *(s32*)(p+0x150+i*16)=x;*(s32*)(p+0x154+i*16)=y;
                    *(s32*)(p+0x158+i*16)=48;*(s32*)(p+0x15c+i*16)=48;
                    *(s32*)(p+0x190+i*16)=((w-sw)>>1)+*(s32*)(p+0x1d0+i*16);
                    *(s32*)(p+0x194+i*16)=((h-sh)>>1)+*(s32*)(p+0x1d4+i*16);
                    *(s32*)(p+0x198+i*16)=sw;*(s32*)(p+0x19c+i*16)=sh;
                }
            }
            p[0x217+i]=0;
        }
    } else if(*(s32*)(p+0x138)>0 && !fn_8022C8EC(0)) {
        s32 actor=fn_8022EA0C(0);
        Vec out,pos;
        Vec* src;
        if(fn_8023E10C(actor)<8){src=fn_8023E214(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}else {src=fn_8023E32C(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
        Camera_ProjectToScreen(*(void**)((u8*)lbl_8053AB10+0x24),&pos,0,0,&out);
        f32 x=pos.x-lbl_80541580*(f32)(s32)(lbl_80541530*pos.x)<lbl_805415AC ? lbl_80541574 : lbl_805414F8;
        f32 y=pos.y-lbl_805415B0*(f32)(s32)(lbl_805415B4*pos.y)<lbl_805414FC ? lbl_80541574 : lbl_805414F8;
        fn_80433718(*(void**)(p+0xfc));
        p[0x214]=1;
        {
        u8* pane=*(u8**)(p+0xfc);
        s32 w = *(f32*)((pane)+(0x70+pane[0xa4]*4)) * (scale[0]);
        s32 h = *(f32*)((pane)+(0x70+pane[0xa4]*4)+8) * (other[0]);
        u16 tag=0;
        bool sel;
        if(*(u8*)((u8*)lbl_8053AAF8+0x7f)) {s32 stage=*(s32*)((u8*)lbl_8053AAF8+0x4c);u8 flag=0;switch(stage){case 7:case 8:case 9:case 22:case 10:case 11:flag=1;}sel=flag!=0;}
        else {s32 stage=*(s32*)((u8*)lbl_8053AAF8+0x4c);u8 flag=0;switch(stage){case 7:case 8:case 9:case 22:case 10:case 11:case 12:flag=1;}sel=flag!=0;}
        if(sel)tag=*(u16*)(*(u8**)(p+0xfc)+0x9e);
        u8* camera=*(u8**)((u8*)lbl_8053AB10+0x24);
        if(!camera[0x7f4])camera[0x7f5]=1;
        pane=*(u8**)(p+0xfc);
        s32 tx=*(s16*)(table+0x68+pane[0xa4]*18+tag*2);
        s32 ty=*(s16*)(table+0x8c+pane[0xa4]*18+tag*2);
        s32 cx = ((s32)*(f32*)((pane)+(0x70+pane[0xa4]*4))-w)>>1;
        s32 cy = ((s32)*(f32*)((pane)+(0x70+pane[0xa4]*4)+8)-h)>>1;
        u8* point = (pane) + 0x40 + (pane)[0xa4]*12;
        ((s32*)(p+0x21c))[0] = ((out).x+(f32)w*(x))*(lbl_80541518-(scale[0])) + (scale[0])*((f32)(tx)+((f32)cx+*(f32*)point));
        ((s32*)(p+0x21c))[1] = ((out).y+(f32)h*(y))*(lbl_80541518-(other[0])) + (other[0])*((f32)(ty)+((f32)cy+*(f32*)(point+4)));
        ((s32*)(p+0x21c))[2] = w;
        ((s32*)(p+0x21c))[3] = h;
        {
        pane=*(u8**)(p+0xfc);
        s32 w = *(f32*)((pane)+(0x80+pane[0xa4]*4)) * (scale[0]);
        s32 h = *(f32*)((pane)+(0x80+pane[0xa4]*4)+8) * (other[0]);
        p[0x148]=1;*(s32*)(p+0x150)=0;*(s32*)(p+0x154)=0;
        *(s32*)(p+0x158)=(s32)lbl_80541584;*(s32*)(p+0x15c)=(s32)lbl_8054158C;
        pane=*(u8**)(p+0xfc);
        s32 tx=*(s16*)(table+0x68+pane[0xa4]*18+tag*2);
        s32 ty=*(s16*)(table+0x8c+pane[0xa4]*18+tag*2);
        s32 cx = ((s32)*(f32*)((pane)+(0x80+pane[0xa4]*4))-w)>>1;
        s32 cy = ((s32)*(f32*)((pane)+(0x80+pane[0xa4]*4)+8)-h)>>1;
        u8* point = (pane) + 0x58 + (pane)[0xa4]*12;
        ((s32*)(p+0x190))[0] = ((out).x+(f32)w*(x))*(lbl_80541518-(scale[0])) + (scale[0])*((f32)(tx)+((f32)cx+*(f32*)point));
        ((s32*)(p+0x190))[1] = ((out).y+(f32)h*(y))*(lbl_80541518-(other[0])) + (other[0])*((f32)(ty)+((f32)cy+*(f32*)(point+4)));
        ((s32*)(p+0x190))[2] = w;
        ((s32*)(p+0x190))[3] = h;
        }
        }
        p[0x210]=1;
    }
    if(p[0x214])fn_80432AF8(*(void**)(p+0xfc));
    else {u8* pane=*(u8**)(p+0xfc);*(u16*)(pane+0xa0)=0xffff;pane[0xa4]=0;}
    *(s32*)(p+0x2394)+=1;
    if(*(s32*)(p+0x2394)>=10) {
        *(s32*)(p+0x2394)=0;
        *(s32*)(p+0x2390)+=1;
        if(*(s32*)(p+0x2390)>=4)*(s32*)(p+0x2390)=0;
        u8* dest=*(u8**)(p+8)+0x200;
        u8* src=*(u8**)(p+0x238c)+*(s32*)(p+0x2390)*64;
        for(int i=0;i<64;i++)*dest++=*src++;
    }
}
#pragma dont_inline reset
extern "C" f32 lbl_80541524;
static inline f32 WarpSqrt802F(f32 x) {
    f32 y;
    if(x>0.0f) {
        // The estimate is used in single precision, without a rounding step.
        y=((f32 (*)(f32))__frsqrte)(x);
        f32 root=y*x;
        y=3.0f-root*y;
        y=y*root;
        y*=0.5f;
    } else {
        y=x;
    }
    return y;
}
static inline f32 WarpCos802F(f32 angle) {
    if(angle<0.0f) angle=-angle;
    return sincosTable___5JMath[(((s32)(5.688889f*angle))&0x7ff)*2+1];
}
static inline f32 WarpSin802F(f32 angle) {
    if(angle<0.0f) return -sincosTable___5JMath[(((s32)(-5.688889f*angle))&0x7ff)*2];
    return sincosTable___5JMath[(((s32)(5.688889f*angle))&0x7ff)*2];
}
static inline f32 WarpSwing802F(f32 angle) {
    return angle<0.0f ? -sincosTable___5JMath[(((s32)(-5.688889f*angle))&0x7ff)*2]
                      : sincosTable___5JMath[(((s32)(5.688889f*angle))&0x7ff)*2];
}
struct WarpLine802F {
    WarpLine802F(const JGeometry::TVec3<f32>& origin,const JGeometry::TVec3<f32>& direction) {
        start.set(origin);
        dir.set(direction);
    }
    JGeometry::TVec3<f32> start;
    JGeometry::TVec3<f32> dir;
};
static inline f32 WarpLineDistance802F(const JGeometry::TVec3<f32>& point,const WarpLine802F& line) {
    JGeometry::TVec3<f32> delta;delta.sub(point,line.start);
    f32 length=line.dir.squared(), projection=line.dir.dot(delta), distance=delta.squared();
    f32 squared=(length*distance-projection*projection)/length;
    if(squared<=0.0f) return squared;
    f32 inv=__frsqrte(squared);
    return squared*(0.5f*inv*(3.0f-squared*(inv*inv)));
}
#pragma dont_inline on
extern "C" f32 lbl_805415FC, lbl_80541600, lbl_80541604, lbl_80541608, lbl_8054160C, lbl_805415DC;
extern "C" f32 lbl_805415B8, lbl_805415BC, lbl_805415C0, lbl_805415C8, lbl_805415C4, lbl_805415E0;
extern "C" f32 lbl_8054151C, lbl_805415A8, lbl_805415B8, lbl_805415BC, lbl_805415C0, lbl_805415C8, lbl_805415C4, lbl_805415E0, lbl_805415CC, lbl_805415D0, lbl_805415D4, lbl_805415D8, lbl_805415DC, lbl_805415E4, lbl_805415E8, lbl_805415EC, lbl_805415F0, lbl_805415F4, lbl_805415F8;
extern "C" f32 lbl_805415FC, lbl_80541600, lbl_80541604, lbl_80541608, lbl_8054160C;
#pragma dont_inline reset
#pragma opt_lifetimes off
extern "C" void fn_802FDDD4(u8* this_) {
    *(s32*)(this_ + 0x2388) = *(s32*)(this_ + 0x2388) + 1;
    if (*(s32*)(this_ + 0x2388) >= 2) {
        *(s32*)(this_ + 0x2388) = 0;
    }
    Vec* row = ((Vec**)(this_ + 0x100))[*(s32*)(this_ + 0x2388)];
    for (s32 i = 0; i <= *(s32*)(this_ + 0x2384); i++) {
        f32 y = 8.0f * i;
        for (s32 j = 0; j <= *(s32*)(this_ + 0x2380); j++, row++) {
            row->x = 8.0f * j;
            row->y = y;
            row->z = 0.0f;
        }
    }
    *(s32*)(this_ + 0xc21c) = 0;
    Vec* v;
    for (s32 k = 0; k < 16; k++) {
        Tu802F5040Effect& e = ((Tu802F5040Effects*)this_)->entries[k];
        if (!e.type) continue;
        JGeometry::TVec3<f32> center;
        center.sub(e.pos, *(JGeometry::TVec3<f32>*)(this_ + 0x2368));
        v = *(Vec**)(this_ + *(s32*)(this_ + 0x2388) * 4 + 0x100) + 65;
        switch (e.type) {
        case 2: {
            f32 time = e.timer / 60.0f;
            f32 radius, width, amp;
            width = 96.0f * e.a;
            amp = 0.25f * (e.b * time);
            radius = 4.0f * ((1.0f - time) * width);
            f32 low = radius - width, high = width + radius;
            if (low > 0.0f) low *= low;
            high *= high;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    f32 squared = delta.squared();
                    f32 d = squared;
                    if (low < squared && high > squared) {
                        if (squared > 0.0f) d = WarpSqrt802F(squared);
                        f32 x = width - __fabsf(d - radius);
                        v->z += x * amp * -WarpCos802F(180.0f * x / 96.0f);
                    }
                }
                v++;
            }
            break;
        }
        case 1: {
            f32 amp = 8.0f * (e.b * WarpSqrt802F(e.timer / 5.0f));
            f32 radius = 48.0f * e.a;
            f32 rate = 180.0f / radius;
            f32 limit = radius * radius;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    f32 d = delta.squared();
                    if (d < limit) v->z += amp * (-1.0f - WarpCos802F(rate * WarpSqrt802F(d)));
                }
                v++;
            }
            break;
        }
        case 3: {
            f32 t = e.timer / 18.0f;
            f32 amp = 0.7f * (t * (t * (e.b * WarpSwing802F(3000.0f * WarpSqrt802F(1.0f - t)))));
            if (amp < 0.0f) amp *= 0.5f;
            f32 width = 40.0f * e.a;
            f32 rate, length;
            length = 2.0f * width;
            rate = 180.0f / width;
            JGeometry::TVec3<f32> normal;
            normal.cross(e.direction, JGeometry::TVec3<f32>(0.0f, 0.0f, 1.0f));
            normal.normalize();
            WarpLine802F line1(center, e.direction);
            WarpLine802F line2(center, normal);
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> point(v->x, v->y, 0.0f), delta;
                    delta.sub(point, center);
                    if (delta.dot(e.direction) > 0.0f) {
                        f32 side = WarpLineDistance802F(point, line1);
                        if (side < width) {
                            f32 along = WarpLineDistance802F(point, line2);
                            if (along < length) {
                                JGeometry::TVec3<f32> shift;
                                shift.set(e.direction);
                                shift *= amp * ((length - along) * (1.0f + WarpCos802F(side * rate)));
                                *(JGeometry::TVec3<f32>*)v += shift;
                            }
                        }
                    }
                }
                v++;
            }
            break;
        }
        case 5: {
            f32 radius = 36.0f * e.a;
            f32 amp = 8.0f * e.b;
            f32 rate = 180.0f / radius;
            f32 limit = radius * radius;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    f32 d = delta.squared();
                    if (d < limit) v->z += amp * (1.0f + WarpCos802F(rate * WarpSqrt802F(d)));
                }
                v++;
            }
            break;
        }
        case 6: {
            f32 amp = 32.0f * (e.b * WarpSqrt802F(e.timer / 300.0f));
            f32 radius = 128.0f * e.a;
            f32 rate = 90.0f / radius;
            f32 limit = radius * radius;
            f32 low = 0.6f * radius, high = 0.8f * radius;
            f32 lowLimit = low * low, highLimit = high * high;
            f32 outer = 0.2f * amp;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    f32 d = delta.squared();
                    if (!(d < limit)) continue;
                    if (d < lowLimit) {
                        v->z += amp * -WarpCos802F(rate * (1.6666666f * WarpSqrt802F(d)));
                    } else if (d > highLimit) {
                        f32 angle = rate * (10.0f * (WarpSqrt802F(d) - high));
                        v->z += outer * (0.5f * (1.0f + WarpCos802F(angle)));
                    } else {
                        v->z += outer * WarpSin802F(rate * (5.0f * (WarpSqrt802F(d) - low)));
                    }
                }
                v++;
            }
            if (e.timer == 290) fn_802F601C((Tu802F5040Effects*)this_, &e.pos.x, 2, 0, 1.0f, 1.0f);
            break;
        }
        default:
            break;
        }
        ++*(s32*)(this_ + 0xc21c);
        e.timer--;
        if (e.timer == 0) e.type = 0;
    }
    Vec* vertex = ((Vec**)(this_ + 0x100))[*(s32*)(this_ + 0x2388)];
    u8* color = ((u8**)(this_ + 0x108))[*(s32*)(this_ + 0x2388)];
    for (s32 i = 0; i <= *(s32*)(this_ + 0x2384); i++) {
        if (!i) {
            for (s32 j = 0; j <= *(s32*)(this_ + 0x2380); j++, vertex++, color += 4) {
                color[0] = 128; color[1] = 128; color[2] = 128; color[3] = 128;
            }
            continue;
        }
        for (s32 j = 0; j <= *(s32*)(this_ + 0x2380); j++, vertex++, color += 4) {
            if (!j) {
                color[0] = 128; color[1] = 128; color[2] = 128; color[3] = 128;
                continue;
            }
            f32 slope = 0.5f * ((vertex->z - vertex[-1].z) + (vertex->z - (vertex - *(s32*)(this_ + 0x2380))[-1].z));
            if (slope >= 0.1f || slope <= -0.1f) {
                f32 length = WarpSqrt802F(2.0f * (slope * slope + 1.0f));
                f32 light = (1.0f + slope) / length - 0.70710677f;
                if (light > 0.0f) light *= 2.0f;
                s32 c = JGeometry::TUtilf::clamp(56.0f * light + 128.0f, 0.0f, 255.0f);
                color[0] = c; color[1] = c; color[2] = c; color[3] = 128;
            } else {
                color[0] = 128; color[1] = 128; color[2] = 128; color[3] = 128;
            }
        }
    }
    DCStoreRange(((Vec**)(this_ + 0x100))[*(s32*)(this_ + 0x2388)], 0xc60c);
    DCStoreRange(((u8**)(this_ + 0x108))[*(s32*)(this_ + 0x2388)], 0x4204);
}
#pragma opt_lifetimes on
// Scale of a sprite that shrinks from `scale` to 1 as `ratio` goes to 1.
static inline f32 SpriteFadeScale802F(f32 scale, f32 ratio) { return scale - (scale - 1.0f) * ratio; }
static inline void SpriteMatrixSet802F(MtxPtr m, const void* __restrict src) { JMath::gekko_ps_copy12(m, src); }
static inline void SpriteMatrixScale802F(MtxPtr m, f32 s) {
    m[0][0] *= s; m[1][0] *= s; m[2][0] *= s;
    m[0][1] *= s; m[1][1] *= s; m[2][1] *= s;
    m[0][2] *= s; m[1][2] *= s; m[2][2] *= s;
    m[0][3] *= s; m[1][3] *= s; m[2][3] *= s;
}
#pragma opt_propagation off
extern "C" void fn_802FEE68(Tu802F5040Tbl* base) {
    u8* p;
    s32 i;
    f32 ratio;
    MtxPtr orig;
    Mtx m;

    i = 0xff;
    p = (u8*)base + 0x9b64;
    do {
        if (*(s32*)(p + 0x2398) > 0) {
            ratio = (f32)*(s32*)(p + 0x2398) / (f32)*(s32*)(p + 0x239c);
            p[0x23d0] = p[0x242c];
            p[0x23d1] = p[0x242d];
            p[0x23d2] = p[0x242e];
            p[0x23d3] = (u8)(int)((f32)p[0x242f] * ratio);
            p[0x23d4] = p[0x2430];
            p[0x23d5] = p[0x2431];
            p[0x23d6] = p[0x2432];
            p[0x23d7] = (u8)(int)((f32)p[0x2433] * ratio);
            if (1.0f != *(f32*)(p + 0x23a0)) {
                const void* __restrict src = *(MtxPtr*)(p + 0x23d8);
                orig = (MtxPtr)src;
                SpriteMatrixSet802F(m, src);
                SpriteMatrixScale802F(m, SpriteFadeScale802F(*(f32*)(p + 0x23a0), ratio));
                *(MtxPtr*)(p + 0x23d8) = m;
            }
            if (*(u32*)(p + 0x23b0) != 0) {
                fn_802F86CC(base, p + 0x23a4, *(s32*)(p + 0x23b0), *(u32*)(p + 0x23b4), p + 0x23c0, 1.0f, 1.0f);
            } else if (*(u32*)(p + 0x23b8) != 0) {
                fn_802F745C(base, p + 0x23a4, *(s32*)(p + 0x23b8), p + 0x23c0);
            } else if (*(u32*)(p + 0x23bc) != 0) {
                fn_802F6CF4(base, p + 0x23a4, *(s32*)(p + 0x23bc), p + 0x23c0);
            }
            if (1.0f != *(f32*)(p + 0x23a0)) {
                *(MtxPtr*)(p + 0x23d8) = orig;
            }
        }
        i--;
        p -= 0x9c;
    } while (i >= 0);
}
#pragma opt_propagation reset
// Draws the selection box around player i's sprite when it is the selected one (or all are).
static inline bool SpriteSelectBox802F(u8* p, s32 i) {
    if (p[0x214] != 0) {
        s32 sel = *(s32*)(p + 0x230);
        if (i == sel || sel == -1) {
            fn_80432750(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, (f32)*(s32*)(p + 0x21c), (f32)*(s32*)(p + 0x220), (f32)*(s32*)(p + 0x224), (f32)*(s32*)(p + 0x228));
            return true;
        }
    }
    return false;
}
// Fade effect level and alpha of player i's sprite.
static inline void SpritePlayerFade802F(s32 i, u32& effect, s32& alpha) {
    effect = 0;
    alpha = 0xff;
    if (fn_80301D30(i) == 1) {
        effect = (u32)gPlayerFadeLevel[i] >> 1;
    } else if (fn_80301D30(i) == 2) {
        if (AnimTable_IsField0xe0LessThan3(lbl_8053AD30, fn_8030AAF4(i)) != 0 || ((s32*)lbl_80506D88)[i] == ((s32*)lbl_80506D98)[i]) {
            alpha = (0x10 - gPlayerFadeLevel[i]) * 0x10;
            if (alpha > 0xff) {
                alpha = 0xff;
            }
        }
    }
}
// Draws the four players' sprites; true when the selection box was drawn.
static inline bool SpriteDrawPlayers802F(u8* p) {
    bool drew = false;
    for (s32 i = 0; i < 4; i++) {
        if (p[i + 0x148] != 0 && *(s32*)((u8*)lbl_8053AAF8 + 0x4c) != 0xc) {
            if (p[0x214] != 0) {
                s32 sel = *(s32*)(p + 0x230);
                if (i == sel || sel == -1) {
                    fn_80432750(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, (f32)*(s32*)(p + 0x21c), (f32)*(s32*)(p + 0x220), (f32)*(s32*)(p + 0x224), (f32)*(s32*)(p + 0x228));
                    drew = true;
                }
            }
            u32 effect;
            s32 alpha;
            SpritePlayerFade802F(i, effect, alpha);
            fn_802FB69C(p, i, *(s32*)(p + 0x11c + i * 4), p + 0x150 + i * 0x10, p + 0x190 + i * 0x10, *(bool*)(p + i + 0x210), effect, (u8)alpha);
        }
    }
    return drew;
}
static inline void SpriteSelectFrame802F(void* obj, u32 all, s32 x, s32 y, s32 w, s32 h) {
    fn_80432750(obj, all, (f32)x, (f32)y, (f32)w, (f32)h);
}
#define SEL802F *(s32*)(p + 0x230)
#define DRAW802F(NAME, TOP, BOX, AFTER) \
static inline bool NAME(u8* p) { \
    TOP \
    bool drew = false; \
    for (s32 i = 0; i < 4; i++) { \
        if (p[i + 0x148] != 0 && *(s32*)((u8*)lbl_8053AAF8 + 0x4c) != 0xc) { \
            if (p[0x214] != 0) { BOX } \
            u32 effect; \
            s32 alpha; \
            SpritePlayerFade802F(i, effect, alpha); \
            fn_802FB69C(p, i, *(s32*)(p + 0x11c + i * 4), p + 0x150 + i * 0x10, p + 0x190 + i * 0x10, *(bool*)(p + i + 0x210), effect, (u8)alpha); \
        } \
    } \
    AFTER \
}
#define F802F (f32)*(s32*)(p + 0x21c), (f32)*(s32*)(p + 0x220), (f32)*(s32*)(p + 0x224), (f32)*(s32*)(p + 0x228)
#define S802F *(s32*)(p + 0x21c), *(s32*)(p + 0x220), *(s32*)(p + 0x224), *(s32*)(p + 0x228)
DRAW802F(SpriteDrawA, , s32 sel = SEL802F; if (i == sel || sel == -1) { SpriteSelectFrame802F(*(void**)(p + 0xfc), sel == -1, S802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawB, s32 sel;, sel = SEL802F; if (i == sel || sel == -1) { fn_80432750(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, F802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawC, , if (i == SEL802F || SEL802F == -1) { SpriteSelectFrame802F(*(void**)(p + 0xfc), SEL802F == -1, S802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawD, , if (i == SEL802F || SEL802F == -1) { u32 all = SEL802F == -1; fn_80432750(*(void**)(p + 0xfc), all, F802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawE, , s32 sel = SEL802F; if (i == sel || sel == -1) { u32 all = sel == -1; fn_80432750(*(void**)(p + 0xfc), all, F802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawF, , if (i == SEL802F || SEL802F == -1) { fn_80432750(*(void**)(p + 0xfc), (-1 - SEL802F) ? 0 : 1, F802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawG, , if (i == SEL802F || SEL802F == -1) { SpriteSelectFrame802F(*(void**)(p + 0xfc), (-1 - SEL802F) ? 0 : 1, S802F); drew = true; }, return drew;)
DRAW802F(SpriteDrawH, , s32 sel = SEL802F; if (i == sel || sel == -1) { SpriteSelectFrame802F(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, S802F); drew = true; }, return drew;)
static inline void SpriteSelectRect802F(void* obj, BOOL all, const s32* r) {
    s32 x = r[0], y = r[1], w = r[2], h = r[3];
    fn_80432750(obj, all, (f32)x, (f32)y, (f32)w, (f32)h);
}
static inline void SpriteSelectSel802F(u8* p, s32 sel) {
    s32 x = *(s32*)(p + 0x21c), y = *(s32*)(p + 0x220), w = *(s32*)(p + 0x224), h = *(s32*)(p + 0x228);
    fn_80432750(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, (f32)x, (f32)y, (f32)w, (f32)h);
}
static inline void SpriteSelectAll802F(u8* p, BOOL all) {
    s32 x = *(s32*)(p + 0x21c), y = *(s32*)(p + 0x220), w = *(s32*)(p + 0x224), h = *(s32*)(p + 0x228);
    fn_80432750(*(void**)(p + 0xfc), all, (f32)x, (f32)y, (f32)w, (f32)h);
}
static inline void SpriteSelectRev802F(void* obj, f32 h, f32 w, f32 y, f32 x, BOOL all) {
    fn_80432750(obj, all, x, y, w, h);
}
static inline void SpriteSelectRevS802F(void* obj, BOOL all, s32 h, s32 w, s32 y, s32 x) {
    fn_80432750(obj, all, (f32)x, (f32)y, (f32)w, (f32)h);
}
static inline void SpriteDrawPlayer802F(u8* self, s32 player, s32 regs, u8* rect, u8* viewport, bool enabled, s32 effect, u8 opacity) {
    fn_802FB69C(self, player, regs, rect, viewport, enabled, effect, opacity);
}
#define DRAWX802F(NAME, BOX) \
static inline bool NAME(u8* p) { \
    bool drew = false; \
    for (s32 i = 0; i < 4; i++) { \
        if (p[i + 0x148] != 0 && *(s32*)((u8*)lbl_8053AAF8 + 0x4c) != 0xc) { \
            if (p[0x214] != 0) { s32 sel = SEL802F; if (i == sel || sel == -1) { BOX drew = true; } } \
            u32 effect; \
            s32 alpha; \
            SpritePlayerFade802F(i, effect, alpha); \
            SpriteDrawPlayer802F(p, i, *(s32*)(p + 0x11c + i * 4), p + 0x150 + i * 0x10, p + 0x190 + i * 0x10, *(bool*)(p + i + 0x210), effect, (u8)alpha); \
        } \
    } \
    return drew; \
}
#define R802F(o) (f32)*(s32*)(p + o)
#define I802F(o) *(s32*)(p + o)
DRAWX802F(SpriteDrawI, SpriteSelectRect802F(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, (s32*)(p + 0x21c));)
DRAWX802F(SpriteDrawJ, SpriteSelectAll802F(p, (-1 - sel) ? 0 : 1);)
DRAWX802F(SpriteDrawK, SpriteSelectSel802F(p, sel);)
DRAWX802F(SpriteDrawL, SpriteSelectRev802F(*(void**)(p + 0xfc), R802F(0x228), R802F(0x224), R802F(0x220), R802F(0x21c), (-1 - sel) ? 0 : 1);)
DRAWX802F(SpriteDrawM, SpriteSelectRevS802F(*(void**)(p + 0xfc), (-1 - sel) ? 0 : 1, I802F(0x228), I802F(0x224), I802F(0x220), I802F(0x21c));)
extern "C" void fn_802FF0EC(u8* p) {
    if (SpriteDrawPlayers802F(p)) {
        fn_80432638(*(void**)(p + 0xfc));
    }
    p[0xbf98] = 0;
}

extern "C" void fn_802FF2D8(u8* this_) {
    s32 i;
    u8* p;
    u8* e;
    p = this_;
    for (i = 0; i < *(s32*)(this_ + 0xe424); i++) {
        e = p + 0xd324;
        if (*(u32*)(e + 0xc) != 0) {
            fn_802F86CC((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0xc), *(u32*)(e + 0x10), e + 0x1c, lbl_80541518, lbl_80541518);
        } else if (*(u32*)(e + 0x14) != 0) {
            fn_802F745C((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x14), e + 0x1c);
        } else if (*(u32*)(e + 0x18) != 0) {
            fn_802F6CF4((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x18), e + 0x1c);
        }
        p += 0x88;
    }
    *(s32*)(this_ + 0xe424) = 0;
    fn_802FEE68((Tu802F5040Tbl*)this_);
}

extern "C" void fn_802FF3B0(u8* this_) {
    if (this_[0xe451] != 0 && *(u32*)((u8*)lbl_8053AAF8 + 0x4) != 0) {
        fn_802FA3FC(this_);
    }
}

extern "C" void fn_802FF3F0(u8* this_) {
    struct V2 { u32 x, y; void set(u32 a, u32 b) { x = a; y = b; } };
    struct R { V2 i, f; R() {} R(u32 a, u32 b, u32 c, u32 d) { i.set(a, b); f.set(c, d); } };
    s32 i;
    u8* p;
    u8* e;
    if (this_[0x248] != 0 && *(u32*)(this_ + 0x254) != 0) {
        *(R*)(*(u8**)((u8*)lbl_8053AB10 + 0x24) + 0x144) = *(R*)(this_ + 0x24c);
    } else {
        struct RO { u8 pad[4]; u16 w; u16 h; };
        struct VM { u8 pad[4]; RO* ro; u16 getW() const { return ro->w; } u16 getH() const { return ro->h; } };
        R rect(0, 0, ((VM*)sManager__8JUTVideo)->getW(), ((VM*)sManager__8JUTVideo)->getH());
        u8* mgr = *(u8**)((u8*)lbl_8053AB10 + 0x24);
        *(R*)(mgr + 0x144) = rect;
    }
    fn_802FC80C(this_);
    p = this_;
    for (i = 0; i < *(s32*)(this_ + 0xd320); i++) {
        e = p + 0xc220;
        if (*(u32*)(e + 0xc) != 0) {
            fn_802F86CC((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0xc), *(u32*)(e + 0x10), e + 0x1c, lbl_80541518, lbl_80541518);
        } else if (*(u32*)(e + 0x14) != 0) {
            fn_802F745C((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x14), e + 0x1c);
        } else if (*(u32*)(e + 0x18) != 0) {
            fn_802F6CF4((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x18), e + 0x1c);
        }
        p += 0x88;
    }
    *(s32*)(this_ + 0xd320) = 0;
}

extern "C" void fn_802FA3FC(void* mgr);
extern void* lbl_8053AAF8;
extern "C" void fn_802FA3FC(void* mgr);
extern "C" void fn_802FF548(void* mgr) {
    SpriteMgr_Reset(mgr);
}

extern "C" void fn_802FDDD4(u8* this_);
extern "C" void fn_802FCE74(u8* this_);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" void fn_802FF568(u8* this_) {
    u8* p;
    s32 i;
    bool f;
    s32 k;
    fn_802FDDD4(this_);
    if (((u8*)lbl_8053AAF8)[0x7f] != 0) {
        u8 flag = *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 7 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 8 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 9 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xb;
        f = flag != 0;
    } else {
        u8 flag = *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 7 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 8 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 9 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xb || *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xc;
        f = flag != 0;
    }
    if (f == 1) fn_802FCE74(this_);
    p = this_;
    for (i = 0; i < 0x100; i++) {
        if (*(s32*)(p + 0x2398) > 0) --*(s32*)(p + 0x2398);
        p += 0x9c;
    }
    this_[0xbf98] = 1;
    this_[0xe461] = 1;
    if (((u8*)lbl_8053AAF8)[0x7f] == 0) {
        s32 j = 0;
        k = 0;
        for (; j < 4; j++) {
            if (Player_IsEnabled(j) != 0 && ((((u8*)lbl_8053AAF8)[0x83] >> k) & 3U) == 2) {
                this_[0xe461] = 0;
                return;
            }
            k += 2;
        }
    }
}

static inline void SetRect802F(s32* rect, s32 x, s32 y, s32 w, s32 h) {
    rect[0] = x;
    rect[1] = y;
    rect[2] = w;
    rect[3] = h;
}
extern "C" f32 lbl_80541528;
extern "C" f32 lbl_8054152C;
extern "C" f32 lbl_80541530;
extern "C" f32 lbl_80541538;
extern "C" f32 lbl_8054153C;
extern "C" f32 lbl_80541610;
extern "C" f32 lbl_80541614;
// Resets sprite state and initializes tile UVs, viewport rectangles, and palette textures.
extern "C" void SpriteMgr_Reset(void* manager) {
    s32 corner;
    s32 layer;
    s32 textureBank;
    s32 palette;
    s32 groupIndex;
    s32 slot;
    s32 tileIndex;
    u8* group;
    u8* spriteManager = (u8*)manager;

    for (groupIndex = 0; groupIndex < 4; groupIndex++) {
        spriteManager[0x235c + groupIndex] = 0;
        spriteManager[0x2360 + groupIndex] = 0;
    }
    spriteManager[0x2364] = 0;
    spriteManager[0x2365] = 1;
    *(f32*)(spriteManager + 0x2368) = *(f32*)(spriteManager + 0x236c) = *(f32*)(spriteManager + 0x2370) = 0.0f;
    *(f32*)(spriteManager + 0x2374) = *(f32*)(spriteManager + 0x2378) = *(f32*)(spriteManager + 0x237c) = 0.0f;
    *(s32*)(spriteManager + 0x2380) = 0x40;
    *(s32*)(spriteManager + 0x2384) = 0x40;
    group = spriteManager;
    for (groupIndex = 0; groupIndex < 0x20; groupIndex++) {
        for (slot = 0; slot < 8; slot++) {
            *(s32*)(group + 0x2398 + slot * 0x9c) = 0;
        }
        group += 0x4e0;
    }
    spriteManager[0xbf98] = 0;
    *(s32*)(spriteManager + 0x2388) = 0;
    for (int effectIndex = 0; effectIndex < 0x10; effectIndex++) {
        *(s32*)(spriteManager + 0xbf9c + effectIndex * 0x28) = 0;
    }
    for (int row = 0; row < 0x40; row++) {
        for (int col = 0; col < 0x10; col++) {
            tileIndex = row * 0x10 + col;
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2] = 0.0078125f * (8.0f * (f32)col + 0.501f);
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 1] = 0.001953125f * (8.0f * (f32)row + 0.501f);
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x800] = 6.98f / 128.0f + ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2];
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x801] = ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 1];
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x1000] = ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2];
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x1001] = 6.98f / 512.0f + ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 1];
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x1800] = 6.98f / 128.0f + ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2];
            ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 0x1801] = 6.98f / 512.0f + ((f32*)*(u8**)(spriteManager + 0x110))[tileIndex * 2 + 1];
        }
    }
    *(s32*)(spriteManager + 0xc21c) = 0;
    *(s32*)(spriteManager + 0xd320) = 0;
    *(s32*)(spriteManager + 0xe424) = 0;
    fn_802FDDD4(spriteManager);
    for (corner = 0; corner < 4; corner++) {
        spriteManager[0x12c + corner] = 0;
        *(s32*)(spriteManager + corner * 4 + 0x138) = 0;
        spriteManager[0x148 + corner] = 0;
        spriteManager[0x14c + corner] = 0;
        spriteManager[0x210 + corner] = 0;
        SetRect802F((s32*)(spriteManager + corner * 0x10 + 0x1d0),
                    (corner & 1) ? *(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 4) - 0x60 : 0x18,
                    (corner & 2) ? *(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 6) - 0x90 : 0x48,
                    0x48, 0x48);
        spriteManager[0x217 + corner] = 0;
    }
    spriteManager[0x216] = 0;
    spriteManager[0x214] = 0;
    spriteManager[0x215] = 0;
    *(s32*)(spriteManager + 0x22c) = -1;
    *(s32*)(spriteManager + 0x230) = -1;
    *(s32*)(spriteManager + 0x234) = 0;
    spriteManager[0x248] = 0;
    spriteManager[0xe450] = 1;
    spriteManager[0xe451] = 1;
    *(f32*)(spriteManager + 0xe458) = 1.8f;
    *(f32*)(spriteManager + 0xe45c) = -0.25f;
    *(s32*)(spriteManager + 0x2390) = 0;
    *(s32*)(spriteManager + 0x2394) = 0;
    spriteManager[0xe461] = 1;
    for (layer = 0; layer < 3; layer++) {
        for (textureBank = 0; textureBank < 4; textureBank++) {
            for (palette = 0; palette < 0x10; palette++) {
                GXInitTlutObj((GXTlutObj*)(spriteManager + 0x25c + layer * 0x300 + textureBank * 0xc0 + palette * 0xc),
                              *(u8**)(spriteManager + 0xc8 + (layer * 4 + textureBank) * 4) + palette * 0x20, GX_TL_RGB5A3, 0x10);
                GXInitTexObjCI((GXTexObj*)(spriteManager + 0xb5c + layer * 0x800 + textureBank * 0x200 + palette * 0x20),
                               *(void**)(spriteManager + 0x88 + textureBank * 4), 0x100, 0x100, GX_TF_C4, GX_CLAMP,
                               GX_CLAMP, 0, ((u32*)lbl_8046F940)[palette]);
            }
        }
    }
}

extern "C" void* fn_802FFBF8(void* self, s16 flag) {
    struct VObj { virtual void Delete(s32); };
    u8* p = (u8*)self;
    if (p != NULL) {
        *(u8**)p = lbl_804AA858;
        __dt__10JUTTextureFv(*(void**)(p + 0xE454), 1);
        {
            u8* q; s32 i;
            i = 9; q = p + 0x24;
            do { __dt__10JUTTextureFv(*(void**)(q + 0xE428), 1); q -= 4; } while (--i >= 0);
        }
        {
            s32 i = 3; u8* q = p + 0xC;
            do { __dl__FPv(*(void**)(q + 0x11C)); q -= 4; } while (--i >= 0);
        }
        if (*(void**)(p + 0x110) != NULL) {
            __dla__FPv((u8*)*(void**)(p + 0x110) - 0x10);
        }
        {
            s32 i = 1; u8* q = p + 0x4;
            do {
                if (*(void**)(q + 0x108) != NULL) __dla__FPv((u8*)*(void**)(q + 0x108) - 0x10);
                if (*(void**)(q + 0x100) != NULL) __dla__FPv((u8*)*(void**)(q + 0x100) - 0x10);
                q -= 4;
            } while (--i >= 0);
        }
        __dla__FPv(*(void**)(p + 0xF8));
        {
            s32 i = 3; u8* q = p + 0xC;
            do {
                __dla__FPv(*(void**)(q + 0xC8));
                __dla__FPv(*(void**)(q + 0x98));
                __dla__FPv(*(void**)(q + 0x88));
                q -= 4;
            } while (--i >= 0);
        }
        {
            s32 i = 15; u8* q = p + 0x3C;
            do { __dla__FPv(*(void**)(q + 0x48)); q -= 4; } while (--i >= 0);
        }
        {
            s32 i = 3; u8* q = p + 0xC;
            do {
                __dla__FPv(*(void**)(q + 0x38));
                __dla__FPv(*(void**)(q + 0x28));
                q -= 4;
            } while (--i >= 0);
        }
        __dla__FPv(*(void**)(p + 0x24));
        {
            s32 i = 2; u8* q = p + 0x8;
            do {
                __dla__FPv(*(void**)(q + 0x18));
                __dla__FPv(*(void**)(q + 0xC));
                q -= 4;
            } while (--i >= 0);
        }
        {
            s32 i = 1; u8* q = p + 0x4;
            do { __dla__FPv(*(void**)(q + 0x4)); q -= 4; } while (--i >= 0);
        }
        if (*(VObj**)(p + 0xFC) != NULL) {
            (*(VObj**)(p + 0xFC))->Delete(1);
        }
        *(void**)(p + 0xFC) = NULL;
        __dl__FPv(*(void**)(p + 0x238C));
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_8043395C(void* p);
extern "C" char lbl_804711D4[];
extern "C" char lbl_804711E4[];
// Construct the sprite renderer and allocate its geometry buffers, textures, and GBA window.
extern "C" void* fn_802FFDEC(u8* renderer, JKRHeap* heap) {
    s32 bufferIndex;
    s32 vertexBuffer;
    s32 slotIndex;
    s32 filterIndex;
    char textureName[32];

    *(u8**)renderer = lbl_804AA858;
    __construct_array(renderer + 0x150, (void*)fn_803004C0, 0, 0x10, 4);
    __construct_array(renderer + 0x190, (void*)fn_803004C0, 0, 0x10, 4);
    __construct_array(renderer + 0x1d0, (void*)fn_803004C0, 0, 0x10, 4);
    __construct_array(renderer + 0x2398, (void*)fn_803003AC, 0, 0x9c, 0x100);
    __construct_array(renderer + 0xbf9c, (void*)fn_803003A8, 0, 0x28, 0x10);
    __construct_array(renderer + 0xc220, (void*)fn_8030029C, 0, 0x88, 0x20);
    __construct_array(renderer + 0xd324, (void*)fn_8030029C, 0, 0x88, 0x20);
    heap->getTotalFreeSize();
    for (bufferIndex = 0; bufferIndex < 2; bufferIndex++) {
        *(void**)(renderer + 0x4 + bufferIndex * 4) = ::operator new[](0x8000, heap, 0x20);
    }
    for (bufferIndex = 0; bufferIndex < 3; bufferIndex++) {
        *(void**)(renderer + 0xc + bufferIndex * 4) = ::operator new[](0x200, heap, 0x20);
        *(void**)(renderer + 0x18 + bufferIndex * 4) = ::operator new[](0x200, heap, 0x20);
    }
    *(void**)(renderer + 0x24) = ::operator new[](0x2000, heap, 0x20);
    for (bufferIndex = 0; bufferIndex < 4; bufferIndex++) {
        *(void**)(renderer + 0x28 + bufferIndex * 4) = ::operator new[](0x2000, heap, 0x20);
        *(void**)(renderer + 0x38 + bufferIndex * 4) = ::operator new[](0x2000, heap, 0x20);
    }
    for (bufferIndex = 0; bufferIndex < 16; bufferIndex++) {
        *(void**)(renderer + 0x48 + bufferIndex * 4) = ::operator new[](0x2000, heap, 0x20);
    }
    for (bufferIndex = 0; bufferIndex < 4; bufferIndex++) {
        *(void**)(renderer + 0x88 + bufferIndex * 4) = ::operator new[](0x8000, heap, 0x20);
    }
    for (bufferIndex = 0; bufferIndex < 12; bufferIndex++) {
        *(void**)(renderer + 0x98 + bufferIndex * 4) = ::operator new[](0x200, heap, 0x20);
        *(void**)(renderer + 0xc8 + bufferIndex * 4) = ::operator new[](0x200, heap, 0x20);
    }
    *(void**)(renderer + 0xf8) = ::operator new[](0x8000, heap, 0x20);
    for (vertexBuffer = 0; vertexBuffer < SPRITE_VERTEX_BUFFER_COUNT; vertexBuffer++) {
        *(JGeometry::TVec3<f32>**)(renderer + SPRITE_POSITION_BUFFERS + vertexBuffer * 4) = new (heap, 0) JGeometry::TVec3<f32>[SPRITE_POSITION_COLOR_CAPACITY];
        *(JUtility::TColor**)(renderer + SPRITE_COLOR_BUFFERS + vertexBuffer * 4) = new (heap, 0) JUtility::TColor[SPRITE_POSITION_COLOR_CAPACITY];
    }
    *(JGeometry::TVec2<f32>**)(renderer + SPRITE_TEXCOORD_BUFFER) = new (heap, 0) JGeometry::TVec2<f32>[SPRITE_TEXCOORD_CAPACITY];
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        *(void**)(renderer + 0x11c + slotIndex * 4) = ::operator new(0x68, heap, 0);
    }
    for (filterIndex = 0; filterIndex < SPRITE_FILTER_TEXTURE_COUNT; filterIndex++) {
        sprintf(textureName, lbl_804711D4, filterIndex == 0 ? 1 : filterIndex);
        *(JUTTexture**)(renderer + SPRITE_FILTER_TEXTURES + filterIndex * 4) = new (heap, 0) JUTTexture(
            (ResTIMG*)(*(Tu802F5040ResMgr**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, textureName));
    }
    *(JUTTexture**)(renderer + SPRITE_CIRCLE_TEXTURE) = new (heap, 0) JUTTexture(
        (ResTIMG*)(*(Tu802F5040ResMgr**)((u8*)lbl_8053AAF8 + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, lbl_804711E4));
    {
        void* gbaWindow = ::operator new(0xb0, heap, 0);
        if (gbaWindow != NULL) {
            gbaWindow = fn_8043395C(gbaWindow);
        }
        *(void**)(renderer + SPRITE_GBA_WINDOW) = gbaWindow;
    }
    *(void**)(renderer + 0x238c) = ::operator new[](0x100, heap, 0x20);
    return renderer;
}

extern "C" void fn_8030029C(u8* p) {
    *(s32*)(p + 0x2c) = -1;
    *(s32*)(p + 0x30) = -1;
    for (int i = 0; (u8)i < 0x10; i += 8) {
        p[(u8)(i + 0) + 0x1c] = i + 0;
        p[(u8)(i + 1) + 0x1c] = i + 1;
        p[(u8)(i + 2) + 0x1c] = i + 2;
        p[(u8)(i + 3) + 0x1c] = i + 3;
        p[(u8)(i + 4) + 0x1c] = i + 4;
        p[(u8)(i + 5) + 0x1c] = i + 5;
        p[(u8)(i + 6) + 0x1c] = i + 6;
        p[(u8)(i + 7) + 0x1c] = i + 7;
    }
    *(s32*)(p + 0x2c) = -1;
    *(s32*)(p + 0x30) = 0;
    *(s32*)(p + 0x34) = 0;
    p[0x38] = 0;
    p[0x39] = 0;
    p[0x3a] = 0;
    p[0x3b] = 1;
    p[0x3c] = 1;
    p[0x3d] = 0;
    p[0x3e] = 0;
    p[0x3f] = 0;
    p[0x40] = 0;
    p[0x41] = 0;
    p[0x42] = 1;
    *(s32*)(p + 0x44) = 3;
    p[0x48] = 1;
    p[0x49] = 0;
    p[0x4a] = 0;
    *(s32*)(p + 0x4c) = -1;
    *(s32*)(p + 0x50) = 0;
    *(s32*)(p + 0x54) = 2;
}

extern "C" void fn_803003A8(void) {}

extern "C" void fn_803003AC(void* p) {
    u8* b = (u8*)p;
    *(s32*)(b + 0x38) = -1;
    *(s32*)(b + 0x3c) = -1;
    for (int i = 0; (u8)i < 0x10; i += 8) {
        b[(u8)(i + 0) + 0x28] = i + 0;
        b[(u8)(i + 1) + 0x28] = i + 1;
        b[(u8)(i + 2) + 0x28] = i + 2;
        b[(u8)(i + 3) + 0x28] = i + 3;
        b[(u8)(i + 4) + 0x28] = i + 4;
        b[(u8)(i + 5) + 0x28] = i + 5;
        b[(u8)(i + 6) + 0x28] = i + 6;
        b[(u8)(i + 7) + 0x28] = i + 7;
    }
    *(s32*)(b + 0x38) = -1;
    *(s32*)(b + 0x3c) = 0;
    *(s32*)(b + 0x40) = 0;
    b[0x44] = 0;
    b[0x45] = 0;
    b[0x46] = 0;
    b[0x47] = 1;
    b[0x48] = 1;
    b[0x49] = 0;
    b[0x4a] = 0;
    b[0x4b] = 0;
    b[0x4c] = 0;
    b[0x4d] = 0;
    b[0x4e] = 1;
    *(s32*)(b + 0x50) = 3;
    b[0x54] = 1;
    b[0x55] = 0;
    b[0x56] = 0;
    *(s32*)(b + 0x58) = -1;
    *(s32*)(b + 0x5c) = 0;
    *(s32*)(b + 0x60) = 2;
    *(s32*)(b + 0x94) = -1;
    *(s32*)(b + 0x98) = -1;
}

extern "C" void fn_803004C0(void) {}

void __sinit_tu_802F5040_cpp() {}

extern "C" void __register_global_object(void*, void*, void*);
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" u8 memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[0x10];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" u8 memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[0x10];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" u8 memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[0x10];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" u8 memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[0x10];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" u8 memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[0x10];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" u8 memPool___30JASPoolAllocObject_9JAIStream[0x10];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" u8 memPool___35JASPoolAllocObject_13JAISoundChild[0x10];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" u8 memPool___27JASPoolAllocObject_6JAISeq[0x10];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" u8 memPool___26JASPoolAllocObject_5JAISe[0x10];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" u8 lbl_804D69B8[];
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "sdk/stl/math.h"
#include "JSystem/JGeometry/Box.h"

