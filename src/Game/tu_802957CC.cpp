#include "types.h"
extern "C" const f32 lbl_80540668, lbl_8054066C, lbl_80540680, lbl_80540684;
extern "C" const f32 lbl_805406F4, lbl_805406E4;
extern "C" const f32 lbl_80540674, lbl_8054067C, lbl_80540688, lbl_8054068C, lbl_805406F0;
extern "C" f32 lbl_805406A8;
extern "C" const f32 lbl_80540678;
extern "C" const f32 lbl_80540670;
#include "JSystem/JParticle/JPAEmitter.h"

#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "Game/RegionalOffsets.h"


#include "dolphin/mtx.h"
#include "JSystem/JAudio/System/JASHeapCtrl.h"
#include "JSystem/JAudio/System/JASTrack.h"
class JASPoolObj3_FSA;
class JASPoolObj4_FSA;
class JAIStream;
class JAISoundChild;
class JAISeq;
class JAISe;


extern "C" char __vt__4HOUS[];
extern "C" void ReleaseEmitter(s32);
extern "C" void Players_RegisterArea(void*, s32, void*);
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" u8 IsPlayerLinked(s32 a);
extern "C" u8 fn_80235274(s32 a);
extern "C" u8 HitPlayerGroup(s32, s32, void*, s32);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" s32 GetPlayerRoom(s32 x);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_802317F0(s32 i, s32 a, void* b, void* c, s32 d);
extern "C" void* GetAreaManager();
extern "C" void* GetStageTypeName();
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 mode, f32 a, f32 b, s32 c);
extern "C" void fn_802A20F0(void* mgr, void* v, s32 a, s32 room, s32 c, s32 d);
extern "C" void fn_802A1050(void* mgr, void* v);
extern "C" void Camera_AddFocusPoint(void* obj, void* v);
extern "C" void fn_802C59B0(void* obj, const f32* offset);
extern "C" void setRoomSwitch(void* mgr, s32 kind, s32 a, s32 b);
extern "C" void* lbl_8053AC98;
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_8046C238[];
extern "C" s32 SpawnParticleEffect(s32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void Actor_PlaySound(void* a, s32 code, s32 z);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
static inline void clearHouseActors(char* self, s32 countOffset, s32 handleOffset) {
    for (s32 index = 0; index < *(s32*)(self + countOffset); index++) {
        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(self + index * 4 + handleOffset));
        if (actor) *(u8*)(actor + 0x11c) = 0;
    }
}
static inline void clearHouseFollowers(char* self, s32 countOffset, s32 handleOffset) {
    s32 index;
    char* entry;
    for (index = 0, entry = self; index < *(s32*)(self + countOffset); entry += 4, index++) {
        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(entry + handleOffset));
        if (actor) *(u8*)(actor + 0x11c) = 0;
    }
}
// Calls AreaManager_ShakeRoom for the house's room, then removes the house's actors.
static inline void resetHouse(char* self) {
    char* entry;
    s32 mode;
    s32 index;
    u32 n = (*(u32*)(self + 0x90) >> 7) & 0x1f;
    if (n == 0) mode = 0; else mode = n + 7;
    AreaManager_ShakeRoom(GetAreaManager(), mode, 16.0f, 0.0f, 1);
    for (index = 0, entry = self; index < *(s32*)(self + 0x2a0); entry += 4, index++) {
        char* actor = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(entry + 0x26c));
        if (actor) *(u8*)(actor + 0x11c) = 0;
    }
}
extern "C" s32 ActorPool_FindNextOfType(void*, u32, s32);
extern "C" u16 getMapTileId(void*, s32);
extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* a, s32 room, void* v, void* h, s32 c);
extern "C" u8 fn_802A1490(void* g, void* v);
extern "C" u8 Player_CheckAreaByIndex(s32 idx, void* box, s32 room, s32 a, f32 f);
extern "C" const Vec sHousProbeStep[];
extern "C" f32 sHousPlayerStep[];
extern "C" u8 Hous_CanPush(void* p, u8 mode);
extern "C" s32 CountPlayersStandingOn(void* h);
extern "C" s32 fn_80238BC4(void* h);
extern "C" s32 fn_80239470(void* box, s32 room, void* h);
extern "C" s32 fn_80238A68(void* h);
extern "C" s32 fn_8023885C(void* h);
extern "C" void fn_80238E08(void* h);
extern "C" u8 fn_802A1554(void* g, void* v);
extern "C" void fn_802A381C(void* g, void* v, s32 a, s32 b);

// Push direction from a player standing against the block, or -1.
static inline s32 PushDirFromPlayer(char* self) {
    if (CountPlayersStandingOn(*(void**)(self + 0x198)) >= 4) {
        s32 room = *(s32*)(self + 4);
        if (GetPlayerRoom(0) == room) {
            s32 d = fn_80238BC4(*(void**)(self + 0x198));
            if (d >= 0 && d < 4) {
                *(s32*)(self + 0x2cc) = 1;
                return d;
            }
        }
    }
    return -1;
}

// Push direction from a player pulling the block (reversed), or -1.
static inline s32 PushDirFromPull(char* self) {
    JGeometry::TBox2f box;
    box.i.x = *(f32*)(self + 0x80);
    box.i.y = *(f32*)(self + 0x84);
    box.f.x = *(f32*)(self + 0x88);
    box.f.y = *(f32*)(self + 0x8c);
    box.addPos(*(JGeometry::TVec2f*)(self + 0xc));
    if (fn_80239470(&box, *(s32*)(self + 4), *(void**)(self + 0x198)) >= 0 &&
        fn_80238A68(*(void**)(self + 0x198)) >= 4) {
        s32 d = fn_8023885C(*(void**)(self + 0x198));
        if (d >= 0 && d < 4) {
            if (d == 0) {
                d = 1;
            } else if (d == 1) {
                d = 0;
            } else if (d == 2) {
                d = 3;
            } else if (d == 3) {
                d = 2;
            }
            *(s32*)(self + 0x2cc) = -1;
            return d;
        }
    }
    return -1;
}

static inline void HouseCopyBounds(JGeometry::TBox2f& dst, const JGeometry::TBox2f& src) {
    const u32* in = (const u32*)&src;
    u32* out = (u32*)&dst;
    u32 d;
    u32 a;
    u32 b;
    u32 c;
    a = in[0];
    b = in[1];
    c = in[2];
    d = in[3];
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

struct PushProbe {
    PushProbe() {}
    JGeometry::TVec3f pos;
    JGeometry::TBox2f area;
};

extern "C" void* lbl_8053AC98;
extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* a, s32 room, void* v, void* h, s32 c);
extern "C" void* GetAreaManager();

// Whether the six cells along the block's right edge are free to push into.
static inline u8 PushPathClearRight(char* self) {
    s32 room = *(s32*)(self + 4);
    char* m = (char*)GetAreaManager();
    JGeometry::TBox2f* src = (JGeometry::TBox2f*)(room < 8 ? m + 0xcc : m + 0xdc);
    u8 ok = 1;
    PushProbe pt;
    pt.area = *src;
    pt.pos = *(JGeometry::TVec3f*)(self + 0xc);
    pt.pos.x += *(f32*)(self + 0x68);
    pt.pos.x += 8.0f;
    f32 x0 = pt.area.i.x - -32.0f;
    f32 y0 = pt.area.i.y - -32.0f;
    f32 x1 = pt.area.f.x + -32.0f;
    f32 y1 = pt.area.f.y + -32.0f;
    pt.area.i.x = x0;
    pt.area.i.y = y0;
    pt.area.f.x = x1;
    pt.area.f.y = y1;
    pt.pos.y += *(f32*)(self + 0x64);
    pt.pos.y += 8.0f;
    pt.pos.z = 0.0f;
    for (s32 i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, &pt)) {
            ok = 0;
            break;
        }
        void* h = *(void**)(self + 0x198);
        s32 r = *(s32*)(self + 4);
        char* base = (char*)fn_8020D58C();
        if (fn_8020D6AC(base + 4 + *(u8*)(base + 1) * 0x784, r, &pt, h, 0) == 1) {
            ok = 0;
            break;
        }
        bool in = false;
        if (pt.pos.x >= x0 && pt.pos.y >= y0 && pt.pos.x < x1 && pt.pos.y < y1) {
            in = true;
        }
        if (!in) {
            ok = 0;
            break;
        }
        pt.pos.y += 16.0f;
    }
    return ok;
}

// Writes the 6x6 tile grid under the block into the room map.
static inline void PushStampGrid(char* self) {
    JGeometry::TVec3f grid;
    JGeometry::TVec3f base;
    base = *(JGeometry::TVec3f*)(self + 0xc);
    base.x += *(f32*)(self + 0x60);
    base.y += *(f32*)(self + 0x64);
    base.x += 8.0f;
    base.y += 8.0f;
    base.z = 0.0f;
    grid = base;
    for (s32 i = 0; i < 6; i++) {
        grid.y = base.y;
        char* col = self;
        for (s32 j = 0; j < 6; j++) {
            fn_802A381C(lbl_8053AC98, &grid, 0, *(u16*)(col + 0x3b0));
            fn_802A381C(lbl_8053AC98, &grid, 1, 0);
            grid.y += 16.0f;
            col += 2;
        }
        grid.x += 16.0f;
        self += 0xc;
    }
}

// The four ways a house can be pushed, as Hous_CanPush takes them.
enum HousPushDir { HOUS_PUSH_NONE = -1, HOUS_PUSH_RIGHT = 0, HOUS_PUSH_LEFT = 1, HOUS_PUSH_DOWN = 2, HOUS_PUSH_UP = 3 };

// Actor 'HOUS': a house of 6x6 tiles that players can push around, one tile at a time.
struct HousObj {
    u8 pad000[0x4];
    s32 room;                  // 0x004
    u8 pad008[0xc - 0x8];
    JGeometry::TVec3f pos;     // 0x00C
    u8 pad018[0x3c - 0x18];
    JGeometry::TVec3f vel;     // 0x03C
    u8 pad048[0x60 - 0x48];
    JGeometry::TBox2f box;     // 0x060: relative to pos
    u8 pad070[0xc4 - 0x70];
    u8 isCarried;              // 0x0C4
    u8 pad0C5[0xc8 - 0xc5];
    s32 carrier;               // 0x0C8: player
    u8 pad0CC[0x198 - 0xcc];
    void* handle;              // 0x198
    u8 pad19C[0x244 - 0x19c];
    s32 type;                  // 0x244: HousType
    s32 pushTimer;             // 0x248: frames since the push started
    u8 tilesPlaced;            // 0x24C: its tiles are in the room map, so it's solid
    u8 pad24D[0x250 - 0x24d];
    JGeometry::TVec3f push;    // 0x250: what's left of the push
    s32 followers[4];          // 0x25C: handles of the actors pushed along with it
    s32 riders[4];             // 0x26C: handles of the actors carried by position
    s32 flames[8];             // 0x27C: handles
    s32 followerCount;         // 0x29C
    s32 riderCount;            // 0x2A0
    s32 flameCount;            // 0x2A4
    u8 pad2A8[0x2ac - 0x2a8];
    s32 slideFade;             // 0x2AC: rises to 128 while it's pushed, then falls back to 0
    u8 pad2B0[0x2b4 - 0x2b0];
    u8 areaClear;              // 0x2B4: from houseIsClearBox
    u8 pad2B5;
    u8 bottomDoorOpen;         // 0x2B6: set once the house stands against a door tile
    u8 topDoorOpen;            // 0x2B7
    u8 pushed;                 // 0x2B8
    u8 field_2B9;
    u8 isBlownAway;            // 0x2BA: see Hous_UpdateBlownAway
    u8 isDestroyed;            // 0x2BB: set by Hous_Destroy
    u8 playerInRange[4];       // 0x2BC: per player, set by Hous_Destroy
    u8 pushJustEnded;          // 0x2C0: no new push in the first frame after one
    u8 pad2C1[0x310 - 0x2c1];
    void* emitters[4];         // 0x310: push effects
    u16 savedUpper[6][6];      // 0x320: room map tiles under the house, layer 1
    u16 savedLower[6][6];      // 0x368: and layer 0
    u16 tiles[6][6];           // 0x3B0: the house's own tiles, by column
};

enum HousType {
    HOUS_HOUSE,       // one door, at the bottom
    HOUS_ROOM,        // a door at the top and one at the bottom
    HOUS_HOUSE3       // always open
};

// The actor's constants, from lbl_8046C238 on. Each model comes in two parts; the second
// is drawn one layer higher.
struct HousRodata {
    f32 offsets[4][3][3];              // 0x00
    char house2[0x10];                 // 0x90: house2_smp.bin, door shut
    char house[0x10];                  // 0xA0: house_smp.bin
    char house1[0x10];                 // 0xB0: house1_smp.bin
    char room2Top[0x10];               // 0xC0: room2_u_smp.bin, door shut
    char room3Top[0x10];               // 0xD0: room3_u_smp.bin
    char roomTop[0x10];                // 0xE0: room_u_smp.bin
    char room1Top[0x10];               // 0xF0: room1_u_smp.bin
    char room2Bottom[0x10];            // 0x100: room2_smp.bin, door shut
    char room3Bottom[0x10];            // 0x110: room3_smp.bin
    char roomBottom[0x10];             // 0x120: room_smp.bin
    char room1Bottom[0x10];            // 0x130: room1_smp.bin
    char house3[0x10];                 // 0x140: house3_smp.bin
    char house31[0x10];                // 0x150: house31_smp.bin
};

#include "Game/House.h"


static inline s32 WarpDestination(const char* actor) {
    int room = (*(const u32*)(actor + 0x90) >> 24) & 7;
    s32 result = room + 7;
    if (room == 0) result = room;
    return result;
}
static inline s32 HouseDestination(const char* actor) {
    s32 room = (*(const u32*)(actor + 0x90) >> 7) & 0x1f;
    room = room == 0 ? 0 : room + 7;
    return room;
}
static inline bool WarpDestinationIs(const char* other, s32 room) { return room == WarpDestination(other); }


// Whether pos hits a collision rect of the current list (excluding this actor's own handle).
static inline u8 HitsRect(char* self, void* pos) {
    s32 room;
    void* h = *(void**)(self + 0x198);
    room = *(s32*)(self + 4);
    char* base = (char*)fn_8020D58C();
    return fn_8020D6AC(base + 4 + *(u8*)(base + 1) * 0x784, room, pos, h, 0);
}


// The room the object at self is in
static inline s32 RoomOf(char* self) {
    return *(s32*)(self + 4);
}

