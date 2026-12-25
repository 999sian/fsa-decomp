#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

extern "C" {
void* GetAreaManager();
void MapData_SetTile(void* mgr, s32 room, u32 key, s32 n);
}

static inline s32 clampTileCoordinate(s32 v) {
    s32 r = v;
    if (v < 0) r = 0;
    else if (v >= 0x200) r = 0x1ff;
    return r;
}

struct Box4 {
    f32 a, b, c, d;
};

extern "C" const f32 lbl_805408C8;
extern "C" const f32 lbl_805408DC;
extern "C" const f32 lbl_805408F4;
extern "C" const f32 lbl_805408FC;
extern "C" const f32 lbl_80540900;
extern "C" const f32 lbl_80540904;
extern "C" const f32 lbl_80540908;
extern "C" const f32 lbl_8054090C;
extern "C" f32 lbl_80540948;
extern "C" f32 lbl_8054094C;
extern "C" f32 lbl_80540950;
extern "C" f32 lbl_80540954;
extern "C" f32 lbl_80540958;
extern "C" f32 lbl_8054095C;
extern "C" s32 sBlockTileRows[];
extern "C" s32 sBlockTileColumns[];
extern void* lbl_8053AAF8;
extern void* lbl_8053AB10;


extern "C" char lbl_804A83A0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802ACEA4(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804A83A0;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

#include "Game/ItemBase.h"
#include "JSystem/JKernel/JKRFileLoader.h"
extern "C" void fn_802F745C(void* mgr, Vec* pos, void* resource, DrawRec* rec);
extern "C" void fn_802F6CF4(void* mgr, Vec* pos, void* resource, DrawRec* rec);
extern "C" void* GetAreaManager();
extern "C" f64 lbl_805408D0;
extern "C" void* lbl_8053AAF8;
extern "C" void* lbl_8053AB10;
extern "C" f32 lbl_805408CC;
extern "C" f32 lbl_805408D8;

#pragma pool_data on
extern "C" const s32 platformTileX[7]={4,4,6,4,6,6,4};
extern "C" const s32 platformTileY[7]={4,4,5,5,6,6,4};
extern "C" const u16 platformTiles[16]={0x1b0,0x1b0,0x1b0,0x1b0,0x1b0,0x1d8,0x1da,0x1b0,0x1b0,0x1d9,0x1db,0x1b0,0x1b0,0x1b0,0x1b0,0x1b0};
extern "C" const f32 platformCenterX[7]={32,32,48,32,64,64,32};
extern "C" const f32 platformCenterY[7]={32,32,40,40,64,64,32};
extern "C" const f32 platformScaleX[7]={1,1,1.5f,1,1,1,1};
extern "C" const f32 platformScaleY[7]={1,1,1.3f,1.3f,1,1,1};
extern "C" const char platformTexture[20]="otosiana_bg_s.bti";
extern "C" const char platformFloor[16]="floor_smp.bin";
extern "C" const char platformSwordLeft[28]="mastersword_left_smp.bin";
extern "C" const char platformHouseLeft[20]="house_left_smp.bin";
extern "C" const char platformTree0[16]="tree0_smp.bin";
extern "C" const char platformTree1[16]="tree1_smp.bin";
extern "C" const char platformField[16]="field_smp.bin";
extern "C" const char platformSwordRight[28]="mastersword_right_smp.bin";
extern "C" const char platformHouseRight[20]="house_right_smp.bin";
extern "C" const char platformGround[16]="jimen_smp.bin";
extern "C" const char platformHouse[16]="house_smp.bin";
#pragma pool_data reset

static inline void platformTranslate(f32 m[3][4], f32 x, f32 y, f32 z) {
    m[0][3]=x; m[1][3]=y; m[2][3]=z;
}
static inline void platformSet33(f32 m[3][4], f32 xx, f32 xy, f32 xz, f32 yx, f32 yy, f32 yz, f32 zx, f32 zy, f32 zz) {
    m[0][0]=xx; m[0][1]=xy; m[0][2]=xz;
    m[1][0]=yx; m[1][1]=yy; m[1][2]=yz;
    m[2][0]=zx; m[2][1]=zy; m[2][2]=zz;
}
static inline void platformSetVec(Vec* v, f32 x, f32 y, f32 z) {
    v->x=x; v->y=y; v->z=z;
}
extern "C" double cos(double);
extern "C" double sin(double);
extern "C" const f32 sincosTable___5JMath[];
// Draws the platform model called `name` at `pos`
static inline void platformDrawModel(Actor* self, Vec* pos, const char* name, DrawRec* rec) {
    if ((s32)self->field_04 < 8) {
        void* model = (*(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4))->getResource('SMP ', name);
        fn_802F6CF4(*(void**)((u8*)lbl_8053AB10 + 0x20), pos, model, rec);
    }
}
static inline void platformRotation(f32 m[3][4], const f32 ry) {
    f32 sz, sy, sx, cz, cy, cx;
    cx=cos(0.0);
    cy=cos(ry);
    cz=cos(0.0);
    sx=sin(0.0);
    sy=sin(ry);
    sz=sin(0.0);
    m[0][0]=cy*cx;
    m[1][0]=cy*sx;
    m[2][0]=-sy;
    f32 czcx=cz*cx;
    f32 szsy=sz*sy;
    f32 czsx=cz*sx;
    f32 szsx=sz*sx;
    f32 szcx=sz*cx;
    m[0][1]=szsy*cx-czsx;
    m[1][1]=szsy*sx+czcx;
    m[2][1]=sz*cy;
    m[0][2]=czcx*sy+szsx;
    m[1][2]=czsx*sy-szcx;
    m[2][2]=cz*cy;
}
static inline void platformRotationY(f32 m[3][4], const f32 ry) {
    f32 sz, sx, cz, cy, cx, sy;
    cx=cos(0.0);
    cy=cos(ry);
    cz=cos(0.0);
    sx=sin(0.0);
    sy=sin(ry);
    sz=sin(0.0);
    m[0][0]=cy*cx;
    m[1][0]=cy*sx;
    m[2][0]=-sy;
    f32 czcx=cz*cx;
    f32 szsy=sz*sy;
    f32 czsx=cz*sx;
    f32 szsx=sz*sx;
    f32 szcx=sz*cx;
    m[0][1]=szsy*cx-czsx;
    m[1][1]=szsy*sx+czcx;
    m[2][1]=sz*cy;
    m[0][2]=czcx*sy+szsx;
    m[1][2]=czsx*sy-szcx;
    m[2][2]=cz*cy;
}
static inline f32 platformSin(f32 angle) {
    return JMASinRadian(angle);
}
static inline f32 platformCos(f32 angle) {
    if (angle < 0.0f) angle = -angle;
    return JMath::sincosTable_.mTable[static_cast<u16>(2048.0f / JMath::TAngleConstant_<f32>::RADIAN_DEG360() * angle) & 0x7ff].second;
}

#pragma optimization_level 4
// Draws a trapdoor (kind at +0x234): the pit texture beneath it, then its two halves,
// each rotated open by the angle at +0x248 (the right half mirrored around its hinge).
extern "C" void TrapDoor_Draw(Actor* self) {
    DrawRec rec;
    f32 mtx[3][4];
    Vec pitCenter;

    rec.b1c = -1;
    rec.b1d = -2;
    platformTranslate(mtx, 0.0f, 0.0f, 0.0f);
    platformSet33(mtx, platformScaleX[*(s32*)((u8*)self + 0x234)], 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                  platformScaleY[*(s32*)((u8*)self + 0x234)]);
    rec.w18 = mtx;
    void* pitTexture = (*(JKRFileLoader**)((u8*)lbl_8053AAF8 + 0xa4))->getResource('TIMG', platformTexture);
    platformSetVec(&pitCenter, self->field_0C.x + platformCenterX[*(s32*)((u8*)self + 0x234)],
                   self->field_0C.y + platformCenterY[*(s32*)((u8*)self + 0x234)], self->field_0C.z);
    if ((s32)self->field_04 < 8) {
        fn_802F745C(*(void**)((u8*)lbl_8053AB10 + 0x20), &pitCenter, pitTexture, &rec);
    }

    // Left half.
    platformTranslate(mtx, 0.0f, 0.0f, 0.0f);
    platformRotationY(mtx, *(f32*)((u8*)self + 0x248));
    rec.b1c = -1;
    rec.b1d = -1;
    rec.b21 = 1;
    rec.w18 = mtx;
    switch (*(s32*)((u8*)self + 0x234)) {
    default:
        platformDrawModel(self, &self->field_0C, platformFloor, &rec);
        break;
    case 1:
        platformDrawModel(self, &self->field_0C, platformSwordLeft, &rec);
        break;
    case 2:
        platformDrawModel(self, &self->field_0C, platformHouseLeft, &rec);
        break;
    case 3:
        platformDrawModel(self, &self->field_0C, platformTree0, &rec);
        platformDrawModel(self, &self->field_0C, platformTree1, &rec);
        break;
    case 4:
    case 5:
        break;
    case 6:
        platformDrawModel(self, &self->field_0C, platformField, &rec);
        break;
    }

    // Right half.
    platformTranslate(mtx, 0.0f, 0.0f, 0.0f);
    if (*(s32*)((u8*)self + 0x234) == 3 || *(s32*)((u8*)self + 0x234) == 4 || *(s32*)((u8*)self + 0x234) == 5) {
        platformRotation(mtx, 3.1415927f - *(f32*)((u8*)self + 0x248));
    } else {
        platformRotation(mtx, -*(f32*)((u8*)self + 0x248));
    }
    rec.w18 = mtx;
    switch (*(s32*)((u8*)self + 0x234)) {
    default: {
        Vec floorPos;
        f32 angle = *(f32*)((u8*)self + 0x248);
        platformSetVec(&floorPos, (64.0f + self->field_0C.x) - 32.0f * platformCos(-angle),
                       32.0f * platformSin(angle) + self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &floorPos, platformFloor, &rec);
        break;
    }
    case 1: {
        Vec swordPos;
        f32 angle = *(f32*)((u8*)self + 0x248);
        platformSetVec(&swordPos, (64.0f + self->field_0C.x) - 32.0f * platformCos(-angle),
                       32.0f * platformSin(angle) + self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &swordPos, platformSwordRight, &rec);
        break;
    }
    case 2: {
        Vec housePos;
        f32 angle = *(f32*)((u8*)self + 0x248);
        platformSetVec(&housePos, (96.0f + self->field_0C.x) - 48.0f * platformCos(-angle),
                       48.0f * platformSin(angle) + self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &housePos, platformHouseRight, &rec);
        break;
    }
    case 3: {
        Vec tree0Pos;
        platformSetVec(&tree0Pos, 64.0f + self->field_0C.x, self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &tree0Pos, platformTree0, &rec);
        Vec tree1Pos;
        platformSetVec(&tree1Pos, 64.0f + self->field_0C.x, self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &tree1Pos, platformTree1, &rec);
        break;
    }
    case 4:
    case 5:
        rec.b1c = 1;
        rec.b1d = -1;
        if (*(s32*)((u8*)self + 0x230) == 7) {
            Vec groundPos;
            platformSetVec(&groundPos, 96.0f + self->field_0C.x, self->field_0C.y, self->field_0C.z);
            platformDrawModel(self, &groundPos, platformGround, &rec);
        } else if (*(s32*)((u8*)self + 0x230) != 8) {
            Vec housePos;
            platformSetVec(&housePos, 96.0f + self->field_0C.x, self->field_0C.y, self->field_0C.z);
            platformDrawModel(self, &housePos, platformHouse, &rec);
        }
        break;
    case 6: {
        Vec fieldPos;
        f32 angle = *(f32*)((u8*)self + 0x248);
        platformSetVec(&fieldPos, (64.0f + self->field_0C.x) - 32.0f * platformCos(-angle),
                       32.0f * platformSin(angle) + self->field_0C.y, self->field_0C.z);
        platformDrawModel(self, &fieldPos, platformField, &rec);
        break;
    }
    }
}
extern "C" {
void fn_80239914(void* box, s32 room, void* obj);
Vec* GetPlayerPosition(s32 idx);
u8 fn_8022F478(s32 idx);
u8 fn_80234F68(s32 idx);
s32 fn_801F2718(Actor* a, u32 fourcc);
void fn_8023A89C(void* box, s32 room, void* out);
u8 fn_8023A97C(s32 idx, void* box, s32 room, void* out);
u8 isRoomSwitchSet(void* mgr, s32 idx);
u16 MapData_GetTile(void* mgr, s32 room, s32 key);
void SpawnParticleEffect(s32 room, Vec* vec, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f);
void Actor_PlaySound(Actor* a, u32 id, s32 n);
void fn_802D79E8(void* mgr, s32 room, s32 n, f32 a, f32 b);
char* GetStageTypeName(void* mgr);
}
static inline Box4 platformRoomBox(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    return *(Box4*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}
// Index of the map tile at (x, y), in pixels from the room's corner
static inline s32 platformTileIndex(s32 x, s32 y) {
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
static inline JGeometry::TBox2f& platformRoomTBox(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    return *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}
static inline void platformGetRoomBox(Box4& out, s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    out = *(Box4*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}
extern "C" const f32 lbl_805408EC;
extern "C" const f32 lbl_805408F0;
extern "C" const f32 lbl_805408F8;
extern "C" const f32 lbl_80540910;
extern "C" const f32 lbl_80540914;
extern "C" const f32 lbl_80540918;
extern "C" const f32 lbl_8054091C;
extern "C" const f32 lbl_80540920;
extern "C" const f64 lbl_80540928;
extern "C" const f32 lbl_80540930;
extern "C" const f64 lbl_80540938;
extern "C" const f32 lbl_80540940;
extern "C" const f32 lbl_80540944;
static inline s32 platformTileAt(JGeometry::TBox2f& b, Actor* a) {
    f32 py;
    f32 px = a->field_0C.x;
    py = a->field_0C.y;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    s32 tx = (s32)(px - b.i.x);
    s32 ty = (s32)(py - b.i.y);
    s32 x = clampTileCoordinate(tx);
    if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
    s32 y = ty;
    return ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
}
static inline void platformFillCol(Actor* a, s32 tx, f32 by, f32 step, f32& y, s32 tile) {
    u8* p = (u8*)a;
    y = a->field_0C.y;
    for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
        s32 ty = (s32)(y - by);
        MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, platformTileIndex(tx, ty), tile);
        y += step;
    }
}
static inline void platformFillColPit(Actor* a, s32 tx, f32 by, f32 step, f32& y) {
    u8* p = (u8*)a;
    y = a->field_0C.y;
    for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
        s32 ty = (s32)(y - by);
        MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, platformTileIndex(tx, ty), (u16)(*(u16*)(p + 0x252) & 0xffff));
        y += step;
    }
}
static inline void platformFill6(Actor* a, JGeometry::TBox2f& b) {
    f32 bx, step, y, x, by;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, 6);
        x += step;
    }
}
static inline void platformFill6(Actor* a, JGeometry::TBox2f& b, s32& i) {
    f32 bx, step, y, x, by;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, 6);
        x += step;
    }
}
static inline void platformFillConst(Actor* a, JGeometry::TBox2f& b, s32 tile) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, tile);
        x += step;
    }
}
static inline void platformFillConst(Actor* a, JGeometry::TBox2f& b, s32 tile, s32& i) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, tile);
        x += step;
    }
}
static inline void platformFillPit(Actor* a, JGeometry::TBox2f& b) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillColPit(a, tx, by, step, y);
        x += step;
    }
}
static inline void platformFillPit(Actor* a, JGeometry::TBox2f& b, s32& i) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        platformFillColPit(a, tx, by, step, y);
        x += step;
    }
}
static inline void platformRestoreTiles(Actor* a, JGeometry::TBox2f& b) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    s32 kind;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (s32 j = 0; j < platformTileY[kind = *(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - by);
            s32 tile = platformTileIndex(tx, ty);
            if (kind != 1) {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, (u16)(*(u16*)(p + 0x250) & 0xffff));
            } else {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, ((const u16(*)[4])platformTiles)[i][j]);
            }
            y += step;
        }
        x += step;
    }
}
static inline void platformFillParam(Actor* a, JGeometry::TBox2f& b) {
    f32 step, bx, by, x, y;
    s32 j;
    u8* p = (u8*)a;
    x = lbl_805408F0 + a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
            s32 cx = tx;
            s32 ty = (s32)(y - by);
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
            MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((ty << 1) & 0x200) | (cx & 0x100) | (ty & 0xf0) | ((cx >> 4) & 0xf),
                            *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void platformFillParam(Actor* a, JGeometry::TBox2f& b, s32& i) {
    f32 step, bx, by, x, y;
    s32 j;
    u8* p = (u8*)a;
    x = lbl_805408F0 + a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
            s32 cx = tx;
            s32 ty = (s32)(y - by);
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
            MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((ty << 1) & 0x200) | (cx & 0x100) | (ty & 0xf0) | ((cx >> 4) & 0xf),
                            *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
#pragma opt_lifetimes off
static inline void platformFill6(Actor* a, JGeometry::TBox2f& b, s32& tx, s32& i) {
    f32 bx, step, y, x, by;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, 6);
        x += step;
    }
}
static inline void platformFillConst(Actor* a, JGeometry::TBox2f& b, s32 tile, s32& tx, s32& i) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        tx = (s32)(x - bx);
        platformFillCol(a, tx, by, step, y, tile);
        x += step;
    }
}
static inline void platformFillPit(Actor* a, JGeometry::TBox2f& b, s32& tx, s32& i) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        tx = (s32)(x - bx);
        platformFillColPit(a, tx, by, step, y);
        x += step;
    }
}
static inline void platformFillParam(Actor* a, JGeometry::TBox2f& b, s32& i, const s32* tableX) {
    f32 step, bx, by, x, y;
    s32 j;
    u8* p = (u8*)a;
    x = lbl_805408F0 + a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < tableX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
            s32 cx = tx;
            s32 ty = (s32)(y - by);
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
            MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((ty << 1) & 0x200) | (cx & 0x100) | (ty & 0xf0) | ((cx >> 4) & 0xf),
                            *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
static inline void platformEffect(Actor* a, s32 id, s32 mode) {
    JGeometry::TVec3<f32> v(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
    SpawnParticleEffect(a->field_04, &v, id, mode, 0, 0, 0, 1, lbl_805408CC);
}
static inline s32 platformTileAt2(JGeometry::TBox2f& b, Actor* a) {
    f32 py;
    f32 px = a->field_0C.x;
    py = a->field_0C.y;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    s32 tx = (s32)(px - b.i.x);
    s32 ty = (s32)(py - b.i.y);
    if (tx < 0) tx = 0; else if (tx >= 0x200) tx = 0x1ff;
    if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
    s32 hi = ((ty << 1) & 0x200) | (tx & 0x100) | (ty & 0xf0);
    return hi | ((tx >> 4) & 0xf);
}
static inline void platformRestoreTiles(Actor* a, JGeometry::TBox2f& b, s32& j) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    s32 room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    s32 kind;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (j = 0; j < platformTileY[kind = *(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - by);
            s32 tile = platformTileIndex(tx, ty);
            if (kind != 1) {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, (u16)(*(u16*)(p + 0x250) & 0xffff));
            } else {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, ((const u16(*)[4])platformTiles)[i][j]);
            }
            y += step;
        }
        x += step;
    }
}
static inline void platformRestoreTilesRoom(Actor* a, JGeometry::TBox2f& b, s32& room) {
    f32 bx, step, by, x, y;
    u8* p = (u8*)a;
    x = a->field_0C.x;
    room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    s32 kind;
    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (s32 j = 0; j < platformTileY[kind = *(s32*)(p + 0x234)]; j++) {
            s32 ty = (s32)(y - by);
            s32 tile = platformTileIndex(tx, ty);
            if (kind != 1) {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, (u16)(*(u16*)(p + 0x250) & 0xffff));
            } else {
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, tile, ((const u16(*)[4])platformTiles)[i][j]);
            }
            y += step;
        }
        x += step;
    }
}
static inline void platformFillParamRoom(Actor* a, JGeometry::TBox2f& b, s32& i, s32& room) {
    f32 step, bx, by, x, y;
    s32 j;
    u8* p = (u8*)a;
    x = lbl_805408F0 + a->field_0C.x;
    room = a->field_04;
    u8* mgr = (u8*)GetAreaManager();
    b = *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
    by = b.i.y;
    step = 16.0f;
    bx = b.i.x;
    for (i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
        s32 tx = (s32)(x - bx);
        y = a->field_0C.y;
        for (j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
            s32 cx = tx;
            s32 ty = (s32)(y - by);
            if (cx < 0) cx = 0; else if (cx >= 0x200) cx = 0x1ff;
            if (ty < 0) ty = 0; else if (ty >= 0x200) ty = 0x1ff;
            MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((ty << 1) & 0x200) | (cx & 0x100) | (ty & 0xf0) | ((cx >> 4) & 0xf),
                            *(s32*)(p + 0x240) & 0xffff);
            y += step;
        }
        x += step;
    }
}
extern "C" void fn_802ADC18(Actor* a) {
    u8* p = (u8*)a;
    s32 hit, sbal, k, count, i7;
    JGeometry::TBox2f b;
    JGeometry::TVec2<f32> pt;
    JGeometry::TBox2f box;
    JGeometry::TVec3<f32> pos(a->field_0C);

    switch (*(s32*)(p + 0x234)) {
    case 6:
    default:
        a->field_0C.x += lbl_805408DC;
        a->field_0C.y += lbl_805408DC;
        break;
    case 2:
        a->field_0C.x += lbl_805408EC;
        a->field_0C.y += lbl_805408F4;
        break;
    case 3:
        a->field_0C.x += lbl_805408DC;
        a->field_0C.y += lbl_805408F4;
        break;
    case 4:
    case 5:
        *(f32*)(p + 0x80) = lbl_805408F8;
        *(f32*)(p + 0x84) = lbl_805408F8;
        *(f32*)(p + 0x88) = lbl_805408EC;
        *(f32*)(p + 0x8c) = lbl_805408EC;
        box = *(JGeometry::TBox2f*)(p + 0x80);
        a->field_0C.x += lbl_805408EC;
        a->field_0C.y += lbl_805408EC;
        pt = JGeometry::TVec2<f32>(a->field_0C.x, a->field_0C.y);
        box.addPos(pt);
        fn_80239914(&box, a->field_04, *(void**)(p + 0x198));
        *(JGeometry::TVec3<f32>*)&a->field_0C = pos;
        a->field_0C.y += lbl_805408EC;
        a->field_60 = lbl_805408FC;
        a->field_64 = lbl_80540900;
        a->field_68 = lbl_80540904;
        a->field_6C = lbl_80540908;
        break;
    }

    hit = -1;
    pt = JGeometry::TVec2<f32>(a->field_0C.x, a->field_0C.y);
    box.set(*(JGeometry::TBox2f*)&a->field_60);
    box.addPos(pt);
    for (s32 j = 0; j < 4; j++) {
        JGeometry::TVec3<f32> v(*GetPlayerPosition(j));
        u8 inside = 0;
        if (v.x >= box.i.x && v.y >= box.i.y && v.x < box.f.x && v.y < box.f.y) inside = 1;
        if (inside) {
            hit = j;
            if (!fn_8022F478(j)) break;
            hit = -1;
        }
    }
    if (*(s32*)(p + 0x23c) == 1 && hit >= 0 && !fn_80234F68(hit)) hit = -1;
    sbal = fn_801F2718(a, 'SBAL');
    fn_8023A89C(&box, a->field_04, &pt);
    count = 0;
    for (k = 0; k < 4; k++) {
        if (fn_8023A97C(k, &box, a->field_04, &pt)) count++;
    }
    *(JGeometry::TVec3<f32>*)&a->field_0C = pos;
    JGeometry::TVec3<f32> v4;

    switch (*(s32*)(p + 0x230)) {
    case 0: {
        *(u16*)(p + 0x250) = MapData_GetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, platformTileAt(b, a));
        *(s32*)(p + 0x230) = 1;
        break;
    }
    case 1: {
        s32 n = *(s32*)(p + 0x238);
        if (n != 0) {
            if (isRoomSwitchSet(GetAreaManager(), n)) *(s32*)(p + 0x230) = 2;
        } else {
            *(s32*)(p + 0x230) = 2;
        }
        s32 type = *(s32*)(p + 0x234);
        if (type == 4 || type == 5) {
            *(s32*)(p + 0x230) = 2;
        } else if (*(s32*)(p + 0x230) == 2 && type >= 2) {
            *(s32*)(p + 0x230) = 3;
            Actor_PlaySound(a, 0x3001b, 0);
        }
        break;
    }
    case 2:
        switch (*(s32*)(p + 0x234)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6: {
            s32 mode = *(s32*)(p + 0x23c);
            if (!((mode == 0 || mode == 2) && (hit >= 0 || sbal >= 0))) {
                if (mode == 0) break;
                if (!(u8)a->v11()) break;
            }
            JGeometry::TVec3<f32> v0(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v0, 0x381, 0, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v1(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v1, 0x382, 0, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v2(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v2, 0x383, 0, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v3(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v3, 0x384, 0, 0, 0, 0, 1, lbl_805408CC);
            if (hit >= 0) {
                a->v10(0xff, 1);
                Actor_PlaySound(a, 0x30009, 0);
            }
            platformFill6(a, b);
            *(s32*)(p + 0x230) = 3;
            Actor_PlaySound(a, 0x3001b, 0);
            break;
        }
        case 4:
        case 5:
            if (count == 4) {
                a->v10(0xff, 1);
                Actor_PlaySound(a, 0x30009, 0);
                platformFillConst(a, b, 0x7c);
                *(f32*)(p + 0x24c) = lbl_80540910;
                *(s32*)(p + 0x230) = 6;
                Actor_PlaySound(a, 0x3001b, 0);
            }
            break;
        }
        break;
    case 3:
        *(f32*)(p + 0x248) += lbl_80540914;
        if (*(f32*)(p + 0x248) >= lbl_80540918) {
            *(f32*)(p + 0x248) = lbl_8054091C;
            platformFillPit(a, b);
            *(s32*)(p + 0x244) = 0x28;
            if (*(s32*)(p + 0x23c) == 2) {
                *(s32*)(p + 0x230) = 8;
            } else {
                *(s32*)(p + 0x230) = 4;
            }
        }
        break;
    case 4:
        if (*(s32*)(p + 0x244) == 0 && hit < 0 && sbal < 0) {
            Actor_PlaySound(a, 0x3001c, 0);
            *(s32*)(p + 0x230) = 5;
        } else if (*(s32*)(p + 0x244) != 0) {
            *(s32*)(p + 0x244) -= 1;
            if (*(s32*)(p + 0x244) == 0 && *(s32*)(p + 0x23c) != 0 && (u8)a->v11() == 1) {
                *(s32*)(p + 0x244) = 1;
            }
        }
        break;
    case 5:
        *(f32*)(p + 0x248) -= 0.04f;
        if (*(f32*)(p + 0x248) < 0.0f) {
            *(f32*)(p + 0x248) = 0.0f;
            platformRestoreTiles(a, b);
            *(s32*)(p + 0x230) = 2;
            JGeometry::TVec3<f32> v0(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v0, 0x381, 1, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v1(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v1, 0x382, 1, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v2(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v2, 0x383, 1, 0, 0, 0, 1, lbl_805408CC);
            JGeometry::TVec3<f32> v3(lbl_805408DC + a->field_0C.x, lbl_805408DC + a->field_0C.y, lbl_805408C8);
            SpawnParticleEffect(a->field_04, &v3, 0x384, 1, 0, 0, 0, 1, lbl_805408CC);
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
        u8* game = *(u8**)((u8*)lbl_8053AB10 + 0x24);
        if (game[0x7f4] == 0) game[0x7f5] = 1;
        break;
    }
    case 7: {
        if (*(s32*)(p + 0x244) == 0) {
            *(f32*)(p + 0x248) -= *(f32*)(p + 0x24c);
            *(f32*)(p + 0x24c) += 0.0012;
            if (*(f32*)(p + 0x248) <= -3.2f) {
                *(f32*)(p + 0x248) = -3.2f;
                *(s32*)(p + 0x230) = 8;
                fn_802D79E8(GetAreaManager(), a->field_04, 1, lbl_80540944, lbl_805408C8);
                v4.x = lbl_805408EC + (lbl_805408F0 + a->field_0C.x);
                v4.y = lbl_805408EC + a->field_0C.y;
                v4.z = lbl_805408C8;
                SpawnParticleEffect(a->field_04, &v4, 0x263, 0, 0, 0, 0, 1, lbl_805408CC);
                if (*(s32*)(p + 0x234) == 4) {
                    char* name = GetStageTypeName(GetAreaManager());
                    SpawnParticleEffect(a->field_04, &v4, 0x82, 1, 0, 0, 0, 1, lbl_805408CC);
                    SpawnParticleEffect(a->field_04, &v4, 0x83, 1, 0, 0, 0, 1, lbl_805408CC);
                    SpawnParticleEffect(a->field_04, &v4, 0x84, 1, 0, 0, 0, 1, lbl_805408CC);
                    if (name[0] == 'r' || name[0] == 's' || name[0] == 'y') {
                        SpawnParticleEffect(a->field_04, &v4, 0x80, 1, 0, 0, 0, 1, lbl_805408CC);
                    } else {
                        SpawnParticleEffect(a->field_04, &v4, 0x81, 1, 0, 0, 0, 1, lbl_805408CC);
                    }
                    Actor_PlaySound(a, 0x30001, 0);
                } else {
                    platformFillParam(a, b, i7);
                }
                *(u8*)(p + 0x11c) = 0;
            }
        } else {
            *(s32*)(p + 0x244) -= 1;
        }
        u8* game = *(u8**)((u8*)lbl_8053AB10 + 0x24);
        if (game[0x7f4] == 0) game[0x7f5] = 1;
        break;
    }
    case 8:
        break;
    default:
        *(u8*)(p + 0x11c) = 0;
        break;
    }
}
#pragma opt_lifetimes reset
// Init: decodes the spawn parameter (type, two settings, size), sets the hit box for the type and,
// for types 2 and up, stamps tile 6 over every 16px map tile the object covers.
extern "C" void fn_802AEE10(Actor* a) {
    f32 tileSize;
    f32 originX;
    f32 tileX;
    f32 tileY;
    f32 originY;
    s32 col;
    u8* p = (u8*)a;
    f32 zero = 0.0f;
    *(s32*)(p + 0x234) = a->field_90 & 0x7f;           // type
    *(s32*)(p + 0x238) = (a->field_90 >> 7) & 0x1f;
    *(s32*)(p + 0x240) = (a->field_90 >> 12) & 0xfff;
    *(s32*)(p + 0x23c) = (a->field_90 >> 24) & 3;      // size
    *(f32*)(p + 0x248) = zero;

    switch (*(s32*)(p + 0x234)) {
    case 6:
    default:
        if (*(s32*)(p + 0x23c) == 1) {
            a->field_60 = -20.0f;
            a->field_64 = -20.0f;
            a->field_68 = 20.0f;
            a->field_6C = 20.0f;
        } else {
            a->field_60 = -32.0f;
            a->field_64 = -32.0f;
            a->field_68 = 32.0f;
            a->field_6C = 32.0f;
        }
        break;
    case 2:
        a->field_60 = -40.0f;
        a->field_64 = -32.0f;
        a->field_68 = 40.0f;
        a->field_6C = 32.0f;
        break;
    case 3:
        a->field_60 = -24.0f;
        a->field_64 = -32.0f;
        a->field_68 = 24.0f;
        a->field_6C = 32.0f;
        break;
    case 4:
    case 5:
        a->field_60 = -16.0f;
        a->field_64 = -50.0f;
        a->field_68 = 24.0f;
        a->field_6C = 50.0f;
        *(f32*)(p + 0x248) = -0.06f;
        break;
    }

    *(s32*)(p + 0x244) = 0x14;
    if (((u8*)lbl_8053AAF8)[0x7f] == 1) {
        *(s16*)(p + 0x252) = 12;
    } else {
        *(s16*)(p + 0x252) = 13;
    }

    if (*(s32*)(p + 0x234) >= 2) {
        tileX = a->field_0C.x;
        s32 room = a->field_04;
        u8* mgr = (u8*)GetAreaManager();
        // map origin of the TV (room < 8) or GBA screen
        Box4 bounds = *(Box4*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
        s32* rows = sBlockTileRows;
        s32* columns = sBlockTileColumns;
        originY = bounds.b;
        tileSize = 16.0f;
        originX = bounds.a;
        for (col = 0; col < columns[*(s32*)(p + 0x234)]; col++) {
            s32 mapX = (s32)(tileX - originX);
            tileY = a->field_0C.y;
            for (s32 row = 0; row < rows[*(s32*)(p + 0x234)]; row++) {
                s32 mapY = (s32)(tileY - originY);
                s32 x = clampTileCoordinate(mapX);
                if(mapY < 0) mapY = 0;
                else if(mapY >= 0x200) mapY = 0x1ff;
                s32 y = mapY;
                // tile index in a 2x2 grid of 16x16-tile blocks
                MapData_SetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                  ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), 6);
                tileY += tileSize;
            }
            tileX += tileSize;
        }
    }
    *(s32*)(p + 0x230) = 0;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
