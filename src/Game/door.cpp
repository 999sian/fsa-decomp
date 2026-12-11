// TU 0x802c5950-0x802c8500 (actor DOOR).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#include "JSystem/JGeometry/Box.h"

extern "C" s32 fn_80226BC4(JGeometry::TVec2<f32>* pos, s32 room);

// ---- fn_802C5950_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804A8D88[];

extern "C" void* fn_802C5950(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A8D88;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// fn_802C59B0 - DOOR: add a 2D offset to this->0x258.
extern "C" void fn_802C59B0(char* p, const f32* d) {
    *(f32*)(p + 0x258) += d[0];
    *(f32*)(p + 0x25c) += d[1];
}

// ---- oscluster_802c59d4.cpp ----
extern "C" {

// fn_802C59D4(this) - DOOR's real draw(). A pure no-op override (just
// `blr`) - DOOR renders nothing itself, confirming its visual
// representation is static level geometry rather than an actor-drawn
// model. See [[project_fsa_door_key0_full_depth]].
void fn_802C59D4(void)
{
}

void* Actor_SetVec3_0x0(void* thisObj, f32 x, f32 y, f32 z);
void fn_8013CC50(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
void* fn_801F856C(void);
char* fn_801F666C(void* mgr, s32 handle);
void Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 param, s32 a, s32 b);
void fn_801F0E34(char* p, u32 id, s32 a);
void fn_801F0D20(char* p, s32 a);
s32 fn_801F2718(char* p, u32 id);
void* fn_802D6A9C(void);
s32 fn_802D4C10(void* cfg, s32 room, u16 tile);
void fn_802D7D00(void* cfg, s32 room, s32 idx, s32 open);
u8 fn_802DCD0C(void* cfg);
void fn_8029DEBC(void* map, s32 room, s32 tile, s32 flip, u16 a, u16 b);
void fn_8029DD50(void* map, s32 room, s32 tile, s32 flip, u16 a, u16 b, u16 c, u16 d);
void fn_8029DB2C(void* map, s32 room, s32 tile, s32 flip, u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void fn_8029DF80(void* map, s32 tile, s32 room, s32 a, s32 b, s32 c, s32 d);
void fn_802A3948(void* map, void* pos, s32 a, s32 room, s32 id);
s32 fn_8023AF14(void* box, s32 room, s32 a, f32 z);
s32 fn_8023B8E4(void* box, s32 room, JGeometry::TVec2<f32>* pos, s32 a);
s32 fn_8022CAF8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_8022F514(s32 player);
s32 fn_8022F3DC(s32 player);
u32 fn_8023EEB4(s32 player);
s32 fn_8023EF50(s32 player);
void fn_8023EE28(s32 player);
JGeometry::TVec3<f32>* fn_8023E724(s32 player);
u8 fn_802308E0(s32 player);
u8 fn_8023077C(void);
u8 fn_8023061C(s32 player, s32 a);
u8 fn_80230534(s32 a);
void fn_8037AE30(void* a);
void fn_802C1D90(char* key);
void fn_802C1DFC(char* key);
void fn_8030C210(void* a, void* pos);
u8 fn_8030C2A8(void* a, void* pos);
extern const u8 lbl_8046D598[];
extern void* lbl_8053AC98;
extern u8* lbl_8053AAF8;
extern char* lbl_8053AB10;
extern void* lbl_8053AD70;
extern const f32 lbl_80540D00;
extern const f32 lbl_80540D04;
extern const f32 lbl_80540D08;
extern const f32 lbl_80540D0C;
extern const f32 lbl_80540D10;
extern const f32 lbl_80540D14;
extern const f32 lbl_80540D18;
extern const f32 lbl_80540D1C;
extern const f32 lbl_80540D20;
extern const f32 lbl_80540D24;
extern const f32 lbl_80540D28;
extern const f32 lbl_80540D2C;
extern const f32 lbl_80540D30;
extern const f32 lbl_80540D34;

struct DoorStateVT {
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
    virtual u8 isTriggered();
};

struct DoorVec3 {
    f32 x, y, z;
};

struct Door {
    void* vtable;                  // 0x000
    s32 room;                      // 0x004
    u8 pad008[0x4];
    JGeometry::TVec3<f32> pos;     // 0x00c
    u8 pad018[0x11c - 0x18];
    u8 unk11c;                     // 0x11c
    u8 pad11d[0x230 - 0x11d];
    s32 state;                     // 0x230
    s32 type;                      // 0x234
    s32 dir;                       // 0x238
    s32 size;                      // 0x23c
    s32 locked;                    // 0x240
    s32 tile;                      // 0x244
    s32 player;                    // 0x248
    s32 unk24c;                    // 0x24c
    s32 wait;                      // 0x250
    s32 timer;                     // 0x254
    JGeometry::TVec3<f32> base;    // 0x258
    JGeometry::TVec2<f32> org;     // 0x264
    JGeometry::TBox2<f32> box;     // 0x26c
};

typedef u16 DoorTiles2[4][2];
typedef u16 DoorTiles4[4][4];
typedef u16 DoorTiles6[4][6];

// Map tiles of an opened door, by door type and facing.
static const u16 sOpenTiles2[9][4][2] = {
    { { 0x342, 0x343 }, { 0x350, 0x351 }, { 0x345, 0x355 }, { 0x346, 0x356 } },
    { { 0x342, 0x343 }, { 0x350, 0x351 }, { 0x345, 0x355 }, { 0x346, 0x356 } },
    { { 0x32a, 0x32b }, { 0x338, 0x339 }, { 0x32d, 0x33d }, { 0x32e, 0x33e } },
    { { 0x3a2, 0x3a3 }, { 0x3b0, 0x3b1 }, { 0x3a5, 0x3b5 }, { 0x3a6, 0x3b6 } },
    { { 0x38a, 0x38b }, { 0x398, 0x399 }, { 0x38d, 0x39d }, { 0x38e, 0x39e } },
    { { 0x38a, 0x38b }, { 0x398, 0x399 }, { 0x38d, 0x39d }, { 0x38e, 0x39e } },
    { { 0x38a, 0x38b }, { 0x398, 0x399 }, { 0x38d, 0x39d }, { 0x38e, 0x39e } },
    { { 0x38a, 0x38b }, { 0x398, 0x399 }, { 0x38d, 0x39d }, { 0x38e, 0x39e } },
    { { 0x3a2, 0x3a3 }, { 0x3b0, 0x3b1 }, { 0x3a5, 0x3b5 }, { 0x3a6, 0x3b6 } },
};
static const u16 sOpenTiles4[3][4][4] = {
    { { 0x2fa, 0x2fe, 0x2fe, 0x2fb }, { 0x2ea, 0x2ee, 0x2ee, 0x2eb }, { 0x2ec, 0x2ef, 0x2ef, 0x2fc }, { 0x2ed, 0x2ff, 0x2ff, 0x2fd } },
    { { 0x2fa, 0x2fe, 0x2fe, 0x2fb }, { 0x2ea, 0x2ee, 0x2ee, 0x2eb }, { 0x2ec, 0x2ef, 0x2ef, 0x2fc }, { 0x2ed, 0x2ff, 0x2ff, 0x2fd } },
    { { 0x2da, 0x2de, 0x2de, 0x2db }, { 0x2ca, 0x2ce, 0x2ce, 0x2cb }, { 0x2cc, 0x2cf, 0x2cf, 0x2dc }, { 0x2cd, 0x2df, 0x2df, 0x2dd } },
};
static const u16 sOpenTiles6[3][4][6] = {
    { { 0x2fa, 0x2fe, 0x2fe, 0x2fe, 0x2fe, 0x2fb }, { 0x2ea, 0x2ee, 0x2ee, 0x2ee, 0x2ee, 0x2eb },
      { 0x2ec, 0x2ef, 0x2ef, 0x2ef, 0x2ef, 0x2fc }, { 0x2ed, 0x2ff, 0x2ff, 0x2ff, 0x2ff, 0x2fd } },
    { { 0x2fa, 0x2fe, 0x2fe, 0x2fe, 0x2fe, 0x2fb }, { 0x2ea, 0x2ee, 0x2ee, 0x2ee, 0x2ee, 0x2eb },
      { 0x2ec, 0x2ef, 0x2ef, 0x2ef, 0x2ef, 0x2fc }, { 0x2ed, 0x2ff, 0x2ff, 0x2ff, 0x2ff, 0x2fd } },
    { { 0x2da, 0x2de, 0x2de, 0x2de, 0x2de, 0x2db }, { 0x2ca, 0x2ce, 0x2ce, 0x2ce, 0x2ce, 0x2cb },
      { 0x2cc, 0x2cf, 0x2cf, 0x2cf, 0x2cf, 0x2dc }, { 0x2cd, 0x2df, 0x2df, 0x2df, 0x2df, 0x2dd } },
};
// Tiles on the far side of a bombable wall.
static const u16 sBombBackTiles2[4][2] = { { 0x33a, 0x33b }, { 0x328, 0x329 }, { 0x32c, 0x33c }, { 0x32f, 0x33f } };
static const u16 sCrackBackTiles2[4][2] = { { 0x39a, 0x39b }, { 0x388, 0x389 }, { 0x38c, 0x39c }, { 0x38f, 0x39f } };
static const u16 sBombBackTiles4[4][4] = {
    { 0x2d4, 0x2d5, 0x2d5, 0x2d6 }, { 0x2c4, 0x2c5, 0x2c5, 0x2c6 }, { 0x2c7, 0x2c8, 0x2c8, 0x2c9 }, { 0x2d7, 0x2d8, 0x2d8, 0x2d9 },
};
static const u16 sBombBackTiles6[4][6] = {
    { 0x2d4, 0x2d5, 0x2d5, 0x2d5, 0x2d5, 0x2d6 }, { 0x2c4, 0x2c5, 0x2c5, 0x2c5, 0x2c5, 0x2c6 },
    { 0x2c7, 0x2c8, 0x2c8, 0x2c8, 0x2c8, 0x2c9 }, { 0x2d7, 0x2d8, 0x2d8, 0x2d8, 0x2d8, 0x2d9 },
};
// Map tiles of a closed door, by facing.
static const u16 sClosedTiles2[4][2] = { { 0x2f0, 0x2f1 }, { 0x2e0, 0x2e1 }, { 0x2e2, 0x2f2 }, { 0x2e3, 0x2f3 } };
static const u16 sClosedTiles4[4][4] = {
    { 0x31a, 0x310, 0x311, 0x31b }, { 0x30a, 0x300, 0x301, 0x30b }, { 0x30c, 0x302, 0x312, 0x31c }, { 0x30d, 0x303, 0x313, 0x31d },
};
static const u16 sClosedTiles6[4][6] = {
    { 0x31a, 0x318, 0x310, 0x311, 0x318, 0x31b }, { 0x30a, 0x308, 0x300, 0x301, 0x308, 0x30b },
    { 0x30c, 0x309, 0x302, 0x312, 0x309, 0x31c }, { 0x30d, 0x319, 0x303, 0x313, 0x319, 0x31d },
};
// Offset to the tile behind the door, by facing.
static const s32 sBackX[4] = { 0, 0, -16, 16 };
static const s32 sBackY[4] = { 16, -16, 0, 0 };

// A position built in place by Actor_SetVec3_0x0.
struct DoorPos : DoorVec3 {
    DoorPos() {}
    void* ptr() { return this; }
};

#define DOOR_POS(x, y, z) Actor_SetVec3_0x0(DoorPos().ptr(), x, y, z)
// Spawns effect `id` at (x, y) in the door's room.
#define DOOR_EFFECT(id, x, y, b) fn_8013CC50(d->room, DOOR_POS(x, y, lbl_80540D04), id, 0, b, 0, 0, 1, lbl_80540D08)

// Spawns a KMRI actor at (x, y) in the door's room.
static inline void doorSmoke(char* p, f32 x, f32 y) {
    Actor_CreateByID(fn_801F856C(), 'KMRI', *(s32*)(p + 0x4), Actor_SetVec3_0x0(DoorPos().ptr(), x, y, lbl_80540D04), 0, -1, -1);
}

// Spawns effect `id` at (x, y) in the door's room.
static inline void doorEffect(char* p, s32 id, f32 x, f32 y, s32 b = 0) {
    DoorVec3 v;
    fn_8013CC50(*(s32*)(p + 0x4), Actor_SetVec3_0x0(&v, x, y, lbl_80540D04), id, 0, b, 0, 0, 1, lbl_80540D08);
}

extern "C" void fn_802C59D8(char* p) {
    Door* d = (Door*)p;
    const u8* tbl = lbl_8046D598;
    JGeometry::TVec2<f32> pos(d->base.x, d->base.y);
    s32 tile = fn_80226BC4(&pos, d->room);

    switch (d->state) {
    case 0:
    case 3:
        if (d->type != 5 && d->type != 6 && d->type != 7) {
            if (d->state == 3) {
                s32 idx = fn_802D4C10(fn_802D6A9C(), d->room, d->tile);
                if (idx != -1) {
                    fn_802D7D00(fn_802D6A9C(), d->room, idx, 1);
                }
            }
            s32 room = d->room;
            u8 step = 8;
            if (room < 8) {
                step = 1;
            }
            switch (d->size) {
            case 0:
                fn_8029DEBC(lbl_8053AC98, room, tile, (d->dir >> 1) & 1,
                            ((const DoorTiles2*)tbl)[d->type][d->dir][0], ((const DoorTiles2*)tbl)[d->type][d->dir][1]);
                if (d->type == 0 && d->state == 3) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x443, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x446, lbl_80540D00 + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x444, d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x445, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                    }
                }
                if (d->type == 2 || d->type == 4) {
                    JGeometry::TVec2<f32> next(d->base.x + (f32)((const s32*)(tbl + 0x250))[d->dir],
                                               d->base.y + (f32)((const s32*)(tbl + 0x260))[d->dir]);
                    s32 nextTile = fn_80226BC4(&next, d->room);
                    if (d->type == 2) {
                        fn_8029DEBC(lbl_8053AC98, d->room + step, nextTile, (d->dir >> 1) & 1,
                                    (*(const DoorTiles2*)(tbl + 0x180))[d->dir][0], (*(const DoorTiles2*)(tbl + 0x180))[d->dir][1]);
                    } else {
                        fn_8029DEBC(lbl_8053AC98, d->room + step, nextTile, (d->dir >> 1) & 1,
                                    (*(const DoorTiles2*)(tbl + 0x190))[d->dir][0], (*(const DoorTiles2*)(tbl + 0x190))[d->dir][1]);
                    }
                }
                break;
            case 1:
                fn_8029DD50(lbl_8053AC98, room, tile, (d->dir >> 1) & 1,
                            ((const DoorTiles4*)(tbl + 0x90))[d->type][d->dir][0], ((const DoorTiles4*)(tbl + 0x90))[d->type][d->dir][1],
                            ((const DoorTiles4*)(tbl + 0x90))[d->type][d->dir][2], ((const DoorTiles4*)(tbl + 0x90))[d->type][d->dir][3]);
                if (d->type == 0 && d->state == 3) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x43f, lbl_80540D0C + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x442, lbl_80540D0C + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x440, d->base.x, lbl_80540D0C + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x441, lbl_80540D00 + d->base.x, lbl_80540D0C + d->base.y);
                    }
                }
                if (d->type == 2) {
                    JGeometry::TVec2<f32> next(d->base.x + (f32)((const s32*)(tbl + 0x250))[d->dir],
                                               d->base.y + (f32)((const s32*)(tbl + 0x260))[d->dir]);
                    s32 nextTile = fn_80226BC4(&next, d->room);
                    fn_8029DD50(lbl_8053AC98, d->room + step, nextTile, (d->dir >> 1) & 1,
                                (*(const DoorTiles4*)(tbl + 0x1a0))[d->dir][0], (*(const DoorTiles4*)(tbl + 0x1a0))[d->dir][1],
                                (*(const DoorTiles4*)(tbl + 0x1a0))[d->dir][2], (*(const DoorTiles4*)(tbl + 0x1a0))[d->dir][3]);
                }
                break;
            case 2:
                fn_8029DB2C(lbl_8053AC98, room, tile, (d->dir >> 1) & 1,
                            ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][0], ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][1],
                            ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][2], ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][3],
                            ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][4], ((const DoorTiles6*)(tbl + 0xf0))[d->type][d->dir][5]);
                if (d->type == 0 && d->state == 3) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x43b, lbl_80540D10 + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x43e, lbl_80540D10 + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x43c, d->base.x, lbl_80540D10 + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x43d, lbl_80540D00 + d->base.x, lbl_80540D10 + d->base.y);
                    }
                }
                if (d->type == 2) {
                    JGeometry::TVec2<f32> next(d->base.x + (f32)((const s32*)(tbl + 0x250))[d->dir],
                                               d->base.y + (f32)((const s32*)(tbl + 0x260))[d->dir]);
                    s32 nextTile = fn_80226BC4(&next, d->room);
                    fn_8029DB2C(lbl_8053AC98, d->room, nextTile, (d->dir >> 1) & 1,
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][0], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][1],
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][2], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][3],
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][4], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][5]);
                    fn_8029DB2C(lbl_8053AC98, d->room + step, nextTile, (d->dir >> 1) & 1,
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][0], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][1],
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][2], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][3],
                                (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][4], (*(const DoorTiles6*)(tbl + 0x1c0))[d->dir][5]);
                }
                break;
            }
            if (d->type == 8) {
                fn_801F0E34(p, 0x30006, 0);
            } else {
                fn_801F0E34(p, 0x30007, 0);
            }
            if ((d->state == 3 && d->type == 2) || d->type == 4) {
                if (d->room >= 8) {
                    JGeometry::TVec3<f32> from = d->base;
                    DoorVec3 at;
                    Actor_SetVec3_0x0(&at, lbl_80540D14 + from.x, lbl_80540D18 + from.y, lbl_80540D04);
                    Actor_CreateByID(fn_801F856C(), 'KMRI', d->room, &at, 0, -1, -1);
                }
            } else if (d->type == 8) {
                fn_801F0D20(p, 3);
            }
            if (d->state == 3 && d->type == 0 && d->locked == 0) {
                Actor_CreateByID(fn_801F856C(), 'SEN2', d->room, &d->pos, 0x2800, -1, -1);
            }
            if (d->state == 0) {
                d->state = 1;
            } else if (d->type != 0 || d->locked == 0) {
                if (d->type == 0 && d->room < 8 && d->unk24c != 0) {
                    d->state = 9;
                    d->wait = 0x78;
                } else {
                    d->state = 5;
                }
            } else {
                d->state = 6;
            }
        } else if (d->state == 3) {
            if (d->type == 5) {
                fn_802A3948(lbl_8053AC98, &d->base, 0, d->room, 0x9e);
                if (d->room >= 8) {
                    JGeometry::TVec3<f32> at = d->base;
                    at.z = lbl_80540D04;
                    Actor_CreateByID(fn_801F856C(), 'KMRI', d->room, &at, 0, -1, -1);
                } else {
                    fn_8013CC50(d->room, &d->base, 0x564, 0, 0, 0, 0, 1, lbl_80540D1C);
                    fn_8013CC50(d->room, &d->base, 0x503, 1, 0, 0, 0, 1, lbl_80540D08);
                }
                fn_801F0E34(p, 0x30075, 0);
                d->state = 5;
            } else if (d->type == 6) {
                fn_8029DF80(lbl_8053AC98, tile, d->room, 0x3e7, 0x3e8, 0x3e9, 0x3ea);
                if (d->room >= 8) {
                    JGeometry::TVec3<f32> at = d->base;
                    at.z = lbl_80540D04;
                    Actor_CreateByID(fn_801F856C(), 'KMRI', d->room, &at, 0, -1, -1);
                } else {
                    fn_8013CC50(d->room, &d->base, 0x564, 0, 0, 0, 0, 1, lbl_80540D1C);
                    fn_8013CC50(d->room, &d->base, 0x503, 1, 0, 0, 0, 1, lbl_80540D08);
                }
                fn_801F0E34(p, 0x30075, 0);
                d->state = 5;
            }
        }
        break;
    case 1:
        if (!fn_802DCD0C(fn_802D6A9C()) && d->type == 0) {
            d->state = 4;
        } else {
            d->state = 2;
        }
        break;
    case 2:
        switch (d->type) {
        case 0:
            if (((DoorStateVT*)p)->isTriggered()) {
                if (d->room < 8 && d->unk24c != 0 && d->locked == 0) {
                    d->state = 8;
                } else {
                    d->state = 3;
                }
            }
            break;
        case 1:
        case 3:
        case 5:
        case 6:
            d->player = fn_8023AF14(&d->box, d->room, 0, lbl_80540D04);
            if (d->player >= 0) {
                if (fn_8022CAF8(d->player) == 4) {
                    if (!fn_8022F478(d->player) && fn_8023EEB4(d->player) == 'KEY0') {
                        s32 handle = fn_8023EF50(d->player);
                        char* key = fn_801F666C(fn_801F856C(), handle);
                        if (key != 0 && (*(u32*)(key + 0x90) & 0x1f) == 0) {
                            fn_8023EE28(d->player);
                            fn_802C1D90(key);
                            d->state = 10;
                        }
                    }
                } else {
                    for (s32 i = 0; i < 4; i++) {
                        if (i == d->player || (fn_8022F514(i) == 1 && d->player == fn_8022F3DC(i))) {
                            if (fn_8023EEB4(i) == 'KEY0') {
                                s32 handle = fn_8023EF50(i);
                                char* key = fn_801F666C(fn_801F856C(), handle);
                                if (key != 0 && (*(u32*)(key + 0x90) & 0x1f) == 0) {
                                    fn_8023EE28(i);
                                    fn_802C1D90(key);
                                    d->state = 10;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 2:
        case 4:
            if (d->locked == 0) {
                s32 handle = fn_801F2718(p, 'HBMB');
                if (handle >= 0) {
                    char* bomb = fn_801F666C(fn_801F856C(), handle);
                    if (*(u16*)(bomb + 0x94) != 0) {
                        d->state = 3;
                        Actor_CreateByID(fn_801F856C(), 'SEN2', d->room, &d->pos, 0x3c00, -1, -1);
                        if (d->dir == 0) {
                            doorEffect(p, 0x5d, lbl_80540D00 + d->base.x, d->base.y);
                        } else if (d->dir == 1) {
                            if (d->size == 0) {
                                doorEffect(p, 0x60, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                            } else if (d->size == 2) {
                                doorEffect(p, 0x60, lbl_80540D20 + d->base.x, lbl_80540D00 + d->base.y);
                                doorEffect(p, 0x60, lbl_80540D24 + d->base.x, lbl_80540D00 + d->base.y);
                                doorEffect(p, 0x60, lbl_80540D28 + d->base.x, lbl_80540D00 + d->base.y);
                                doorEffect(p, 0x60, lbl_80540D2C + d->base.x, lbl_80540D00 + d->base.y);
                            }
                        } else if (d->dir == 2) {
                            doorEffect(p, 0x5e, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                        } else if (d->dir == 3) {
                            doorEffect(p, 0x5f, d->base.x, lbl_80540D00 + d->base.y);
                        }
                        if (*(u32*)(bomb + 0x90) != 0xc) {
                            s32 warpHandle = fn_801F2718(p, 'WARP');
                            if (warpHandle >= 0) {
                                char* warp = fn_801F666C(fn_801F856C(), warpHandle);
                                if (warp != 0) {
                                    s32 n = (*(u32*)(warp + 0x90) >> 24) & 7;
                                    s32 room = n + 7;
                                    if (n == 0) {
                                        room = n;
                                    }
                                    Actor_CreateByID(fn_801F856C(), 'HBMB', room, warp + 0x238, 0xc, -1, -1);
                                }
                            }
                        }
                    }
                }
            } else if (((DoorStateVT*)p)->isTriggered()) {
                d->state = 3;
            }
            break;
        case 7:
            d->player = fn_8023AF14(&d->box, d->room, 0, lbl_80540D04);
            if (d->player >= 0 && fn_8023EEB4(d->player) == 'KEY0') {
                s32 handle = fn_8023EF50(d->player);
                char* key = fn_801F666C(fn_801F856C(), handle);
                if (key != 0 && (*(u32*)(key + 0x90) & 0xf) == 1) {
                    u8 done;
                    fn_8023EE28(d->player);
                    fn_802C1DFC(key);
                    done = 0;
                    if (lbl_8053AAF8[0x7e] == 1) {
                        if (fn_802308E0(d->player) == 1) {
                            done = 1;
                        }
                    } else if (fn_8023077C() == 1) {
                        fn_8037AE30(lbl_8053AD70);
                        done = 1;
                    }
                    if (done == 1) {
                        d->state = 12;
                    }
                }
            }
            break;
        case 8: {
            JGeometry::TVec2<f32> at(d->base.x, d->base.y);
            d->player = fn_8023B8E4(&d->box, d->room, &at, 1);
            if (d->player >= 0) {
                d->state = 3;
            }
            break;
        }
        }
        break;
    case 4:
        if (d->type == 0 && ((DoorStateVT*)p)->isTriggered()) {
            d->state = 6;
        } else {
            s32 idx = fn_802D4C10(fn_802D6A9C(), d->room, d->tile);
            if (idx != -1) {
                fn_802D7D00(fn_802D6A9C(), d->room, idx, 0);
            }
            switch (d->size) {
            case 0:
                fn_8029DEBC(lbl_8053AC98, d->room, tile, (d->dir >> 1) & 1,
                            (*(const DoorTiles2*)(tbl + 0x1f0))[d->dir][0], (*(const DoorTiles2*)(tbl + 0x1f0))[d->dir][1]);
                if (d->type == 0) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x437, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x43a, lbl_80540D00 + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x438, d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x439, lbl_80540D00 + d->base.x, lbl_80540D00 + d->base.y);
                    }
                }
                break;
            case 1:
                fn_8029DD50(lbl_8053AC98, d->room, tile, (d->dir >> 1) & 1,
                            (*(const DoorTiles4*)(tbl + 0x200))[d->dir][0], (*(const DoorTiles4*)(tbl + 0x200))[d->dir][1],
                            (*(const DoorTiles4*)(tbl + 0x200))[d->dir][2], (*(const DoorTiles4*)(tbl + 0x200))[d->dir][3]);
                if (d->type == 0) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x433, lbl_80540D0C + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x436, lbl_80540D0C + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x434, d->base.x, lbl_80540D0C + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x435, lbl_80540D00 + d->base.x, lbl_80540D0C + d->base.y);
                    }
                }
                break;
            case 2:
                fn_8029DB2C(lbl_8053AC98, d->room, tile, (d->dir >> 1) & 1,
                            (*(const DoorTiles6*)(tbl + 0x220))[d->dir][0], (*(const DoorTiles6*)(tbl + 0x220))[d->dir][1],
                            (*(const DoorTiles6*)(tbl + 0x220))[d->dir][2], (*(const DoorTiles6*)(tbl + 0x220))[d->dir][3],
                            (*(const DoorTiles6*)(tbl + 0x220))[d->dir][4], (*(const DoorTiles6*)(tbl + 0x220))[d->dir][5]);
                if (d->type == 0) {
                    if (d->dir == 0) {
                        doorEffect(p, 0x42f, lbl_80540D10 + d->base.x, lbl_80540D00 + d->base.y);
                    } else if (d->dir == 1) {
                        doorEffect(p, 0x432, lbl_80540D10 + d->base.x, d->base.y);
                    } else if (d->dir == 2) {
                        doorEffect(p, 0x430, d->base.x, lbl_80540D10 + d->base.y);
                    } else if (d->dir == 3) {
                        doorEffect(p, 0x431, lbl_80540D00 + d->base.x, lbl_80540D10 + d->base.y);
                    }
                }
                break;
            }
            fn_801F0E34(p, 0x30008, 0);
            d->state = 2;
        }
        break;
    case 5:
        d->unk11c = 0;
        break;
    case 6:
        switch (d->type) {
        case 0:
            if (!((DoorStateVT*)p)->isTriggered()) {
                d->state = 4;
            }
            break;
        }
        break;
    case 7:
        if (d->player >= 0) {
            if (fn_802308E0(d->player) == 1) {
                s32 owner = d->player;
                if (fn_8022F514(d->player)) {
                    owner = fn_8022F3DC(d->player);
                }
                for (s32 i = 0; i < 4; i++) {
                    JGeometry::TVec3<f32> from = *fn_8023E724(i);
                    JGeometry::TVec3<f32> at = from;
                    at.x = lbl_80540D08 + from.x;
                    at.y = from.y - lbl_80540D30;
                    at.z = from.z;
                    if (fn_8022F514(i) == 1 && owner == fn_8022F3DC(i)) {
                        s32 player = d->player;
                        if (i == player) {
                            Actor_CreateByID(fn_801F856C(), 'IMUP', d->room, &at, 0x800004 + (i << 24) + (player << 26), -1, -1);
                        }
                    } else if (i == owner) {
                        s32 player = d->player;
                        if (i == player) {
                            Actor_CreateByID(fn_801F856C(), 'IMUP', d->room, &at, 0x800004 + (i << 24) + (player << 26), -1, -1);
                        }
                    }
                }
                d->state = 3;
            }
        } else {
            d->state = 3;
        }
        break;
    case 8:
        fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), &d->pos);
        if (fn_8030C2A8(*(void**)(lbl_8053AB10 + 0x24), &d->pos) == 1) {
            d->state = 3;
        }
        break;
    case 9:
        fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), &d->pos);
        if (d->wait == 0) {
            d->state = 5;
        } else {
            d->wait--;
        }
        break;
    case 10:
        if (d->type == 5) {
            doorEffect(p, 0x4b3, lbl_80540D14 + d->base.x, lbl_80540D34 + d->base.y);
            doorEffect(p, 0x4b4, lbl_80540D14 + d->base.x, lbl_80540D34 + d->base.y);
            doorEffect(p, 0x4b5, lbl_80540D14 + d->base.x, lbl_80540D34 + d->base.y);
        } else {
            f32 width = lbl_80540D04;
            if (d->dir == 0) {
                if (d->size == 0) {
                    width = lbl_80540D00;
                } else if (d->size == 1) {
                    width = lbl_80540D0C;
                } else if (d->size == 2) {
                    width = lbl_80540D10;
                }
                doorEffect(p, 0x4aa, d->base.x + width, lbl_80540D00 + d->base.y);
                doorEffect(p, 0x4ab, d->base.x + width, lbl_80540D00 + d->base.y);
                doorEffect(p, 0x4ac, d->base.x + width, lbl_80540D00 + d->base.y);
            } else if (d->dir == 1) {
                if (d->size == 0) {
                    width = lbl_80540D00;
                } else if (d->size == 1) {
                    width = lbl_80540D0C;
                } else if (d->size == 2) {
                    width = lbl_80540D10;
                }
                doorEffect(p, 0x4b3, d->base.x + width, d->base.y);
                doorEffect(p, 0x4b4, d->base.x + width, d->base.y);
                doorEffect(p, 0x4b5, d->base.x + width, d->base.y);
            } else if (d->dir == 2) {
                if (d->size == 0) {
                    width = lbl_80540D00;
                } else if (d->size == 1) {
                    width = lbl_80540D0C;
                } else if (d->size == 2) {
                    width = lbl_80540D10;
                }
                doorEffect(p, 0x4ad, d->base.x, d->base.y + width);
                doorEffect(p, 0x4ae, d->base.x, d->base.y + width);
                doorEffect(p, 0x4af, d->base.x, d->base.y + width);
            } else if (d->dir == 3) {
                if (d->size == 0) {
                    width = lbl_80540D00;
                } else if (d->size == 1) {
                    width = lbl_80540D0C;
                } else if (d->size == 2) {
                    width = lbl_80540D10;
                }
                doorEffect(p, 0x4b0, lbl_80540D00 + d->base.x, d->base.y + width);
                doorEffect(p, 0x4b1, lbl_80540D00 + d->base.x, d->base.y + width);
                doorEffect(p, 0x4b2, lbl_80540D00 + d->base.x, d->base.y + width);
            }
        }
        d->timer = 0x11;
        d->state = 11;
        break;
    case 11:
        d->timer--;
        if (d->timer == 0) {
            d->state = 3;
            fn_801F0E34(p, 0x30009, 0);
            if (lbl_8053AAF8[0x7e] == 1) {
                d->state = 7;
            }
        }
        break;
    case 12:
        doorEffect(p, 0x4b3, lbl_80540D00 + d->base.x, lbl_80540D34 + d->base.y);
        doorEffect(p, 0x4b4, lbl_80540D00 + d->base.x, lbl_80540D34 + d->base.y);
        doorEffect(p, 0x4b5, lbl_80540D00 + d->base.x, lbl_80540D34 + d->base.y);
        d->timer = 0x11;
        d->state = 13;
        break;
    case 13:
        d->timer--;
        if (d->timer == 0) {
            fn_802A3948(lbl_8053AC98, &d->base, 0, d->room, 0xbc);
            {
                s32 room = d->room;
                DoorVec3 at;
                Actor_SetVec3_0x0(&at, lbl_80540D00 + d->base.x, d->base.y, d->base.z);
                fn_802A3948(lbl_8053AC98, &at, 0, room, 0xbd);
            }
            doorEffect(p, 0xcd, lbl_80540D00 + d->base.x, lbl_80540D14 + d->base.y);
            doorEffect(p, 0xce, lbl_80540D00 + d->base.x, lbl_80540D14 + d->base.y, 1);
            doorEffect(p, 0xcf, lbl_80540D00 + d->base.x, lbl_80540D14 + d->base.y, 1);
            fn_801F0E34(p, 0x30076, 0);
            d->timer = 0xf;
            d->state = 14;
        }
        break;
    case 14:
        if (d->timer == 0) {
            u8 done = 0;
            if (lbl_8053AAF8[0x7e] == 1) {
                if (fn_8023061C(d->player, 0) == 1) {
                    done = 1;
                }
            } else if (fn_80230534(0) == 1) {
                done = 1;
            }
            if (done == 1) {
                Actor_CreateByID(fn_801F856C(), 'TKRA', d->room, &d->pos, (d->player << 12) + 0x208, -1, -1);
                d->state = 5;
            }
        } else {
            d->timer--;
        }
        break;
    }
}

} // extern "C"