// What fn_8020D58C returns: two collision rect lists and which one is in use.
struct RectLists {
    u8 unk0;
    u8 current;
    u8 hits(s32 room, void* pos, void* h) {
        return fn_8020D6AC((char*)this + 4 + current * 0x784, room, pos, h, 0);
    }
};

// What GetAreaManager returns: holds the scroll bounds of the TV and of the GBA screens.
struct ScreenScroll {
    u8 unk0[0xcc];
    JGeometry::TBox2f tv;
    JGeometry::TBox2f gba;
    JGeometry::TBox2f* bounds(s32 room) { return room < 8 ? &tv : &gba; }
};

// The scroll bounds of the screen the object at self is on
static inline JGeometry::TBox2f* ScrollBoundsOf(char* self) {
    return ((ScreenScroll*)GetAreaManager())->bounds(RoomOf(self));
}


#pragma opt_lifetimes off
// Whether the house can be pushed one step in direction `dir` (HousPushDir). It moves the house 28 units
// that way for a moment and tests a row of six points (16 apart) just past the leading edge: each must be
// on the map (fn_802A1490) and hit no collision rect. If that fails, the push is still allowed unless a
// player standing in the house's box would end up off the map or in a wall when carried 16 units along.
// The house's position, velocity and box are put back afterwards.
extern "C" u8 Hous_CanPush(void* house, u8 dir) {
    struct HitHelper {
        static inline void* handleOf(char* self) {
            return *(void**)(self + 0x198);
        }
        static inline u8 testRow(char* self, void* pos, s32& room) {
            return ((RectLists*)fn_8020D58C())->hits(room = RoomOf(self), pos, *(void**)(self + 0x198));
        }
        static inline u8 test(char* self, void* pos, s32& room) {
            s32 r;
            void* h = handleOf(self);
            room = RoomOf(self);
            r = room;
            return ((RectLists*)fn_8020D58C())->hits(r, pos, h);
        }
    };
    char* self = (char*)house;
    u8 canPush = 1;
    s32 room;

    JGeometry::TVec3f savedPos(*(JGeometry::TVec3f*)(self + 0xc));
    f32 stepX = sHousProbeStep[dir].x;
    f32 stepY = sHousProbeStep[dir].y;
    f32 stepZ = sHousProbeStep[dir].z;
    ((JGeometry::TVec3f*)(self + 0x3c))->set(stepX, stepY, stepZ);
    *(JGeometry::TVec3f*)(self + 0xc) += *(JGeometry::TVec3f*)(self + 0x3c);
    *(f32*)(self + 0x60) = -44.0f;
    *(f32*)(self + 0x64) = -44.0f;
    *(f32*)(self + 0x68) = 44.0f;
    *(f32*)(self + 0x6c) = 44.0f;

    JGeometry::TBox2f screen;
    room = RoomOf(self);
    screen = *((ScreenScroll*)GetAreaManager())->bounds(room);
    screen.i.x -= -32.0f;
    screen.i.y -= -32.0f;
    screen.f.x += -32.0f;

    JGeometry::TVec3f probe(*(JGeometry::TVec3f*)(self + 0xc));
    probe.z = 0.0f;
    if (false) {
        fn_802A1490(lbl_8053AC98, &screen);
    }

    if (dir == HOUS_PUSH_RIGHT || dir == HOUS_PUSH_LEFT) {
        if (dir == HOUS_PUSH_RIGHT) {
            probe.x += *(f32*)(self + 0x68);
            probe.x += 8.0f;
        } else {
            probe.x += *(f32*)(self + 0x60);
            probe.x -= 8.0f;
        }
        probe.y += *(f32*)(self + 0x64);
        probe.y += 8.0f;
        for (s32 i = 0; i < 6; i++) {
            if (!fn_802A1490(lbl_8053AC98, &probe) ||
                HitHelper::testRow(self, &probe, room) == 1) {
                canPush = 0;
                break;
            }
            probe.y += 16.0f;
        }
    } else {
        if (dir == HOUS_PUSH_DOWN) {
            probe.y += *(f32*)(self + 0x6c);
            probe.y += 8.0f;
        } else {
            probe.y += *(f32*)(self + 0x64);
            probe.y -= 8.0f;
        }
        probe.x += *(f32*)(self + 0x60);
        probe.x += 8.0f;
        for (s32 i = 0; i < 6; i++) {
            if (!fn_802A1490(lbl_8053AC98, &probe) ||
                HitHelper::test(self, &probe, room) == 1) {
                canPush = 0;
                break;
            }
            probe.x += 16.0f;
        }
    }

    if (!canPush) {
        canPush = 1;
        JGeometry::TBox2f box;
        box.i.x = *(f32*)(self + 0x60);
        box.i.y = *(f32*)(self + 0x64);
        box.f.x = *(f32*)(self + 0x68);
        box.f.y = *(f32*)(self + 0x6c);
        box.addPos(*(JGeometry::TVec2f*)(self + 0xc));
        for (s32 player = 0; player < 4; player++) {
            if (Player_CheckAreaByIndex(player, &box, *(s32*)(self + 4), 0, 0.0f)) {
                JGeometry::TVec3f* playerPos = (JGeometry::TVec3f*)GetPlayerPosition(player);
                JGeometry::TVec3f movedPos;
                JGeometry::TVec3f step;
                step.set(((JGeometry::TVec3f*)sHousPlayerStep)[dir]);
                movedPos = *playerPos;
                movedPos += step;
                if (fn_802A1490(lbl_8053AC98, &movedPos) != 1 ||
                    HitHelper::test(self, &movedPos, room)) {
                    canPush = 0;
                }
            }
        }
    }

    *(JGeometry::TVec3f*)(self + 0xc) = savedPos;
    *(f32*)(self + 0x3c) = 0.0f;
    *(f32*)(self + 0x40) = 0.0f;
    *(f32*)(self + 0x44) = 0.0f;
    *(f32*)(self + 0x60) = -48.0f;
    *(f32*)(self + 0x64) = -48.0f;
    *(f32*)(self + 0x68) = 48.0f;
    *(f32*)(self + 0x6c) = 48.0f;
    return canPush;
}
#pragma opt_lifetimes reset
// Destroys the house: marks which players in its destination room are in range, plays the collapse
// effects (smoke depends on the stage type) and sound, stops its emitters and puts out its linked flames.
extern "C" void Hous_Destroy(HousObj* house) {
    s32 room;
    s32 i;
    char* stageType;
    char* link;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) != 0 && IsPlayerLinked(i) == 0) {
            room = (*(u32*)((char*)house + 0x90) >> HOUSE_DESTINATION_SHIFT) & HOUSE_DESTINATION_MASK;
            room = room == 0 ? 0 : room + HOUSE_DESTINATION_ROOM_BIAS;
            if (room == GetPlayerRoom(i)) {
                room = house->room;
                if (fn_802317F0(i, room, GetPlayerPosition(i), &house->pos, 0x1f) != 0) {
                    house->playerInRange[i] = 1;
                } else {
                    room = house->room;
                    house->playerInRange[i] = fn_802317F0(i, room, GetPlayerPosition(i), &house->pos, 0x21);
                }
            }
        }
    }

    GetAreaManager();
    stageType = (char*)GetStageTypeName();
    SpawnParticleEffect(house->room, &house->pos, 1.0f, 0x82, 1, 0, 0, 0, 1);
    SpawnParticleEffect(house->room, &house->pos, 1.0f, 0x83, 1, 0, 0, 0, 1);
    SpawnParticleEffect(house->room, &house->pos, 1.0f, 0x84, 1, 0, 0, 0, 1);
    if (*stageType == 'r' || *stageType == 's') {
        SpawnParticleEffect(house->room, &house->pos, 1.0f, 0x80, 1, 0, 0, 0, 1);
    } else {
        SpawnParticleEffect(house->room, &house->pos, 1.0f, 0x81, 1, 0, 0, 0, 1);
    }
    Actor_PlaySound(house, 0x30092, 0);

    struct HousEmit {
        u8 pad[0x2fc];
        JPABaseEmitter* e[2][2];
    };
    for (s32 row = 0; row < 2; row++) {
        for (s32 col = 0; col < 2; col++) {
            JPABaseEmitter* emitter = ((HousEmit*)house)->e[row][col];
            if (emitter != 0) {
                emitter->becomeInvalidEmitter();
                ((HousEmit*)house)->e[row][col] = 0;
            }
        }
    }

    // Walks HOUSLinks::flames (0x27C).
    for (link = (char*)house, j = 0; j < ((HOUSLinks*)house)->flameCount; link += 4, j++) {
        char* flame = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(link + 0x27c));
        if (flame != 0) {
            *(u8*)(flame + 0x11c) = 0; // inactive
        }
    }

    house->isDestroyed = 1;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
// House blown away (isBlownAway): for its first 60 frames it flies off along the blow
// direction, slowing down, with its four smoke emitters following; then the emitters stop.
// Every frame it hits the players in its room; when the timer runs out the house is removed.
extern "C" void Hous_UpdateBlownAway(char* this_) {
    char* self = this_;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    if (*(s32*)(self + 0x2c4) <= 0) {
        ((ItemBase*)self)->v07();
        return;
    }
    if (*(s32*)(self + 0x2c8) - *(s32*)(self + 0x2c4) < 60) {
        // vel = blowDir * 2 * (frames left of the 60) / 60
        *(JGeometry::TVec3f*)(self + 0x3c) = *(JGeometry::TVec3f*)(self + 0x2d0);
        ((JGeometry::TVec3f*)(self + 0x3c))->scale(2.0f * ((f32)(*(s32*)(self + 0x2c4) + 60 - *(s32*)(self + 0x2c8)) / 60.0f));
        ((JGeometry::TVec3f*)(self + 0xc))->add(*(JGeometry::TVec3f*)(self + 0x3c));
        // the emitters sit at the corners (+-25, +-25), scaled
        for (i = 0; i < 2; i++) {
            f32 x = 50.0f * i - 25.0f;
            for (j = 0; j < 2; j++) {
                void* emitter = *(void**)(self + 0x2fc + i * 8 + j * 4);
                if (emitter != 0) {
                    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(self + 0xc);
                    f32 y = 50.0f * j - 25.0f;
                    pos.x += x * *(f32*)(self + 0x54);
                    pos.y += y * *(f32*)(self + 0x54);
                    UpdateEmitterPosition(emitter, &pos, 0, -1, 1);
                }
            }
        }
    } else {
        char* q = self;
        for (s32 row = 0; row < 2; row++) {
            for (s32 col = 0; col < 2; col++) {
                JPABaseEmitter* emitter = *(JPABaseEmitter**)(q + 0x2fc + col * 4);
                if (emitter != 0) {
                    emitter->becomeInvalidEmitter();
                    *(JPABaseEmitter**)(q + 0x2fc + col * 4) = 0;
                }
            }
            q += 8;
        }
        ((JGeometry::TVec3f*)(self + 0x3c))->zero();
    }
    for (k = 0; k < 4; k++) {
        // GBA room from the spawn param: 0, or 8 + (n - 1)
        n = (*(u32*)(self + 0x90) >> 7) & 0x1f;
        n = n == 0 ? 0 : n + 7;
        s32 room = GetPlayerRoom(k);
        if (room == n && !fn_80235274(k)) {
            HitPlayerGroup(k, 0, GetPlayerPosition(k), 12);
        }
    }
    --*(s32*)(self + 0x2c4);
}

extern "C" s32 fn_801F2718(void* p, u32 id);
extern "C" void fn_802A381C(void* mgr, void* v, s32 a, s32 b);
static inline void restoreHouseGrid(char* self) {
    char* row;
    s32 i, j;
    char* col;
    JGeometry::TVec3f gridBase;
            *(u8*)(self + 0x24c) = 0;
            if (*(u8*)(self + 0x24c) == 0) {
                *(u8*)(self + 0x24c) = 1;
                gridBase = *(JGeometry::TVec3f*)(self + 0xc);
                gridBase.x += *(f32*)(self + 0x60);
                gridBase.x += 8.0f;
                gridBase.y += *(f32*)(self + 0x64);
                gridBase.y += 8.0f;
                gridBase.z = 0.0f;
                JGeometry::TVec3f grid(gridBase);
                for (i = 0, row = self; i < 6; i++, row += 0xc) {
                    grid.y = gridBase.y;
                    for (j = 0, col = row; j < 6; j++, col += 2) {
                        fn_802A381C(lbl_8053AC98, &grid, 0, *(u16*)(col + 0x3b0));
                        fn_802A381C(lbl_8053AC98, &grid, 1, 0);
                        grid.y += 16.0f;
                    }
                    grid.x += 16.0f;
                }
            }

}

// Starts the house movement when SLR3 reaches state 5, spawning effects and restoring the tile grid.
extern "C" void fn_802961AC(void* house) {
    char* houseData = (char*)house;
    char* triggerActor;
    s32 rowIndex;
    char* effectRow;
    char* effectSlot;
    JGeometry::TVec3f* pushDirection;
    JGeometry::TVec3f effectPosition;
    f32 xOffset;
    s32 triggerHandle;
    s32 columnIndex;

    triggerHandle = fn_801F2718(houseData, 'SLR3');
    if (triggerHandle < 0) {
        return;
    }
    triggerActor = (char*)ActorPool_GetByHandle(GetActorPool(), triggerHandle);
    if (triggerActor) {
        if (*(u16*)(triggerActor + 0x94) == 5) {
            pushDirection = (JGeometry::TVec3f*)(houseData + 0x2d0);
            *pushDirection = *(JGeometry::TVec3f*)(houseData + 0xc) - *(JGeometry::TVec3f*)(triggerActor + 0xc);
            pushDirection->normalize();
            *(JGeometry::TVec3f*)(houseData + 0x3c) = *pushDirection;
            Actor_PlaySound(houseData, 0x30075, 0);

            for (rowIndex = 0, effectRow = houseData; rowIndex < 2; rowIndex++, effectRow += 8) {
                xOffset = (f32)rowIndex * 50.0f - 25.0f;
                for (columnIndex = 0, effectSlot = effectRow; columnIndex < 2; columnIndex++, effectSlot += 4) {
                    if (*(u32*)(effectSlot + 0x2fc) == 0) {
                        effectPosition = *(JGeometry::TVec3f*)(houseData + 0xc);
                        effectPosition.x += xOffset;
                        effectPosition.y += (f32)columnIndex * 50.0f - 25.0f;
                        *(s32*)(effectSlot + 0x2fc) = SpawnParticleEffect(*(s32*)(houseData + 4), &effectPosition, 3.0f, 0x3d3, 0, -1, 0, 0, 1);
                    }
                }
            }

            resetHouse(houseData);
            clearHouseFollowers(houseData, 0x29c, 0x25c);

            restoreHouseGrid(houseData);
            *(s32*)(houseData + 0x2c4) = 120;
            *(s32*)(houseData + 0x2c8) = 120;
            *(u8*)(houseData + 0x2ba) = 1;
        }
    }
}

