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

// Spawns effect `id` at (x, y) in the door's room.
static inline void doorEffect(char* p, s32 id, f32 x, f32 y, s32 b = 0) {
    DoorVec3 v;
    fn_8013CC50(*(s32*)(p + 0x4), Actor_SetVec3_0x0(&v, x, y, lbl_80540D04), id, 0, b, 0, 0, 1, lbl_80540D08);
}

extern "C" void fn_802C59D8(char* p) {
    JGeometry::TVec2<f32> pos(*(f32*)(p + 0x258), *(f32*)(p + 0x25c));
    s32 room = fn_80226BC4(&pos, *(s32*)(p + 0x4));
    switch (*(s32*)(p + 0x230)) {
    default:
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
