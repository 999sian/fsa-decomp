// TU 0x802f184c-0x802f3b74 (actor TFL2).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "Game/esd/types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JKernel/JKRFileLoader.h"
struct Tfl2Rect { f32 x0,y0,x1,y1; };
struct Tfl2RoomCfg { u8 pad[0xcc]; Tfl2Rect rectA,rectB; };
struct Tfl2Root { u8 pad[0x20]; void* x20; };
extern "C" Tfl2RoomCfg* GetAreaManager();
extern "C" void MapData_SetTile(void*,u32,s32,s32);
extern Tfl2Root* gGraphicsMgr;
extern u8* gGameContext;
extern const s32 lbl_8046F788[];
extern const f32 lbl_80541440;
extern const f32 lbl_80541444;
extern const f32 lbl_80541454;
extern const f32 lbl_80541464;
extern const f32 lbl_80541468;

// ---- Tfl2_dtor_802F184C.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804AA628[];

extern "C" void* fn_802F184C(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AA628;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" double cos(double);
extern "C" double sin(double);
extern "C" void SpriteMgr_DrawTileMap(void*,void*,void*,void*);
extern "C" void Sprite_DrawTexture(void*,void*,void*,void*);
extern const f64 lbl_80541448;
extern const f32 lbl_80541450;
extern const f32 lbl_80541458;
extern const f32 lbl_8054145C;
extern const f32 lbl_80541460;
extern "C" f32 sincosTable___5JMath[][2];
#pragma pool_data on
extern "C" const s32 tfl2TileX[7]={4,4,6,4,6,6,4};
extern "C" const s32 tfl2TileY[7]={4,4,5,5,6,6,4};
extern "C" const u16 tfl2Tiles[4][4]={{0x1b0,0x1b0,0x1b0,0x1b0},{0x1b0,0x1d8,0x1da,0x1b0},{0x1b0,0x1d9,0x1db,0x1b0},{0x1b0,0x1b0,0x1b0,0x1b0}};
extern "C" const f32 tfl2CenterX[7]={32,32,48,32,64,64,32};
extern "C" const f32 tfl2CenterY[7]={32,32,40,40,64,64,32};
extern "C" const f32 tfl2ScaleX[7]={1,1,1.5f,1,1,1,1};
extern "C" const f32 tfl2ScaleY[7]={1,1,1.3f,1.3f,1,1,1};
extern "C" const char tfl2Texture[20]="otosiana_bg_s.bti";
extern "C" const char tfl2Floor[16]="floor_smp.bin";
extern "C" const char tfl2SwordLeft[28]="mastersword_left_smp.bin";
extern "C" const char tfl2HouseLeft[20]="house_left_smp.bin";
extern "C" const char tfl2Tree0[16]="tree0_smp.bin";
extern "C" const char tfl2Tree1[16]="tree1_smp.bin";
extern "C" const char tfl2Field[16]="field_smp.bin";
extern "C" const char tfl2SwordRight[28]="mastersword_right_smp.bin";
extern "C" const char tfl2HouseRight[20]="house_right_smp.bin";
extern "C" const char tfl2Ground[16]="jimen_smp.bin";
extern "C" const char tfl2House[16]="house_smp.bin";
#pragma pool_data reset

static inline void tfl2Translate(f32 m[3][4], f32 x, f32 y, f32 z) {
    m[0][3] = x; m[1][3] = y; m[2][3] = z;
}
static inline void tfl2Set33(f32 m[3][4], f32 xx, f32 xy, f32 xz, f32 yx, f32 yy, f32 yz, f32 zx, f32 zy, f32 zz) {
    m[0][0] = xx; m[0][1] = xy; m[0][2] = xz;
    m[1][0] = yx; m[1][1] = yy; m[1][2] = yz;
    m[2][0] = zx; m[2][1] = zy; m[2][2] = zz;
}
static inline void tfl2SetVec(Vec* v, f32 x, f32 y, f32 z) {
    v->x = x; v->y = y; v->z = z;
}
// Draws the platform model called `name` at `pos`
static inline void tfl2DrawModel(u8* p, void* pos, const char* name, DrawRec* rec) {
    if (*(s32*)(p + 4) < 8) {
        void* model = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource('SMP ', name);
        SpriteMgr_DrawTileMap(gGraphicsMgr->x20, pos, model, rec);
    }
}
static inline void tfl2Rotation(f32 m[3][4], const f32 ry) {
    f32 sz, sy, sx, cz, cy, cx;
    cx = cos(0.0);
    cy = cos(ry);
    cz = cos(0.0);
    sx = sin(0.0);
    sy = sin(ry);
    sz = sin(0.0);
    m[0][0] = cy * cx;
    m[1][0] = cy * sx;
    m[2][0] = -sy;
    f32 czcx = cz * cx;
    f32 szsy = sz * sy;
    f32 czsx = cz * sx;
    f32 szsx = sz * sx;
    f32 szcx = sz * cx;
    m[0][1] = szsy * cx - czsx;
    m[1][1] = szsy * sx + czcx;
    m[2][1] = sz * cy;
    m[0][2] = czcx * sy + szsx;
    m[1][2] = czsx * sy - szcx;
    m[2][2] = cz * cy;
}
// Same matrix as tfl2Rotation, with sy declared last (it takes the angle's register)
static inline void tfl2RotationY(f32 m[3][4], const f32 ry) {
    f32 sz, sx, cz, cy, cx, sy;
    cx = cos(0.0);
    cy = cos(ry);
    cz = cos(0.0);
    sx = sin(0.0);
    sy = sin(ry);
    sz = sin(0.0);
    m[0][0] = cy * cx;
    m[1][0] = cy * sx;
    m[2][0] = -sy;
    f32 czcx = cz * cx;
    f32 szsy = sz * sy;
    f32 czsx = cz * sx;
    f32 szsx = sz * sx;
    f32 szcx = sz * cx;
    m[0][1] = szsy * cx - czsx;
    m[1][1] = szsy * sx + czcx;
    m[2][1] = sz * cy;
    m[0][2] = czcx * sy + szsx;
    m[1][2] = czsx * sy - szcx;
    m[2][2] = cz * cy;
}
static inline f32 tfl2Cos(f32 angle) {
    if (angle < 0.0f) angle = -angle;
    return JMath::sincosTable_.mTable[static_cast<u16>(2048.0f / JMath::TAngleConstant_<f32>::RADIAN_DEG360() * angle) & 0x7ff].second;
}

extern "C" void fn_802F18AC(u8* p) {
    DrawRec rec;
    f32 m[3][4];
    Vec pos;

    rec.b1c = -1;
    rec.b1d = -2;
    tfl2Translate(m, 0.0f, 0.0f, 0.0f);
    tfl2Set33(m, tfl2ScaleX[*(s32*)(p + 0x234)], 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
              tfl2ScaleY[*(s32*)(p + 0x234)]);
    rec.w18 = m;
    void* texture = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', tfl2Texture);
    tfl2SetVec(&pos, *(f32*)(p + 0xc) + tfl2CenterX[*(s32*)(p + 0x234)],
               *(f32*)(p + 0x10) + tfl2CenterY[*(s32*)(p + 0x234)], *(f32*)(p + 0x14));
    if (*(s32*)(p + 4) < 8) {
        Sprite_DrawTexture(gGraphicsMgr->x20, &pos, texture, &rec);
    }

    tfl2Translate(m, 0.0f, 0.0f, 0.0f);
    tfl2RotationY(m, *(f32*)(p + 0x248));
    rec.b1c = -1;
    rec.b1d = -1;
    rec.b21 = 1;
    rec.w18 = m;
    switch (*(s32*)(p + 0x234)) {
    default:
        tfl2DrawModel(p, p + 0xc, tfl2Floor, &rec);
        break;
    case 1:
        tfl2DrawModel(p, p + 0xc, tfl2SwordLeft, &rec);
        break;
    case 2:
        tfl2DrawModel(p, p + 0xc, tfl2HouseLeft, &rec);
        break;
    case 3:
        tfl2DrawModel(p, p + 0xc, tfl2Tree0, &rec);
        tfl2DrawModel(p, p + 0xc, tfl2Tree1, &rec);
        break;
    case 4:
    case 5:
        break;
    case 6:
        tfl2DrawModel(p, p + 0xc, tfl2Field, &rec);
        break;
    }

    tfl2Translate(m, 0.0f, 0.0f, 0.0f);
    if (*(s32*)(p + 0x234) == 3 || *(s32*)(p + 0x234) == 4 || *(s32*)(p + 0x234) == 5) {
        tfl2Rotation(m, 3.1415927f - *(f32*)(p + 0x248));
    } else {
        tfl2Rotation(m, -*(f32*)(p + 0x248));
    }
    rec.w18 = m;
    switch (*(s32*)(p + 0x234)) {
    default: {
        Vec v0;
        f32 angle = *(f32*)(p + 0x248);
        tfl2SetVec(&v0, (64.0f + *(f32*)(p + 0xc)) - 32.0f * tfl2Cos(-angle),
                   32.0f * JMASinRadian(angle) + *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v0, tfl2Floor, &rec);
        break;
    }
    case 1: {
        Vec v1;
        f32 angle = *(f32*)(p + 0x248);
        tfl2SetVec(&v1, (64.0f + *(f32*)(p + 0xc)) - 32.0f * tfl2Cos(-angle),
                   32.0f * JMASinRadian(angle) + *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v1, tfl2SwordRight, &rec);
        break;
    }
    case 2: {
        Vec v2;
        f32 angle = *(f32*)(p + 0x248);
        tfl2SetVec(&v2, (96.0f + *(f32*)(p + 0xc)) - 48.0f * tfl2Cos(-angle),
                   48.0f * JMASinRadian(angle) + *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v2, tfl2HouseRight, &rec);
        break;
    }
    case 3: {
        Vec v3;
        tfl2SetVec(&v3, 64.0f + *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v3, tfl2Tree0, &rec);
        Vec v4;
        tfl2SetVec(&v4, 64.0f + *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v4, tfl2Tree1, &rec);
        break;
    }
    case 4:
    case 5:
        rec.b1c = 1;
        rec.b1d = -1;
        if (*(s32*)(p + 0x230) == 7) {
            Vec v5;
            tfl2SetVec(&v5, 96.0f + *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
            tfl2DrawModel(p, &v5, tfl2Ground, &rec);
        } else if (*(s32*)(p + 0x230) != 8) {
            Vec v6;
            tfl2SetVec(&v6, 96.0f + *(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
            tfl2DrawModel(p, &v6, tfl2House, &rec);
        }
        break;
    case 6: {
        Vec v7;
        f32 angle = *(f32*)(p + 0x248);
        tfl2SetVec(&v7, (64.0f + *(f32*)(p + 0xc)) - 32.0f * tfl2Cos(-angle),
                   32.0f * JMASinRadian(angle) + *(f32*)(p + 0x10), *(f32*)(p + 0x14));
        tfl2DrawModel(p, &v7, tfl2Field, &rec);
        break;
    }
    }
}
#pragma opt_common_subs reset
extern const s32 lbl_8046F7A4[];
extern "C" void Players_RegisterArea(void*,s32,void*);
extern "C" s32 FindPlayerInBox(void*,s32,s32,f32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" void fn_8023A89C(void*,s32,void*);
extern "C" u8 fn_8023A97C(s32,void*,s32,void*);
extern "C" s32 fn_801F2718(void*,u32);
extern "C" u8 fn_80234F68(s32);
extern "C" u16 MapData_GetTile(void*,u32,s32);
extern "C" void SpawnParticleEffect(u32,void*,s32,s32,s32,s32,s32,s32,f32);
extern "C" void Actor_PlaySound(void*,u32,u32);
extern "C" void AreaManager_ShakeRoom(void*,s32,s32,f32,f32);
extern "C" const char* GetStageTypeName(void*);
struct Tfl2Virtual {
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
virtual void trigger(s32,s32);
virtual u8 ready();
};
extern const f32 lbl_80541440;
extern const f32 lbl_80541444;
extern const f32 lbl_80541454;
extern const f32 lbl_80541464;
extern const f32 lbl_80541468;
extern const f32 lbl_8054146C;
extern const f32 lbl_80541470;
extern const f32 lbl_80541474;
extern const f32 lbl_80541478;
extern const f32 lbl_8054147C;
extern const f32 lbl_80541480;
extern const f32 lbl_80541484;
extern const f32 lbl_80541488;
extern const f32 lbl_8054148C;
extern const f32 lbl_80541490;
extern const f32 lbl_80541494;
extern const f32 lbl_80541498;
extern const f32 lbl_8054149C;
extern const f32 lbl_805414A8;
extern const f32 lbl_805414B8;
extern const f32 lbl_805414BC;
extern const f64 lbl_805414A0,lbl_805414B0;
// Index of the map tile at (x, y), in pixels from the room's corner
static inline s32 tfl2TileIndex(s32 x, s32 y) {
    if (x < 0) {
        x = 0;
    } else if (x >= 0x200) {
        x = 0x1ff;
    }
    if (y < 0) {
        y = 0;
    } else if (y >= 0x200) {
        y = 0x1ff;
    }
    return ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
}
// The room's rectangle in the world
static inline JGeometry::TBox2f& tfl2RoomBox(s32 room) {
    Tfl2RoomCfg* cfg = GetAreaManager();
    return *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
}
// Index of the map tile at world position `pos`; `box` receives the room's rectangle
static inline s32 tfl2TileIndexF(s32 y, s32 x) {
    if (x < 0) {
        x = 0;
    } else if (x >= 0x200) {
        x = 0x1ff;
    }
    if (y < 0) {
        y = 0;
    } else if (y >= 0x200) {
        y = 0x1ff;
    }
    return ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
}
static inline s32 tfl2TileIndexAt(JGeometry::TBox2f& box, const Vec* pos, s32 room) {
    f32 x = pos->x;
    f32 y = pos->y;
    box = tfl2RoomBox(room);
    s32 tx = (s32)(x - box.i.x);
    s32 ty = (s32)(y - box.i.y);
    if (tx < 0) {
        tx = 0;
    } else if (tx >= 0x200) {
        tx = 0x1ff;
    }
    if (ty < 0) {
        ty = 0;
    } else if (ty >= 0x200) {
        ty = 0x1ff;
    }
    return ((ty << 1) & 0x200) | (tx & 0x100) | (ty & 0xf0) | ((tx >> 4) & 0xf);
}
// Sets the tiles of one column of the platform, `tx` pixels from the room's left edge
static inline void tfl2FillColumn(u8* p, s32 tx, f32 top, f32 step, f32& y, s32 tile) {
    y = *(f32*)(p + 0x10);
    for (s32 j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
        s32 ty = (s32)(y - top);
        MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tfl2TileIndex(tx, ty), tile);
        y += step;
    }
}
// Same, with the platform's pit tile
static inline void tfl2FillColumnPit(u8* p, s32 tx, f32 top, f32 step, f32& y) {
    y = *(f32*)(p + 0x10);
    for (s32 j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
        s32 ty = (s32)(y - top);
        MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tfl2TileIndex(tx, ty), (u16)(*(u16*)(p + 0x252) & 0xffff));
        y += step;
    }
}
// Sets every tile under the platform to `tile`; `box` receives the room's rectangle
static inline void tfl2Fill(u8* p, JGeometry::TBox2f& box, s32 tile) {
    f32 left, step, top, x, y;
    x = *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (s32 i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        tfl2FillColumn(p, tx, top, step, y, tile);
        x += step;
    }
}
static inline void tfl2FillPit(u8* p, JGeometry::TBox2f& box) {
    f32 left, step, top, x, y;
    x = *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (s32 i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        tfl2FillColumnPit(p, tx, top, step, y);
        x += step;
    }
}
// Puts back the tiles that were there before the platform opened
static inline void tfl2RestoreTiles(u8* p, JGeometry::TBox2f& box) {
    f32 left, step, top, x, y;
    x = *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    s32 kind;
    for (s32 i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (s32 j = 0; j < tfl2TileY[kind = *(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - top);
            s32 tile = tfl2TileIndex(tx, ty);
            if (kind != 1) {
                MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, (u16)(*(u16*)(p + 0x250) & 0xffff));
            } else {
                MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, tfl2Tiles[i][j]);
            }
            y += step;
        }
        x += step;
    }
}
// Sets the tiles under the fallen object to the one given by the actor's parameter
static inline void tfl2FillParam(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamA(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    u32 room = *(u32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamB(u8* p, JGeometry::TBox2f& box, s32& i) {
    s32 room = *(s32*)(p + 4);
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamC(u8* p, JGeometry::TBox2f& box, s32 room, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamD(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - top);
            s32 tile = tfl2TileIndex(tx, ty);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamE(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - top);
            s32 tile = tfl2TileIndexF(ty, tx);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamF(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - top);
            s32 cx = tx, cy = ty;
            if (cy < 0) cy = 0; else if (cy >= 0x200) cy = 0x1ff;
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            s32 tile = ((cy << 1) & 0x200) | (cx & 0x100) | (cy & 0xf0) | ((cx >> 4) & 0xf);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamG(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - top);
            s32 cx = tx, cy = ty;
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            if (cy < 0) cy = 0; else if (cy >= 0x200) cy = 0x1ff;
            s32 tile = ((cy << 1) & 0x200) | (cx & 0x100) | (cy & 0xf0) | ((cx >> 4) & 0xf);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamH(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    int room = (int)*(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamI(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        int tx = (int)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            s32 tile = tfl2TileIndex(tx, (s32)(y - top));
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamJ(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            int ty = (int)(y - top);
            s32 tile = tfl2TileIndex(tx, ty);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2FillParamK(u8* p, JGeometry::TBox2f& box, s32& i) {
    f32 step, left, top, x, y;
    s32 j;
    x = 48.0f + *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        int tx = (int)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            int ty = (int)(y - top);
            s32 tile = tfl2TileIndex(tx, ty);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
// Sets the tiles under the platform to the first frame of its opening
static inline void tfl2FillOpen(u8* p, JGeometry::TBox2f& box) {
    f32 left, step, y, x, top;
    x = *(f32*)(p + 0xc);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (s32 i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        tfl2FillColumn(p, tx, top, step, y, 6);
        x += step;
    }
}
// Index of the map tile the actor stands on; `box` receives the room's rectangle
static inline s32 tfl2ActorTile(JGeometry::TBox2f& box, u8* p) {
    f32 y;
    f32 x = *(f32*)(p + 0xc);
    y = *(f32*)(p + 0x10);
    s32 room = *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    s32 tx = (s32)(x - box.i.x);
    s32 ty = (s32)(y - box.i.y);
    if (tx < 0) {
        tx = 0;
    } else if (tx >= 0x200) {
        tx = 0x1ff;
    }
    if (ty < 0) {
        ty = 0;
    } else if (ty >= 0x200) {
        ty = 0x1ff;
    }
    s32 cx = tx;
    s32 cy = ty;
    return ((cx >> 4) & 0xf) | (((cy << 1) & 0x200) | (cx & 0x100) | (cy & 0xf0));
}
static inline void tfl2Effect(u8* p,s32 id,s32 mode) {
 JGeometry::TVec3<f32> v(lbl_80541454+*(f32*)(p+0xc),
                         lbl_80541454+*(f32*)(p+0x10),lbl_80541440);
 SpawnParticleEffect(*(u32*)(p+4),&v,id,mode,0,0,0,1,lbl_80541444);
}
#pragma opt_lifetimes off
extern "C" void fn_802F25C0(u8* p) {
    struct L {
// Sets the tiles under the fallen object to the one given by the actor's parameter
static inline void tfl2FillParam(u8* p, JGeometry::TBox2f& box, s32& i, s32& room, s32& ty) {
    f32 step, left, top, x, y;
    s32 j, cx;
    x = 48.0f + *(f32*)(p + 0xc);
    room = 0;
    room += *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        for (j = 0; j < tfl2TileY[*(s32*)(p + 0x234)]; j++) {
            ty = (s32)(y - top);
            cx = tx;
            if (tx < 0) cx = 0;
            else if (tx >= 512) cx = 511;
            if (ty < 0) ty = 0;
            else if (ty >= 512) ty = 511;
            s32 tile = (((ty << 1) & 0x200) | (cx & 0x100) | (ty & 0xf0)) | __rlwinm(cx, 28, 28, 31);
            MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void tfl2RestoreTiles(u8* p, JGeometry::TBox2f& box, s32& room, s32& j) {
    f32 left, step, top, x, y;
    x = *(f32*)(p + 0xc);
    room = 0;
    room += *(s32*)(p + 4);
    Tfl2RoomCfg* cfg = GetAreaManager();
    box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
    top = box.i.y;
    step = 16.0f;
    left = box.i.x;
    s32 kind;
    for (s32 i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - left);
        y = *(f32*)(p + 0x10);
        const u16* row = tfl2Tiles[i];
        for (j = 0; j < tfl2TileY[kind = *(s32*)(p + 0x234)]; ++row, ++j) {
            s32 ty = (s32)(y - top);
            s32 tile = tfl2TileIndex(tx, ty);
            if (kind != 1) {
                MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, (u16)(*(u16*)(p + 0x250) & 0xffff));
            } else {
                MapData_SetTile(gGraphicsMgr->x20, *(u32*)(p + 4), tile, *row);
            }
            y += step;
        }
        x += step;
    }
}
        static inline void effect5(u8* p, s32 id, s32 mode) {
            JGeometry::TVec3<f32> v(32.0f + *(f32*)(p + 0xc),
                                    32.0f + *(f32*)(p + 0x10), 0.0f);
            SpawnParticleEffect(*(u32*)(p + 4), &v, id, mode, 0, 0, 0, 1, 1.0f);
        }
        static inline void actorTileCoords(JGeometry::TBox2f& box, u8* p, s32& x, s32& y) {
            f32 py;
            f32 px = *(f32*)(p + 0xc);
            py = *(f32*)(p + 0x10);
            s32 room = *(s32*)(p + 4);
            Tfl2RoomCfg* cfg = GetAreaManager();
            box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
            x = (s32)(px - box.i.x);
            y = (s32)(py - box.i.y);
            if (x < 0) x = 0; else if (x >= 0x200) x = 0x1ff;
            if (y < 0) y = 0; else if (y >= 0x200) y = 0x1ff;
        }
    };
    
    s32 column, player, ball, j, count, tx, i;
    JGeometry::TVec2<f32> pos2;
    JGeometry::TBox2f region;
    JGeometry::TBox2f box;
    JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)(p + 0xc);
    switch (*(s32*)(p + 0x234)) {
    default:
    case 6:
        *(f32*)(p + 0xc) += 32.0f;
        *(f32*)(p + 0x10) += 32.0f;
        break;
    case 2:
        *(f32*)(p + 0xc) += 64.0f;
        *(f32*)(p + 0x10) += 40.0f;
        break;
    case 3:
        *(f32*)(p + 0xc) += 32.0f;
        *(f32*)(p + 0x10) += 40.0f;
        break;
    case 4:
    case 5:
        *(f32*)(p + 0x80) = -48.0f;
        *(f32*)(p + 0x84) = -48.0f;
        *(f32*)(p + 0x88) = 64.0f;
        *(f32*)(p + 0x8c) = 64.0f;
        box = *(JGeometry::TBox2f*)(p + 0x80);
        *(f32*)(p + 0xc) += 64.0f;
        *(f32*)(p + 0x10) += 64.0f;
        pos2.set(*(f32*)(p + 0xc), *(f32*)(p + 0x10));
        box.addPos(pos2);
        Players_RegisterArea(&box, *(s32*)(p + 4), *(void**)(p + 0x198));
        *(JGeometry::TVec3<f32>*)(p + 0xc) = saved;
        *(f32*)(p + 0x10) += 64.0f;
        *(f32*)(p + 0x60) = -16.0f;
        *(f32*)(p + 0x64) = -50.0f;
        *(f32*)(p + 0x68) = 24.0f;
        *(f32*)(p + 0x6c) = 50.0f;
        break;
    }
    pos2.set(*(f32*)(p + 0xc), *(f32*)(p + 0x10));
    box.set(*(JGeometry::TBox2f*)(p + 0x60));
    box.addPos(pos2);
    player = FindPlayerInBox(&box, *(s32*)(p + 4), 0, 4.5f);
    if (player >= 0 && IsPlayerLinked(player) == 1 && player == fn_8022F478(player)) {
        player = -1;
    }
    if (*(s32*)(p + 0x23c) == 1 && player >= 0 && !fn_80234F68(player)) {
        player = -1;
    }
    ball = fn_801F2718(p, 'SBAL');
    fn_8023A89C(&box, *(s32*)(p + 4), &pos2);
    count = 0;
    for (j = 0; j < 4; j++) {
        if (fn_8023A97C(j, &box, *(s32*)(p + 4), &pos2)) {
            count++;
        }
    }
    *(JGeometry::TVec3<f32>*)(p + 0xc) = saved;
    struct F {
    static inline void fillOpen(u8* p, JGeometry::TBox2f& box, s32& tx, s32& i) {
        f32 left, step, y, x, top;
        x = *(f32*)(p + 0xc);
        s32 room = *(s32*)(p + 4);
        Tfl2RoomCfg* cfg = GetAreaManager();
        box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
        top = box.i.y;
        step = 16.0f;
        left = box.i.x;
        for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
            tx = (s32)(x - left);
            tfl2FillColumn(p, tx, top, step, y, 6);
            x += step;
        }
    }
    static inline void fill(u8* p, JGeometry::TBox2f& box, s32 tile, s32& tx, s32& i) {
        f32 left, step, top, x, y;
        x = *(f32*)(p + 0xc);
        s32 room = *(s32*)(p + 4);
        Tfl2RoomCfg* cfg = GetAreaManager();
        box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
        top = box.i.y;
        step = 16.0f;
        left = box.i.x;
        for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
            tx = (s32)(x - left);
            tfl2FillColumn(p, tx, top, step, y, tile);
            x += step;
        }
    }
    static inline void fillPit(u8* p, JGeometry::TBox2f& box, s32& tx, s32& i) {
        f32 left, step, top, x, y;
        x = *(f32*)(p + 0xc);
        s32 room = *(s32*)(p + 4);
        Tfl2RoomCfg* cfg = GetAreaManager();
        box = *(JGeometry::TBox2f*)(room < 8 ? &cfg->rectA : &cfg->rectB);
        top = box.i.y;
        step = 16.0f;
        left = box.i.x;
        for (i = 0; i < tfl2TileX[*(s32*)(p + 0x234)]; i++) {
            tx = (s32)(x - left);
            tfl2FillColumnPit(p, tx, top, step, y);
            x += step;
        }
    }
    };
    switch (*(s32*)(p + 0x230)) {
    case 0: {
        s32 x, y;
        L::actorTileCoords(region, p, x, y);
        s32 tile = (((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0)) | __rlwinm(x, 28, 28, 31);
        void* map = gGraphicsMgr->x20;
        *(u16*)(p + 0x250) = MapData_GetTile(map, *(u32*)(p + 4), tile);
        *(s32*)(p + 0x230) = 2;
        break;
    }
    case 2:
        switch (*(s32*)(p + 0x234)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            if (((Tfl2Virtual*)p)->ready() && (player >= 0 || ball >= 0)) {
                tfl2Effect(p, 0x381, 0);
                tfl2Effect(p, 0x382, 0);
                tfl2Effect(p, 0x383, 0);
                tfl2Effect(p, 0x384, 0);
                F::fillOpen(p, region, tx, i);
                *(s32*)(p + 0x230) = 3;
                Actor_PlaySound(p, 0x3001b, 0);
            }
            break;
        case 4:
        case 5:
            if (count == 4) {
                ((Tfl2Virtual*)p)->trigger(255, 1);
                Actor_PlaySound(p, 0x30009, 0);
                F::fill(p, region, 0x7c, tx, i);
                *(f32*)(p + 0x24c) = 0.07f;
                *(s32*)(p + 0x230) = 6;
                Actor_PlaySound(p, 0x3001b, 0);
            }
            break;
        }
        break;
    case 3:
        *(f32*)(p + 0x248) += 0.2f;
        if (*(f32*)(p + 0x248) >= 1.6f) {
            *(f32*)(p + 0x248) = 1.6384f;
            F::fillPit(p, region, tx, i);
            *(s32*)(p + 0x244) = 40;
            if (*(s32*)(p + 0x23c) == 2) {
                *(s32*)(p + 0x230) = 8;
            } else {
                *(s32*)(p + 0x230) = 4;
            }
        }
        break;
    case 4:
        if (*(s32*)(p + 0x244) == 0 && player < 0 && ball < 0) {
            Actor_PlaySound(p, 0x3001c, 0);
            *(s32*)(p + 0x230) = 5;
        } else if (*(s32*)(p + 0x244) != 0) {
            --*(s32*)(p + 0x244);
            if (*(s32*)(p + 0x244) == 0 && *(s32*)(p + 0x23c) != 0 && ((Tfl2Virtual*)p)->ready() == 1) {
                *(s32*)(p + 0x244) = 1;
            }
        }
        break;
    case 5:
        *(f32*)(p + 0x248) -= 0.04f;
        if (*(f32*)(p + 0x248) < 0.0f) {
            *(f32*)(p + 0x248) = 0.0f;
            L::tfl2RestoreTiles(p, region, player, column);
            *(s32*)(p + 0x230) = 2;
            L::effect5(p, 0x381, 1);
            tfl2Effect(p, 0x382, 1);
            tfl2Effect(p, 0x383, 1);
            tfl2Effect(p, 0x384, 1);
        }
        break;
    case 6: {
        *(f32*)(p + 0x248) -= *(f32*)(p + 0x24c);
        *(f32*)(p + 0x24c) -= 0.001;
        if (*(f32*)(p + 0x248) <= -1.6f) {
            *(f32*)(p + 0x248) = -1.6f;
            *(s32*)(p + 0x244) = 4;
            *(s32*)(p + 0x230) = 7;
        }
        u8* mgr = *(u8**)((u8*)gGraphicsMgr + 0x24);
        if (!mgr[0x7f4]) {
            mgr[0x7f5] = 1;
        }
        break;
    }
    case 7: {
        if (*(s32*)(p + 0x244) == 0) {
            *(f32*)(p + 0x248) -= *(f32*)(p + 0x24c);
            *(f32*)(p + 0x24c) += 0.0012;
            if (*(f32*)(p + 0x248) <= -3.2f) {
                *(f32*)(p + 0x248) = -3.2f;
                *(s32*)(p + 0x230) = 8;
                AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(p + 4), 1, 8.0f, 0.0f);
                JGeometry::TVec3<f32> v;
                v.x = 64.0f + (48.0f + *(f32*)(p + 0xc));
                v.y = 64.0f + *(f32*)(p + 0x10);
                v.z = 0.0f;
                SpawnParticleEffect(*(u32*)(p + 4), &v, 0x263, 0, 0, 0, 0, 1, 1.0f);
                if (*(s32*)(p + 0x234) == 4) {
                    const char* name = GetStageTypeName(GetAreaManager());
                    SpawnParticleEffect(*(u32*)(p + 4), &v, 0x82, 1, 0, 0, 0, 1, 1.0f);
                    SpawnParticleEffect(*(u32*)(p + 4), &v, 0x83, 1, 0, 0, 0, 1, 1.0f);
                    SpawnParticleEffect(*(u32*)(p + 4), &v, 0x84, 1, 0, 0, 0, 1, 1.0f);
                    if (*name == 'r' || *name == 's' || *name == 'y') {
                        SpawnParticleEffect(*(u32*)(p + 4), &v, 0x80, 1, 0, 0, 0, 1, 1.0f);
                    } else {
                        SpawnParticleEffect(*(u32*)(p + 4), &v, 0x81, 1, 0, 0, 0, 1, 1.0f);
                    }
                    Actor_PlaySound(p, 0x30001, 0);
                } else {
                    L::tfl2FillParam(p, region, i, j, ball);
                }
                p[0x11c] = 0;
            }
        } else {
            --*(s32*)(p + 0x244);
        }
        u8* mgr = *(u8**)((u8*)gGraphicsMgr + 0x24);
        if (!mgr[0x7f4]) {
            mgr[0x7f5] = 1;
        }
        break;
    }
    default:
    case 1:
        p[0x11c] = 0;
        break;
    case 8:
        break;
    }
}
#pragma opt_lifetimes reset
// TFL2 init (vtable slot 1)
static inline s32 tfl2Clamp(s32 v) {
    s32 r = v;
    if (v < 0) {
        r = 0;
    } else if (v >= 0x200) {
        r = 0x1ff;
    }
    return r;
}

// TFL2 init (vtable slot 1): decode the spawn parameter (kind, mode, tile to leave behind),
// set the hit box for the kind, and mark the floor's tiles (0x6) under it.
extern "C" void Tfl2_Init(u8* this_) {
    u8* tfl = this_;
    /* kind */ *(u32*)(tfl + 0x234) = *(u32*)(tfl + 0x90) & 0xf;
    /* mode */ *(u32*)(tfl + 0x238) = (*(u32*)(tfl + 0x90) >> 4) & 0xf;
    /* tile left behind */ *(u32*)(tfl + 0x240) = (*(u32*)(tfl + 0x90) >> 12) & 0xfff;
    /* tilt angle */ *(f32*)(tfl + 0x248) = 0.0f;
    switch (*(s32*)(tfl + 0x234)) {
    default:
    case 6:
        *(f32*)(tfl + 0x60) = -32.0f;
        *(f32*)(tfl + 0x64) = -32.0f;
        *(f32*)(tfl + 0x68) = 32.0f;
        *(f32*)(tfl + 0x6c) = 32.0f;
        break;
    case 2:
        *(f32*)(tfl + 0x60) = -40.0f;
        *(f32*)(tfl + 0x64) = -32.0f;
        *(f32*)(tfl + 0x68) = 40.0f;
        *(f32*)(tfl + 0x6c) = 32.0f;
        break;
    case 3:
        *(f32*)(tfl + 0x60) = -24.0f;
        *(f32*)(tfl + 0x64) = -32.0f;
        *(f32*)(tfl + 0x68) = 24.0f;
        *(f32*)(tfl + 0x6c) = 32.0f;
        break;
    case 4:
    case 5:
        *(f32*)(tfl + 0x60) = -16.0f;
        *(f32*)(tfl + 0x64) = -50.0f;
        *(f32*)(tfl + 0x68) = 24.0f;
        *(f32*)(tfl + 0x6c) = 50.0f;
        *(f32*)(tfl + 0x248) = -0.06f;
        break;
    }
    /* timer */ *(s32*)(tfl + 0x244) = 20;
    if (gGameContext[0x7f] == 1) {
        /* open tile */ *(s16*)(tfl + 0x252) = 12;
    } else {
        *(s16*)(tfl + 0x252) = 13;
    }
    if (*(s32*)(tfl + 0x234) >= 2) {
        f32 x = *(f32*)(tfl + 0xc);
        s32 room = *(s32*)(tfl + 0x4);
        Tfl2RoomCfg* cfg = GetAreaManager();
        Tfl2Rect roomRect = room < 8 ? cfg->rectA : cfg->rectB;
        f32 y;
        f32 roomTop = roomRect.y0;
        for (s32 col = 0; col < lbl_8046F788[*(s32*)(tfl + 0x234)]; col++) {
            s32 tileX = (s32)(x - roomRect.x0);
            y = *(f32*)(tfl + 0x10);
            for (s32 row = 0; row < lbl_8046F7A4[*(s32*)(tfl + 0x234)]; row++) {
                s32 tileY = (s32)(y - roomTop);
                s32 clampedX = tfl2Clamp(tileX);
                if (tileY < 0) {
                    tileY = 0;
                } else if (tileY >= 0x200) {
                    tileY = 0x1ff;
                }
                s32 clampedY = tileY;
                MapData_SetTile(gGraphicsMgr->x20, *(u32*)(tfl + 0x4),
                            ((clampedY << 1) & 0x200) | (clampedX & 0x100) | (clampedY & 0xf0) | ((clampedX >> 4) & 0xf), 6);
                y += 16.0f;
            }
            x += 16.0f;
        }
    }
    /* state */ *(s32*)(tfl + 0x230) = 0;
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