extern "C" u8* gGameContext;
extern "C" void SpriteMgr_DrawTileMap(void* obj, JGeometry::TVec3f* pos, void* res, DrawRec* rec);
extern "C" s32 GetPlayerDrawSubLayer(s32);
extern "C" u8 GetPlayerDrawLayer(s32);
// HOUS draw (vtable slot 6): draws the house on the TV, while its tiles are in the room map
// or it's being pushed. A HOUS_ROOM is drawn as a top half and a bottom half; each door has
// its own models for open and shut.
extern "C" void fn_802965BC(HousObj* house)
{
    struct ResMgr {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void* getRes(u32 type, const char* name);
    };
    HousObj* self = house;
    const HousRodata* rodata = (const HousRodata*)lbl_8046C238;
    if ((self->tilesPlaced != 0 || self->slideFade != 0) && self->isDestroyed != 1) {
        DrawRec rec;
        Mtx m;
        const char* lowerModel;
        const char* upperModel;
        PSMTXTrans(m, self->box.i.x, self->box.i.y, 0.0f);
        rec.mMatrix = m;
        rec.mSubLayer = -2;
        if (self->isCarried) {
            // Just in front of the player holding it.
            rec.b20 = 0;
            rec.mSubLayer = GetPlayerDrawSubLayer(self->carrier) + 1;
            rec.mLayer = GetPlayerDrawLayer(self->carrier);
        }
        JGeometry::TVec3f pos = self->pos;
        if (self->type == HOUS_HOUSE) {
            lowerModel = rodata->house;
            if (!self->bottomDoorOpen) {
                lowerModel = rodata->house2;
            }
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', lowerModel), &rec);
            }
            rec.mLayer++;
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', rodata->house1), &rec);
            }
            rec.mLayer--;
        } else if (self->type == HOUS_ROOM) {
            if (!self->topDoorOpen) {
                lowerModel = rodata->room2Top;
                upperModel = rodata->room3Top;
            } else {
                lowerModel = rodata->roomTop;
                upperModel = rodata->room1Top;
            }
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', lowerModel), &rec);
            }
            rec.mLayer++;
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', upperModel), &rec);
            }
            rec.mLayer--;
            pos.y += 48.0f;
            if (!self->bottomDoorOpen) {
                lowerModel = rodata->room2Bottom;
                upperModel = rodata->room3Bottom;
            } else {
                lowerModel = rodata->roomBottom;
                upperModel = rodata->room1Bottom;
            }
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', lowerModel), &rec);
            }
            rec.mLayer++;
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', upperModel), &rec);
            }
            rec.mLayer--;
        } else {
            lowerModel = rodata->house3;
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', lowerModel), &rec);
            }
            rec.mLayer++;
            if (self->room < 8) {
                SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &pos, (*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', rodata->house31), &rec);
            }
            rec.mLayer--;
        }
    }
}

extern "C" u8 fn_8022D75C(s32 i);
extern "C" u8 fn_80236E3C(s32 i);
extern "C" u8 fn_80239C00(s32 i, void* box, s32 room);
extern "C" u8 TryPlayerPickUpActor(s32 i, void* handle, s32 a, s32 b);
extern "C" s32 fn_801F82CC(void* mgr, void* actor, u8 kind, f32 radius);
extern "C" u8 fn_8023A30C();
extern "C" void fn_8023B484(s32 i);
extern "C" void fn_802D79A4(void* mgr, s32 i, f32 a, f32 b, f32 c);
extern "C" void Camera_AddFocusBox(void* p, void* box);
extern "C" void* GetPlayerPos(s32 i);
extern "C" u8 Actor_HitOverlappingPlayers(void* p, s32 a, s32 b, s32 c);
extern "C" u8 fn_801F2B20(void* p, s32 a);
extern "C" void fn_802984B0(void* p);
extern "C" void PushBlock_RegisterLinkedAreas(void* p);
extern "C" void fn_80298C18(char* self);
extern "C" void fn_80298FC4(char* self);
extern "C" void fn_80299374(char* self);
extern "C" void fn_80299720(char* self);
extern "C" void fn_80299AD0(char* self);
extern "C" void fn_80299FB0(char* self);
extern "C" void fn_8029A494(char* self);
extern "C" void fn_8029A974(char* self);

// Puts the block's own tiles into the room map (once).
static inline void stampHouseGrid(char* self) {
    JGeometry::TVec3f gridBase;
    if (*(u8*)(self + 0x24c) == 0) {
        *(u8*)(self + 0x24c) = 1;
        gridBase = *(JGeometry::TVec3f*)(self + 0xc);
        gridBase.x += *(f32*)(self + 0x60);
        gridBase.x += 8.0f;
        gridBase.y += *(f32*)(self + 0x64);
        gridBase.y += 8.0f;
        gridBase.z = 0.0f;
        JGeometry::TVec3f grid(gridBase);
        for (s32 i = 0; i < 6; i++) {
            grid.y = gridBase.y;
            for (s32 j = 0; j < 6; j++) {
                fn_802A381C(lbl_8053AC98, &grid, 0, *(u16*)(self + i * 0xc + j * 2 + 0x3b0));
                fn_802A381C(lbl_8053AC98, &grid, 1, 0);
                grid.y += 16.0f;
            }
            grid.x += 16.0f;
        }
    }
}

// Takes the block's tiles back out of the room map, restoring what was saved.
static inline void unstampHouseGrid(char* self) {
    JGeometry::TVec3f gridBase;
    if (*(u8*)(self + 0x24c) != 0 && *(s32*)(self + 0x2ac) <= 0) {
        gridBase = *(JGeometry::TVec3f*)(self + 0xc);
        gridBase.x += *(f32*)(self + 0x60);
        gridBase.x += 8.0f;
        gridBase.y += *(f32*)(self + 0x64);
        gridBase.y += 8.0f;
        gridBase.z = 0.0f;
        JGeometry::TVec3f grid(gridBase);
        for (s32 i = 0; i < 6; i++) {
            grid.y = gridBase.y;
            for (s32 j = 0; j < 6; j++) {
                *(u16*)(self + i * 0xc + j * 2 + 0x3b0) = getMapTileId(&grid, 0);
                fn_802A381C(lbl_8053AC98, &grid, 0, *(u16*)(self + i * 0xc + j * 2 + 0x368));
                fn_802A381C(lbl_8053AC98, &grid, 1, *(u16*)(self + i * 0xc + j * 2 + 0x320));
                grid.y += 16.0f;
            }
            grid.x += 16.0f;
        }
        *(u8*)(self + 0x24c) = 0;
    }
}

// Remembers the room map tiles under the block.
static inline void saveHouseGrid(char* self) {
    JGeometry::TVec3f gridBase;
    gridBase = *(JGeometry::TVec3f*)(self + 0xc);
    gridBase.x += *(f32*)(self + 0x60);
    gridBase.x += 8.0f;
    gridBase.y += *(f32*)(self + 0x64);
    gridBase.y += 8.0f;
    gridBase.z = 0.0f;
    JGeometry::TVec3f grid(gridBase);
    for (s32 i = 0; i < 6; i++) {
        grid.y = gridBase.y;
        for (s32 j = 0; j < 6; j++) {
            *(u16*)(self + i * 0xc + j * 2 + 0x320) = getMapTileId(&grid, 1);
            *(u16*)(self + i * 0xc + j * 2 + 0x368) = getMapTileId(&grid, 0);
            if (*(u8*)(self + 0x2b5) == 0) {
                if (*(s32*)(self + 0x244) == 0 || *(s32*)(self + 0x244) == 2)
                    *(u16*)(self + i * 0xc + j * 2 + 0x3b0) = 0x78;
                else
                    *(u16*)(self + i * 0xc + j * 2 + 0x3b0) = 0x360;
            }
            grid.y += 16.0f;
        }
        grid.x += 16.0f;
    }
    *(u8*)(self + 0x2b5) = 1;
}

// Whether player i is in the house this block leads to.
static inline s32 HouseRoom(const char* actor) {
    u32 n = (*(const u32*)(actor + 0x90) >> 7) & 0x1f;
    s32 room;
    if (n == 0) room = 0; else room = n + 7;
    return room;
}

static inline bool houseLeadsTo(char* self, s32 i) {
    s32 dest = HouseRoom(self);
    return dest == GetPlayerRoom(i);
}

static inline bool houseNear(f32 a, f32 b, f32 eps) {
    bool near = false;
    f32 d = a - b;
    if (-eps <= d && d <= eps) {
        near = true;
    }
    return near;
}

static inline bool houseSameXY(const JGeometry::TVec3f& a, const JGeometry::TVec3f& b, f32 eps) {
    bool same = false;
    if (houseNear(a.x, b.x, eps) && houseNear(a.y, b.y, eps)) {
        same = true;
    }
    return same;
}

static inline bool houseSamePos(const JGeometry::TVec3f& a, const JGeometry::TVec3f& b, f32 eps) {
    bool same = false;
    if (houseSameXY(a, b, eps) && houseNear(a.z, b.z, eps)) {
        same = true;
    }
    return same;
}

static inline bool housePointInside(const f32* p, f32 x0, f32 y0, f32 x1, f32 y1) {
    bool in = false;
    f32 x = p[0];
    if (x >= x0) {
        f32 y = p[1];
        if (y >= y0 && x < x1 && y < y1) {
            in = true;
        }
    }
    return in;
}

// Type of the actor touching the block; left alone when there's none.
static inline void houseTouchingType(char* self, u32& type) {
    s32 id = fn_801F82CC(GetActorPool(), self, 0, 32.0f);
    if (id >= 0) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
        if (a) {
            type = *(u32*)(a + 0x1a0);
        }
    }
}

// No player stands on the block or is inside the house it leads to.
static inline u8 houseIsClear(char* self) {
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022D75C(i) == 1) {
            if ((*(s32*)(self + 4) == GetPlayerRoom(i) &&
                 housePointInside((f32*)GetPlayerPosition(i), *(f32*)(self + 0x60) + *(f32*)(self + 0xc),
                                  *(f32*)(self + 0x64) + *(f32*)(self + 0x10), *(f32*)(self + 0x68) + *(f32*)(self + 0xc),
                                  *(f32*)(self + 0x6c) + *(f32*)(self + 0x10)) == true) ||
                houseLeadsTo(self, i)) {
                return 0;
            }
        }
    }
    return 1;
}

static inline u8 houseIsClear(char* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    x0 += *(f32*)(self + 0xc);
    x1 += *(f32*)(self + 0xc);
    y0 += *(f32*)(self + 0x10);
    y1 += *(f32*)(self + 0x10);
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022D75C(i) == 1) {
            if ((*(s32*)(self + 4) == GetPlayerRoom(i) && housePointInside((f32*)GetPlayerPosition(i), x0, y0, x1, y1) == true) ||
                GetPlayerRoom(i) == HouseRoom(self)) {
                return 0;
            }
        }
    }
    return 1;
}

static inline u8 houseIsClearIn(char* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022D75C(i) == 1) {
            if ((*(s32*)(self + 4) == GetPlayerRoom(i) && housePointInside((f32*)GetPlayerPosition(i), x0, y0, x1, y1) == true) ||
                GetPlayerRoom(i) == HouseRoom(self)) {
                return 0;
            }
        }
    }
    return 1;
}

// Same, from the block's own box.
static inline u8 houseIsClearBox(char* self) {
    f32 y1, x1, y0, x0;
    x0 = *(f32*)(self + 0x60);
    x1 = *(f32*)(self + 0x68);
    y0 = *(f32*)(self + 0x64);
    y1 = *(f32*)(self + 0x6c);
    x0 += *(f32*)(self + 0xc);
    x1 += *(f32*)(self + 0xc);
    y0 += *(f32*)(self + 0x10);
    y1 += *(f32*)(self + 0x10);
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022D75C(i) == 1) {
            if ((*(s32*)(self + 4) == GetPlayerRoom(i) && housePointInside((f32*)GetPlayerPosition(i), x0, y0, x1, y1) == true) ||
                GetPlayerRoom(i) == HouseRoom(self)) {
                return 0;
            }
        }
    }
    return 1;
}

static inline void houseStopEmitter(char* slot) {
    char* e = *(char**)slot;
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(char**)slot = 0;
    }
}

// Pushes the players away from the incoming actors while the block is being moved.
static inline void housePushIncoming(char* self) {
    for (s32 i = 0; i < *(s32*)(self + 0x2a0); i++) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(self + i * 4 + 0x26c));
        if (a) {
            u8 zero = ((JGeometry::TVec3f*)(self + 0x250))->isZero();
            if (zero != 0) {
                continue;
            }
            JGeometry::TBox2f bx;
            bx.set(-10.0f, -10.0f, 10.0f, 10.0f);
            bx.addPos(*(JGeometry::TVec2f*)(a + 0xc));
            Players_RegisterArea(&bx, 0, *(void**)(self + 0x198));
        }
    }
}

static inline void houseAddVec(JGeometry::TVec3f* dst, JGeometry::TVec3f d) {
    dst->add(d);
}

static inline void houseMoveActor(char* actor, s32 offset, JGeometry::TVec3f d) {
    houseAddVec((JGeometry::TVec3f*)(actor + offset), d);
}

// Carries the linked actors along by the block's movement of this frame.
static inline void houseMoveActors(char* self, s32 countOffset, s32 handleOffset, s32 posOffset, JGeometry::TVec3f d) {
    char* q;
    s32 i;
    for (i = 0, q = self; i < *(s32*)(self + countOffset); q += 4, i++) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(q + handleOffset));
        if (a) {
            houseMoveActor(a, posOffset, d);
        }
    }
}

static inline void houseMoveLinked(s32 handle, s32 offset, JGeometry::TVec3f d) {
    char* a = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
    if (a) {
        houseAddVec((JGeometry::TVec3f*)(a + offset), d);
    }
}