// ---- Actor_SetVec3_0x0.cpp ----
// Actor_SetVec3_0x0 - trivial 3-float vector setter (this->0x0/0x4/0x8 = x,y,z).
extern "C" void* Actor_SetVec3_0x0(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
	return thisObj;
}

// ---- fn_802C7CC8: DOOR init (vtable slot 1) ----
extern "C" s32 fn_80226BC4(JGeometry::TVec2<f32>* pos, s32 room);
extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D49A8(void* cfg, s32 room, u16 tile);
extern "C" u8 fn_802D4ADC(void* cfg, s32 room, u16 tile);
extern const f32 lbl_80540D00;
extern const f32 lbl_80540D14;
extern const f32 lbl_80540D30;
extern const f32 lbl_80540D34;
extern const f32 lbl_80540D40;
extern const f32 lbl_80540D44;
extern const f32 lbl_80540D48;
extern const f32 lbl_80540D4C;
extern const f32 lbl_80540D50;
extern const f32 lbl_80540D54;

struct DoorVT {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void open();
};

static inline void doorShift(char* p, f32 dx, f32 dy) {
    *(f32*)(p + 0xc) += dx;
    *(f32*)(p + 0x10) += dy;
}

static inline void doorShiftDir(char* p, f32 d) {
    switch (*(s32*)(p + 0x238)) {
    case 0:
        doorShift(p, d, lbl_80540D34);
        break;
    case 1:
        doorShift(p, d, lbl_80540D30);
        break;
    case 2:
        doorShift(p, lbl_80540D30, d);
        break;
    case 3:
        doorShift(p, lbl_80540D34, d);
        break;
    }
}

