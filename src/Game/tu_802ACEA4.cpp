#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

extern "C" {
void* fn_802D6A9C();
void fn_802F9974(void* mgr, s32 room, u32 key, s32 n);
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
extern "C" s32 lbl_8046C8CC[];
extern "C" s32 lbl_8046C8B0[];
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
extern "C" void* fn_802D6A9C();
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
u16 MapData_GetTile(void* mgr, s32 room, u32 key);
void SpawnParticleEffect(s32 room, Vec* vec, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f);
void Actor_PlaySound(Actor* a, u32 id, s32 n);
void fn_802D79E8(void* mgr, s32 room, s32 n, f32 a, f32 b);
char* GetStageTypeName(void* mgr);
}
static inline Box4 platformRoomBox(s32 room) {
    u8* mgr = (u8*)fn_802D6A9C();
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
    u8* mgr = (u8*)fn_802D6A9C();
    return *(JGeometry::TBox2f*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}
static inline void platformGetRoomBox(Box4& out, s32 room) {
    u8* mgr = (u8*)fn_802D6A9C();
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
extern "C" void fn_802ADC18(Actor* a) {
    u8* p = (u8*)a;
    JGeometry::TBox2f b;
    JGeometry::TVec2<f32> pt;
    JGeometry::TBox2f box;
    JGeometry::TVec3<f32> pos(a->field_0C);
    s32 count;
    s32 sbal;
    s32 hit;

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
    for (s32 i = 0; i < 4; i++) {
        JGeometry::TVec3<f32> v(*GetPlayerPosition(i));
        u8 inside = 0;
        if (v.x >= box.i.x && v.y >= box.i.y && v.x < box.f.x && v.y < box.f.y) inside = 1;
        if (inside) {
            hit = i;
            if (!fn_8022F478(i)) break;
            hit = -1;
        }
    }
    if (*(s32*)(p + 0x23c) == 1 && hit >= 0 && !fn_80234F68(hit)) hit = -1;
    sbal = fn_801F2718(a, 'SBAL');
    fn_8023A89C(&box, a->field_04, &pt);
    count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (fn_8023A97C(i, &box, a->field_04, &pt)) count++;
    }
    *(JGeometry::TVec3<f32>*)&a->field_0C = pos;
    JGeometry::TVec3<f32> v4;

    switch (*(s32*)(p + 0x230)) {
    case 0: {
        f32 py = a->field_0C.y;
        f32 px = a->field_0C.x;
        b = platformRoomTBox(a->field_04);
        s32 xi = (s32)(px - b.i.x);
        s32 yi = (s32)(py - b.i.y);
        s32 x = clampTileCoordinate(xi);
        s32 y = clampTileCoordinate(yi);
        *(u16*)(p + 0x250) = MapData_GetTile(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
            ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf));
        *(s32*)(p + 0x230) = 1;
        break;
    }
    case 1: {
        s32 n = *(s32*)(p + 0x238);
        if (n != 0) {
            if (isRoomSwitchSet(fn_802D6A9C(), n)) *(s32*)(p + 0x230) = 2;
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
            {
                f32 px = a->field_0C.x;
                b = platformRoomTBox(a->field_04);
                f32 by = b.i.y;
                const f32 one = 16.0f;
                f32 bx = b.i.x;
                for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
                    s32 xi = (s32)(px - bx);
                    f32 py = a->field_0C.y;
                    for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
                        s32 yi = (s32)(py - by);
                        s32 x = clampTileCoordinate(xi);
                        s32 y = clampTileCoordinate(yi);
                        fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), 6);
                        py += one;
                    }
                    px += one;
                }
            }
            *(s32*)(p + 0x230) = 3;
            Actor_PlaySound(a, 0x3001b, 0);
            break;
        }
        case 4:
        case 5:
            if (count == 4) {
                a->v10(0xff, 1);
                Actor_PlaySound(a, 0x30009, 0);
                f32 px = a->field_0C.x;
                b = platformRoomTBox(a->field_04);
                f32 by = b.i.y;
                const f32 one = 16.0f;
                f32 bx = b.i.x;
                for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
                    s32 xi = (s32)(px - bx);
                    f32 py = a->field_0C.y;
                    for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
                        s32 yi = (s32)(py - by);
                        s32 x = clampTileCoordinate(xi);
                        s32 y = clampTileCoordinate(yi);
                        fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                            ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), 0x7c);
                        py += one;
                    }
                    px += one;
                }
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
            f32 px = a->field_0C.x;
            b = platformRoomTBox(a->field_04);
            f32 by = b.i.y;
            const f32 one = 16.0f;
            f32 bx = b.i.x;
            for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
                s32 xi = (s32)(px - bx);
                f32 py = a->field_0C.y;
                for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
                    s32 yi = (s32)(py - by);
                    s32 x = clampTileCoordinate(xi);
                    s32 y = clampTileCoordinate(yi);
                    fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                        ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), *(u16*)(p + 0x252));
                    py += one;
                }
                px += one;
            }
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
        if (*(f32*)(p + 0x248) < lbl_805408C8) {
            *(f32*)(p + 0x248) = lbl_805408C8;
            f32 px = a->field_0C.x;
            b = platformRoomTBox(a->field_04);
            const u16* tiles = platformTiles;
            f32 by = b.i.y;
            const f32 one = 16.0f;
            f32 bx = b.i.x;
            for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
                s32 xi = (s32)(px - bx);
                f32 py = a->field_0C.y;
                const u16* row = tiles;
                for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
                    s32 yi = (s32)(py - by);
                    s32 x = clampTileCoordinate(xi);
                    s32 y = clampTileCoordinate(yi);
                    u32 key = ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
                    if (*(s32*)(p + 0x234) != 1) {
                        fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, key, *(u16*)(p + 0x250));
                    } else {
                        fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04, key, *row);
                    }
                    py += one;
                    row++;
                }
                px += one;
                tiles += 4;
            }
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
        *(f32*)(p + 0x24c) = *(f32*)(p + 0x24c) - 0.001;
        if (*(f32*)(p + 0x248) <= (-1.6f)) {
            *(f32*)(p + 0x248) = (-1.6f);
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
            *(f32*)(p + 0x24c) = *(f32*)(p + 0x24c) + 0.0012;
            if (*(f32*)(p + 0x248) <= (-3.2f)) {
                *(f32*)(p + 0x248) = (-3.2f);
                *(s32*)(p + 0x230) = 8;
                fn_802D79E8(fn_802D6A9C(), a->field_04, 1, lbl_80540944, lbl_805408C8);
                v4.x = lbl_805408EC + (lbl_805408F0 + a->field_0C.x);
                v4.y = lbl_805408EC + a->field_0C.y;
                v4.z = lbl_805408C8;
                SpawnParticleEffect(a->field_04, &v4, 0x263, 0, 0, 0, 0, 1, lbl_805408CC);
                if (*(s32*)(p + 0x234) == 4) {
                    char* name = GetStageTypeName(fn_802D6A9C());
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
                    f32 px = lbl_805408F0 + a->field_0C.x;
                    b = platformRoomTBox(a->field_04);
                    f32 by = b.i.y;
                    const f32 one = 16.0f;
                    f32 bx = b.i.x;
                    for (s32 i = 0; i < platformTileX[*(s32*)(p + 0x234)]; i++) {
                        s32 xi = (s32)(px - bx);
                        f32 py = a->field_0C.y;
                        for (s32 j = 0; j < platformTileY[*(s32*)(p + 0x234)]; j++) {
                            s32 yi = (s32)(py - by);
                            s32 x = clampTileCoordinate(xi);
                            s32 y = clampTileCoordinate(yi);
                            fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                                ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), (u16)*(s32*)(p + 0x240));
                            py += one;
                        }
                        px += one;
                    }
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

#pragma opt_propagation off
extern "C" void fn_802AEE10(Actor* a) {
    f32 one;
    f32 bx;
    f32 px;
    f32 py;
    f32 ry0;
    s32 i;
    u8* p = (u8*)a;
    f32 zero = 0.0f;
    *(s32*)(p + 0x234) = a->field_90 & 0x7f;
    *(s32*)(p + 0x238) = (a->field_90 >> 7) & 0x1f;
    *(s32*)(p + 0x240) = (a->field_90 >> 12) & 0xfff;
    *(s32*)(p + 0x23c) = (a->field_90 >> 24) & 3;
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
        px = a->field_0C.x;
        s32 room = a->field_04;
        u8* mgr = (u8*)fn_802D6A9C();
        Box4 box = *(Box4*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
        s32* ta = lbl_8046C8CC;
        s32* tb = lbl_8046C8B0;
        ry0 = box.b;
        one = 16.0f;
        bx = box.a;
        for (i = 0; i < tb[*(s32*)(p + 0x234)]; i++) {
            s32 xi = (s32)(px - bx);
            py = a->field_0C.y;
            for (s32 j = 0; j < ta[*(s32*)(p + 0x234)]; j++) {
                s32 yi = (s32)(py - ry0);
                s32 x = clampTileCoordinate(xi);
                if(yi < 0) yi = 0;
                else if(yi >= 0x200) yi = 0x1ff;
                s32 y = yi;
                fn_802F9974(*(void**)((u8*)lbl_8053AB10 + 0x20), a->field_04,
                  ((y << 1) & 0x200) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf), 6);
                py += one;
            }
            px += one;
        }
    }
    *(s32*)(p + 0x230) = 0;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