static inline void houseMoveLinks(char* self, JGeometry::TVec3f d) {
    for (s32 i = 0; i < *(s32*)(self + 0x29c); i++) {
        houseMoveLinked(*(s32*)(self + i * 4 + 0x25c), 0x238, d);
    }
    for (s32 i = 0; i < *(s32*)(self + 0x2a0); i++) {
        houseMoveLinked(*(s32*)(self + i * 4 + 0x26c), 0xc, d);
    }
}

static inline void houseMoveFlames(char* self, JGeometry::TVec3f d) {
    for (s32 i = 0; i < *(s32*)(self + 0x2a4); i++) {
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(self + i * 4 + 0x27c));
        if (a) {
            *(JGeometry::TVec3f*)(a + 0xc) = *(JGeometry::TVec3f*)(a + 0xc) + d;
        }
    }
}

// Carries the linked actors along by the block's movement of this frame.
static inline void houseCarry(char* self, JGeometry::TVec3f d) {
    if (!d.isZero()) {
        houseMoveLinks(self, d);
        houseMoveFlames(self, d);
    }
}

extern "C" void fn_80296A84(u8* this_) {
    char* self;
    char* e;

    ((JGeometry::TVec3f*)(this_ + 0xc))->set(*(JGeometry::TVec3f*)(this_ + 0x238));
    for (s32 i = 0; i < 4; i++) {
        if (GetPlayerRoom(i) == HouseRoom((char*)this_)) {
            JGeometry::TBox2f area;
            area.set(*(JGeometry::TBox2f*)(this_ + 0x60));
            area.addPos(*(JGeometry::TVec2f*)(this_ + 0xc));
            Camera_AddFocusBox(((void**)gGraphicsMgr)[9], &area);
            break;
        }
    }

    self = (char*)this_;
    JGeometry::TVec3f* pos = (JGeometry::TVec3f*)(self + 0xc);
    JGeometry::TVec3f* vel = (JGeometry::TVec3f*)(self + 0x3c);
    JGeometry::TVec3f* push = (JGeometry::TVec3f*)(self + 0x250);
    if (*(u8*)(self + 0x2bb) == 1) {
        u8 done = 1;
        for (s32 i = 0; i < 4; i++) {
            if (*(u8*)(self + i + 0x2bc) == 1 && Player_IsEnabled(i) == 1 && !IsPlayerLinked(i)) {
                if (!fn_8022D75C(i) && HitPlayerGroup(i, 1, GetPlayerPosition(i), 0) == 1) {
                    *(u8*)(self + i + 0x2bc) = 0;
                } else {
                    done = 0;
                }
            }
        }
        if (done == 1) {
            *(u8*)(self + 0x11c) = 0;
        }
        return;
    }

    switch (*(s32*)(self + 0x230)) {
    case 0: {
        u32 tag;
        s32 player;
        JGeometry::TBox2f box;
        box.set(*(JGeometry::TBox2f*)(self + 0x60));
        box.addPos(*(JGeometry::TVec2f*)(self + 0xc));
        fn_802984B0(self);
        if (push->isZero()) {
            for (player = 0; player < 4; player++) {
                if (Player_IsEnabled(player) == 1 && fn_80236E3C(player) == 1 && fn_80239C00(player, &box, *(s32*)(self + 4)) &&
                    TryPlayerPickUpActor(player, *(void**)(self + 0x198), 1, 0)) {
                    *(s32*)(self + 0x234) = 0x32;
                    clearHouseActors(self, 0x2a0, 0x26c);
                    clearHouseActors(self, 0x29c, 0x25c);
                    *(s32*)(self + 0x230) = 1;
                    break;
                }
            }
        }
        if (*(s32*)(self + 0x230) != 0) {
            break;
        }
        if (*(s32*)(self + 0x234) == 0) {
            tag = 'NULL';
            houseTouchingType(self, tag);
            if ((*(s32*)(self + 0x244) != 1 || (*(u8*)(self + 0x2b6) == 1 && *(u8*)(self + 0x2b7) == 1)) &&
                (fn_8023A30C() || tag == 'BBMB') && push->isZero()) {
                *(s32*)(self + 0x234) = 0x32;
                stampHouseGrid(self);
                *(s32*)(self + 0x230) = 3;
                Actor_PlaySound(self, 0x3000f, 0);
                vel->zero();
                char* rng = (char*)gGameContext;
                *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
                u32 bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
                vel->z = 4.0f + (1.0f - 2.0f * (*(f32*)&bits - 1.0f));
                for (s32 i = 0; i < 4; i++) {
                    if (GetPlayerRoom(i) == HouseRoom(self)) {
                        fn_8023B484(i);
                        fn_802D79A4(GetAreaManager(), i, vel->z, 0.3f, 0.5f);
                    }
                }
                break;
            }

            if (push->isZero() && *(u8*)(self + 0x24c) == 0 && *(s32*)(self + 0x2ac) == 0) {
                if (*(u8*)(self + 0x2b6) == 0) {
                    JGeometry::TVec3f left = *pos;
                    left.y += 40.0f;
                    left.x -= 8.0f;
                    JGeometry::TVec3f right = left;
                    right.x += 16.0f;
                    if (getMapTileId(&left, 0) == 0x19e || getMapTileId(&right, 0) == 0x19f ||
                        getMapTileId(&left, 0) == 0x338 || getMapTileId(&right, 0) == 0x339) {
                        saveHouseGrid(self);
                        *(u8*)(self + 0x2b6) = 1;
                    }
                }
                if (*(u8*)(self + 0x2b7) == 0) {
                    JGeometry::TVec3f left = *pos;
                    left.y -= 40.0f;
                    left.x -= 8.0f;
                    JGeometry::TVec3f right = left;
                    right.x += 16.0f;
                    if (getMapTileId(&left, 0) == 0x32a || getMapTileId(&right, 0) == 0x32b) {
                        saveHouseGrid(self);
                        *(u8*)(self + 0x2b7) = 1;
                    }
                }
            }

            if (*(u8*)(self + 0x2ba) == 0) {
                fn_802961AC(self);
            }
            if (*(u8*)(self + 0x2ba) == 1) {
                Hous_UpdateBlownAway(self);
            }
            if (*(u8*)(self + 0x2ba) != 0) {
                break;
            }

            PushBlock_RegisterLinkedAreas(self);
            housePushIncoming(self);
            *(u8*)(self + 0x2b4) = houseIsClearBox(self);

            if (*(s32*)(self + 0x244) != 1 || (*(u8*)(self + 0x2b6) == 1 && *(u8*)(self + 0x2b7) == 1)) {
                fn_8029A974(self);
                fn_8029A494(self);
                fn_80299FB0(self);
                fn_80299AD0(self);
                fn_80299720(self);
                fn_80299374(self);
                fn_80298FC4(self);
                fn_80298C18(self);
            }

            if (!push->isZero()) {
                if (*(s32*)(self + 0x244) == 1) {
                    if (*(void**)(self + 0x310) == 0) {
                        s32 snd;
                        f32 vx = push->x;
                        if ((vx > 0.0f && *(s32*)(self + 0x2cc) == 1) || (vx < 0.0f && *(s32*)(self + 0x2cc) == -1)) {
                            snd = 0x316;
                        } else if ((vx > 0.0f && *(s32*)(self + 0x2cc) == -1) || (vx < 0.0f && *(s32*)(self + 0x2cc) == 1)) {
                            snd = 0x317;
                        } else {
                            f32 vy = push->y;
                            if ((vy > 0.0f && *(s32*)(self + 0x2cc) == 1) || (vy < 0.0f && *(s32*)(self + 0x2cc) == -1)) {
                                snd = 0x318;
                            } else if ((vy > 0.0f && *(s32*)(self + 0x2cc) == -1) || (vy < 0.0f && *(s32*)(self + 0x2cc) == 1)) {
                                snd = 0x315;
                            }
                        }
                        *(s32*)(self + 0x310) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, snd, 0, 0, 0, 0, 1);
                    } else {
                        UpdateEmitterPosition(*(void**)(self + 0x310), self + 0xc, 0, 0, 1);
                    }
                } else {
                    u16 idsA[4] = { 0x321, 0x322, 0x323, 0x324 };
                    u16 idsB[4] = { 0x31d, 0x31e, 0x31f, 0x320 };
                    u8 flag = *((bool*)GetAreaManager() + 0x131f2);
                    for (s32 i = 0; i < 4; i++) {
                        if (*(void**)(self + i * 4 + 0x310) == 0) {
                            s32 snd = idsA[i];
                            if ((u8)flag == 1) {
                                snd = idsB[i];
                            }
                            *(s32*)(self + i * 4 + 0x310) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, snd, 0, 0, 0, 0, 1);
                        } else {
                            UpdateEmitterPosition(*(void**)(self + i * 4 + 0x310), self + 0xc, 0, 0, 1);
                        }
                    }
                }
            } else {
                for (s32 i = 0; i < 4; i++) {
                    houseStopEmitter(self + 0x310 + i * 4);
                }
            }

            if (push->isZero()) {
                if (*(s32*)(self + 0x2ac) > 0) {
                    *(s32*)(self + 0x2ac) -= 4;
                    if (*(s32*)(self + 0x2ac) <= 0) {
                        *(s32*)(self + 0x2ac) = 0;
                        unstampHouseGrid(self);
                    }
                }
            } else {
                if (*(s32*)(self + 0x2ac) < 0x80) {
                    *(s32*)(self + 0x2ac) += 8;
                    if (*(s32*)(self + 0x2ac) >= 0x80) {
                        *(s32*)(self + 0x2ac) = 0x80;
                    }
                }
            }
            if (*(s32*)(self + 0x2ac) > 0) {
                fn_801F2B20(self, 6);
            }
        } else {
            if (*(u8*)(self + 0x2ba) == 0) {
                PushBlock_RegisterLinkedAreas(self);
                housePushIncoming(self);
            }
            --*(s32*)(self + 0x234);
        }
        break;
    }
    case 3:
        fn_802984B0(self);
        pos->add(*vel);
        if (pos->z > 0.0f) {
            vel->z -= 0.3f;
        } else if (pos->z <= 0.0f) {
            pos->z = 0.0f;
            unstampHouseGrid(self);
            AreaManager_ShakeRoom(GetAreaManager(), HouseRoom(self), 8.0f, 0.0f, 1);
            SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x263, 0, 0, 0, 0, 1);
            *(s32*)(self + 0x230) = 0;
            *(s32*)(self + 0x234) = 0x3c;
        }
        break;
    case 1:
        --*(s32*)(self + 0x234);
        if (*(s32*)(self + 0x234) == 0) {
            if (*(void**)(self + 0x30c) == 0) {
                JGeometry::TVec3f p = *(JGeometry::TVec3f*)GetPlayerPos(*(s32*)(self + 0xc8));
                *(s32*)(self + 0x30c) = SpawnParticleEffect(*(s32*)(self + 4), &p, 1.0f, 0x27e, 0, 0, 0, 0, 1);
            }
            stampHouseGrid(self);
            *(s32*)(self + 0x234) = 0x3c;
            *(s32*)(self + 0x230) = 2;
        }
        break;
    case 2:
        if (*(u8*)(self + 0xc4) != 0) {
            for (s32 i = 0; i < *(s32*)(self + 0x29c); i++) {
                JGeometry::TBox2f bx;
                bx.set(-4.0f, -4.0f, 4.0f, 4.0f);
                bx.addPos(*(JGeometry::TVec2f*)(self + i * 8 + 0x2dc));
                Players_RegisterArea(&bx, HouseRoom(self), *(void**)(self + 0x198));
            }
            pos->set(*(JGeometry::TVec3f*)GetPlayerPos(*(s32*)(self + 0xc8)));
            if (!houseSamePos(*pos, *(JGeometry::TVec3f*)(self + 0x238), JGeometry::TUtil<f32>::epsilon())) {
                for (s32 i = 0; i < 4; i++) {
                    if (!IsPlayerLinked(i)) {
                        if (GetPlayerRoom(i) == HouseRoom(self)) {
                            fn_802D79A4(GetAreaManager(), i, 0.8f, 0.08f, 1.0f);
                        }
                    }
                }
            }
            if (*(s32*)(self + 0x234) > 0) {
                --*(s32*)(self + 0x234);
                if (*(s32*)(self + 0x234) == 0) {
                    e = *(char**)(self + 0x30c);
                    if (e) {
                        *(u32*)(e + 0xf4) |= 1;
                        *(s32*)(e + 0x24) = 1;
                    }
                } else {
                    JGeometry::TVec3f* p = (JGeometry::TVec3f*)GetPlayerPos(*(s32*)(self + 0xc8));
                    e = *(char**)(self + 0x30c);
                    ((JGeometry::TVec3f*)(e + 0xa4))->set(*p);
                }
            }
        } else {
            e = *(char**)(self + 0x30c);
            if (e) {
                *(u32*)(e + 0xf4) |= 1;
                *(s32*)(e + 0x24) = 1;
            }
            vel->z += -0.15f;
            pos->add(*vel);
            if (pos->z < 0.0f) {
                for (s32 i = 0; i < 4; i++) {
                    if (GetPlayerRoom(i) == HouseRoom(self) && !IsPlayerLinked(i)) {
                        HitPlayerGroup(i, 1, GetPlayerPosition(i), 0);
                    }
                }
                ((ItemBase*)self)->v07();
            } else if (Actor_HitOverlappingPlayers(self, 0, *(s32*)(self + 0xc8), 6) || fn_801F2B20(self, 0)) {
                for (s32 i = 0; i < 4; i++) {
                    if (GetPlayerRoom(i) == HouseRoom(self) && !IsPlayerLinked(i)) {
                        HitPlayerGroup(i, 1, GetPlayerPosition(i), 0);
                    }
                }
                ((ItemBase*)self)->v07();
            }
        }
        break;
    }

#if defined(VERSION_G4SP01)
    // PAL carries linked actors relative to the house's own saved position.
    JGeometry::TVec3f delta = *pos - *(JGeometry::TVec3f*)(self + 0x238);
#else
    JGeometry::TVec3f delta = *pos - *(JGeometry::TVec3f*)(self + 0x18);