extern "C" void fn_802C7CC8(char* p) {
    *(JGeometry::TVec3<f32>*)(p + 0x258) = *(JGeometry::TVec3<f32>*)(p + 0xc);
    *(s32*)(p + 0x234) = *(u32*)(p + 0x90) & 0x7f;
    *(s32*)(p + 0x238) = (*(u32*)(p + 0x90) >> 7) & 0x1f;
    *(s32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 12) & 0x1f;
    *(s32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 17) & 1;
    *(s32*)(p + 0x24c) = (*(u32*)(p + 0x90) >> 18) & 1;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x248) = -1;
    if (*(s32*)(p + 0x234) == 0) {
        *(s32*)(p + 0x230) = 0;
    } else {
        *(s32*)(p + 0x230) = 1;
    }
    ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80540D40, lbl_80540D40, lbl_80540D14, lbl_80540D14);
    switch (*(s32*)(p + 0x234)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 8:
        switch (*(s32*)(p + 0x23c)) {
        case 0:
            switch (*(s32*)(p + 0x238)) {
            case 0:
                doorShift(p, lbl_80540D30, lbl_80540D34);
                break;
            case 1:
                doorShift(p, lbl_80540D30, lbl_80540D30);
                break;
            case 2:
                doorShift(p, lbl_80540D30, lbl_80540D30);
                break;
            case 3:
                doorShift(p, lbl_80540D34, lbl_80540D30);
                break;
            }
            break;
        case 1:
            switch (*(s32*)(p + 0x238)) {
            case 0:
                doorShift(p, lbl_80540D44, lbl_80540D34);
                break;
            case 1:
                doorShift(p, lbl_80540D44, lbl_80540D30);
                break;
            case 2:
                doorShift(p, lbl_80540D30, lbl_80540D44);
                break;
            case 3:
                doorShift(p, lbl_80540D34, lbl_80540D44);
                break;
            }
            break;
        case 2:
            switch (*(s32*)(p + 0x238)) {
            case 0:
                doorShift(p, lbl_80540D48, lbl_80540D34);
                break;
            case 1:
                doorShift(p, lbl_80540D48, lbl_80540D30);
                break;
            case 2:
                doorShift(p, lbl_80540D30, lbl_80540D48);
                break;
            case 3:
                doorShift(p, lbl_80540D34, lbl_80540D48);
                break;
            }
            break;
        }
        break;
    case 5:
        ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80540D4C, lbl_80540D4C, lbl_80540D50, lbl_80540D50);
        doorShift(p, lbl_80540D14, lbl_80540D14);
        *(s32*)(p + 0x230) = 2;
        break;
    case 6:
        ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80540D54, lbl_80540D54, lbl_80540D30, lbl_80540D30);
        doorShift(p, lbl_80540D00, lbl_80540D00);
        *(s32*)(p + 0x230) = 2;
        break;
    case 7:
        ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80540D4C, lbl_80540D4C, lbl_80540D50, lbl_80540D50);
        doorShift(p, lbl_80540D00, lbl_80540D14);
        *(s32*)(p + 0x230) = 2;
        break;
    }
    JGeometry::TVec2<f32>* org = (JGeometry::TVec2<f32>*)(p + 0x264);
    org->set(((JGeometry::TVec2<f32>*)(p + 0xc))->x, ((JGeometry::TVec2<f32>*)(p + 0xc))->y);
    JGeometry::TBox2<f32>* box = (JGeometry::TBox2<f32>*)(p + 0x26c);
    box->set(*(JGeometry::TBox2<f32>*)(p + 0x60));
    box->addPos(*org);
    if (*(s32*)(p + 0x23c) == 0 || (*(s32*)(p + 0x23c) == 2 && *(s32*)(p + 0x234) == 0)) {
        JGeometry::TVec2<f32> pos(*(f32*)(p + 0x258), *(f32*)(p + 0x25c));
        *(s32*)(p + 0x244) = fn_80226BC4(&pos, *(s32*)(p + 0x4));
    } else if (*(s32*)(p + 0x238) < 2) {
        JGeometry::TVec2<f32> pos(lbl_80540D00 + *(f32*)(p + 0x258), *(f32*)(p + 0x25c));
        *(s32*)(p + 0x244) = fn_80226BC4(&pos, *(s32*)(p + 0x4));
    } else {
        JGeometry::TVec2<f32> pos(*(f32*)(p + 0x258), lbl_80540D00 + *(f32*)(p + 0x25c));
        *(s32*)(p + 0x244) = fn_80226BC4(&pos, *(s32*)(p + 0x4));
    }
    s32 type = *(s32*)(p + 0x234);
    if ((type >= 1 && type <= 4) || type == 8) {
        s32 room = *(s32*)(p + 0x4);
        if (room < 8) {
            if (fn_802D49A8(fn_802D6A9C(), room, *(s32*)(p + 0x244)) == 1) {
                *(s32*)(p + 0x230) = 3;
                ((DoorVT*)p)->open();
                *(s32*)(p + 0x230) = 5;
            }
        } else {
            if (fn_802D4ADC(fn_802D6A9C(), room, *(s32*)(p + 0x244)) == 1) {
                *(s32*)(p + 0x230) = 3;
                ((DoorVT*)p)->open();
                *(s32*)(p + 0x230) = 5;
            }
        }
    } else if (type >= 5) {
        if (fn_802D4ADC(fn_802D6A9C(), *(s32*)(p + 0x4), *(s32*)(p + 0x244)) == 1) {
            *(s32*)(p + 0x230) = 5;
        }
    } else {
        ((DoorVT*)p)->open();
    }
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
