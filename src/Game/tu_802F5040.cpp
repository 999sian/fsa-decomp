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
extern "C" void SpriteDraw_SetupGX(void*, u8*);
extern "C" void SpriteDraw_LoadMatrix(void*, f32*, u8*, u8*, f32);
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
extern "C" f32 lbl_80541510;
extern "C" f32 lbl_80541514;
extern "C" f32 sSpriteDrawOne;

extern void* gGraphicsMgr;
extern "C" void GraphicsMgr_LoadModelMatrix(void* mgr, void* mtx);
extern "C" void GraphicsMgr_SelectPNMTX8(void* mgr);
extern void* sManager__8JUTVideo;
extern "C" void fn_802FC80C(u8* this_);
static inline void WarpMatrixSet802F(MtxPtr m, f32 xx, f32 yx, f32 zx, f32 tx, f32 xy, f32 yy, f32 zy, f32 ty, f32 xz, f32 yz, f32 zz, f32 tz) {
    m[0][0]=xx; m[0][1]=yx; m[0][2]=zx; m[0][3]=tx;
    m[1][0]=xy; m[1][1]=yy; m[1][2]=zy; m[1][3]=ty;
    m[2][0]=xz; m[2][1]=yz; m[2][2]=zz; m[2][3]=tz;
}
extern "C" u8 SpriteRenderer_BuildGridMatrix(u8* this_, f32* src, MtxPtr mtx);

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
extern "C" u8* gGameOver;
static inline u8 RendererFadeAlpha802F() {
    return gGameOver ? gGameOver[0x5c] : 0;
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

extern void* gGameContext;
static inline u8 RendererStage11_802F() {
    return *(s32*)((u8*)gGameContext+0x4c)==11;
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
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u8 AnimTable_IsField0xe0LessThan3(void* table, s32 slot);

extern void* gPadState;
extern u8 gPlayerFadeLevel[4];
extern u8 lbl_80506D88[];
extern u8 lbl_80506D98[];
extern void* gGameContext;
extern "C" f32 SpriteDraw_HeightToScale(f32 x);
static inline f32 SpriteDepthScale802F(f32 x) {
    f32 a = lbl_805414FC;
    f32 v = (x >= lbl_80541500) ? lbl_80541500 : x;
    return a / (a - v);
}
static inline u8 SpriteDepthEnabled802F(u8* ent) {
    u8 flag = *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x20) + 0xe461);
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
extern "C" void Graphics_SetupTexturedDraw(void* mgr);
static inline int Tu802F93F4_c5(int v) {
    f32 f = __fmadds((f32)v, sSpriteDrawOne, lbl_805414F8);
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
        GraphicsMgr_LoadModelMatrix(gGraphicsMgr, modelMatrix);
        origin[0] = origin[1] = origin[2] = lbl_805414F8;
    } else {
        GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
        f32 x=position[0];
        f32 y=position[1];
        f32 z=position[2];
        origin[0]=x;
        origin[1]=y+depthOffset;
        origin[2]=z+depthOffset;
    }
    Graphics_SetupTexturedDraw(gGraphicsMgr);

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
extern "C" s32 ResolveLinkedPlayerIndex(s32 idx);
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
                    *(s32*)(lbl_80506DD8 + ((s32)n << 2)) = ResolveLinkedPlayerIndex(n);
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
extern "C" void SpriteRenderer_ResolveGridTransform(u8* renderer, f32* __restrict position, u8* params, f32* outPos, u8** outParams, MtxPtr matrix, u8* scratch) {
    // Follow the background grid with a local matrix or just its interpolated height.
    if (params == NULL || *(s32*)(params + 0x38) == SPRITE_GRID_MATRIX) {
        if (SpriteRenderer_BuildGridMatrix(renderer, position, matrix) != 0) {
            if (params != NULL) {
                *(ActorDrawParam*)scratch = *(ActorDrawParam*)params;
                if (((ActorDrawParam*)scratch)->mMatrix != NULL) {
                    PSMTXConcat(((ActorDrawParam*)scratch)->mMatrix, matrix, matrix);
                }
            }
            ((ActorDrawParam*)scratch)->mMatrix = matrix;
            *outParams = scratch;
        } else {
            *outParams = params;
        }
        f32 x = position[0];
        f32 y = position[1];
        outPos[0] = x;
        f32 z = position[2];
        outPos[1] = y;
        outPos[2] = z;
    } else if (*(s32*)(params + 0x38) == SPRITE_GRID_HEIGHT) {
        f32 z = position[2];
        f32 height = z;
        if (*(s32*)(renderer + SPRITE_GRID_ACTIVITY) > 0) {
            f32 originX;
            f32 x;
            x = position[0];
            originX = *(f32*)(renderer + SPRITE_BG_ORIGIN_X);
            if (x >= originX && x < 8.0f * (f32)*(s32*)(renderer + SPRITE_BG_WIDTH_TILES) + originX) {
                f32 originY;
                f32 y;
                y = position[1];
                originY = *(f32*)(renderer + SPRITE_BG_ORIGIN_Y);
                if (y >= originY && y < 8.0f * (f32)*(s32*)(renderer + SPRITE_BG_HEIGHT_TILES) + originY) {
                    int column;
                    int row;
                    f32 dy;
                    f32 dx;
                    dx = x - originX;
                    dy = y - originY;
                    y = 0.125f;
                    column = (s32)(y * dx);
                    row = (s32)(y * dy);
                    x = 1.0f;
                    f32 fx = y * (dx - 8.0f * (f32)column);
                    f32 fy = y * (dy - 8.0f * (f32)row);
                    u8* bufferSlot = renderer;
                    bufferSlot += *(s32*)(renderer + SPRITE_BG_BUFFER_INDEX) * 4;
                    Vec* cell = &(*(Vec(**)[SPRITE_BG_VERTICES_PER_ROW])(bufferSlot + SPRITE_POSITION_BUFFERS))[row][column];
                    dy = 1.0f - fx;
                    height += (x - fy) * (cell[0].z * dy + cell[1].z * fx)
                            + fy * (dy * cell[SPRITE_BG_VERTICES_PER_ROW].z + fx * cell[SPRITE_BG_VERTICES_PER_ROW + 1].z);
                }
            }
        }
        f32 x = position[0];
        f32 y = position[1];
        z += height;
        outPos[0] = x;
        outPos[1] = y;
        outPos[2] = z;
        *outParams = params;
    } else {
        f32 x = position[0];
        f32 y = position[1];
        outPos[0] = x;
        f32 z = position[2];
        outPos[1] = y;
        outPos[2] = z;
        *outParams = params;
    }
}
#pragma pop
// Interpolate the warp grid position and orientation for a point inside the sprite area.
extern "C" u8 SpriteRenderer_BuildGridMatrix(u8* spriteSystem, f32* point, MtxPtr outMatrix) {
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
extern "C" f32 SpriteDraw_HeightToScale(f32 x) {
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
// Queue a background warp-grid distortion effect into the first free slot (of 16), or overwrite
// the active slot with the shortest remaining timer; normalizes `direction` for gust effects (type 3).
extern "C" void SpriteMgr_AddWarpEffect(Tu802F5040Effects* spriteMgr, f32* position, s32 effectType, f32* __restrict direction, f32 radiusScale, f32 amplitude) {
    enum {
        WARP_EFFECT_SLOT_COUNT = 16,
        WARP_EFFECT_IMPACT = 1,
        WARP_EFFECT_SHOCKWAVE = 2,
        WARP_EFFECT_GUST = 3,
        WARP_EFFECT_INVERTED_BUMP = 4,
        WARP_EFFECT_BUMP = 5,
        WARP_EFFECT_CRATER = 6,
        WARP_DURATION_IMPACT = 5,
        WARP_DURATION_SHOCKWAVE = 60,
        WARP_DURATION_GUST = 18,
        WARP_DURATION_BUMP = 1,
        WARP_DURATION_CRATER = 300
    };
    f32 invLength;
    f32 posZ;
    f32 posY;
    f32 posX;
    u8* cursor;
    s32 shortestTimer;
    s32 shortestSlot;
    s32 slot;
    s32 index;
    Tu802F5040Effect* effect;
    u8* entryBase;

    cursor = (u8*)spriteMgr;
    shortestTimer = -1;
    shortestSlot = 0;
    slot = -1;
    for (index = 0; index < WARP_EFFECT_SLOT_COUNT; index++) {
        // Offset 0xBF9C (type) and 0xBFAC (timer) expressed as +0x10000 - 0x4064 / 0x4054.
        entryBase = cursor + 0x10000;
        if (*(s32*)(entryBase - 0x4064) == 0) {
            slot = index;
            break;
        }
        if (shortestTimer < 0 || shortestTimer > *(s32*)(entryBase - 0x4054)) {
            shortestTimer = *(s32*)(entryBase - 0x4054);
            shortestSlot = index;
        }
        cursor += sizeof(Tu802F5040Effect);
    }
    if (slot < 0) {
        slot = shortestSlot;
    }

    posX = position[0];
    posY = position[1];
    posZ = position[2];
    effect = &spriteMgr->entries[slot];
    effect->type = effectType;
    effect->pos.set(posX, posY, posZ);
    effect->a = radiusScale;
    effect->b = amplitude;

    switch (effectType) {
    case WARP_EFFECT_SHOCKWAVE:
        effect->timer = WARP_DURATION_SHOCKWAVE;
        break;
    case WARP_EFFECT_IMPACT:
        effect->timer = WARP_DURATION_IMPACT;
        break;
    case WARP_EFFECT_GUST: {
        effect->timer = WARP_DURATION_GUST;
        effect->direction.set(*(JGeometry::TVec3<f32>*)direction);
        f32 squaredLength = effect->direction.squared();
        if (squaredLength <= JGeometry::TUtilf::epsilon()) {
            return;
        }
        if (squaredLength <= 0.0f) {
            invLength = squaredLength;
        } else {
            invLength = Tu802F5040_invSqrtStep(squaredLength);
        }
        effect->direction.scale(invLength);
        break;
    }
    case WARP_EFFECT_INVERTED_BUMP:
        effect->type = WARP_EFFECT_BUMP;
        effect->a = -effect->a;
        effect->timer = WARP_DURATION_BUMP;
        break;
    case WARP_EFFECT_BUMP:
        effect->timer = WARP_DURATION_BUMP;
        break;
    case WARP_EFFECT_CRATER:
        effect->timer = WARP_DURATION_CRATER;
        break;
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
extern "C" void* gGameContext;
extern const u32 paletteTluts802F[16] = {         // 0x0000
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
// Handheld screen offsets by position: with several players, then alone by pane size.
extern const s16 paneOffsetX802F[10] = {          // 0x0040
    0, -119, 0, 123, -119, 123, -119, 0, 123, 0,
};
extern const s16 paneOffsetY802F[10] = {          // 0x0054
    0, -107, -107, -107, 0, 0, 70, 70, 70, 0,
};
extern const s16 soloPaneOffsetX802F[2][9] = {    // 0x0068
    { 0, -119, 0, 123, -119, 123, -119, 0, 123 },
    { 0, -195, 0, 210, -195, 210, -195, 0, 210 },
};
extern const s16 soloPaneOffsetY802F[2][9] = {    // 0x008c
    { 0, -107, -107, -107, 0, 0, 70, 70, 70 },
    { 0, -163, -163, -163, 0, 0, 123, 123, 123 },
};
// TODO: scrollTables802F only holds the place of the 0x1570 bytes before the sprite tables: its values are not
// written yet.
extern const u8 scrollTables802F[0x1570] = {1};   // 0x00b0 PLACEHOLDER
// Sprites: the texture map by palette parity and priority, the TLUT by palette, the size in tiles by shape and size.
// G4SE01 selects maps 4 through 7 for even palettes and 0 through 3 for odd palettes.
extern const u32 spriteTexMaps802F[8] = {         // 0x1620
    4, 5, 6, 7, 0, 1, 2, 3,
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
static inline int TrailMinInt802F(int a, int b) {
    return a < b ? a : b;
}
static inline u8 TrailMinU8_802F(int a, int b) {
    return a < b ? a : b;
}
static inline s32 TrailMinU322F(u32 a, u32 b) {
    return a < b ? a : b;
}
#pragma push
#pragma opt_lifetimes off
extern "C" u8 fn_802F6800(u8* this_, f32* __restrict src, s32 param_3, s32 param_4, s32 param_5, s32 param_6, u8* __restrict param_7) {
    struct { s32 kind; } values;
    SpriteTrails802F* self = (SpriteTrails802F*)this_;
    const TrailDrawRec802F* rec = (const TrailDrawRec802F*)param_7;
    BOOL done = FALSE;
    values.kind = rec->trail;
    s32 interval = trailInterval802F[values.kind];
    if (self->enabled && (u32)(param_3 + param_5 + param_6) % interval == *(s32*)((u8*)gGameContext + 0x5c) % interval) {
        for (s32 i = 0; i < 0x100; i++) {
            SpriteTrail802F* trail = &self->trails[i];
            if (trail->timer == 0) {
                trail->timer = trailTime802F[values.kind];
                trail->scale = trailScale802F[rec->trail];
                const u8* mul = trailMulColor802F[values.kind];
                const u8* add = trailAddColor802F[values.kind];
                const int max = 255;
                u8 a = rec->mulA * mul[3] / max;
                trail->time = trail->timer;
                trail->x = src[0];
                trail->y = src[1];
                trail->z = src[2];
                s32 b = rec->mulB * mul[2] / max;
                s32 g = rec->mulG * mul[1] / max;
                s32 r = rec->mulR * mul[0] / max;
                trail->data = param_3;
                trail->frame = param_4;
                trail->timg = param_5;
                trail->tiles = param_6;
                trail->mulColor.set(r, g, b, a);
                u8 alpha = TrailMin802F(rec->addA + add[3], max);
                u8 blue = TrailMin802F(rec->addB + add[2], max);
                u8 green = TrailMin802F(rec->addG + add[1], max);
                u8 red = TrailMin802F(rec->addR + add[0], max);
                trail->addColor.r = red;
                trail->addColor.b = blue;
                trail->addColor.g = green;
                trail->addColor.a = alpha;
                trail->rec = *rec;
                void* matrix = *(void**)(param_7 + 0x18);
                trail->rec.b2c = 0;
                const u8 frameIndex = rec->b1d - 1;
                trail->rec.b2d = 1;
                trail->rec.b2e = 0;
                trail->rec.trail = -1;
                trail->rec.w38 = 0;
                trail->rec.b1c = rec->b1c;
                trail->rec.b1d = frameIndex;
                if (matrix != 0) {
                    JMath::gekko_ps_copy12(trail->mtx, matrix);
                    trail->rec.mtx = trail->mtx;
                } else if (sSpriteDrawOne != trail->scale) {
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
#pragma pop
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
extern "C" void SpriteMgr_DrawTileMap(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr) {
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
Graphics_SetupTexturedDraw(gGraphicsMgr);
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
        mgr = (u8*)gGameContext;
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
// The double-buffered 65x65 warp grid inside the sprite manager.
struct WarpGrid802F {
    u8 pad0[0x100];
    Vec* positions[2];
    GXColor* colors[2];
    u8 pad110[0x2368-0x110];
    f32 originX,originY,originZ;
    u8 pad2374[0x2388-0x2374];
    s32 current;
};
static inline void WarpGridOffset802F(const WarpGrid802F* grid,s32 vertex,s32 vertexColor,f32 depth,f32 u,f32 v,f32 s,f32 t) {
    vertex+=(s32)grid->positions[grid->current];
    vertexColor+=(s32)grid->colors[grid->current];
    const Vec& position=*(const Vec*)vertex;
    const GXColor& color=*(const GXColor*)vertexColor;
    f32 y=position.y+grid->originY;
    f32 x=position.x+grid->originX;
    f32 z=position.z+depth;
    u8 r=color.r,g=color.g,b=color.b,a=color.a;
    GXPosition3f32(x,depth+y,z);
    GXColor4u8(r,g,b,a);
    GXTexCoord2f32(u,v);
    GXTexCoord2f32(s,t);
}
extern "C" u8 fn_802DCD0C(void*);
extern "C" f32 lbl_80541540;
extern "C" f32 lbl_80541544;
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
#pragma opt_lifetimes on
extern "C" void Sprite_DrawTexture(Tu802F5040Tbl* base, void* elem, s32 a, void* __restrict ptr) {
    f32 origin[3];
    f32 x,y,cosine,sine;

    u8* img;
    struct Flag { bool value; operator bool() const { return value; } } useTex, requested;
    s32 countX,countY;
    f32 f30,f31,w,h,f27,f26;
    if(!((u8*)base)[0x2364]) return;
    if(((u8*)ptr) && ((u8*)ptr)[0x21]) {if(fn_802F654C(((u8*)base),((f32*)elem),0,0,(s32)((u8*)a),0,((u8*)ptr))) return;}
    if(((u8*)ptr) && ((u8*)ptr)[0x22]) {if(fn_802F6298(((u8*)base),(Vec*)((f32*)elem),0,0,(s32)((u8*)a),0,((u8*)ptr))) return;}
    JUTTexture texture((ResTIMG*)((u8*)a));

    useTex.value=false;
    img=(u8*)texture.mTexInfo;
    w=(f32)(s32)*(u16*)(img+2);
    h=(f32)(s32)*(u16*)(img+4);
    requested=useTex;if(((u8*)ptr)&&((u8*)ptr)[0x24])requested.value=true;
    if(requested&&((u8*)base)[0xe450])useTex.value=true;
    Graphics_SetupTexturedDraw(gGraphicsMgr);
    texture.load((GXTexMapID)0);
    fn_802F5040(((f32*)elem),((u8*)ptr),origin);
    f27=((f32*)elem)[0]-(f30=0.5f*w);
    f26=((f32*)elem)[1]-(f31=0.5f*h);
    if(((u8*)ptr)) {
        if(*(void**)(((u8*)ptr)+0x18)) {
            f27+=((f32*)*(u8**)(((u8*)ptr)+0x18))[3];
            f26+=((f32*)*(u8**)(((u8*)ptr)+0x18))[7];
        }
    }
    f27/=128.0f;
    f26/=128.0f;

if(((u8*)ptr)&&((u8*)ptr)[0x23]&&!*(void**)(((u8*)ptr)+0x18)&&!fn_802DCD0C(GetAreaManager())) {
struct Point { f32 x, y; } screen;
screen.x = ((f32*)elem)[0];
screen.y = ((f32*)elem)[1] - ((f32*)elem)[2];
x = screen.x; y = screen.y;u8* mgr=(u8*)GetAreaManager();
bool inside=false;if(x>=*(f32*)(mgr+0xcc)&&y>=*(f32*)(mgr+0xd0)&&x<*(f32*)(mgr+0xd4)&&y<*(f32*)(mgr+0xd8))inside=true;
if(inside){
countX=0.125f*w;countY=0.125f*h;
f32 unitU=8.0f/w,unitV=8.0f/h;
origin[0]-=f30;origin[1]-=f31;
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
u8* mgr=(u8*)gGameContext;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(((u8*)base)+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)2,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)255);
GXSetTevColorIn((GXTevStageID)2,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)2,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)2,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)2,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)2,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)2);GXSetNumTevStages(3);}
GXBegin((GXPrimitive)0x80,(GXVtxFmt)0,countX*countY*4);
f32 oz=origin[2],oy=origin[1],ox=origin[0];
const WarpGrid802F* grid=(const WarpGrid802F*)base;
for(int row=0;row<countY;row++){
f32 v=(f32)row*unitV;
int y=0.125f*((((f32)(row*8)+oy)-oz)-grid->originY);
if(y<0)y=0;else if(y>64)y=64;
f32 t=(f32)(row*8)/128.0f+f26,nextT=0.0625f+t;
int baseRow=y*65;
int x;
f32 py;
int red, alpha, green, blue;
for(int col=0;col<countX;col++){
f32 u=(f32)col*unitU;
x=0.125f*((f32)(col*8)+ox-grid->originX);
if(x<0)x=0;else if(x>64)x=64;
f32 ss=(f32)(col*8)/128.0f+f27,nextS=0.0625f+ss;
{
const Vec& pos = *(grid->positions[grid->current] + baseRow + x);
const GXColor& clr = *(grid->colors[grid->current] + baseRow + x);
py = grid->originY + pos.y;
f32 px = pos.x + grid->originX;
f32 pz = oz + pos.z;
red = clr.r; green = clr.g; blue = clr.b; alpha = clr.a;
GXPosition3f32(px, oz + py, pz); GXColor4u8(red, green, blue, alpha); GXTexCoord2f32(u, v); GXTexCoord2f32(ss, t);
}
{
const Vec& pos = (grid->positions[grid->current] + baseRow + x)[1];
const GXColor& clr = (grid->colors[grid->current] + baseRow + x)[1];
py = grid->originY + pos.y;
f32 px = pos.x + grid->originX;
f32 pz = pos.z + oz;
red = clr.r; s32 cornerGreen = clr.g; s32 cornerBlue = clr.b; alpha = clr.a;
GXPosition3f32(px, oz + py, pz); GXColor4u8(red, cornerGreen, cornerBlue, alpha); GXTexCoord2f32(u + unitU, v); GXTexCoord2f32(nextS, t);
}
{
const Vec& pos = (grid->positions[grid->current] + baseRow + x)[66];
const GXColor& clr = (grid->colors[grid->current] + baseRow + x)[66];
f32 pz = pos.z + oz;
f32 px = pos.x + grid->originX;
py = pos.y + grid->originY;
red = clr.r; green = clr.g; blue = clr.b; alpha = clr.a;
GXPosition3f32(px, oz + py, pz); GXColor4u8(red, green, blue, alpha); GXTexCoord2f32(u + unitU, v + unitV); GXTexCoord2f32(nextS, nextT);
}
{
const GXColor& clr = (grid->colors[grid->current] + baseRow + x)[65];
const Vec& pos = (grid->positions[grid->current] + baseRow + x)[65];
f32 pz = pos.z + oz;
f32 px = pos.x + grid->originX;
f32 finalY = oz + (pos.y + grid->originY);
red = clr.r; s32 cornerAlpha = clr.a; blue = clr.b; green = clr.g;
GXPosition3f32(px, finalY, pz); GXColor4u8(red, green, blue, cornerAlpha); GXTexCoord2f32(u, v + unitV); GXTexCoord2f32(ss, nextT);
}
}
}
goto finished;
}}
if(((u8*)ptr)&&*(void**)(((u8*)ptr)+0x18)&&((u8*)ptr)[0x25]){
f32 halfY=0.5f*f31;
GXClearVtxDesc();
GXSetVtxDesc((GXAttr)9,(GXAttrType)1);
GXSetVtxDesc((GXAttr)13,(GXAttrType)1);
GXSetVtxDesc((GXAttr)14,(GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)9,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)13,(GXCompCnt)1,(GXCompType)4,0);
GXSetVtxAttrFmt((GXVtxFmt)0,(GXAttr)14,(GXCompCnt)1,(GXCompType)4,0);
if(useTex){GXSetTexCoordGen2((GXTexCoordID)1,(GXTexGenType)1,(GXTexGenSrc)5,(GXTexMtx)0x3c,(GXBool)0,(GXPTTexMtx)0x7d);GXSetNumTexGens(2);
u8* mgr=(u8*)gGameContext;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(((u8*)base)+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)1,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)255);
GXSetTevColorIn((GXTevStageID)1,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)1,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)1,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)1);GXSetNumTevStages(2);}
Vec corners[4];
Vec out;
Vec a0;a0.x=-f30;a0.y=-halfY;a0.z=halfY;PSMTXMultVecSR((MtxPtr)*(void**)(((u8*)ptr)+0x18),&a0,&corners[0]);
Vec a1;a1.x=f30;a1.y=-halfY;a1.z=halfY;PSMTXMultVecSR((MtxPtr)*(void**)(((u8*)ptr)+0x18),&a1,&corners[1]);
Vec a2;a2.x=f30;a2.y=halfY;a2.z=-halfY;PSMTXMultVecSR((MtxPtr)*(void**)(((u8*)ptr)+0x18),&a2,&corners[2]);
Vec a3;a3.x=-f30;a3.y=halfY;a3.z=-halfY;PSMTXMultVecSR((MtxPtr)*(void**)(((u8*)ptr)+0x18),&a3,&corners[3]);
MtxPtr mat=(MtxPtr)*(void**)(((u8*)ptr)+0x18);
f32 su=((origin[0]+mat[0][3])-f30)/128.0f;
f32 sv=((origin[1]+mat[1][3])-halfY)/128.0f;
f32 eu=(f30+(origin[0]+mat[0][3]))/128.0f;
f32 ev=(halfY+(origin[1]+mat[1][3]))/128.0f;
Mtx rotation;
rotation[2][3]=rotation[1][3]=rotation[0][3]=0.0f;
sine=sin(lbl_80541540);cosine=cos(lbl_80541540);
rotation[0][0]=1.0f;
rotation[1][1]=cosine;rotation[1][2]=-sine;
rotation[2][1]=sine;rotation[2][2]=cosine;
rotation[0][1]=rotation[1][0]=rotation[0][2]=rotation[2][0]=0.0f;
Vec* corner = corners;
for(s32 i=0;i<4;i++,corner++){
PSMTXMultVecSR(rotation,corner,&out);
f32 divisor=128.0f-out.z;
f32 left=origin[0];
f32 scale=128.0f/(divisor>=1.0f?divisor:1.0f);
MtxPtr mat=(MtxPtr)*(void**)(((u8*)ptr)+0x18);
corner->x=left+(scale*corner->x+mat[0][3]);
f32 cornerY=corner->y;
corner->y=origin[1]+(cornerY+mat[1][3]);
f32 cornerZ=corner->z;
corner->z=origin[2]+(cornerZ+mat[2][3]);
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
u8* mgr=(u8*)gGameContext;bool flag;
if(mgr[0x7f]) {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11;flag=v!=0;}
else {u8 v=*(s32*)(mgr+0x4c)==7||*(s32*)(mgr+0x4c)==8||*(s32*)(mgr+0x4c)==9||*(s32*)(mgr+0x4c)==22||*(s32*)(mgr+0x4c)==10||*(s32*)(mgr+0x4c)==11||*(s32*)(mgr+0x4c)==12;flag=v!=0;}
s32 idx;
if(flag&&*(void**)(mgr+4))idx=*(s32*)((u8*)GetAreaManager()+0x50);else idx=0;
load__10JUTTextureF11_GXTexMapID(((void**)(((u8*)base)+0xe428))[idx],1);
GXSetTevOrder((GXTevStageID)1,(GXTexCoordID)1,(GXTexMapID)1,(GXChannelID)4);
GXSetTevColorIn((GXTevStageID)1,(GXTevColorArg)15,(GXTevColorArg)0,(GXTevColorArg)8,(GXTevColorArg)15);
GXSetTevAlphaIn((GXTevStageID)1,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)7,(GXTevAlphaArg)0);
GXSetTevColorOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevAlphaOp((GXTevStageID)1,(GXTevOp)0,(GXTevBias)0,(GXTevScale)0,(GXBool)1,(GXTevRegID)0);
GXSetTevSwapMode((GXTevStageID)1,(GXTevSwapSel)0,(GXTevSwapSel)0);
GXSetTevDirect((GXTevStageID)1);GXSetNumTevStages(2);
f32 eu=w/128.0f+f27,ev=h/128.0f+f26;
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
if(((u8*)ptr)&&*(s32*)(((u8*)ptr)+0x30)!=-1)fn_802F6800(((u8*)base),((f32*)elem),0,0,(s32)((u8*)a),0,((u8*)ptr));
}
#pragma opt_lifetimes reset
// How deep a sprite is drawn: 1024 units a layer, 128 a sublayer.
static inline f32 SpriteDepth802F(const u8* param, const f32* pos) {
    u8 front = (*(u8**)((u8*)gGraphicsMgr + 0x20))[0xe461];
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
#pragma inline_max_size(4000)
extern "C" void Map_DrawSpriteFrame(Tu802F5040Tbl* base, void* elem, void* __restrict a, s32 frame, void* ptr, f32 scaleX, f32 scaleY) {
    if (!((u8*)base)[0x2364]) return;
    if (((u8*)ptr) && ((u8*)ptr)[0x21]) {
        if (fn_802F654C(((u8*)base),((f32*)elem),(s32)((u8*)a),frame,0,0,((u8*)ptr))) return;
    }
    if (((u8*)ptr) && ((u8*)ptr)[0x22]) {
        if (fn_802F6298(((u8*)base),(Vec*)((f32*)elem),(s32)((u8*)a),frame,0,0,((u8*)ptr))) return;
    }
    s32 bank, count, priority, start;
    Mtx matrix;
    const u8* header = (const u8*)a + frame * 2;
    start = header[2] | (header[3]<<8);
    s32 end = header[4] | (header[5]<<8);
    count = ((s32)end-start)/6;
    DrawRec record;
    f32 origin[3];
    SpriteOam802F object;
    u8* resolved;
    u8 transformed;
    f32 depth, x, z, y, u, v, u2, v2, width, height;
    s32 offsetY, offsetX, index;
    s32 lastPriority = -1;
    s32 lastPalette = -1;
    SpriteRenderer_ResolveGridTransform(((u8*)base),((f32*)elem),((u8*)ptr),origin,&resolved,matrix,(u8*)&record);
    if (resolved) {
        depth=SpriteDepthOffset802F(origin, resolved);
    } else depth=0.0f;
    SpriteDraw_LoadMatrix(((u8*)base),origin,resolved,&transformed,depth);
    SpriteDraw_SetupGX(((u8*)base),resolved);
    offsetY=4.0f*(1.0f-scaleY);
    offsetX=4.0f*(1.0f-scaleX);
    for (index=count-1;index>=0;index--) {
        const u8* source=(const u8*)a+start+index*6;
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
        priority=object.priority;
        if (lastPriority!=priority || lastPalette!=object.palette) {
            lastPriority=priority;
            lastPalette=object.palette;
            bank=0;
            if (resolved) bank=resolved[0x1e];
            GXLoadTlut((GXTlutObj*)(((u8*)base)+0x25c+bank*0x300+lastPriority*0xc0+lastPalette*0xc), (GXTlut)spriteTluts802F[lastPalette]);
            const u32* texMap;
            GXLoadTexObj((GXTexObj*)(((u8*)base)+0xb5c+(bank<<11)+(lastPriority<<9)+(lastPalette<<5)), (GXTexMapID)*(texMap = &spriteTexMaps802F[((lastPalette&1)<<2)|lastPriority]));
            GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD0,(GXTexMapID)*texMap,GX_COLOR_NULL);
        }
        const s32* size=spriteSizes802F[object.shape][object.size];
        width=(f32)(size[0]*8);
        height=(f32)(size[1]*8);
        if (object.x&0x100) x = (s16)(((*(u16*)((u8*)&object+2)>>7)&0x1ff) | 0xfe00);
        else x = (u8)((*(u16*)((u8*)&object+2)>>7)&0xff);
        z=0.0f;
        y=-(f32)*(s8*)&object;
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
extern GXColor sSpriteDefaultTevColor0;
extern GXColor sSpriteDefaultTevColor1;
#pragma opt_propagation off
// Sets up GX to draw GBA sprite quads (position + one texture coordinate, f32): colour = C1 + C0 * texture
// colour, alpha = A1 + A0 * texture alpha. The TEV colours, blend mode (+0x34: 0 normal, 1 additive,
// 2 destination alpha), z mode and alpha test come from the draw record `rec`, or defaults when it's NULL.
extern "C" void SpriteDraw_SetupGX(void*, u8* rec) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    if (rec != NULL) {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)(rec + 0x10));
        GXSetTevColor(GX_TEVREG1, *(GXColor*)(rec + 0x14));
    } else {
        GXSetTevColor(GX_TEVREG0, sSpriteDefaultTevColor0);
        GXSetTevColor(GX_TEVREG1, sSpriteDefaultTevColor1);
    }
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_C1);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_A1);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    if (rec != NULL && *(s32*)(rec + 0x34) == 1) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if (rec != NULL && *(s32*)(rec + 0x34) == 2) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTALPHA, GX_BL_INVDSTALPHA, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    if (rec != NULL) {
        u8 zEnable = rec[0x26];
        u8 zUpdate = rec[0x2c];
        GXCompare zCompare = *(GXCompare*)(rec + 0x28);
        GXSetZMode(zEnable, zCompare, zUpdate);
    } else {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    }
    GXSetZCompLoc(GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    if (rec != NULL) {
        GXSetAlphaUpdate(*(u8*)(rec + 0x2d));
        GXSetAlphaCompare(GX_GREATER, *(u8*)(rec + 0x2e), GX_AOP_AND, GX_ALWAYS, 0);
    } else {
        GXSetAlphaUpdate(GX_FALSE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }
    GXSetCullMode(GX_CULL_NONE);
}
#pragma opt_propagation reset
// Load the sprite transform with optional height scaling, or select GX_PNMTX8 for untransformed sprites.
extern "C" void SpriteDraw_LoadMatrix(void* renderer, f32* __restrict origin, u8* drawParams, u8* transformed, f32 depth) {
    Mtx matrix;
    SpriteDrawParam* params = (SpriteDrawParam*)drawParams;

    *transformed = 0;
    if ((drawParams && params->mMatrix) || (0.0f != origin[2] && (!drawParams || params->scalesWithHeight()))) {
        if (drawParams && params->mMatrix) {
            JMath::gekko_ps_copy12(matrix, params->mMatrix);
            if (0.0f == matrix[0][0] && 0.0f == matrix[1][1] && 0.0f == matrix[2][2]) {
                matrix[0][0] = sSpriteDrawOne;
                matrix[1][1] = sSpriteDrawOne;
                matrix[2][2] = sSpriteDrawOne;
            }
        } else {
            PSMTXIdentity(matrix);
        }
        if (0.0f != origin[2] && (!drawParams || params->scalesWithHeight())) {
            f32 scale = SpriteDraw_HeightToScale(origin[2]);
            matrix[0][0] *= scale;
            matrix[1][0] *= scale;
            matrix[2][0] *= scale;
            matrix[0][1] *= scale;
            matrix[1][1] *= scale;
            matrix[2][1] *= scale;
            matrix[0][2] *= scale;
            matrix[1][2] *= scale;
            matrix[2][2] *= scale;
            matrix[0][3] *= scale;
            matrix[1][3] *= scale;
            matrix[2][3] *= scale;
        }
        matrix[0][3] += origin[0];
        matrix[1][3] += origin[1] + depth;
        matrix[2][3] += origin[2] + depth;
        GraphicsMgr_LoadModelMatrix(gGraphicsMgr, matrix);
        *transformed = 1;
    } else {
        GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
    }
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
            resSize = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResSize(res);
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
    return (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResSize(src);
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
            JKRArchive* archive = *(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE);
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
extern "C" void Map_DrawSpriteFrame(Tu802F5040Tbl* base, void* elem, void* __restrict a, s32 b, void* ptr, f32 f1, f32 f2);
extern "C" void Sprite_DrawTexture(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr);
extern "C" void SpriteMgr_DrawTileMap(Tu802F5040Tbl* base, void* elem, s32 a, void* ptr);
extern "C" void SpriteMgr_DrawTrails(Tu802F5040Tbl* base);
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
            JKRArchive* obj = *(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE);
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
            r = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResSize(src);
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
            resourceSize = (*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResSize(resource);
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
// Load 4bpp background tiles in renderer pixel order and refresh the bank 1 tile copy.
extern "C" void LoadBgCharData(u8* renderer, const u8* src, u32 srcOffset, s32 bank, u8* dstOffset, u32 size) {
    u8* dst;
    u8* self;
    s32 index;
    self = renderer;
    index = bank;
    dst = dstOffset;
    s32 length;
    const u8* tiles;
    if (size == 0) {
        s32 resourceSize = ResourceSize802F(src);
        if (resourceSize < 0) length = SPRITE_UNPACK_BUFFER_SIZE;
        else length = resourceSize;
    } else length = size;
    dst = ((u8**)(self + SPRITE_BG_CHAR_BANKS))[index] + (u32)dst;
    if (JKRDecomp::checkCompressed((u8*)src)) {
        JKRDecomp::decode((u8*)src, *(u8**)(self + SPRITE_UNPACK_BUFFER), SPRITE_UNPACK_BUFFER_SIZE, 0);
        tiles = *(u8**)(self + SPRITE_UNPACK_BUFFER);
    } else tiles = src;
    tiles += srcOffset;
    CopySwapNibbles802F(dst, tiles, length);
    if (index == 1) {
        u8* bankTiles = *(u8**)(self + SPRITE_BG_CHAR_BANK1) + 0x200;
        u8* tileCopy = *(u8**)(self + SPRITE_BG_TILE_COPY);
        for (u32 i = 0; i < 0x100; i++) *tileCopy++ = *bankTiles++;
    }
}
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

static inline void DecalLayerColor802F(const GXColor& layer, u8 alpha) {
    GXColor color = layer;
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
}

#pragma opt_lifetimes off
extern "C" void fn_802FA3FC(void* mgr) {
    f32 scale = sSpriteDrawOne;
    u8* cur;
    s32 cnt;
    char stage;
    u16* map;
    s32 row;
    s32 col;
    u16 key;
    s32 j;
    f32 ox;
    f32 oy;
    f32 ex;
    f32 ey;
    f32 vy;
    f32 wx;
    f32 wy;
    f32 px;
    f32 py;
    f32 ux;
    f32 uy;
    s32 n;
    s32 a;
    s32 b;
    u8 alpha;
    void* res;
    char tex[0x40];
    u8* p = (u8*)mgr;
    u8* const base = lbl_8046F940;
    stage = *(const char*)GetStageTypeName(GetAreaManager());
    const char* name = (const char*)(base + 0x1888);
    s32 c = stage;
    res = ((Tu802F5040ResMgr*)*(void**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', name);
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
        scale = lbl_80541560;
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
    fn_8013B438(gGraphicsMgr);
    Graphics_SetupTexturedDraw(gGraphicsMgr);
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
                        s32 keyRow = (a * 2 + b) * 16 + row;
                        py = 614.4f + (16.0f * (f32)(a * 16 + row) + oy);
                        for (col = 0; col < 16 && b * 16 + col < *(s32*)(p + 0x2380) / 2; col++) {
                            key = map[keyRow * 16 + col];
                            px = 16.0f * (f32)(b * 16 + col) + ox;
                            for (j = 0; j < cnt; j++) {
                                u8* ent = cur + j * 0x28;
                                if (*(u16*)ent != key) {
                                    continue;
                                }
                                ex = px;
                                ey = py;
                                ex += *(f32*)(ent + 0xc);
                                ey += *(f32*)(ent + 0x10);
                                alpha = DecalAlpha802F(ent, scale);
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
                                    f32 ux;
                                    f32 uy;
                                    f32 vx;
                                    ux = *(f32*)(ent + 0x18);
                                    uy = *(f32*)(ent + 0x1c);
                                    vx = *(f32*)(ent + 0x20);
                                    vy = *(f32*)(ent + 0x24);
                                    ux *= 96.0f;
                                    uy *= 96.0f;
                                    vx *= 96.0f;
                                    vy *= 96.0f;
                                    DecalLayerColor802F(lbl_80543F54, alpha);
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
                                    f32 hy;
                                    f32 hx;
                                    f32 uy;
                                    f32 ux;
                                    ux = *(f32*)(ent + 0x18);
                                    uy = *(f32*)(ent + 0x1c);
                                    hx = *(f32*)(ent + 0x20);
                                    hy = *(f32*)(ent + 0x24);
                                    ux *= 64.0f;
                                    uy *= 64.0f;
                                    hx *= 24.0f;
                                    hy *= 24.0f;
                                    DecalLayerColor802F(lbl_80543F58, alpha);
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
                                    ux = *(f32*)(ent + 0x18);
                                    uy = *(f32*)(ent + 0x1c);
                                    wx = ux;
                                    wy = uy;
                                    f32 hx = *(f32*)(ent + 0x20);
                                    f32 hy = *(f32*)(ent + 0x24);
                                    ux *= 64.0f;
                                    uy *= 64.0f;
                                    hx *= 24.0f;
                                    wx *= -4.0f;
                                    wy *= -4.0f;
                                    hy *= 24.0f;
                                    DecalLayerColor802F(lbl_80543F5C, alpha);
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
#pragma opt_lifetimes reset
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
    Graphics_SetupTexturedDraw(gGraphicsMgr);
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
static inline void FillRect802F(f32 left, f32 top, f32 right, f32 bottom, u8 r, u8 g, u8 b, u8 a) {
    JGeometry::TBox2<f32> box;
    JUtility::TColor color(r, g, b, a);
    box.set(left, top, right, bottom);
    fn_8013B004(&box, &color);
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
    int startX,startY,step,left;
    s32 top,y;
    int width,height;
    struct { s32 endX,endY; } bounds;
    int color;
    void* controller;
    s32* wave;
    s32* rect=(s32*)rectData;
    s32* viewport=(s32*)viewportData;
    JGeometry::TBox2<f32> box((f32)rect[0],(f32)rect[1],(f32)(rect[0]+rect[2]),(f32)(rect[1]+rect[3]));
    fn_8013B414(gGraphicsMgr,&box,0);
    GXSetViewport(viewport[0],viewport[1],viewport[2],viewport[3],lbl_805414F8,sSpriteDrawOne);
    GXSetScissor(viewport[0],viewport[1],viewport[2],viewport[3]);
    ScrollByte802F* sb=(ScrollByte802F*)registerPtr;
    startX=(sb[0xb].hi<<5)|(sb[0xb].bit<<4)|sb[0xf].hi;
    startY=(sb[0x13].hi<<5)|(sb[0x13].bit<<4)|sb[0x17].hi;
    wave=NULL;
    controller=fn_8022BCD4(player);
    if (enabled) {
        u8 special=0;
        if (((((((u8*)registerPtr)[2]>>2)&7)-1)&7)==0 || self[0x134+player]!=0) special=1;
        color=((u16*)(self+0x114))[special ? 1 : 2];
        GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
        f32 bgTop,bgLeft,right,bottom;
        bottom=(f32)(rect[1]+rect[3]);
        bgTop=(f32)rect[1];
        bgLeft=(f32)rect[0];
        right=(f32)(rect[0]+rect[2]);
        JGeometry::TBox2<f32> bg;
        s32 red = color & 0x7c00;
        s32 green = color & 0x3e0;
        s32 blue = color & 0x1f;
        JUtility::TColor bgColor((red>>7)|(red>>12), (green>>2)|(green>>7), (blue<<3)|(blue>>2), 255);
        bg.set(bgLeft,bgTop,right,bottom);
        fn_8013B004(&bg,&bgColor);
        if ((((u8*)registerPtr)[0x17]>>3)&1) {
            u8* game=(u8*)gGameContext;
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
        Graphics_SetupTexturedDraw(gGraphicsMgr);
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
        f32 my,mx;
        my=(f32)maskY;
        MaskVertex802F((f32)maskX,my,-1.0f,-1.0f);
        my=(f32)maskY;
        MaskVertex802F((f32)maskRight,my,1.0f,-1.0f);
        my=(f32)maskBottom;
        MaskVertex802F((f32)maskRight,my,1.0f,1.0f);
        my=(f32)maskBottom;
        MaskVertex802F((f32)maskX,my,-1.0f,1.0f);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetAlphaCompare(GX_GREATER,0,GX_AOP_AND,GX_ALWAYS,0);
    }
    fn_8030275C((u8*)registerPtr,player,enabled,self[0x134+player]!=0);
    if (enabled) {
        GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
        if ((((u8*)registerPtr)[0x17]>>3)&1) {
            u8* game=(u8*)gGameContext;
            if ((!(u8)((u32)__cntlzw(11 - *(s32*)(game + 0x4c)) >> 5) && game[0x88]==0) || RendererFadeAlpha802F()<255) {
                if (self[0x130+player]==1)
                    fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],128,255,wave);
                else if (self[0x130+player]==2)
                    fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],0,192,wave);
                else fn_802FAC10(self,((((u8*)registerPtr)[2]>>2)&7)+7,startX,startY,self[0x134+player],255,255,wave);
            }
        }
        u8* game=(u8*)gGameContext;
        bool fade;
        if (*(s32*)(game+0x4c)==11) fade=true;
        else fade=game[0x88]==2;
        if (fade) {
            GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
            JGeometry::TBox2<f32> overlay((f32)rect[0],(f32)rect[1],(f32)(rect[0]+rect[2]),(f32)(rect[1]+rect[3]));
            fn_8013B004(&overlay,&JUtility::TColor(0,0,0,RendererFadeAlpha802F()));
        }
    }
    fn_803022C4((u8*)registerPtr,player,enabled,self[0x134+player]!=0);
    if (effect) {
        step=effect+1;
        GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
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
        left=viewport[0];top=viewport[1];
        bounds.endX=startX+240;
        bounds.endY=startX+160;
        width=viewport[2];height=viewport[3];
        for (y=startX;y<bounds.endY;y+=step) {
            s32 sampleY=(s32)(lbl_80541590*(f32)(height*y)+(f32)top);
            for (s32 x=startX;x<bounds.endX;x+=step) {
                s32 sampleX=(s32)(lbl_80541594*(f32)(width*x)+(f32)left);
                ((void(*)(s32,s32,u32*))GXPeekARGB)(sampleX,sampleY,(u32*)pixel);
                GXWGFifo.f32=(f32)x;
                GXWGFifo.f32=(f32)y;
                GXWGFifo.f32=0.0f;
                GXWGFifo.u8=pixel[1];GXWGFifo.u8=pixel[2];GXWGFifo.u8=pixel[3];GXWGFifo.u8=pixel[0];
            }
        }
    }
    if (enabled) {
        if (opacity<255) {
            GraphicsMgr_SelectPNMTX8(gGraphicsMgr);
            f32 b=(f32)(rect[1]+rect[3]);
            f32 t=(f32)(rect[1]);
            f32 l=(f32)(rect[0]);
            f32 r=(f32)(rect[0]+rect[2]);
            FillRect802F(l,t,r,b,0,0,0,255-opacity);
        }
    }
    fn_8030DFE8(*(void**)((u8*)gGraphicsMgr+0x24),1);
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
extern "C" u32 sBgLayerTlutIds[];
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
static inline void bgOffsetDepth(JGeometry::TVec3<f32>& trans, f32 depth) {
    trans.y+=depth;
    trans.z+=depth;
}
static inline void GXPosition1x16(const u16 index) { GXWGFifo.u16=index; }
static inline void GXColor1x16(const u16 index) { GXWGFifo.u16=index; }
static inline void GXTexCoord1x16(const u16 index) { GXWGFifo.u16=index; }
static inline void bgTileVertex(u16 vertex, u16 tile, f32 s, f32 t) {
    GXPosition1x16(vertex);
    GXColor1x16(vertex);
    GXTexCoord1x16(tile);
    GXTexCoord2f32(s,t);
}
static inline f32 bgLayerDepth(s32 layer) { return 1024.0f*((f32)layer-0.5f); }
#pragma opt_lifetimes on
// Count tiles by palette so each palette can be drawn in a single GX batch.
extern "C" void SpriteMgr_DrawBgLayer(u8* renderer, JGeometry::TVec3<f32>* __restrict position, s32 layer,
                                      u16* tileMap) {
    // Count the 8x8 tiles in each palette, then draw one batch per nonempty palette.

    JGeometry::TVec3<f32> trans(*position);
    GXTexObj texObj;
    Mtx modelMatrix;
    s32 quadCount[SPRITE_BG_PALETTE_COUNT];
    GXTlutObj tlut[SPRITE_BG_PALETTE_COUNT];
    JGeometry::TVec3<f32>* origin = position;
    bgOffsetDepth(trans, bgLayerDepth(layer));
    PSMTXTrans(modelMatrix, trans.x, trans.y, trans.z);
    GraphicsMgr_LoadModelMatrix(gGraphicsMgr, modelMatrix);
    for (int i = 0; i < SPRITE_BG_PALETTE_COUNT; i++) {
        GXInitTlutObj(&tlut[i], *(u8**)(renderer + SPRITE_BG_BRIGHT_PALETTES) + i * SPRITE_BG_PALETTE_BYTES,
                      GX_TL_RGB5A3, 16);
        GXLoadTlut(&tlut[i], sBgLayerTlutIds[i]);
    }
    for (int i = 0; i < SPRITE_BG_PALETTE_COUNT; i++)
        quadCount[i] = 0;
    for (int blockY = 0; blockY < 2; blockY++) {
        for (int blockX = 0; blockX < 2; blockX++) {
            for (int y = 0; y < SPRITE_BG_BLOCK_SIZE && blockY * SPRITE_BG_BLOCK_SIZE + y <
                                                            *(s32*)(renderer + SPRITE_BG_HEIGHT_TILES) / 2;
                 y++) {
                for (int x = 0; x < SPRITE_BG_BLOCK_SIZE && blockX * SPRITE_BG_BLOCK_SIZE + x <
                                                                *(s32*)(renderer + SPRITE_BG_WIDTH_TILES) / 2;
                     x++) {
                    u16 mapTile =
                        tileMap[((blockY * 2 + blockX) * SPRITE_BG_BLOCK_SIZE + y) * SPRITE_BG_BLOCK_SIZE +
                                x];
                    if (mapTile) {
                        for (int partY = 0; partY < 2; partY++)
                            for (int partX = 0; partX < 2; partX++)
                                quadCount[((*(u16**)(renderer + SPRITE_BG_TILE_PARTS))[mapTile * 4 +
                                                                                       partY * 2 + partX] >>
                                           BG_TILE_PALETTE_SHIFT) &
                                          BG_TILE_PALETTE_MASK]++;
                    }
                }
            }
        }
    }
    for (int palette = 0; palette < SPRITE_BG_PALETTE_COUNT; palette++) {
        if (quadCount[palette] > 0) {
            GXInitTexObjCI(&texObj, *(void**)(renderer + SPRITE_BG_CHAR_BANKS), 0x80, 0x200, GX_TF_C4,
                           GX_CLAMP, GX_CLAMP, GX_FALSE, sBgLayerTlutIds[palette]);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            GXBegin(GX_QUADS, GX_VTXFMT0, quadCount[palette] * 4);
            for (int blockY = 0; blockY < 2; blockY++) {
                for (int blockX = 0; blockX < 2; blockX++) {
                    u16 vertex, bottomRight, tile;
                    s32 y, x;
                    for (y = 0;
                         y < SPRITE_BG_BLOCK_SIZE &&
                         blockY * SPRITE_BG_BLOCK_SIZE + y < *(s32*)(renderer + SPRITE_BG_HEIGHT_TILES) / 2;
                         y++) {
                        for (x = 0;
                             x < SPRITE_BG_BLOCK_SIZE && blockX * SPRITE_BG_BLOCK_SIZE + x <
                                                             *(s32*)(renderer + SPRITE_BG_WIDTH_TILES) / 2;
                             x++) {
                            u16 mapTile = tileMap[((blockY * 2 + blockX) * SPRITE_BG_BLOCK_SIZE + y) *
                                                      SPRITE_BG_BLOCK_SIZE +
                                                  x];
                            if (mapTile) {
                                for (int partY = 0; partY < 2; partY++)
                                    for (int partX = 0; partX < 2; partX++) {
                                        tile =
                                            (*(u16**)(renderer +
                                                      SPRITE_BG_TILE_PARTS))[mapTile * 4 + partY * 2 + partX];
                                        if (((tile >> BG_TILE_PALETTE_SHIFT) & BG_TILE_PALETTE_MASK) ==
                                            palette) {
                                            int px = blockX * 32 + x * 2 + partX;
                                            int py = blockY * 32 + y * 2 + partY;
                                            vertex = py * SPRITE_BG_VERTICES_PER_ROW + px;
                                            f32 tx = (origin->x + (f32)(px * 8)) / 128.0f;
                                            f32 ty = (origin->y + (f32)(py * 8)) / 128.0f;
                                            u16 texCoordIndex = tile & BG_TILE_TEXCOORD_MASK;
                                            f32 tx1 = 0.0625f + tx;
                                            f32 ty1 = 0.0625f + ty;
                                            bgTileVertex(vertex, texCoordIndex, tx, ty);
                                            vertex++;
                                            bgTileVertex(vertex, texCoordIndex ^ BG_TILE_FLIP_X, tx1, ty);
                                            bottomRight = vertex + SPRITE_BG_VERTICES_PER_ROW;
                                            bgTileVertex(bottomRight,
                                                         texCoordIndex ^ (BG_TILE_FLIP_X | BG_TILE_FLIP_Y),
                                                         tx1, ty1);
                                            vertex = bottomRight - 1;
                                            bgTileVertex(vertex, texCoordIndex ^ BG_TILE_FLIP_Y, tx, ty1);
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
extern "C" void fn_8013B438(void* mgr);
extern "C" void* GetAreaManager();
extern "C" void load__10JUTTextureF11_GXTexMapID(void* tex, s32 id);
extern "C" u32 lbl_805414E8;
extern "C" void fn_802FC80C(u8* this_) {
    s32 i;
    u8* mgr;
    bool flag;
    s32 idx;

    Graphics_SetupTexturedDraw(gGraphicsMgr);
    fn_8013B438(gGraphicsMgr);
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
        mgr = (u8*)gGameContext;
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
            SpriteMgr_DrawBgLayer(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2368), i, *(u16**)(this_ + i * 4 + 0x28));
        } else if (i >= 4 && i < 8 && this_[i + 0x235c] != 0) {
            GXSetAlphaCompare((GXCompare)4, 0, (GXAlphaOp)0, (GXCompare)7, 0);
            GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)1);
            SpriteMgr_DrawBgLayer(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2374), i - 4, *(u16**)(this_ + i * 4 + 0x28));
        } else if (this_[0x2365] != 0 && i == 8 && this_[0x235c] != 0) {
            GXSetAlphaCompare((GXCompare)1, 0xff, (GXAlphaOp)0, (GXCompare)4, 0);
            GXSetZMode((GXBool)1, (GXCompare)3, (GXBool)0);
            SpriteMgr_DrawBgLayer(this_, (JGeometry::TVec3<f32>*)(this_ + 0x2368), 0, *(u16**)(this_ + 0x28));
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
    dst[0] = (pos.x+(f32)w*x)*(sSpriteDrawOne-sx) + sx*((f32)tx+((f32)cx+*(f32*)point));
    dst[1] = (pos.y+(f32)h*y)*(sSpriteDrawOne-sy) + sy*((f32)ty+((f32)cy+*(f32*)(point+4)));
    dst[2] = w;
    dst[3] = h;
}

struct HudPaneView {
    u8 _pad[0x40];
    Vec point[2];
    Vec viewPoint[2];
    f32 width[2];
    f32 height[2];
    f32 viewWidth[2];
    f32 viewHeight[2];
    u8 _90[0xe];
    u16 tag;
    u16 _a0;
    u8 _a2[2];
    u8 state;

    f32 getWidth() const { return width[state]; }
    f32 getHeight() const { return height[state]; }
    f32 getViewWidth() const { return viewWidth[state]; }
    f32 getViewHeight() const { return viewHeight[state]; }
    const Vec& getPoint() const { return point[state]; }
    const Vec& getViewPoint() const { return viewPoint[state]; }
};

struct HudRect {
    s32 x, y, w, h;
};

struct HudTimers {
    u8 _000[8];
    u8* animDest;
    u8 _00c[0xf0];
    HudPaneView* pane;
    u8 _100[0x1c];
    u8* sprites[4];         // 0x11c
    u8 requested[4];        // 0x12c
    u8 _130[8];
    s32 timer[4];           // 0x138
    u8 visible[4];          // 0x148
    u8 windowed[4];         // 0x14c
    HudRect source[4];      // 0x150
    HudRect dest[4];        // 0x190
    HudRect home[4];        // 0x1d0
    u8 zoomed[4];           // 0x210
    u8 paneShown;           // 0x214
    u8 soundPlayed;         // 0x215
    u8 suppressed;          // 0x216
    u8 hidden[4];           // 0x217
    HudRect paneRect;       // 0x21c
    s32 next;               // 0x22c
    s32 current;            // 0x230
    s32 position;           // 0x234
    u8 _238[0x10];
    u8 _248;
    u8 _249[0x2143];
    u8* animFrames;         // 0x238c
    s32 animFrame;          // 0x2390
    s32 animTick;           // 0x2394
};

#pragma inline_depth(3)
#pragma inline_max_size(500)
#pragma inline_max_total_size(10000)

#pragma push
#pragma opt_strength_reduction on
extern "C" void SpriteMgr_UpdateHudWindows(HudTimers* hud) {
    int i;
    int height, width;
    for(i=0;i<4;i++) {
        if(hud->requested[i] && !hud->suppressed && hud->current==hud->next) {
            if(hud->timer[i]<40) {
                hud->timer[i]++;
                u32 mode=(*(u8*)((u8*)gGameContext+0x83)>>(i*2))&3;
                if(((mode==2 && i==0)||(mode==1 && i==hud->current)) && !hud->soundPlayed) {
                    PlayMenuSound(gSoundMgr,0x52,-1);
                    hud->soundPlayed=1;
                }
            }
        } else if(hud->timer[i]>0) {
            hud->timer[i]--;
            if(hud->soundPlayed==1) {
                s32 stage=*(s32*)((u8*)gGameContext+0x4c);
                if(stage!=10 && stage!=12) PlayMenuSound(gSoundMgr,0x53,-1);
                hud->soundPlayed=0;
            }
        }
        hud->requested[i]=0;
    }
    hud->suppressed=0;
    if(hud->current==-1) {
        s32 next=hud->next;
        if(next!=-1 && (u32)((*(u8*)((u8*)gGameContext+0x83)>>(next*2))&3)==1)
            hud->timer[next]=0;
    }
    if(hud->current==-1 || hud->timer[hud->current]<=0) {
        s32 next=hud->next;
        if(next==-1 || hud->timer[next]<=0) hud->current=next;
    }
    hud->next=-1;
    u8 clear = 0;
    hud->_248=clear;
    hud->paneShown=clear;
    f32 scale[4],other[4];
    u8* zoom = hud->zoomed;
    int remaining = 4;
    for(i=0;remaining;--remaining, ++i, zoom++) {
        f32 t=0.05f*(f32)(hud->timer[i]-20);
        f32 angle=90.0f*(0.0f>=t ? 0.0f : t);
        f32 v;
        if(angle<0.0f) v=-sincosTable___5JMath[((s32)(-5.688889f*angle)&0x7ff)*2];
        else v=sincosTable___5JMath[((s32)(5.688889f*angle)&0x7ff)*2];
        scale[i]=v; other[i]=scale[i];
        u8 off = 0;
        hud->visible[i]=off; hud->windowed[i]=off; *zoom=off;
    }
    if(*(u8*)((u8*)gGameContext+0x7e)) {
        width=lbl_80541584; height=lbl_8054158C;
        for(i=0;i<4;i++) {
            if(hud->timer[i]>0) {
                if(hud->current==i) {
                    s32 actor=ResolveLinkedPlayerIndex(i);
                    Vec out;
                    Vec pos;
                    Vec* src;
                    if(fn_8023E10C(actor)<8) {src=fn_8023E214(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
                    else {src=fn_8023E32C(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
                    Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr+0x24),&pos,0,0,&out);
                    f32 x=pos.x-512.0f*(f32)(s32)(0.001953125f*pos.x)<256.0f ? -1.0f : 0.0f;
                    f32 y=pos.y-384.0f*(f32)(s32)(0.0026041667f*pos.y)<192.0f ? -1.0f : 0.0f;
                    {
                        f32 fullW=hud->pane->getWidth();
                        f32 fullH=hud->pane->getHeight();
                        s32 w=fullW*scale[i];
                        s32 h=fullH*other[i];
                        s32 cx=((s32)fullW-w)>>1;
                        s32 cy=((s32)fullH-h)>>1;
                        hud->paneShown=1;
                        s32 tx=paneOffsetX802F[hud->position];
                        s32 ty=paneOffsetY802F[hud->position];
                        s32 left=(out.x+(f32)w*x)*(1.0f-scale[i])+scale[i]*((f32)tx+((f32)cx+hud->pane->getPoint().x));
                        s32 top=(out.y+(f32)h*y)*(1.0f-other[i])+other[i]*((f32)ty+((f32)cy+hud->pane->getPoint().y));
                        hud->paneRect.x=left;
                        hud->paneRect.y=top;
                        hud->paneRect.w=w;
                        hud->paneRect.h=h;
                    }
                    {
                        s32 w=hud->pane->getViewWidth()*scale[i];
                        s32 h=hud->pane->getViewHeight()*other[i];
                        s32 cx=((s32)hud->pane->getViewWidth()-w)>>1;
                        s32 cy=((s32)hud->pane->getViewHeight()-h)>>1;
                        hud->visible[i]=1;
                        hud->source[i].x=0;hud->source[i].y=0;
                        hud->source[i].w=width;hud->source[i].h=height;
                        s32 tx=paneOffsetX802F[hud->position];
                        s32 ty=paneOffsetY802F[hud->position];
                        s32 left=(out.x+(f32)w*x)*(1.0f-scale[i])+scale[i]*((f32)tx+((f32)cx+hud->pane->getViewPoint().x));
                        s32 top=(out.y+(f32)h*y)*(1.0f-other[i])+other[i]*((f32)ty+((f32)cy+hud->pane->getViewPoint().y));
                        hud->dest[i].x=left;
                        hud->dest[i].y=top;
                        hud->dest[i].w=w;
                        hud->dest[i].h=h;
                    }
                    hud->zoomed[i]=1;
                } else if(!hud->hidden[i]) {
                    u8* data=hud->sprites[i]+8+((s32*)lbl_80506DD8)[i]*4;
                    s32 w, h;
                    s32 x=((s32)data[2]|((data[3]&1)<<8))-24;
                    s32 y=(s32)data[1]-32;
                    x=x<=0?0:x;
                    y=y<=0?0:y;
                    s32 leftEdge=(x+48>240?240:x+48)-48;
                    s32 topEdge=(y+40>160?160:y+40)-40;
                    w=hud->home[i].w;
                    h=hud->home[i].h;
                    s32 sw=(f32)w*scale[i];
                    s32 sh=(f32)h*other[i];
                    hud->visible[i]=1;hud->windowed[i]=1;
                    hud->source[i].x=leftEdge;hud->source[i].y=topEdge;
                    hud->source[i].w=48;hud->source[i].h=48;
                    s32 dx=(w-sw)>>1;
                    s32 dy=(h-sh)>>1;
                    s32 left=dx+hud->home[i].x;
                    s32 top=dy+hud->home[i].y;
                    hud->dest[i].x=left;
                    hud->dest[i].y=top;
                    hud->dest[i].w=sw;hud->dest[i].h=sh;
                }
            }
            hud->hidden[i]=0;
        }
    } else if(hud->timer[0]>0 && !fn_8022C8EC(0)) {
        s32 actor=ResolveLinkedPlayerIndex(0);
        Vec out;
        Vec pos;
        Vec* src;
        if(fn_8023E10C(actor)<8) {src=fn_8023E214(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
        else {src=fn_8023E32C(actor);pos.x=src->x;pos.y=src->y;pos.z=src->z;}
        Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr+0x24),&pos,0,0,&out);
        f32 x=pos.x-512.0f*(f32)(s32)(0.001953125f*pos.x)<256.0f ? -1.0f : 0.0f;
        f32 y=pos.y-384.0f*(f32)(s32)(0.0026041667f*pos.y)<192.0f ? -1.0f : 0.0f;
        fn_80433718(hud->pane);
        struct Center { s32 x, y; } center;
        u16 tag;
        s32 w, h;
        HudPaneView* pane = hud->pane;
        s32 state = pane->state;
        f32 fullW=pane->width[state];
        f32 fullH=pane->height[state];
        w=scale[0]*fullW;
        h=other[0]*fullH;
        center.x=((s32)fullW-w)>>1;
        center.y=((s32)fullH-h)>>1;
        hud->paneShown=1;
        tag=0;
        bool shared;
        u8* game=(u8*)gGameContext;
        if(game[0x7f]) {
            u8 match=*(s32*)(game+0x4c)==7||*(s32*)(game+0x4c)==8||*(s32*)(game+0x4c)==9||*(s32*)(game+0x4c)==22||*(s32*)(game+0x4c)==10||*(s32*)(game+0x4c)==11;
            shared=match!=0;
        } else {
            u8 match=*(s32*)(game+0x4c)==7||*(s32*)(game+0x4c)==8||*(s32*)(game+0x4c)==9||*(s32*)(game+0x4c)==22||*(s32*)(game+0x4c)==10||*(s32*)(game+0x4c)==11||*(s32*)(game+0x4c)==12;
            shared=match!=0;
        }
        if(shared) tag=hud->pane->tag;
        u8* camera=*(u8**)((u8*)gGraphicsMgr+0x24);
        if(!camera[0x7f4]) camera[0x7f5]=1;
        {
            s32 tx=soloPaneOffsetX802F[hud->pane->state][tag];
            s32 ty=soloPaneOffsetY802F[hud->pane->state][tag];
            s32 left=(out.x+(f32)w*x)*(1.0f-scale[0])+scale[0]*((f32)tx+((f32)center.x+hud->pane->getPoint().x));
            s32 top=(out.y+(f32)h*y)*(1.0f-other[0])+other[0]*((f32)ty+((f32)center.y+hud->pane->getPoint().y));
            hud->paneRect.x=left;
            hud->paneRect.y=top;
            hud->paneRect.w=w;
            hud->paneRect.h=h;
        }
        {
            f32 viewW=hud->pane->viewWidth[hud->pane->state];
            s32 w=scale[0]*viewW;
            s32 cx=(s32)viewW-w;
            f32 viewH=hud->pane->viewHeight[hud->pane->state];
            hud->visible[0]=1;hud->source[0].x=0;hud->source[0].y=0;
            s32 h=other[0]*viewH;
            s32 cy=(s32)viewH-h;
            hud->source[0].w=lbl_80541584;hud->source[0].h=lbl_8054158C;
            s32 tx=soloPaneOffsetX802F[hud->pane->state][tag];
            s32 ty=soloPaneOffsetY802F[hud->pane->state][tag];
            s32 left=(out.x+(f32)w*x)*(1.0f-scale[0])+scale[0]*((f32)tx+((f32)(cx>>1)+hud->pane->getViewPoint().x));
            s32 top=(out.y+(f32)h*y)*(1.0f-other[0])+other[0]*((f32)ty+((f32)(cy>>1)+hud->pane->getViewPoint().y));
            hud->dest[0].x=left;
            hud->dest[0].y=top;
            hud->dest[0].w=w;
            hud->dest[0].h=h;
        }
        hud->zoomed[0]=1;
    }
    if(hud->paneShown)fn_80432AF8(hud->pane);
    else {HudPaneView* pane=hud->pane;pane->_a0=0xffff;pane->state=0;}
    hud->animTick++;
    if(hud->animTick>=10) {
        hud->animTick=0;
        hud->animFrame++;
        if(hud->animFrame>=4)hud->animFrame=0;
        u8* src=hud->animFrames+hud->animFrame*64;
        u8* dest=hud->animDest+0x200;
        for(int i=0;i<64;i++)*dest++=*src++;
    }
}
#pragma pop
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
    JGeometry::TVec3<f32> delta;
    JMathInlineVEC::PSVECSubtract(&point, &line.start, &delta);
    f32 distance = JMathInlineVEC::PSVECSquareMag(&delta);
    f32 length = JMathInlineVEC::PSVECSquareMag(&line.dir);
    f32 projection = JMathInlineVEC::PSVECDotProduct(&line.dir, &delta);
    f32 squared=(length*distance-projection*projection)/length;
    if(squared<=0.0f) return squared;
    f32 inv=__frsqrte(squared);
    return squared*(0.5f*inv*(3.0f-squared*(inv*inv)));
}
static inline void WarpNormalize802F(JGeometry::TVec3<f32>& vec) {
    f32 squared=vec.squared();
    if(squared<=JGeometry::TUtilf::epsilon()) return;
    f32 scale;
    if(squared<=0.0f) {
        scale=squared;
    } else {
        scale=Tu802F5040_invSqrtStep(squared);
    }
    vec.scale(scale);
}
#pragma dont_inline on
extern "C" f32 lbl_805415FC, lbl_80541600, lbl_80541604, lbl_80541608, lbl_8054160C, lbl_805415DC;
extern "C" f32 lbl_805415B8, lbl_805415BC, lbl_805415C0, lbl_805415C8, lbl_805415C4, lbl_805415E0;
extern "C" f32 lbl_8054151C, lbl_805415A8, lbl_805415B8, lbl_805415BC, lbl_805415C0, lbl_805415C8, lbl_805415C4, lbl_805415E0, lbl_805415CC, lbl_805415D0, lbl_805415D4, lbl_805415D8, lbl_805415DC, lbl_805415E4, lbl_805415E8, lbl_805415EC, lbl_805415F0, lbl_805415F4, lbl_805415F8;
extern "C" f32 lbl_805415FC, lbl_80541600, lbl_80541604, lbl_80541608, lbl_8054160C;
#pragma dont_inline reset
#pragma opt_lifetimes off
extern "C" void SpriteMgr_UpdateWarpGrid(u8* this_) {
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
    f32 d;
    for (int k = 0; k < 16; k++) {
        Tu802F5040Effect& e = ((Tu802F5040Effects*)this_)->entries[k];
        if (!e.type) continue;
        JGeometry::TVec3<f32> center;
        center.sub(e.pos, *(JGeometry::TVec3<f32>*)(this_ + 0x2368));
        v = *(Vec**)(this_ + *(s32*)(this_ + 0x2388) * 4 + 0x100) + 65;
        switch (e.type) {
        case 2: {
            f32 radius, width, amp, low, high, time;
            time = (f32)e.timer / 60.0f;
            width = 96.0f * e.a;
            amp = 0.25f * (e.b * time);
            radius = 4.0f * ((1.0f - time) * width);
            low = radius - width;
            high = width + radius;
            if (low > 0.0f) low *= low;
            high *= high;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    d = delta.squared();
                    f32 squared = d;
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
            f32 amp = 8.0f * (e.b * WarpSqrt802F((f32)e.timer / 5.0f));
            f32 radius = 48.0f * e.a;
            f32 rate = 180.0f / radius;
            f32 limit = radius * radius;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    d = delta.squared();
                    if (d < limit) v->z += amp * (-1.0f - WarpCos802F(rate * WarpSqrt802F(d)));
                }
                v++;
            }
            break;
        }
        case 3: {
            f32 t = (f32)e.timer / 18.0f;
            f32 amp = 0.7f * (t * (t * (e.b * WarpSwing802F(3000.0f * WarpSqrt802F(1.0f - t)))));
            if (amp < 0.0f) amp *= 0.5f;
            f32 width = 40.0f * e.a;
            f32 rate, length, side, along;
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
                    JMathInlineVEC::PSVECSubtract(&point, &center, &delta);
                    if (delta.dot(e.direction) > 0.0f) {
                        side = WarpLineDistance802F(point, line1);
                        if (side < width) {
                            along = WarpLineDistance802F(point, line2);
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
                    d = delta.squared();
                    if (d < limit) v->z += amp * (1.0f + WarpCos802F(rate * WarpSqrt802F(d)));
                }
                v++;
            }
            break;
        }
        case 6: {
            f32 amp, radius, rate, limit;
            amp = 32.0f * (e.b * WarpSqrt802F((f32)e.timer / 300.0f));
            radius = 128.0f * e.a;
            rate = 90.0f / radius;
            limit = radius * radius;
            f32 low = 0.6f * radius, high = 0.8f * radius;
            f32 lowLimit = low * low, highLimit = high * high;
            f32 outer = 0.2f * amp;
            for (s32 i = 1; i < *(s32*)(this_ + 0x2384); i++) {
                v++;
                for (s32 j = 1; j < *(s32*)(this_ + 0x2380); j++, v++) {
                    JGeometry::TVec3<f32> delta;
                    delta.sub(center, JGeometry::TVec3<f32>(v->x, v->y, 0.0f));
                    d = delta.squared();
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
            if (e.timer == 290) SpriteMgr_AddWarpEffect((Tu802F5040Effects*)this_, &e.pos.x, 2, 0, 1.0f, 1.0f);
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
extern "C" void SpriteMgr_DrawTrails(Tu802F5040Tbl* renderer) {
    // Draw active trails in reverse slot order, fading alpha and applying a temporary scale.

    u8* cursor;
    s32 slot;
    f32 lifeFraction;
    MtxPtr originalMatrix;
    Mtx scaledMatrix;

    slot = 0xff;
    cursor = (u8*)renderer + 0x9b64;
    do {
        if (*(s32*)(cursor + 0x2398) > 0) {
            lifeFraction = (f32) * (s32*)(cursor + 0x2398) / (f32) * (s32*)(cursor + 0x239c);
            cursor[0x23d0] = cursor[0x242c];
            cursor[0x23d1] = cursor[0x242d];
            cursor[0x23d2] = cursor[0x242e];
            cursor[0x23d3] = (u8)(int)((f32)cursor[0x242f] * lifeFraction);
            cursor[0x23d4] = cursor[0x2430];
            cursor[0x23d5] = cursor[0x2431];
            cursor[0x23d6] = cursor[0x2432];
            cursor[0x23d7] = (u8)(int)((f32)cursor[0x2433] * lifeFraction);
            if (1.0f != *(f32*)(cursor + 0x23a0)) {
                const void* __restrict sourceMatrix = *(MtxPtr*)(cursor + 0x23d8);
                originalMatrix = (MtxPtr)sourceMatrix;
                SpriteMatrixSet802F(scaledMatrix, sourceMatrix);
                SpriteMatrixScale802F(scaledMatrix,
                                      SpriteFadeScale802F(*(f32*)(cursor + 0x23a0), lifeFraction));
                *(MtxPtr*)(cursor + 0x23d8) = scaledMatrix;
            }
            if (*(u32*)(cursor + 0x23b0) != 0) {
                Map_DrawSpriteFrame(renderer, cursor + 0x23a4, (void*)*(s32*)(cursor + 0x23b0), *(u32*)(cursor + 0x23b4),
                            cursor + 0x23c0, 1.0f, 1.0f);
            } else if (*(u32*)(cursor + 0x23b8) != 0) {
                Sprite_DrawTexture(renderer, cursor + 0x23a4, *(s32*)(cursor + 0x23b8), cursor + 0x23c0);
            } else if (*(u32*)(cursor + 0x23bc) != 0) {
                SpriteMgr_DrawTileMap(renderer, cursor + 0x23a4, *(s32*)(cursor + 0x23bc), cursor + 0x23c0);
            }
            if (1.0f != *(f32*)(cursor + 0x23a0)) {
                *(MtxPtr*)(cursor + 0x23d8) = originalMatrix;
            }
        }
        slot--;
        cursor -= 0x9c;
    } while (slot >= 0);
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
        if (AnimTable_IsField0xe0LessThan3(gPadState, PlayerIndexToPadChannel(i)) != 0 || ((s32*)lbl_80506D88)[i] == ((s32*)lbl_80506D98)[i]) {
            alpha = (0x10 - gPlayerFadeLevel[i]) * 0x10;
            if (alpha > 0xff) {
                alpha = 0xff;
            }
        }
    }
}
typedef void (*SelBoxFunc802F)(void*, f32, f32, f32, f32, BOOL);
typedef void (*DrawFuncU8802F)(u8*, s32, u8*, u8*, u8*, u8, s32, u8);
// Draws the four players' sprites; true when the selection box was drawn.
static inline bool SpriteDrawPlayers802F(u8* p) {
    bool drew = false;
    for (s32 i = 0; i < 4; i++) {
        if (p[i + 0x148] != 0 && *(s32*)((u8*)gGameContext + 0x4c) != 0xc) {
            if (p[0x214] != 0) {
                s32 sel = *(s32*)(p + 0x230);
                if (i == sel || sel == -1) {
                    ((SelBoxFunc802F)fn_80432750)(*(void**)(p + 0xfc), (f32)*(s32*)(p + 0x21c), (f32)*(s32*)(p + 0x220), (f32)*(s32*)(p + 0x224), (f32)*(s32*)(p + 0x228), (-1 - sel) ? 0 : 1);
                    drew = true;
                }
            }
            u32 effect;
            s32 alpha;
            SpritePlayerFade802F(i, effect, alpha);
            bool enabled = *(bool*)(p + i + 0x210);
            ((DrawFuncU8802F)fn_802FB69C)(p, i, *(u8**)(p + 0x11c + i * 4), p + 0x150 + i * 0x10, p + 0x190 + i * 0x10, enabled, effect, alpha);
        }
    }
    return drew;
}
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
            Map_DrawSpriteFrame((Tu802F5040Tbl*)this_, e, (void*)*(u32*)(e + 0xc), *(u32*)(e + 0x10), e + 0x1c, sSpriteDrawOne, sSpriteDrawOne);
        } else if (*(u32*)(e + 0x14) != 0) {
            Sprite_DrawTexture((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x14), e + 0x1c);
        } else if (*(u32*)(e + 0x18) != 0) {
            SpriteMgr_DrawTileMap((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x18), e + 0x1c);
        }
        p += 0x88;
    }
    *(s32*)(this_ + 0xe424) = 0;
    SpriteMgr_DrawTrails((Tu802F5040Tbl*)this_);
}

extern "C" void fn_802FF3B0(u8* this_) {
    if (this_[0xe451] != 0 && *(u32*)((u8*)gGameContext + 0x4) != 0) {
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
        *(R*)(*(u8**)((u8*)gGraphicsMgr + 0x24) + 0x144) = *(R*)(this_ + 0x24c);
    } else {
        struct RO { u8 pad[4]; u16 w; u16 h; };
        struct VM { u8 pad[4]; RO* ro; u16 getW() const { return ro->w; } u16 getH() const { return ro->h; } };
        R rect(0, 0, ((VM*)sManager__8JUTVideo)->getW(), ((VM*)sManager__8JUTVideo)->getH());
        u8* mgr = *(u8**)((u8*)gGraphicsMgr + 0x24);
        *(R*)(mgr + 0x144) = rect;
    }
    fn_802FC80C(this_);
    p = this_;
    for (i = 0; i < *(s32*)(this_ + 0xd320); i++) {
        e = p + 0xc220;
        if (*(u32*)(e + 0xc) != 0) {
            Map_DrawSpriteFrame((Tu802F5040Tbl*)this_, e, (void*)*(u32*)(e + 0xc), *(u32*)(e + 0x10), e + 0x1c, sSpriteDrawOne, sSpriteDrawOne);
        } else if (*(u32*)(e + 0x14) != 0) {
            Sprite_DrawTexture((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x14), e + 0x1c);
        } else if (*(u32*)(e + 0x18) != 0) {
            SpriteMgr_DrawTileMap((Tu802F5040Tbl*)this_, e, *(u32*)(e + 0x18), e + 0x1c);
        }
        p += 0x88;
    }
    *(s32*)(this_ + 0xd320) = 0;
}

extern "C" void fn_802FA3FC(void* mgr);
extern void* gGameContext;
extern "C" void fn_802FA3FC(void* mgr);
extern "C" void fn_802FF548(void* mgr) {
    SpriteMgr_Reset(mgr);
}

extern "C" void SpriteMgr_UpdateWarpGrid(u8* this_);
extern "C" u8 Player_IsEnabled(s32 i);
// Update the warp grid and HUD windows, age sprite trails and select the draw order.
extern "C" void SpriteMgr_UpdateEffects(u8* renderer) {
    u8* cursor;
    s32 slot;
    bool updateWindows;
    s32 shift;

    SpriteMgr_UpdateWarpGrid(renderer);
    if (((u8*)gGameContext)[SPRITE_CTX_FLAG_7F] != 0) {
        u8 hudMode = *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 7 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 8 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 9 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 0x16 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 10 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 11;
        updateWindows = hudMode != 0;
    } else {
        u8 hudMode = *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 7 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 8 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 9 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 0x16 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 10 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 11 ||
                         *(s32*)((u8*)gGameContext + SPRITE_CTX_MODE) == 12;
        updateWindows = hudMode != 0;
    }
    if (updateWindows == 1) {
        ((void (*)(u8*))SpriteMgr_UpdateHudWindows)(renderer);
    }

    cursor = renderer;
    for (slot = 0; slot < SPRITE_TRAIL_COUNT; slot++) {
        if (((SpriteTrails802F*)cursor)->trails[0].timer > 0) {
            --((SpriteTrails802F*)cursor)->trails[0].timer;
        }
        cursor += sizeof(SpriteTrail802F);
    }
    ((SpriteTrails802F*)renderer)->enabled = 1;
    renderer[0xe461] = 1;
    if (((u8*)gGameContext)[SPRITE_CTX_FLAG_7F] == 0) {
        s32 player = 0;
        shift = 0;
        for (; player < 4; player++) {
            if (Player_IsEnabled(player) != 0 &&
                ((((u8*)gGameContext)[SPRITE_CTX_PLAYER_MODES] >> shift) & 3U) == 2) {
                renderer[0xe461] = 0;
                return;
            }
            shift += 2;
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
    SpriteMgr_UpdateWarpGrid(spriteManager);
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
            (ResTIMG*)(*(Tu802F5040ResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, textureName));
    }
    *(JUTTexture**)(renderer + SPRITE_CIRCLE_TEXTURE) = new (heap, 0) JUTTexture(
        (ResTIMG*)(*(Tu802F5040ResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, lbl_804711E4));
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