#endif
    if (!delta.isZero()) {
        houseMoveLinks(self, delta);
        houseMoveFlames(self, delta);
    }
    ((JGeometry::TVec3f*)(self + 0x238))->set(*pos);
}
#pragma opt_lifetimes reset
// Registers the actor's world-space collision rectangles with each enabled player.
extern "C" void fn_802984B0(void* actorObject) {
    char* actor = (char*)actorObject;
    JGeometry::TBox2f minYLeftBox;
    JGeometry::TBox2f minYRightBox;
    JGeometry::TBox2f maxYLeftBox;
    JGeometry::TBox2f maxYRightBox;
    JGeometry::TBox2f maxYCenterBox;
    JGeometry::TBox2f minYCenterBox;

    switch (*(s32*)(actor + 0x2b0)) {
    case 0:
        minYLeftBox.set(*(JGeometry::TBox2f*)(actor + 0x60));
        minYLeftBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        minYLeftBox.f.y -= 40.0f;
        Players_RegisterArea(&minYLeftBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        break;
    case 1:
        minYLeftBox.set(*(f32*)(actor + 0x60), *(f32*)(actor + 0x64), 42.0f + *(f32*)(actor + 0x60), 42.0f + *(f32*)(actor + 0x64));
        minYLeftBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&minYLeftBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        minYRightBox.set(*(f32*)(actor + 0x68) - 42.0f, *(f32*)(actor + 0x64), *(f32*)(actor + 0x68), 42.0f + *(f32*)(actor + 0x64));
        minYRightBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&minYRightBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        break;
    case 2:
        minYLeftBox.set(*(f32*)(actor + 0x60), *(f32*)(actor + 0x64), 42.0f + *(f32*)(actor + 0x60), *(f32*)(actor + 0x6c) - 40.0f);
        minYLeftBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&minYLeftBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        minYRightBox.set(*(f32*)(actor + 0x68) - 42.0f, *(f32*)(actor + 0x64), *(f32*)(actor + 0x68), *(f32*)(actor + 0x6c) - 40.0f);
        minYRightBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&minYRightBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        break;
    }
    switch (*(s32*)(actor + 0x244)) {
    case 0:
    case 1:
        maxYLeftBox.set(*(f32*)(actor + 0x60), *(f32*)(actor + 0x6c) - 42.0f, 42.0f + *(f32*)(actor + 0x60), *(f32*)(actor + 0x6c));
        maxYLeftBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&maxYLeftBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        maxYRightBox.set(*(f32*)(actor + 0x68) - 42.0f, *(f32*)(actor + 0x6c) - 42.0f, *(f32*)(actor + 0x68), *(f32*)(actor + 0x6c));
        maxYRightBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&maxYRightBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        break;
    case 2:
        maxYLeftBox.set(*(f32*)(actor + 0x60), *(f32*)(actor + 0x6c) - 42.0f, 58.0f + *(f32*)(actor + 0x60), *(f32*)(actor + 0x6c));
        maxYLeftBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&maxYLeftBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        maxYRightBox.set(*(f32*)(actor + 0x68) - 26.0f, *(f32*)(actor + 0x6c) - 42.0f, *(f32*)(actor + 0x68), *(f32*)(actor + 0x6c));
        maxYRightBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
        Players_RegisterArea(&maxYRightBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        break;
    }
    if (*(s32*)(actor + 0x2a8) > 0) {
        if (*(u8*)(actor + 0x2b6) == 0) {
            maxYCenterBox.set(40.0f + *(f32*)(actor + 0x60), *(f32*)(actor + 0x6c) - 16.0f, *(f32*)(actor + 0x68) - 40.0f, *(f32*)(actor + 0x6c));
            maxYCenterBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
            Players_RegisterArea(&maxYCenterBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        }
        if (*(u8*)(actor + 0x2b7) == 0) {
            minYCenterBox.set(40.0f + *(f32*)(actor + 0x60), *(f32*)(actor + 0x64), *(f32*)(actor + 0x68) - 40.0f, 16.0f + *(f32*)(actor + 0x64));
            minYCenterBox.addPos(*(JGeometry::TVec2f*)(actor + 0xc));
            Players_RegisterArea(&minYCenterBox, *(s32*)(actor + 0x4), *(void**)(actor + 0x198));
        }
    }
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" void Players_RegisterArea(void*, s32, void*);
#pragma opt_lifetimes off
// Register each linked block's area while displaced or when a corner passes the room check.
extern "C" void PushBlock_RegisterLinkedAreas(void* block) {
    u8* handleCursor = (u8*)block;
    u8* centerCursor = (u8*)block;
    s32 index;
    s32 registerArea;
    s32 corner;
    u32 targetRoom;
    s32 kind;
    void* linkedBlock;
    JGeometry::TVec3f probe;
    JGeometry::TVec2f* entry;
    JGeometry::TBox2f box;
    JGeometry::TVec3f* offset;

    for (index = 0; index < ((PushBlockLayout*)block)->linkCount; handleCursor += 4, centerCursor += 8, index++) {
        linkedBlock = ActorPool_GetByHandle(GetActorPool(), ((PushBlockLayout*)handleCursor)->linkedHandles[0]);
        registerArea = 0;
        if (linkedBlock != 0) {
            offset = (JGeometry::TVec3f*)((PushBlockLayout*)block)->offset;
            u8 atRest = offset->isZero();
            if (atRest == 0) {
                registerArea = 1;
            } else {
                for (corner = 0; corner < 4; corner++) {
                    JGeometry::setTVec3f(((PushBlockLayout*)linkedBlock)->probeOrigin, &probe.x);
                    kind = ((PushBlockLayout*)linkedBlock)->spawnParam & 0x7f;
                    f32 dx = 8.0f * (f32)((corner & 1) > 0) - 4.0f;
                    f32 dy = 8.0f * (f32)((corner & 2) > 0) - 4.0f;
                    probe.x += dx;
                    probe.y += dy;
                    if (kind == 0 || kind == 3) {
                        probe.y += -16.0f;
                    } else if (kind == 1 || kind == 2) {
                        probe.y += 16.0f;
                    } else if (kind == 0x17) {
                        probe.x += 16.0f;
                    } else if (kind == 0x18) {
                        probe.x += -16.0f;
                    }
                    int room = (((PushBlockLayout*)linkedBlock)->spawnParam >> 24) & 7;
                    if (((ItemBase*)block)->v17(room == 0 ? room : room + 7, &probe.x) == 1U) {
                        registerArea = 1;
                        break;
                    }
                }
            }
            if (registerArea == 1) {
                entry = (JGeometry::TVec2f*)centerCursor;
                box.set(-10.0f, -10.0f, 10.0f, 10.0f);
                box.addPos(*(JGeometry::TVec2f*)((PushBlockLayout*)entry)->areaCenters[0]);
                targetRoom = (((PushBlockLayout*)block)->spawnParam >> 7) & 0x1f;
                targetRoom = targetRoom == 0 ? 0 : targetRoom + 7;
                Players_RegisterArea(&box, targetRoom, ((PushBlockLayout*)block)->roomHandle);
            }
        }
    }
}
#pragma opt_common_subs off
// Slide the house right, sample its leading edge, and move its doors when the push ends.
extern "C" void fn_80298C18(char* self) {
    HousObj* house = (HousObj*)self;
    s32 doorIndex;
    char* doorHandleCursor;
    s32 destinationRoom;
    s32 roomFlag;
    s32 offsetIndex;
    void* roomArrays;
    void* door;
    f32 remainingPushSquared;
    JGeometry::TVec3f tilePosition;
    JGeometry::TVec3f doorDisplacement;
    JGeometry::TVec3f sampleOffset;
    JGeometry::TVec3f samplePosition;
    JGeometry::TVec3f* remainingPush;

    if (house->push.x > lbl_80540674) {
        house->pushTimer += 1;
        destinationRoom = (*(u32*)(self + 0x90) >> 7) & 0x1f;
        destinationRoom = destinationRoom == 0 ? 0 : destinationRoom + 7;
        roomArrays = GetAreaManager();
        AreaManager_ShakeRoom(roomArrays, destinationRoom, lbl_80540688, lbl_80540674, 1);
        if (house->push.x > lbl_805406F0) {
            house->pos.x += lbl_805406F0;
            house->push.x -= lbl_805406F0;
        } else {
            house->pos.x += house->push.x;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
        }

        tilePosition = house->pos;
        tilePosition.x += house->box.f.x;
        tilePosition.x -= lbl_8054068C;
        tilePosition.y += house->box.i.y;
        tilePosition.y += lbl_80540678;
        tilePosition.z = lbl_80540674;
        for (int row = 0; row < HOUSE_TILE_GRID_SIZE; row++) {
            fn_802A20F0(lbl_8053AC98, &tilePosition, -1, house->room, 0, 1);
            fn_802A1050(lbl_8053AC98, &tilePosition);
            tilePosition.y += lbl_8054067C;
        }

        samplePosition = house->pos;
        offsetIndex = 0;
        if (((HOUSLinks*)self)->flameCount > 0 && *(s32*)(self + 0x2cc) == -1) {
            offsetIndex ^= 1;
        }
        f32* entry = lbl_8046C238 + offsetIndex * 3;
        sampleOffset.x = entry[0];
        sampleOffset.y = entry[1];
        sampleOffset.z = entry[2];
        samplePosition += sampleOffset;
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &samplePosition);

        remainingPush = &house->push;
        remainingPushSquared = remainingPush->squared();
        if (remainingPushSquared <= lbl_805406A8 * FLT_EPSILON) {
            doorDisplacement.set(lbl_8054067C, lbl_80540674, lbl_80540674);
            doorHandleCursor = self;
            for (doorIndex = 0; doorIndex < ((HOUSLinks*)self)->doorCount; doorIndex++) {
                door = ActorPool_GetByHandle(GetActorPool(), *(s32*)(doorHandleCursor + 0x28c));
                if (door != 0) {
                    *(JGeometry::TVec3f*)((char*)door + 0xc) = *(JGeometry::TVec3f*)((char*)door + 0xc) + doorDisplacement;
                    fn_802C59B0(door, &doorDisplacement.x);
                }
                doorHandleCursor += 4;
            }

            house->pushTimer = 0;
            house->pushed = 0;
            house->vel.z = lbl_80540674;
            house->vel.y = lbl_80540674;
            house->vel.x = lbl_80540674;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
            if (*(s32*)(self + 0x2cc) == 1) {
                roomFlag = (*(u32*)(self + 0x90) >> 12) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 0, 0xff);
                }
            } else {
                roomFlag = (*(u32*)(self + 0x90) >> 17) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 0, 0xff);
                }
            }
            *(s32*)(self + 0x2cc) = 0;
            house->pushJustEnded = 1;
        } else {
            if (*(s32*)(self + 0x2cc) == 1) {
                roomFlag = (*(u32*)(self + 0x90) >> 12) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 1, 0xff);
                }
            } else {
                roomFlag = (*(u32*)(self + 0x90) >> 17) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 1, 0xff);
                }
            }
        }
    }
}
#pragma opt_common_subs on
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 mode, f32 a, f32 b, s32 c);
extern "C" void fn_802A20F0(void* mgr, void* v, s32 a, s32 room, s32 c, s32 d);
extern "C" void fn_802A1050(void* mgr, void* v);
extern "C" void Camera_AddFocusPoint(void* obj, void* v);
extern "C" void setRoomSwitch(void* mgr, s32 kind, s32 a, s32 b);
extern "C" void* lbl_8053AC98;
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_8046C238[];
#pragma opt_common_subs off
// Slide the house left, sample its edge tiles, and move its doors when the push ends.
extern "C" void fn_80298FC4(char* self) {
    HousObj* house = (HousObj*)self;
    s32 doorIndex;
    char* doorHandleCursor;
    s32 destinationRoom;
    s32 roomFlag;
    s32 offsetIndex;
    void* roomArrays;
    void* door;
    f32 remainingPushSquared;
    JGeometry::TVec3f tilePosition;
    JGeometry::TVec3f doorDisplacement;
    JGeometry::TVec3f sampleOffset;
    JGeometry::TVec3f samplePosition;
    JGeometry::TVec3f* remainingPush;

    if (house->push.x < lbl_80540674) {
        house->pushTimer += 1;
        destinationRoom = (*(u32*)(self + 0x90) >> 7) & 0x1f;
        destinationRoom = destinationRoom == 0 ? 0 : destinationRoom + 7;
        roomArrays = GetAreaManager();
        AreaManager_ShakeRoom(roomArrays, destinationRoom, lbl_80540688, lbl_80540674, 1);
        if (house->push.x < lbl_805406F4) {
            house->pos.x -= lbl_805406F0;
            house->push.x += lbl_805406F0;
        } else {
            house->pos.x += house->push.x;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
        }

        tilePosition = house->pos;
        tilePosition.x += house->box.i.x;
        tilePosition.x += lbl_8054068C;
        tilePosition.y += house->box.i.y;
        tilePosition.y += lbl_80540678;
        tilePosition.z = lbl_80540674;
        for (int row = 0; row < HOUSE_TILE_GRID_SIZE; row++) {
            fn_802A20F0(lbl_8053AC98, &tilePosition, -1, house->room, 0, 1);
            fn_802A1050(lbl_8053AC98, &tilePosition);
            tilePosition.y += lbl_8054067C;
        }

        samplePosition = house->pos;
        offsetIndex = 1;
        if (((HOUSLinks*)self)->flameCount > 0 && *(s32*)(self + 0x2cc) == -1) {
            offsetIndex ^= 1;
        }
        f32* entry = lbl_8046C238 + offsetIndex * 3;
        sampleOffset.x = entry[0];
        sampleOffset.y = entry[1];
        sampleOffset.z = entry[2];
        samplePosition += sampleOffset;
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &samplePosition);

        remainingPush = &house->push;
        remainingPushSquared = remainingPush->squared();
        if (remainingPushSquared <= lbl_805406A8 * FLT_EPSILON) {
            doorDisplacement.set(lbl_805406E4, lbl_80540674, lbl_80540674);
            doorHandleCursor = self;
            for (doorIndex = 0; doorIndex < ((HOUSLinks*)self)->doorCount; doorIndex++) {
                door = ActorPool_GetByHandle(GetActorPool(), *(s32*)(doorHandleCursor + 0x28c));
                if (door != 0) {
                    *(JGeometry::TVec3f*)((char*)door + 0xc) = *(JGeometry::TVec3f*)((char*)door + 0xc) + doorDisplacement;
                    fn_802C59B0(door, &doorDisplacement.x);
                }
                doorHandleCursor += 4;
            }

            house->pushTimer = 0;
            house->pushed = 0;
            house->vel.z = lbl_80540674;
            house->vel.y = lbl_80540674;
            house->vel.x = lbl_80540674;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
            if (*(s32*)(self + 0x2cc) == 1) {
                roomFlag = (*(u32*)(self + 0x90) >> 17) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 0, 0xff);
                }
            } else {
                roomFlag = (*(u32*)(self + 0x90) >> 12) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 0, 0xff);
                }
            }
            *(s32*)(self + 0x2cc) = 0;
            house->pushJustEnded = 1;
        } else {
            if (*(s32*)(self + 0x2cc) == 1) {
                roomFlag = (*(u32*)(self + 0x90) >> 17) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 1, 0xff);
                }
            } else {
                roomFlag = (*(u32*)(self + 0x90) >> 12) & 0x1f;
                if (roomFlag > 0) {
                    roomArrays = GetAreaManager();
                    setRoomSwitch(roomArrays, roomFlag, 1, 0xff);
                }
            }
        }
    }
}
#pragma opt_common_subs on
// Slide the house along positive Y, sample its leading edge, and move its doors when the push ends.
extern "C" void fn_80299374(char* self) {
    HousObj* house = (HousObj*)self;
    char* door;
    s32 destinationRoom;
    s32 offsetIndex;
    s32 doorIndex;
    char* doorHandleCursor;
    s32 tileIndexOrFlag;
    f32 remainingPushSquared;
    JGeometry::TVec3f tilePosition;
    JGeometry::TVec3f doorDisplacement;
    JGeometry::TVec3f sampleOffset;
    JGeometry::TVec3f samplePosition;

    if (house->push.y > lbl_80540674) {
        house->pushTimer += 1;
        destinationRoom = (*(u32*)(self + 0x90) >> 7) & 0x1f;
        destinationRoom = (destinationRoom == 0) ? 0 : destinationRoom + 7;
        AreaManager_ShakeRoom(GetAreaManager(), destinationRoom, lbl_80540688, lbl_80540674, 1);

        if (house->push.y > lbl_805406F0) {
            house->pos.y += lbl_805406F0;
            house->push.y -= lbl_805406F0;
        } else {
            house->pos.y += house->push.y;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
        }

        tilePosition = house->pos;
        tilePosition.x += house->box.i.x;
        tilePosition.x += lbl_80540678;
        tilePosition.y += house->box.f.y;
        tilePosition.y -= lbl_8054068C;
        tilePosition.z = lbl_80540674;
        for (tileIndexOrFlag = 0; tileIndexOrFlag < HOUSE_TILE_GRID_SIZE; tileIndexOrFlag++) {
            fn_802A20F0(lbl_8053AC98, &tilePosition, -1, house->room, 0, 1);
            fn_802A1050(lbl_8053AC98, &tilePosition);
            tilePosition.x += lbl_8054067C;
        }

        samplePosition = house->pos;
        offsetIndex = 2;
        if (((HOUSLinks*)self)->flameCount > 0 && *(s32*)(self + 0x2cc) == -1) {
            offsetIndex ^= 1;
        }
        f32* entry = lbl_8046C238 + offsetIndex * 3;
        sampleOffset.x = entry[0];
        sampleOffset.y = entry[1];
        sampleOffset.z = entry[2];
        samplePosition += sampleOffset;
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &samplePosition);

        remainingPushSquared = house->push.squared();
        if (remainingPushSquared <= lbl_805406A8 * FLT_EPSILON) {
            doorDisplacement.x = lbl_80540674;
            doorDisplacement.y = lbl_8054067C;
            doorDisplacement.z = lbl_80540674;
            doorHandleCursor = self;
            for (doorIndex = 0; doorIndex < ((HOUSLinks*)self)->doorCount; doorIndex++) {
                door = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(doorHandleCursor + 0x28c));
                if (door != 0) {
                    *(JGeometry::TVec3f*)(door + 0xc) = *(JGeometry::TVec3f*)(door + 0xc) + doorDisplacement;
                    fn_802C59B0(door, &doorDisplacement.x);
                }
                doorHandleCursor += 4;
            }

            house->pushTimer = 0;
            house->pushed = 0;
            house->vel.z = lbl_80540674;
            house->vel.y = lbl_80540674;
            house->vel.x = lbl_80540674;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
            if (*(s32*)(self + 0x2cc) == 1) {
                tileIndexOrFlag = (*(u32*)(self + 0x90) >> 22) & 0x1f;
                if (tileIndexOrFlag > 0) {
                    setRoomSwitch(GetAreaManager(), tileIndexOrFlag, 0, 0xff);
                }
            } else {
                tileIndexOrFlag = *(u32*)(self + 0x90) >> 27;
                if (tileIndexOrFlag > 0) {
                    setRoomSwitch(GetAreaManager(), tileIndexOrFlag, 0, 0xff);
                }
            }
            *(s32*)(self + 0x2cc) = 0;
            house->pushJustEnded = 1;
        } else {
            if (*(s32*)(self + 0x2cc) == 1) {
                tileIndexOrFlag = (*(u32*)(self + 0x90) >> 22) & 0x1f;
                if (tileIndexOrFlag > 0) {
                    setRoomSwitch(GetAreaManager(), tileIndexOrFlag, 1, 0xff);
                }
            } else {
                tileIndexOrFlag = *(u32*)(self + 0x90) >> 27;
                if (tileIndexOrFlag > 0) {
                    setRoomSwitch(GetAreaManager(), tileIndexOrFlag, 1, 0xff);
                }
            }
        }
    }
}
#pragma opt_common_subs on
// Advances a downward house push, refreshes the tiles along its edge, and resets the push when it ends.
extern "C" void fn_80299720(char* self) {
    HousObj* house = (HousObj*)self;
    char* flame;
    s32 destinationRoom;
    s32 offsetIndex;
    s32 flameIndex;
    char* flameHandleBase;
    s32 switchId;
    f32 remainingPushSq;
    JGeometry::TVec3f tilePos;
    JGeometry::TVec3f flameShift;
    JGeometry::TVec3f probeOffset;
    JGeometry::TVec3f probePos;

    if (house->push.y < lbl_80540674) {
        house->pushTimer += 1;
        destinationRoom = (*(u32*)(self + 0x90) >> HOUSE_DESTINATION_SHIFT) & HOUSE_DESTINATION_MASK;
        destinationRoom = (destinationRoom == 0) ? 0 : destinationRoom + HOUSE_DESTINATION_ROOM_BIAS;
        AreaManager_ShakeRoom(GetAreaManager(), destinationRoom, lbl_80540688, lbl_80540674, 1);

        if (house->push.y < lbl_805406F4) {
            house->pos.y -= lbl_805406F0;
            house->push.y += lbl_805406F0;
        } else {
            house->pos.y += house->push.y;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
        }

        tilePos = house->pos;
        tilePos.x += *(f32*)(self + 0x60);
        tilePos.x += lbl_80540678;
        tilePos.y += *(f32*)(self + 0x64);
        tilePos.y += lbl_8054068C;
        tilePos.z = lbl_80540674;
        for (switchId = 0; switchId < HOUSE_TILE_GRID_SIZE; switchId++) {
            fn_802A20F0(lbl_8053AC98, &tilePos, -1, house->room, 0, 1);
            fn_802A1050(lbl_8053AC98, &tilePos);
            tilePos.x += lbl_8054067C;
        }

        probePos = house->pos;
        offsetIndex = 3;
        if (*(s32*)(self + 0x2a4) > 0 && *(s32*)(self + 0x2cc) == -1) {
            offsetIndex ^= 1;
        }
        f32* offset = lbl_8046C238 + offsetIndex * 3;
        probeOffset.x = offset[0];
        probeOffset.y = offset[1];
        probeOffset.z = offset[2];
        probePos += probeOffset;
        Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &probePos);

        remainingPushSq = house->push.squared();
        if (remainingPushSq <= lbl_805406A8 * FLT_EPSILON) {
            flameShift.x = lbl_80540674;
            flameShift.y = lbl_805406E4;
            flameShift.z = lbl_80540674;
            flameHandleBase = self;
            for (flameIndex = 0; flameIndex < *(s32*)(self + 0x2a8); flameIndex++) {
                flame = (char*)ActorPool_GetByHandle(GetActorPool(), *(s32*)(flameHandleBase + 0x28c));
                if (flame != 0) {
                    *(JGeometry::TVec3f*)(flame + 0xc) = *(JGeometry::TVec3f*)(flame + 0xc) + flameShift;
                    fn_802C59B0(flame, &flameShift.x);
                }
                flameHandleBase += 4;
            }

            house->pushTimer = 0;
            house->pushed = 0;
            house->vel.z = lbl_80540674;
            house->vel.y = lbl_80540674;
            house->vel.x = lbl_80540674;
            house->push.z = lbl_80540674;
            house->push.y = lbl_80540674;
            house->push.x = lbl_80540674;
            if (*(s32*)(self + 0x2cc) == 1) {
                switchId = *(u32*)(self + 0x90) >> 27;
                if (switchId > 0) {
                    setRoomSwitch(GetAreaManager(), switchId, 0, 0xff);
                }
            } else {
                switchId = (*(u32*)(self + 0x90) >> 22) & 0x1f;
                if (switchId > 0) {
                    setRoomSwitch(GetAreaManager(), switchId, 0, 0xff);
                }
            }
            *(s32*)(self + 0x2cc) = 0;
            house->pushJustEnded = 1;
        } else {
            if (*(s32*)(self + 0x2cc) == 1) {
                switchId = *(u32*)(self + 0x90) >> 27;
                if (switchId > 0) {
                    setRoomSwitch(GetAreaManager(), switchId, 1, 0xff);
                }
            } else {
                switchId = (*(u32*)(self + 0x90) >> 22) & 0x1f;
                if (switchId > 0) {
                    setRoomSwitch(GetAreaManager(), switchId, 1, 0xff);
                }
            }
        }
    }
}
#pragma opt_common_subs reset
extern "C" u8 Hous_CanPush(void* p, u8 mode);
extern "C" s32 CountPlayersStandingOn(void* h);
extern "C" s32 fn_80238BC4(void* h);
extern "C" s32 fn_80239470(void* box, s32 room, void* h);
extern "C" s32 fn_80238A68(void* h);
extern "C" s32 fn_8023885C(void* h);
extern "C" void fn_80238E08(void* h);
extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* a, s32 room, void* v, void* h, s32 c);
extern "C" u8 fn_802A1554(void* g, void* v);
extern "C" void fn_802A381C(void* g, void* v, s32 a, s32 b);
extern "C" void Actor_PlaySound(void* p, s32 a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" f32 lbl_805406A8;
static inline bool HouseInsideBounds(f32 x0, f32 y0, f32 x1, f32 y1, const JGeometry::TVec3f& pos) {
    bool inside = false;
    f32 x = pos.x;
    if (x >= x0) {
        f32 y = pos.y;
        if (y >= y0 && x < x1 && y < y1) inside = true;
    }
    return inside;
}

static inline s32 HouseBoxMode(char* self, JGeometry::TBox2f& box) {
    if (fn_80239470(&box, *(s32*)(self + 4), *(void**)(self + 0x198)) >= 0
        && fn_80238A68(*(void**)(self + 0x198)) >= 4) {
        s32 result = fn_8023885C(*(void**)(self + 0x198));
        if (result >= 0 && result < 4) {
            if (result == 0) result = 1;
            else if (result == 1) result = 0;
            else if (result == 2) result = 3;
            else if (result == 3) result = 2;
            *(s32*)(self + 0x2cc) = -1;
            return result;
        }
    }
    return -1;
}

// Push direction from the linked player's input (sets 0x2cc to 1).
static inline s32 PushDirFromLink(char* self) {
    if (CountPlayersStandingOn(*(void**)(self + 0x198)) >= 4) {
        s32 room = *(s32*)(self + 4);
        if (room == GetPlayerRoom(0)) {
            s32 dir = fn_80238BC4(*(void**)(self + 0x198));
            if (dir >= 0 && dir < 4) {
                *(s32*)(self + 0x2cc) = 1;
                return dir;
            }
        }
    }
    return -1;
}

// Push direction from a contact on the side box (sets 0x2cc to -1).
static inline s32 PushDirFromContact(char* self, JGeometry::TBox2f& box);
static inline s32 PushDirFromContact(char* self) {
    JGeometry::TBox2f box;
    return PushDirFromContact(self, box);
}
static inline s32 PushDirFromContact(char* self, JGeometry::TBox2f& box) {
    box.set(*(JGeometry::TBox2f*)(self + 0x80));
    box.addPos(*(JGeometry::TVec2f*)(self + 0xc));
    if (fn_80239470(&box, *(s32*)(self + 4), *(void**)(self + 0x198)) >= 0 && fn_80238A68(*(void**)(self + 0x198)) >= 4) {
        s32 dir = fn_8023885C(*(void**)(self + 0x198));
        if (dir >= 0 && dir < 4) {
            if (dir == 0) {
                dir = 1;
            } else if (dir == 1) {
                dir = 0;
            } else if (dir == 2) {
                dir = 3;
            } else if (dir == 3) {
                dir = 2;
            }
            *(s32*)(self + 0x2cc) = -1;
            return dir;
        }
    }
    return -1;
}

extern "C" const f32 lbl_80540670;
extern "C" const f32 lbl_80540674;
extern "C" const f32 lbl_8054067C;
#pragma opt_common_subs off
static inline bool HouseContains(const JGeometry::TBox2f& area, JGeometry::TVec3f& pos) {
    bool inside = false;
    if (pos.x >= area.i.x && pos.y >= area.i.y && pos.x < area.f.x && pos.y < area.f.y) inside = true;
    return inside;
}
#pragma opt_common_subs on


static inline s32 HouseContactMode(char* self, s32& room) {
    if (CountPlayersStandingOn(*(void**)(self + 0x198)) >= 4) {
        room = *(s32*)(self + 4);
        s32 current = GetPlayerRoom(0);
        if (current != room) goto invalid;
        s32 result = fn_80238BC4(*(void**)(self + 0x198));
        if (result < 0 || result >= 4) goto invalid;
        *(s32*)(self + 0x2cc) = 1;
        return result;
    }
invalid:
    return -1;
}
static inline u8 HouseHitsRect(char* self, void* pos, s32& room, void*& handle) {
    handle = *(void**)(self + 0x198);
    room = *(s32*)(self + 4);
    char* base = (char*)fn_8020D58C();
    return fn_8020D6AC(base + 4 + *(u8*)(base + 1) * 0x784, room, pos, handle, 0);
}

// Checks clearance to the right, then starts a house push and places its map tiles if needed.
extern "C" void fn_80299AD0(char* house) {
    s32 roomOrTileRow;
    void* contactOrTile;
    s32 pushDirection;
    u8 pathClear;
    s32 column;
    JGeometry::TBox2f scrollBounds;
    JGeometry::TVec3f probePosition;
    JGeometry::TBox2f contactBox;
    JGeometry::TVec3f tilePosition;
    JGeometry::TVec3f firstTilePosition;

    if (!(JMathInlineVEC::PSVECSquareMag((JGeometry::TVec3f*)(house + 0x250)) <= 32.0f * FLT_EPSILON)) {
        return;
    }
    if (*(u8*)(house + 0x2c0) == 1) {
        *(u8*)(house + 0x2c0) = 0;
        return;
    }
    if (*(u8*)(house + 0x2b4) == 0) {
        return;
    }
    pushDirection = HOUS_PUSH_NONE;
    if (*(u8*)(house + 0x2b9) == 0) {
        pushDirection = HouseContactMode(house, roomOrTileRow);
        if (pushDirection == HOUS_PUSH_NONE) {
            pushDirection = PushDirFromContact(house, contactBox);
        }
    }
    if (pushDirection != HOUS_PUSH_RIGHT) {
        return;
    }
    roomOrTileRow = *(s32*)(house + 4);
    char* manager = (char*)GetAreaManager();
    scrollBounds = *(JGeometry::TBox2f*)(roomOrTileRow < 8 ? manager + 0xcc : manager + 0xdc);
    pathClear = 1;
    probePosition = *(JGeometry::TVec3f*)(house + 0xc);
    scrollBounds.i.x -= lbl_80540670;
    scrollBounds.i.y -= lbl_80540670;
    scrollBounds.f.x += lbl_80540670;
    scrollBounds.f.y += lbl_80540670;
    probePosition.x += *(f32*)(house + 0x68);
    probePosition.x += 8.0f;
    probePosition.y += *(f32*)(house + 0x64);
    probePosition.y += 8.0f;
    probePosition.z = 0.0f;
    for (column = 0; column < 6; column++) {
        if (!fn_802A1554(lbl_8053AC98, &probePosition) || HouseHitsRect(house, &probePosition, roomOrTileRow, contactOrTile) == 1) {
            pathClear = 0;
            break;
        }
        if (!HouseInsideBounds(scrollBounds.i.x, scrollBounds.i.y, scrollBounds.f.x, scrollBounds.f.y, probePosition)) {
            pathClear = 0;
            break;
        }
        probePosition.y += 16.0f;
    }
    if (!Hous_CanPush(house, HOUS_PUSH_RIGHT)) {
        pathClear = 0;
    }
    if (pathClear != 1) {
        return;
    }
    if (pushDirection == HOUS_PUSH_RIGHT) {
        fn_80238E08(*(void**)(house + 0x198));
        *(f32*)(house + 0x3c) = 0.32f;
        *(u8*)(house + 0x2b8) = 1;
    }
    Actor_PlaySound(house, 0x30004, 0);
    *(f32*)(house + 0x250) = 16.0f;
    *(s32*)(house + 0x248) = column = 0;
    if (*(u8*)(house + 0x24c) == 0) {
        *(u8*)(house + 0x24c) = 1;
        firstTilePosition = *(JGeometry::TVec3f*)(house + 0xc);
        firstTilePosition.x += *(f32*)(house + 0x60);
        firstTilePosition.x += 8.0f;
        firstTilePosition.y += *(f32*)(house + 0x64);
        firstTilePosition.y += 8.0f;
        firstTilePosition.z = 0.0f;
        tilePosition = firstTilePosition;
        for (; column < 6; column++, house += 0xc) {
            tilePosition.y = firstTilePosition.y;
            for (roomOrTileRow = 0, contactOrTile = house; roomOrTileRow < 6; roomOrTileRow++, contactOrTile = (char*)contactOrTile + 2) {
                fn_802A381C(lbl_8053AC98, &tilePosition, 0, *(u16*)((char*)contactOrTile + 0x3b0));
                fn_802A381C(lbl_8053AC98, &tilePosition, 1, 0);
                tilePosition.y += 16.0f;
            }
            tilePosition.x += 16.0f;
        }
    }
}

/*
 * Starts pushing the house one tile to the left, if a player pushes or pulls it that way and the six tiles along
 * its left side are free and at least 32 units inside the screen's bounds. Puts the house's own tiles in the
 * room map, so that it's solid while it moves. Does nothing while a push is under way.
 */
extern "C" void fn_80299FB0(char* self) {
    s32 room;     // later the tile's row
    void* handle; // later the row's tile
    s32 pushDir;
    u8 canMove;
    s32 i;
    JGeometry::TBox2f area;
    JGeometry::TVec3f tilePos;
    JGeometry::TBox2f box;
    JGeometry::TVec3f grid;
    JGeometry::TVec3f gridBase;

    if (!(JMathInlineVEC::PSVECSquareMag(&((HousObj*)self)->push) <= 32.0f * FLT_EPSILON)) {
        return;
    }
    if (((HousObj*)self)->pushJustEnded == 1) {
        ((HousObj*)self)->pushJustEnded = 0;
        return;
    }
    if (((HousObj*)self)->areaClear == 0) {
        return;
    }
    pushDir = HOUS_PUSH_NONE;
    if (((HousObj*)self)->field_2B9 == 0) {
        pushDir = HouseContactMode(self, room);
        if (pushDir == HOUS_PUSH_NONE) {
            pushDir = PushDirFromContact(self, box);
        }
    }
    if (pushDir != HOUS_PUSH_LEFT) {
        return;
    }
    room = ((HousObj*)self)->room;
    char* manager = (char*)GetAreaManager();
    area = *(JGeometry::TBox2f*)(room < 8 ? manager + 0xcc : manager + 0xdc);
    canMove = 1;
    tilePos = ((HousObj*)self)->pos;
    area.i.x -= lbl_80540670; // -32
    area.i.y -= lbl_80540670;
    area.f.x += lbl_80540670;
    area.f.y += lbl_80540670;
    tilePos.x += ((HousObj*)self)->box.i.x;
    tilePos.x -= 8.0f;
    tilePos.y += ((HousObj*)self)->box.i.y;
    tilePos.y += 8.0f;
    tilePos.z = 0.0f;
    for (i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, &tilePos) || HouseHitsRect(self, &tilePos, room, handle) == 1) {
            canMove = 0;
            break;
        }
        if (!HouseInsideBounds(area.i.x, area.i.y, area.f.x, area.f.y, tilePos)) {
            canMove = 0;
            break;
        }
        tilePos.y += 16.0f;
    }
    if (!Hous_CanPush(self, HOUS_PUSH_LEFT)) {
        canMove = 0;
    }
    if (canMove != 1) {
        return;
    }
    if (pushDir == HOUS_PUSH_LEFT) {
        fn_80238E08(((HousObj*)self)->handle);
        ((HousObj*)self)->vel.x = -0.32f;
        ((HousObj*)self)->pushed = 1;
    }
    Actor_PlaySound(self, 0x30004, 0);
    ((HousObj*)self)->push.x = -16.0f;
    ((HousObj*)self)->pushTimer = i = 0;
    if (((HousObj*)self)->tilesPlaced == 0) {
        ((HousObj*)self)->tilesPlaced = 1;
        gridBase = ((HousObj*)self)->pos;
        gridBase.x += ((HousObj*)self)->box.i.x;
        gridBase.x += 8.0f;
        gridBase.y += ((HousObj*)self)->box.i.y;
        gridBase.y += 8.0f;
        gridBase.z = 0.0f;
        grid = gridBase;
        // self and handle move along so that tiles[0][0] is the current tile.
        for (; i < 6; i++, self += sizeof(((HousObj*)self)->tiles[0])) {
            grid.y = gridBase.y;
            for (room = 0, handle = self; room < 6; room++, handle = (char*)handle + sizeof(u16)) {
                fn_802A381C(lbl_8053AC98, &grid, 0, ((HousObj*)handle)->tiles[0][0]);
                fn_802A381C(lbl_8053AC98, &grid, 1, 0);
                grid.y += 16.0f;
            }
            grid.x += 16.0f;
        }
    }
}

#pragma opt_lifetimes off
/*
 * Starts pushing the house one tile down, if a player pushes or pulls it that way and the six tiles along its
 * bottom side are free and at least 32 units inside the screen's bounds. Puts the house's own tiles in the room
 * map, so that it's solid while it moves. Does nothing while a push is under way. (fn_80299FB0 is the same to
 * the left.)
 */
extern "C" void fn_8029A494(char* self) {
    s32 room;     // later the tile's row
    void* handle; // later the row's tile
    s32 pushDir;
    u8 canMove;
    s32 i;
    JGeometry::TBox2f area;
    JGeometry::TVec3f tilePos;
    JGeometry::TBox2f box;
    JGeometry::TVec3f grid;
    JGeometry::TVec3f gridBase;

    if (!(JMathInlineVEC::PSVECSquareMag(&((HousObj*)self)->push) <= 32.0f * FLT_EPSILON)) {
        return;
    }
    if (((HousObj*)self)->pushJustEnded == 1) {
        ((HousObj*)self)->pushJustEnded = 0;
        return;
    }
    if (((HousObj*)self)->areaClear == 0) {
        return;
    }
    pushDir = HOUS_PUSH_NONE;
    if (((HousObj*)self)->field_2B9 == 0) {
        pushDir = HouseContactMode(self, room);
        if (pushDir == HOUS_PUSH_NONE) {
            pushDir = PushDirFromContact(self, box);
        }
    }
    if (pushDir != HOUS_PUSH_DOWN) {
        return;
    }
    room = ((HousObj*)self)->room;
    char* manager = (char*)GetAreaManager();
    area = *(JGeometry::TBox2f*)(room < 8 ? manager + 0xcc : manager + 0xdc);
    canMove = 1;
    tilePos = ((HousObj*)self)->pos;
    area.i.x -= lbl_80540670; // -32
    area.i.y -= lbl_80540670;
    area.f.x += lbl_80540670;
    area.f.y += lbl_80540670;
    tilePos.x += ((HousObj*)self)->box.i.x;
    tilePos.x += 8.0f;
    tilePos.y += ((HousObj*)self)->box.f.y;
    tilePos.y += 8.0f;
    tilePos.z = 0.0f;
    for (i = 0; i < 6; i++) {
        if (!fn_802A1554(lbl_8053AC98, &tilePos) || HouseHitsRect(self, &tilePos, room, handle) == 1) {
            canMove = 0;
            break;
        }
        if (!HouseInsideBounds(area.i.x, area.i.y, area.f.x, area.f.y, tilePos)) {
            canMove = 0;
            break;
        }
        tilePos.x += 16.0f;
    }
    if (!Hous_CanPush(self, HOUS_PUSH_DOWN)) {
        canMove = 0;
    }
    if (canMove != 1) {
        return;
    }
    if (pushDir == HOUS_PUSH_DOWN) {
        fn_80238E08(((HousObj*)self)->handle);
        ((HousObj*)self)->vel.y = 0.32f;
        ((HousObj*)self)->pushed = 1;
    }
    Actor_PlaySound(self, 0x30004, 0);
    ((HousObj*)self)->push.y = 16.0f;
    ((HousObj*)self)->pushTimer = i = 0;
    if (((HousObj*)self)->tilesPlaced == 0) {
        ((HousObj*)self)->tilesPlaced = 1;
        gridBase = ((HousObj*)self)->pos;
        gridBase.x += ((HousObj*)self)->box.i.x;
        gridBase.x += 8.0f;
        gridBase.y += ((HousObj*)self)->box.i.y;
        gridBase.y += 8.0f;
        gridBase.z = 0.0f;
        grid = gridBase;
        // self and handle move along so that tiles[0][0] is the current tile.
        for (; i < 6; i++, self += sizeof(((HousObj*)self)->tiles[0])) {
            grid.y = gridBase.y;
            for (room = 0, handle = self; room < 6; room++, handle = (char*)handle + sizeof(u16)) {
                fn_802A381C(lbl_8053AC98, &grid, 0, ((HousObj*)handle)->tiles[0][0]);
                fn_802A381C(lbl_8053AC98, &grid, 1, 0);
                grid.y += 16.0f;
            }
            grid.x += 16.0f;
        }
    }
}
#pragma opt_lifetimes reset
static inline int HouseFallMode(char* self) {
    if (CountPlayersStandingOn(*(void**)(self + 0x198)) >= 4) {
        int room = *(s32*)(self + 4);
        if (room == GetPlayerRoom(0)) {
            s32 r = fn_80238BC4(*(void**)(self + 0x198));
            if (r >= 0 && r < 4) {
                *(s32*)(self + 0x2cc) = 1;
                return r;
            }
        }
    }
    return -1;
}
static inline s32 HouseBoxMode(char* self, JGeometry::TBox2f* box) {
    box->set(*(JGeometry::TBox2f*)(self + 0x80));
    box->addPos(*(JGeometry::TVec2f*)(self + 0xc));
    if (fn_80239470(box, *(s32*)(self + 4), *(void**)(self + 0x198)) >= 0 &&
        fn_80238A68(*(void**)(self + 0x198)) >= 4) {
        s32 r = fn_8023885C(*(void**)(self + 0x198));
        if (r >= 0 && r < 4) {
            if (r == 0) r = 1;
            else if (r == 1) r = 0;
            else if (r == 2) r = 3;
            else if (r == 3) r = 2;
            *(s32*)(self + 0x2cc) = -1;
            return r;
        }
    }
    return -1;
}
#pragma opt_lifetimes off
extern "C" void fn_8029A974(char* house) {
    // Check the lower edge for a southward push, then restore the tiles under the moving house.
    s32 roomOrTileRow;
    void* contactOrTile;
    s32 pushDirection;
    u8 canMove;
    s32 tileColumn;
    JGeometry::TBox2f scrollBounds;
    JGeometry::TVec3f probePosition;
    JGeometry::TBox2f contactBox;
    JGeometry::TVec3f tilePosition;
    JGeometry::TVec3f firstTilePosition;

    if (!(JMathInlineVEC::PSVECSquareMag((JGeometry::TVec3f*)(house + 0x250)) <= 32.0f * FLT_EPSILON)) {
        return;
    }
    if (*(u8*)(house + 0x2c0) == 1) {
        *(u8*)(house + 0x2c0) = 0;
        return;
    }
    if (*(u8*)(house + 0x2b4) == 0) {
        return;
    }
    pushDirection = -1;
    if (*(u8*)(house + 0x2b9) == 0) {
        pushDirection = HouseContactMode(house, roomOrTileRow);
        if (pushDirection == -1) {
            pushDirection = PushDirFromContact(house, contactBox);
        }
    }
    if (pushDirection != 3) {
        return;
    }
    roomOrTileRow = *(s32*)(house + 4);
    char* roomManager = (char*)GetAreaManager();
    scrollBounds = *(JGeometry::TBox2f*)(roomOrTileRow < 8 ? roomManager + 0xcc : roomManager + 0xdc);
    canMove = 1;
    probePosition = *(JGeometry::TVec3f*)(house + 0xc);
    scrollBounds.i.x -= lbl_80540670;
    scrollBounds.i.y -= lbl_80540670;
    scrollBounds.f.x += lbl_80540670;
    scrollBounds.f.y += lbl_80540670;
    probePosition.x += *(f32*)(house + 0x60);
    probePosition.x += 8.0f;
    probePosition.y += *(f32*)(house + 0x64);
    probePosition.y -= 8.0f;
    probePosition.z = 0.0f;
    for (tileColumn = 0; tileColumn < 6; tileColumn++) {
        if (!fn_802A1554(lbl_8053AC98, &probePosition) || HouseHitsRect(house, &probePosition, roomOrTileRow, contactOrTile) == 1) {
            canMove = 0;
            break;
        }
        if (!HouseInsideBounds(scrollBounds.i.x, scrollBounds.i.y, scrollBounds.f.x, scrollBounds.f.y, probePosition)) {
            canMove = 0;
            break;
        }
        probePosition.x += 16.0f;
    }
    if (!Hous_CanPush(house, 3)) {
        canMove = 0;
    }
    if (canMove != 1) {
        return;
    }
    if (pushDirection == 3) {
        fn_80238E08(*(void**)(house + 0x198));
        *(f32*)(house + 0x40) = -0.32f;
        *(u8*)(house + 0x2b8) = 1;
    }
    Actor_PlaySound(house, 0x30004, 0);
    *(f32*)(house + 0x254) = -16.0f;
    *(s32*)(house + 0x248) = tileColumn = 0;
    if (*(u8*)(house + 0x24c) == 0) {
        *(u8*)(house + 0x24c) = 1;
        firstTilePosition = *(JGeometry::TVec3f*)(house + 0xc);
        firstTilePosition.x += *(f32*)(house + 0x60);
        firstTilePosition.x += 8.0f;
        firstTilePosition.y += *(f32*)(house + 0x64);
        firstTilePosition.y += 8.0f;
        firstTilePosition.z = 0.0f;
        tilePosition = firstTilePosition;
        for (; tileColumn < 6; tileColumn++, house += 0xc) {
            tilePosition.y = firstTilePosition.y;
            for (roomOrTileRow = 0, contactOrTile = house; roomOrTileRow < 6; roomOrTileRow++, contactOrTile = (char*)contactOrTile + 2) {
                fn_802A381C(lbl_8053AC98, &tilePosition, 0, *(u16*)((char*)contactOrTile + 0x3b0));
                fn_802A381C(lbl_8053AC98, &tilePosition, 1, 0);
                tilePosition.y += 16.0f;
            }
            tilePosition.x += 16.0f;
        }
    }
}
#pragma opt_lifetimes reset
// Cache the house's tiles and collect links to its warps, flames, and doors.
extern "C" void fn_8029AE58(char* house) {
    JGeometry::TVec3f warpPosition;
    JGeometry::TVec3f tileCenter;
    JGeometry::TVec3f firstTileCenter;
    firstTileCenter = *(JGeometry::TVec3f*)(house + 0xc);
    firstTileCenter.x += *(f32*)(house + 0x60);
    firstTileCenter.x += 8.0f;
    firstTileCenter.y += *(f32*)(house + 0x64);
    firstTileCenter.y += 8.0f;
    firstTileCenter.z = 0.0f;
    tileCenter = firstTileCenter;
    s32 rowIndex;
    s32 columnIndex;
    char* tileEntry;
    char* columnBase = house;
    for (columnIndex = 0; columnIndex < HOUSE_TILE_GRID_SIZE; columnIndex++) {
        tileCenter.y = firstTileCenter.y;
        tileEntry = columnBase;
        for (rowIndex = 0; rowIndex < HOUSE_TILE_GRID_SIZE; rowIndex++, tileEntry += 2) {
            *(u16*)(tileEntry + 0x320) = getMapTileId(&tileCenter, 1);
            *(u16*)(tileEntry + 0x368) = getMapTileId(&tileCenter, 0);
            if (*(u8*)(house + 0x2b5) == 0) {
                if (*(s32*)(house + 0x244) == 0 || *(s32*)(house + 0x244) == 2)
                    *(u16*)(tileEntry + 0x3b0) = 0x78;
                else
                    *(u16*)(tileEntry + 0x3b0) = 0x360;
            }
            tileCenter.y += 16.0f;
        }
        columnBase += HOUSE_TILE_GRID_SIZE * sizeof(u16);
        tileCenter.x += 16.0f;
    }
    *(u8*)(house + 0x2b5) = 1;
    s32 warpHandle = -1;
    s32 flameHandle = -1;
    s32 doorHandle = -1;
    f32 left, top, right, bottom;
    left = *(f32*)(house + 0x60);
    right = *(f32*)(house + 0x68);
    top = *(f32*)(house + 0x64);
    bottom = *(f32*)(house + 0x6c);
    left += *(f32*)(house + 0xc);
    right += *(f32*)(house + 0xc);
    top += *(f32*)(house + 0x10);
    bottom += *(f32*)(house + 0x10);
    for (;;) {
        warpHandle = ActorPool_FindNextOfType(GetActorPool(), 'WARP', warpHandle);
        if (warpHandle < 0) break;
        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), warpHandle);
        if (!other) continue;
        s32 room = *(s32*)((char*)GetAreaManager() + 0x14);
        if (room != *(s32*)(other + 0x244)) continue;
        s32 stage = *(s32*)((char*)GetAreaManager() + 0x18);
        if (stage != *(s32*)(other + 0x248)) continue;
        {
            s32 otherRoom = *(s32*)(other + 4);
            if (otherRoom == HouseDestination(house) && WarpDestinationIs(other, *(s32*)(house + 4))) {
                if (((HOUSLinks*)house)->outgoingCount < 4) {
                    ((HOUSLinks*)house)->outgoing[((HOUSLinks*)house)->outgoingCount] = warpHandle;
                    ((HOUSLinks*)house)->outgoingCount += 1;
                }
            } else if (WarpDestinationIs(other, HouseDestination(house)) && *(s32*)(house + 4) == otherRoom) {
                if (((HOUSLinks*)house)->incomingCount < 4) {
                    ((HOUSLinks*)house)->incoming[((HOUSLinks*)house)->incomingCount] = warpHandle;
                    ((HOUSLinks*)house)->incomingCount += 1;
                    warpPosition = *(JGeometry::TVec3f*)(other + 0xc);
                    switch (*(u32*)(other + 0x90) & 0x7f) {
                    case 0: case 3: warpPosition.y -= 2.0f; break;
                    case 1: case 2: warpPosition.y += 2.0f; break;
                    case 0x17: warpPosition.x += 2.0f; break;
                    }
                    *(JGeometry::TVec3f*)(other + 0xc) = warpPosition;
                }
            }
        }
    }
    for (s32 linkIndex = 0; linkIndex < ((HOUSLinks*)house)->outgoingCount; linkIndex++) {
        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), ((HOUSLinks*)house)->outgoing[linkIndex]);
        if (other) {
            *(f32*)(house + 0x2dc + linkIndex * 8) = *(f32*)(other + 0xc);
            *(f32*)(house + 0x2e0 + linkIndex * 8) = *(f32*)(other + 0x10);
        }
    }
    for (;;) {
        flameHandle = ActorPool_FindNextOfType(GetActorPool(), 'FLME', flameHandle);
        if (flameHandle < 0) break;
        if (ActorPool_GetByHandle(GetActorPool(), flameHandle)) {
            if (((HOUSLinks*)house)->flameCount >= 4) break;
            ((HOUSLinks*)house)->flames[((HOUSLinks*)house)->flameCount] = flameHandle;
            ((HOUSLinks*)house)->flameCount += 1;
        }
    }
    for (;;) {
        doorHandle = ActorPool_FindNextOfType(GetActorPool(), 'DOOR', doorHandle);
        if (doorHandle < 0) break;
        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), doorHandle);
        if (other) {
            bool inside = false;
            f32 y;
            f32 x = *(f32*)(other + 0xc);
            if (x >= left) {
                y = *(f32*)(other + 0x10);
                if (y >= top && x < right && y < bottom) inside = true;
            }
            if (inside) {
                if (((HOUSLinks*)house)->doorCount >= 4) break;
                ((HOUSLinks*)house)->doors[((HOUSLinks*)house)->doorCount] = doorHandle;
                ((HOUSLinks*)house)->doorCount += 1;
            }
        }
    }
}

extern "C" void fn_8029B2EC(void* p) {
    *(f32*)((char*)p + 0x60) = -48.0f;
    *(f32*)((char*)p + 0x64) = -48.0f;
    *(f32*)((char*)p + 0x68) = 48.0f;
    *(f32*)((char*)p + 0x6c) = 48.0f;
    *(f32*)((char*)p + 0x80) = -48.0f;
    *(f32*)((char*)p + 0x84) = -48.0f;
    *(f32*)((char*)p + 0x88) = 48.0f;
    *(f32*)((char*)p + 0x8c) = 48.0f;
#if defined(VERSION_G4SP01)
    *(s32*)((char*)p + 0xb8) = 2;
#else
    *(s32*)((char*)p + 0xb8) = 1;
#endif
    *(s32*)((char*)p + 0xbc) = 3;
    *(s32*)((char*)p + 0x1a4) = 4;
    *(s32*)((char*)p + 0x108) = 10000;
    *(f32*)((char*)p + 0x250) = 0.0f;
    *(f32*)((char*)p + 0x254) = 0.0f;
    *(f32*)((char*)p + 0x258) = 0.0f;
    *(s32*)((char*)p + 0x2ac) = 0;
    *(u8*)((char*)p + 0x24c) = 0;
    *(s32*)((char*)p + 0x248) = 0;
    *(f32*)((char*)p + 0x54) = 1.0f;
    *(f32*)((char*)p + 0x58) = 1.0f;
    *(f32*)((char*)p + 0x5c) = 1.0f;
    *(s32*)((char*)p + 0x230) = 0;
    *(s32*)((char*)p + 0x244) = *(u32*)((char*)p + 0x90) & 3;
    *(u8*)((char*)p + 0x2b9) = (*(u32*)((char*)p + 0x90) >> 2) & 1;
    *(u8*)((char*)p + 0x2b5) = 0;
    *(u8*)((char*)p + 0x2b8) = 0;
    *(s32*)((char*)p + 0x2b0) = (*(u32*)((char*)p + 0x90) >> 3) & 3;
    *(u8*)((char*)p + 0x2b4) = 1;
    *(u8*)((char*)p + 0x2b6) = 1;
    *(u8*)((char*)p + 0x2b7) = 1;
    if (*(s32*)((char*)p + 0x244) == 0) {
        *(u8*)((char*)p + 0x2b6) = 0;
    } else if (*(s32*)((char*)p + 0x244) == 1) {
        *(u8*)((char*)p + 0x2b6) = 0;
        *(u8*)((char*)p + 0x2b7) = 0;
    }
    *(s32*)((char*)p + 0x25c) = -1;
    *(s32*)((char*)p + 0x26c) = -1;
    *(s32*)((char*)p + 0x260) = -1;
    *(s32*)((char*)p + 0x270) = -1;
    *(s32*)((char*)p + 0x264) = -1;
    *(s32*)((char*)p + 0x274) = -1;
    *(s32*)((char*)p + 0x268) = -1;
    *(s32*)((char*)p + 0x278) = -1;
    *(s32*)((char*)p + 0x27c) = -1;
    *(s32*)((char*)p + 0x280) = -1;
    *(s32*)((char*)p + 0x284) = -1;
    *(s32*)((char*)p + 0x288) = -1;
    *(s32*)((char*)p + 0x28c) = -1;
    *(s32*)((char*)p + 0x290) = -1;
    *(s32*)((char*)p + 0x294) = -1;
    *(s32*)((char*)p + 0x298) = -1;
    *(s32*)((char*)p + 0x29c) = 0;
    *(s32*)((char*)p + 0x2a0) = 0;
    *(s32*)((char*)p + 0x2a4) = 0;
    *(s32*)((char*)p + 0x2a8) = 0;
    *(s32*)((char*)p + 0x2cc) = 0;
    *(u8*)((char*)p + 0x2c0) = 0;
    *(u8*)((char*)p + 0x2ba) = 0;
    *(u8*)((char*)p + 0x2bb) = 0;
    *(u8*)((char*)p + 0x2bc) = 0;
    *(u8*)((char*)p + 0x2bd) = 0;
    *(u8*)((char*)p + 0x2be) = 0;
    *(u8*)((char*)p + 0x2bf) = 0;
    *(s32*)((char*)p + 0x2c4) = 0;
    *(s32*)((char*)p + 0x234) = 0;
    *(s32*)((char*)p + 0x2fc) = 0;
    *(s32*)((char*)p + 0x300) = 0;
    *(s32*)((char*)p + 0x304) = 0;
    *(s32*)((char*)p + 0x308) = 0;
    *(s32*)((char*)p + 0x310) = 0;
    *(s32*)((char*)p + 0x314) = 0;
    *(s32*)((char*)p + 0x318) = 0;
    *(s32*)((char*)p + 0x31c) = 0;
    *(s32*)((char*)p + 0x30c) = 0;
    *(f32*)((char*)p + 0x238) = *(f32*)((char*)p + 0xc);
    *(f32*)((char*)p + 0x23c) = *(f32*)((char*)p + 0x10);
    *(f32*)((char*)p + 0x240) = *(f32*)((char*)p + 0x14);
}

extern "C" void* fn_8029B484(void* p, s16 flag) {
    char* col;
    char* row;
    s32* q;
    s32 i;
    s32 j;
    int k;

    if (p != 0) {
        row = (char*)p;
        *(char**)p = __vt__4HOUS;
        for (i = 0; i < 2; i++) {
            for (j = 0, col = row; j < 2; j++) {
                ReleaseEmitter(*(s32*)(col + 0x2fc));
                col += 4;
            }
            row += 8;
        }
        for (k = 0, q = (s32*)p; k < 4; k++) {
            ReleaseEmitter(q[0x310 / 4]);
            q++;
        }
        __dt__5ActorFv(p, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

#pragma merge_bss off
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "string.h"
#pragma merge_bss reset
