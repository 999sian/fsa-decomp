// TU 0x802684a4-0x8026fc20.
// SetField_0x98 from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
static inline JGeometry::TVec2<f32>& playerSubXY(JGeometry::TVec2<f32>& v, const JGeometry::TVec2<f32>& b) {
    v.x -= b.x;
    v.y -= b.y;
    return v;
}
static inline JGeometry::TVec2<f32> playerDifferenceXY(f32 x, f32 y, const JGeometry::TVec2<f32>& b) {
    JGeometry::TVec2<f32> v(x, y);
    return playerSubXY(v, b);
}

extern "C" void __dl__FPv(void*);
extern "C" s32 Player_GetFormation(void*);
extern "C" bool Player_IsLinked(void*);
extern "C" u8 Player_RequestState(void*, s32);
extern const f32 lbl_80540228;
extern f32 lbl_80540254;
extern "C" u8* gGameContext;
extern "C" s32 Player_GetPushedActorHandle();
extern "C" u16 getMapCellType(JGeometry::TVec3<f32>*, s32);
extern "C" void* GetActorPool();
extern "C" void* Actor_CreateByID(void*, u32, s32, JGeometry::TVec3<f32>*, s32, s32, s32);
extern "C" void* ActorPool_GetByHandle(void*, void*);
extern JGeometry::TVec3<f32> lbl_8046B998[];
extern void* lbl_804A71A8[];
extern const JGeometry::TVec3<f32> lbl_8046BAE8[];
extern "C" u8 fn_80240B84(void*);
extern "C" u8 Player_HasCarryAttachment(void*);
extern "C" u8 fn_8025F590(void*);
extern "C" s32 GetPlayerRoom(s32);
extern "C" s32 fn_8026FC20(void*);
extern "C" u8 fn_802DCD0C(void*);
extern "C" void fn_80269574(u8*);
extern "C" void fn_8026B81C(u8*, u16);
extern "C" void fn_8026C350(u8*, u16);
extern "C" void PlayerMapCollision_UpdateWallPush(u8*);
extern "C" u8* GetAreaManager();
extern "C" u16 Map_GetTerrainAtPosition(struct Vec2f*, s32);
extern "C" u16 getMapTileId(struct Vec2f*, s32);
extern "C" u8 Player_GetField_0xce8(void*);
extern "C" u8 fn_8025F418(void*);
extern "C" u8 fn_8022D75C(s32);
extern "C" u8 Player_GetField_0x454(void*);
extern "C" u8 fn_80241E28(void*, s32, void*);
extern "C" u8 fn_80240D64(void*);
extern "C" void fn_80268BC4(u8*);
extern f32 lbl_80540234;
extern f32 lbl_80540238;
extern f32 lbl_8054023C;
extern f32 lbl_80540240;
extern f32 lbl_80540244;
extern f32 lbl_80540248;
extern const f32 lbl_8054022C;
extern f32 lbl_8054024C;
extern f32 lbl_80540250;

struct Vec2f {
    void set(const Vec2f& o) {
        f32 ox = o.x;
        f32 oy = o.y;
        x = ox;
        y = oy;
    }
    f32 x, y;
};

struct HitRect {
    f32 x0, y0, x1, y1;
};

struct HitRectTable {
    u8 pad0[0x3b4];
    s32 room;
    u8 pad3b8[0x5fc - 0x3b8];
    HitRect rects[80];
    u8 padAFC[0xdb0 - 0xafc];
    s32 ids[80];
    s32 hits[80];
    s32 types[80];
};


inline bool rectContains(const HitRect& r, const Vec2f* p) {
    f32 x;
    f32 y;
    bool in = false;
    if ((x = p->x) >= r.x0 && (y = p->y) >= r.y0 && x < r.x1 && y < r.y1) {
        in = true;
    }
    return in;
}

extern "C" u8 Player_RecordRoomRectHit(HitRectTable* t, const Vec2f* p, s32 type) {
    for (u32 i = 0; i < 80; i++) {
        if (t->ids[i] >= 0 && type == t->types[i] && rectContains(t->rects[i], p)) {
            t->hits[i] = t->ids[i];
            return 1;
        }
    }
    return 0;
}

inline s32 tableRoom(const HitRectTable* t) { return t->room; }

// Corrects the player's position against terrain, then applies directional floor drift while grounded.
extern "C" void fn_802685D4(u8* player) {
    u16 floorTile;
    player[0x3c1] = 0;
    player[0x3c2] = 0;
    if (Player_GetField_0xce8(player)) {
        goto applyFloorDrift;
    }
    if (fn_8025F418(player) && player[0x1216] == 0 && *(s32*)(player + 0x1228) == 0 && fn_8022D75C(*(s32*)(player + 0xd70))) {
        goto applyFloorDrift;
    }
    if (Player_GetField_0x454(player)) {
        goto applyFloorDrift;
    }
    if (!fn_80241E28(player, *(s32*)(player + 0x3bc), player + 0x2c)) {
        goto applyFloorDrift;
    }
    {
        JGeometry::TVec2<f32> currentXPreviousY(*(f32*)(player + 8), *(f32*)(player + 0x30));
        if (Map_GetTerrainAtPosition((Vec2f*)&currentXPreviousY, *(s32*)(player + 0x3b4)) == 1) {
            JGeometry::TVec2<f32> previousXCurrentY(*(f32*)(player + 0x2c), *(f32*)(player + 0xc));
            if (Map_GetTerrainAtPosition((Vec2f*)&previousXCurrentY, *(s32*)(player + 0x3b4)) == 1) {
                JGeometry::TVec2<f32> offsetFromPrevious = playerDifferenceXY(*(f32*)(player + 8), *(f32*)(player + 0xc), *(JGeometry::TVec2<f32>*)(player + 0x2c));
                if (offsetFromPrevious.squared() >= 25.0f) {
                    offsetFromPrevious.normalize();
                    offsetFromPrevious.scale(lbl_80540234);
                }
                *(f32*)(player + 8) = *(f32*)(player + 0x2c) + offsetFromPrevious.x;
                *(f32*)(player + 0xc) = *(f32*)(player + 0x30) + offsetFromPrevious.y;
                goto applyFloorDrift;
            }
        }
        JGeometry::TVec2<f32> currentXY(*(f32*)(player + 8), *(f32*)(player + 0xc));
        if (Map_GetTerrainAtPosition((Vec2f*)&currentXY, *(s32*)(player + 0x3b4)) == 1) {
            JGeometry::TVec2<f32> offsetFromPrevious = playerDifferenceXY(*(f32*)(player + 8), *(f32*)(player + 0xc), *(JGeometry::TVec2<f32>*)(player + 0x2c));
            if (offsetFromPrevious.squared() >= 25.0f) {
                offsetFromPrevious.normalize();
                offsetFromPrevious.scale(lbl_80540234);
            }
            *(f32*)(player + 8) = *(f32*)(player + 0x2c) + offsetFromPrevious.x;
            *(f32*)(player + 0xc) = *(f32*)(player + 0x30) + offsetFromPrevious.y;
            goto applyFloorDrift;
        }
        JGeometry::TVec2<f32> offsetFromPrevious = playerDifferenceXY(*(f32*)(player + 8), *(f32*)(player + 0xc), *(JGeometry::TVec2<f32>*)(player + 0x2c));
        f32 distanceSquared = offsetFromPrevious.squared();
        if (distanceSquared >= lbl_80540238 && distanceSquared <= lbl_8054023C && !player[0xce8] && !fn_80240D64(player)) {
            offsetFromPrevious.normalize();
            offsetFromPrevious.scale(lbl_80540240);
            *(f32*)(player + 8) = *(f32*)(player + 0x2c) + offsetFromPrevious.x;
            *(f32*)(player + 0xc) = *(f32*)(player + 0x30) + offsetFromPrevious.y;
        }
    }
applyFloorDrift:
    fn_80268BC4((u8*)*(void**)(player + 0xbf0));
    *(f32*)(player + 0x2c) = *(f32*)(player + 8);
    *(f32*)(player + 0x30) = *(f32*)(player + 0xc);
    *(f32*)(player + 0x34) = *(f32*)(player + 0x10);
    *(s32*)(player + 0x3bc) = *(s32*)(player + 0x3b4);
    player[0x3c0] = 1;
    floorTile = getMapTileId((Vec2f*)(player + 8), *(s32*)(player + 0x3b4));
    if (*(f32*)(player + 0x10) > 0.0f) {
        *(f32*)(player + 0x420) = 0.0f;
        *(f32*)(player + 0x424) = 0.0f;
        *(f32*)(player + 0x428) = 0.0f;
    } else {
        if (floorTile == 0xa4) {
            *(f32*)(player + 0x424) = *(f32*)(player + 0x424) - lbl_80540244;
            if (*(f32*)(player + 0x424) < -0.5f) {
                *(f32*)(player + 0x424) = -0.5f;
            }
        } else if (floorTile == 0xa5) {
            *(f32*)(player + 0x424) = *(f32*)(player + 0x424) + lbl_80540244;
            if (*(f32*)(player + 0x424) > 0.5f) {
                *(f32*)(player + 0x424) = 0.5f;
            }
        } else if (*(f32*)(player + 0x424) > 0.025f) {
            *(f32*)(player + 0x424) -= 0.025f;
        } else if (*(f32*)(player + 0x424) < -0.025f) {
            *(f32*)(player + 0x424) += 0.025f;
        } else {
            *(f32*)(player + 0x424) = 0.0f;
        }
        if (floorTile == 0xa7) {
            *(f32*)(player + 0x420) = *(f32*)(player + 0x420) + lbl_80540244;
            if (*(f32*)(player + 0x420) > 0.5f) {
                *(f32*)(player + 0x420) = 0.5f;
            }
        } else if (floorTile == 0xa6) {
            *(f32*)(player + 0x420) = *(f32*)(player + 0x420) - lbl_80540244;
            if (*(f32*)(player + 0x420) < -0.5f) {
                *(f32*)(player + 0x420) = -0.5f;
            }
        } else if (*(f32*)(player + 0x420) > 0.025f) {
            *(f32*)(player + 0x420) -= 0.025f;
        } else if (*(f32*)(player + 0x420) < -0.025f) {
            *(f32*)(player + 0x420) += 0.025f;
        } else {
            *(f32*)(player + 0x420) = 0.0f;
        }
    }
    ((JGeometry::TVec3<f32>*)(player + 8))->add(*(JGeometry::TVec3<f32>*)(player + 0x420));
}
#pragma opt_dead_code reset
extern "C" void fn_80268B3C(u8* p) {
    if (Player_GetFormation(p) == 5 && Player_IsLinked(p)) {
        fn_802685D4(p);
    } else {
        f32 saved = *(f32*)(p + 0x10);
        *(f32*)(p + 0x10) = lbl_80540228;
        fn_802685D4(p);
        if (lbl_80540228 == *(f32*)(p + 0x10)) {
            *(f32*)(p + 0x10) = saved;
        }
    }
}

static inline void clearProbeFlags(u8* p) {
    p[0x9a] = 0;
    *(s32*)(p + 0x1c) = 0;
    for (s32 i = 0; i < 8; i++) {
        p[0x20+i] = 0; p[0x28+i] = 0; p[0x38+i] = 0;
        p[0x50+i] = 0; p[0x58+i] = 0; p[0x60+i] = 0;
        p[0x68+i] = 0; p[0x70+i] = 0; p[0x78+i] = 0;
        p[0x80+i] = 0; p[0x88+i] = 0;
    }
}
static inline HitRect* roomRect(s32 room) {
    u8* base = GetAreaManager();
    if (room < 8) return (HitRect*)(base + 0xcc);
    return (HitRect*)(base + 0xdc);
}
extern "C" void fn_80268BC4(u8* p) {
    JGeometry::TVec2<f32> v;
    s32 i;
    u32 j;
    for (i = 0; i < 8; i++) {
        p[0x40 + i] = p[0x48 + i];
        p[0x48 + i] = 0;
        p[0x30 + i] = 0;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 16; j++) {
            *(s32*)(*(u8**)(p + 4) + i * 0x40 + j * 4 + 0xef0) = -1;
        }
    }
    p[0xb5] = p[0xb4]; p[0xb4] = 0; p[0xb6] = 0; p[0xb7] = 0; p[0xb8] = 0; p[0xb9] = 0; p[0xba] = 0;
    *(s32*)(p + 0xac) = 0;
    f32 oldX = *(f32*)(*(u8**)(p + 4) + 8);
    f32 oldY = *(f32*)(*(u8**)(p + 4) + 0xc);
    if (fn_80240B84(*(void**)(p + 4))) {
        return;
    }
    if (Player_HasCarryAttachment(*(void**)(p + 4))) {
        return;
    }
    *(s32*)(p + 0xb0) = 0;
    do {
    clearProbeFlags(p);
    *(s32*)(p + 0xb0) = *(s32*)(p + 0xb0) + 1;
    for (int k = 0; k < 8; k++) {
        const f32* src = &lbl_8046BAE8[k].x;
        f32 x = *src++;
        f32 y = *src++;
        *(f32*)(p + 8) = x;
        f32 z = *src;
        *(f32*)(p + 0xc) = y;
        *(f32*)(p + 0x10) = z;
        *(s32*)(p + 0x1c) = k;
        ((JGeometry::TVec3<f32>*)(p + 8))->add(*(JGeometry::TVec3<f32>*)(*(u8**)(p + 4) + 8));
        u16 r27 = getMapCellType((JGeometry::TVec3<f32>*)(p + 8), *(s32*)(*(u8**)(p + 4) + 0x3b4));
        if (fn_8025F590(*(void**)(p + 4)) && *(s32*)(*(u8**)(p + 4) + 0x3b4) == 8 && GetPlayerRoom(*(s32*)(*(u8**)(p + 4) + 0xd70)) < 8) {
            JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)(p + 8);
            s32 room = *(s32*)(*(u8**)(p + 4) + 0x3b4);
            HitRect* o = roomRect(room);
            (*(f32*)(p + 8)) -= o->x0;
            room = *(s32*)(*(u8**)(p + 4) + 0x3b4);
            o = roomRect(room);
            (*(f32*)(p + 0xc)) -= o->y0;
            room = GetPlayerRoom(*(s32*)(*(u8**)(p + 4) + 0xd70));
            o = roomRect(room);
            (*(f32*)(p + 8)) += o->x0;
            room = GetPlayerRoom(*(s32*)(*(u8**)(p + 4) + 0xd70));
            o = roomRect(room);
            (*(f32*)(p + 0xc)) += o->y0;
            room = GetPlayerRoom(*(s32*)(*(u8**)(p + 4) + 0xd70));
            if ((u8)Player_RecordRoomRectHit((HitRectTable*)*(u8**)(p + 4), (Vec2f*)(p + 8), room)) {
                p[*(s32*)(p + 0x1c) + 0x28] = 1;
            } else {
                fn_8026B81C(p, getMapCellType((JGeometry::TVec3<f32>*)(p + 8), GetPlayerRoom(*(s32*)(*(u8**)(p + 4) + 0xd70))));
            }
            *(JGeometry::TVec3<f32>*)(p + 8) = saved;
        }
        HitRectTable* table = (HitRectTable*)*(u8**)(p + 4);
        if ((u8)Player_RecordRoomRectHit(table, (Vec2f*)(p + 8), tableRoom(table))) {
            p[*(s32*)(p + 0x1c) + 0x28] = 1;
        } else if (fn_8026FC20(*(void**)(p + 4)) <= 0 && !fn_802DCD0C(GetAreaManager())) {
            s32 room = *(s32*)(*(u8**)(p + 4) + 0x3b4);
            u8* base = GetAreaManager();
            HitRect* rect = room < 8 ? (HitRect*)(base + 0xcc) : (HitRect*)(base + 0xdc);
            if (!rectContains(*rect, (Vec2f*)(p + 8))) p[*(s32*)(p + 0x1c) + 0x38] = 1;
            else goto process;
        } else {
        process:
            fn_8026C350(p, r27);
        }
    }
    fn_80269574(p);
    if (*(s32*)(p + 0xb0) <= 1) {
        PlayerMapCollision_UpdateWallPush(p);
    }
    } while (p[0x9a] == 1 && *(s32*)(p + 0xb0) < 100);
    u8 hit = 0;
    if (p[0x98] || p[0x99]) hit = 1;
    if (!hit) {
        u8* pl = *(u8**)(p + 4);
        f32 reset = lbl_80540254;
        *(f32*)(pl + 0xc90) = reset;
        *(f32*)(pl + 0xc94) = reset;
        *(f32*)(pl + 0xc98) = reset;
    } else if (!gGameContext[0x96]) {
        p[0x99] = p[0x98];
        p[0x98] = 0;
    }
    v.set(*(f32*)(*(u8**)(p + 4) + 8), *(f32*)(*(u8**)(p + 4) + 0xc));
    v.x -= oldX;
    v.y -= oldY;
    ((Vec2f*)(p + 0x14))->set(*(Vec2f*)&v);
}

extern "C" {

void SetField_0x98(void* thisPtr) {
	*(u8*)((char*)thisPtr + 0x98) = 1;
}

}


extern const f32 lbl_8046BA88[][3];
extern Vec2f lbl_8046BA68[];
extern "C" s32 fn_80248778(void*);

extern "C" u8* GetAreaManager();

struct Obj8026942C {
    void* vtbl;
    u8* player;
};

extern "C" void fn_8026942C(Obj8026942C* o, s32 idx, JGeometry::TVec3<f32>* out) {
    out->x = lbl_8046BA88[idx][0];
    out->y = lbl_8046BA88[idx][1];
    out->z = lbl_8046BA88[idx][2];
    out->add(*(JGeometry::TVec3<f32>*)(o->player + 8));
}

extern "C" void fn_8026947C(Obj8026942C* o, JGeometry::TVec3<f32>* out) {
    *out = *(JGeometry::TVec3<f32>*)(o->player + 8);
    if (Player_GetFormation(o->player) == 2) {
        out->x += lbl_8046BA68[fn_80248778(o->player)].x;
        s32 room = *(s32*)(o->player + 0x3b4);
        if (*(u8*)((u32)GetAreaManager() + 0x131df + room)) {
            out->y -= lbl_8046BA68[fn_80248778(o->player)].y;
        } else {
            out->y += lbl_8046BA68[fn_80248778(o->player)].y;
        }
    }
}

extern "C" u8 Player_IsInState39(void*);
extern "C" s32 Player_GetEquippedItemLevel(void*);
extern "C" u8 Player_ShouldResolveLink(void*);
extern "C" void* GetLinkedOrOwnPlayerIndex(void*);
extern "C" u8 fn_80234950(void*);
extern "C" s32 Player_GetLinkTargetIndex(void*);
extern "C" u8 fn_8022BC38(s32, s32, void*);
extern "C" void fn_802381B8(void*);
extern "C" void fn_802348C4(s32, s32, void*);
extern "C" s32 fn_80240888(void*);
extern "C" u8 fn_80290070(void*, s32, void*, void*, s32);
extern "C" u8 IsPlayerLinked(void*);
extern "C" s32 GetPlayerFormation(void*);
extern "C" s32 fn_80234004(void*);
extern "C" u8 fn_80247534(void*);
extern "C" s32 ActorPool_FindNextOfType(void*, u32, s32);
extern "C" u8 fn_80240B00(void*);
extern "C" u8 fn_80240D50(void*);
extern "C" u8 fn_80270A8C(void*);
extern "C" u8 fn_80240B34(void*);
extern "C" u8 GetField_0x436(void*);
extern "C" void PlayPlayerSound(void*, s32);
extern "C" u8 Tile_IsBlockedAt(void*, s32, s32);
extern "C" u8 fn_802DEB58(void*);
extern "C" u8 fn_80241230(void*);
extern const f32 lbl_80540230;
extern const f32 lbl_80540258;
extern const f32 lbl_8054025C;
extern const f32 lbl_80540260;
extern const f32 lbl_80540264;
extern const f32 lbl_80540268;
extern const f32 lbl_8054026C;
static inline void* posOf_69574(u8* pl) { return pl + 8; }
static inline JGeometry::TVec2<f32>& subXY_69574(JGeometry::TVec2<f32>& v, const JGeometry::TVec2<f32>& o) {
    v.x -= o.x;
    v.y -= o.y;
    return v;
}
static inline JGeometry::TVec2<f32> diffXY_69574(f32 x, f32 y, const JGeometry::TVec2<f32>& o) {
    JGeometry::TVec2<f32> v(x, y);
    return subXY_69574(v, o);
}
static inline u16 tileAt_69574(const JGeometry::TVec2<f32>& p, s32 room) { return Map_GetTerrainAtPosition((Vec2f*)&p, room); }
static inline u8 roomFlagB_69574(u8* pl) {
    s32 room = *(s32*)(pl + 0x3b4);
    u8* g = GetAreaManager();
    return g[room + 0x131df];
}
extern const JGeometry::TVec3<f32> lbl_8046BA08[];

#define owner_69574(p) (*(u8**)((p) + 4))
static inline u8 roomFlag_69574(u8* pl) {
    s32 room = *(s32*)(pl + 0x3b4);
    return *(u8*)((u32)GetAreaManager() + 0x131df + room);
}
static inline u8 isBusy_69574(u8* p) {
    u8 r = 0;
    if (p[0x98] || p[0x99]) r = 1;
    return r;
}
static inline s32 countHits_69574(u8* p) {
    s32 n = 0;
    for (s32 i = 0; i < 8; i++) {
        if (p[0x38 + i] || p[0x28 + i]) n++;
    }
    return n;
}
static inline bool checkLedge_69574(u8* p) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (!p[0x78 + i] && !p[0x38 + i] && !p[0x28 + i]) return false;
    }
    for (i = 0; i < 8; i++) {
        if (p[0x78 + i]) return true;
    }
    return false;
}
static inline bool allHits_69574(u8* p) {
    for (s32 i = 0; i < 8; i++) {
        if (!p[0x38 + i] && !p[0x28 + i]) return false;
    }
    return true;
}
static inline bool allGround_69574(u8* p) {
    for (s32 i = 0; i < 8; i++) {
        if (!p[0x20 + i]) return false;
    }
    return true;
}
static inline bool anyLatched_69574(u8* p) {
    for (s32 i = 0; i < 8; i++) {
        if (p[0x30 + i]) return true;
    }
    return false;
}
static inline bool sidePushed_69574(u8* p) {
    if (p[0x49] == 1) return true;
    if (p[0x48] == 1) return true;
    return false;
}
static inline f32* roomOrigin_69574(s32 room) {
    u8* g = GetAreaManager();
    return room < 8 ? (f32*)(g + 0xcc) : (f32*)(g + 0xdc);
}
static inline u8 respawn_69574(u8* pl, s32 kind) {
    return fn_80290070(pl, *(s32*)(pl + 0x3b4), pl + 8, pl + 0xd1c, kind);
}
#define isCarried_69574(p)                                                                                             \
    (Player_GetFormation(owner_69574(p)) == 5 && Player_ShouldResolveLink(owner_69574(p)) &&                                                \
     fn_80234950(GetLinkedOrOwnPlayerIndex(*(void**)(owner_69574(p) + 4))))
#define isRiding_69574(p) (Player_IsInState39(owner_69574(p)) && Player_GetEquippedItemLevel(owner_69574(p)) >= 2)
static inline u8 roomFlagAt_69574(s32 idx) { return GetAreaManager()[idx]; }
static inline f32 sqrt_69574(f32 x) {
    if (x <= lbl_80540228) return x;
    f32 y = __frsqrte(x);
    y = lbl_8054022C * y * (lbl_80540230 - x * (y * y));
    return x * y;
}
static inline f32 lengthXY_69574(const JGeometry::TVec2<f32>& v) {
    f32 xx = v.x * v.x;
    f32 yy = v.y * v.y;
    return sqrt_69574(xx + yy);
}
static inline JGeometry::TVec3<f32>& posRef_69574(u8* pl) { return *(JGeometry::TVec3<f32>*)(pl + 8); }
typedef u8 (*CanLinkFn_69574)(s32, s32, const JGeometry::TVec3<f32>&);
typedef void (*LinkFn_69574)(s32, s32, const JGeometry::TVec3<f32>&);
static inline u8 canLinkAt_69574(u8* pl, const JGeometry::TVec3<f32>& pos) {
    return ((CanLinkFn_69574)fn_8022BC38)(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), pos);
}
static inline void linkAt_69574(u8* pl, const JGeometry::TVec3<f32>& pos) {
    ((LinkFn_69574)fn_802348C4)(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), pos);
}
static inline u8 canLinkAtP_69574(u8* pl, const JGeometry::TVec3<f32>* pos) {
    return ((CanLinkFn_69574)fn_8022BC38)(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), *pos);
}
static inline void linkAtP_69574(u8* pl, const JGeometry::TVec3<f32>* pos) {
    ((LinkFn_69574)fn_802348C4)(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), *pos);
}
static inline u8 canLinkSelf_69574(u8* pl) {
    return fn_8022BC38(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), posOf_69574(pl));
}
static inline void linkSelf_69574(u8* pl) {
    fn_802348C4(Player_GetLinkTargetIndex(pl), *(s32*)(pl + 0x3b4), posOf_69574(pl));
}
static inline void copyXY_69574(JGeometry::TVec2<f32>& out, const JGeometry::TVec2<f32>& in) {
    out.x = in.x;
    out.y = in.y;
}

#pragma push
#pragma opt_propagation off
extern "C" void fn_80269574(u8* self)
{
    JGeometry::TVec3<f32> warpPos;
    JGeometry::TVec3<f32> probe;
    JGeometry::TVec3<f32> push;
    JGeometry::TVec3<f32> tilePos;
    s32 r;
    u8* e;
    int idx;
    u32 w;
    void* t;
    s32 n;
    int k;
    u8* player;
    u8* target;
    s32 i;


    for (i = 0; i < 8; i++) {
        if (self[0x38 + i] == 1) goto probesDone;
    }
    for (i = 0; i < 8; i++) {
        if (self[0x50 + i] == 0) goto copyProbes;
    }
    goto probesDone;
copyProbes:
    for (i = 0; i < 8; i++) {
        if (self[0x50 + i] == 1) self[0x38 + i] = 1;
    }
probesDone:
    if (!isRiding_69574(self) && !roomFlag_69574(owner_69574(self)) && isBusy_69574(self) != 1 &&
        owner_69574(self)[0x1216] != 1 && *(s32*)(owner_69574(self) + 0x1228) <= 0 && !isCarried_69574(self) &&
        Player_IsLinked(owner_69574(self)) && Player_GetFormation(owner_69574(self)) != 4) {
        for (s32 j = 0; j < 8; j++) {
            if (!self[0x68 + j] && !self[0x88 + j] && !self[0x38 + j]) goto linkDone;
        }
        player = owner_69574(self);
        if (canLinkSelf_69574(player)) {
            fn_802381B8((void*)Player_GetLinkTargetIndex(owner_69574(self)));
            target = owner_69574(self);
            linkSelf_69574(target);
        }
    }
linkDone:
    if (isBusy_69574(self) == 1) {
        *(s32*)(self + 0xbc) = 0;
        goto relink;
    }
    if (countHits_69574(self) >= 6) goto relink;
    if (*(s32*)(self + 0xbc) > 0) {
        *(s32*)(self + 0xbc) += 1;
    } else {
        if (isRiding_69574(self)) {
            *(s32*)(self + 0xbc) = 0;
            goto relink;
        }
        if (owner_69574(self)[0x1216] == 1 || *(s32*)(owner_69574(self) + 0x1228) > 0) {
            *(s32*)(self + 0xbc) = 0;
            goto relink;
        }
        if (isCarried_69574(self)) {
            *(s32*)(self + 0xbc) = 0;
            goto relink;
        }
        if (roomFlag_69574(owner_69574(self))) {
            for (i = 0; i < 8; i++) {
                if (self[0x68 + i] == 1 && self[0x38 + i] == 0) {
                    *(s32*)(self + 0xbc) = 3;
                    goto warpScan;
                }
            }
            *(s32*)(self + 0xbc) = 0;
            goto relink;
        }
        for (i = 0; i < 8; i++) {
            if (self[0x68 + i] == 0 && self[0x38 + i] == 0) {
                *(s32*)(self + 0xbc) = 0;
                goto relink;
            }
        }
        *(s32*)(self + 0xbc) += 1;
    }
warpScan:
    if (Player_GetFormation(owner_69574(self)) == 4) {
        s32 n = fn_80248778(owner_69574(self));
        s32 m = fn_80240888(owner_69574(self));
        if (m != n) {
            respawn_69574(owner_69574(self), 9);
            *(s32*)(self + 0xbc) = 0;
            goto end;
        }
    }
    {
        idx = -1;
        for (;;) {
            r = ActorPool_FindNextOfType(GetActorPool(), 0x57415250, idx);
            idx = r;
            if (r < 0) break;
            e = (u8*)ActorPool_GetByHandle(GetActorPool(), (void*)r);
            if (e == NULL) continue;
            u8* pl = owner_69574(self);
            if (*(s32*)(pl + 0x3b4) != *(s32*)(e + 4)) continue;
            w = *(u32*)(e + 0x90);
            u8 type = w;
            if (type == 4) {
                if (IsPlayerLinked(*(void**)(pl + 4))) continue;
                if (!IsPlayerLinked(*(void**)(owner_69574(self) + 4)) && GetPlayerFormation(*(void**)(owner_69574(self) + 4)) == 4) {
                    t = *(void**)(owner_69574(self) + 4);
                    n = fn_80248778(owner_69574(self));
                    s32 m = fn_80234004(t);
                    if (m != n) continue;
                }
                volatile Vec2f d;
                f32 dx = *(f32*)(owner_69574(self) + 8);
                f32 dy = *(f32*)(owner_69574(self) + 0xc);
                dx -= *(f32*)(e + 0xc);
                dy -= *(f32*)(e + 0x10);
                d.x = dx;
                d.y = dy;
                if (lengthXY_69574(JGeometry::TVec2<f32>(dx, dy)) < lbl_80540258) {
                    *(s32*)(self + 0xbc) = 0;
                    goto afterRelink;
                }
            } else if (type == 7) {
                k = (w >> 24) & 7;
                f32 ox;
                f32 oy;
                if (k == 0) {
                    u8* g = GetAreaManager();
                    ox = *(f32*)(g + 0xcc);
                    oy = *(f32*)(g + 0xd0);
                } else {
                    ox = oy = lbl_80540228;
                    k += 7;
                }
                if (k >= 8 && gGameContext[0x7e] && !fn_80247534(owner_69574(self))) {
                    u8* o = owner_69574(self);
                    if (fn_80290070(o, 0, o + 8, o + 0xd1c, 9)) {
                        *(s32*)(self + 0xbc) = 0;
                        goto end;
                    }
                    continue;
                }
                tilePos.set(lbl_8054025C + ((f32)(((w >> 16) & 0x3f) << 3) + ox), lbl_8054025C + ((f32)(((w >> 8) & 0x3f) << 3) + oy), lbl_80540228);
                if (fn_80290070(owner_69574(self), k, owner_69574(self) + 8, &tilePos, 7)) {
                    *(s32*)(self + 0xbc) = 0;
                    goto end;
                }
            } else if (type == 8) {
                s32 room, roomY;
                f32* org;
                warpPos.set(*(JGeometry::TVec3<f32>*)(pl + 8));
                s32 k = (w >> 24) & 7;
                if (k != 0) k += 7;
                room = *(s32*)(owner_69574(self) + 0x3b4);
                org = roomOrigin_69574(room);
                warpPos.x -= org[0];
                roomY = *(s32*)(owner_69574(self) + 0x3b4);
                org = roomOrigin_69574(roomY);
                warpPos.y -= org[1];
                org = roomOrigin_69574(k);
                warpPos.x += org[0];
                org = roomOrigin_69574(k);
                warpPos.y += org[1];
                if (k >= 8 && gGameContext[0x7e] && !fn_80247534(owner_69574(self))) {
                    u8* o = owner_69574(self);
                    if (fn_80290070(o, 0, o + 8, o + 0xd1c, 9)) {
                        *(s32*)(self + 0xbc) = 0;
                        goto end;
                    }
                    continue;
                }
                if (fn_80290070(owner_69574(self), k, owner_69574(self) + 8, &warpPos, 8)) {
                    *(s32*)(self + 0xbc) = 0;
                    goto end;
                }
            }
        }
    }
    if (*(s32*)(self + 0xbc) >= 2) {
        owner_69574(self)[0x457] = 1;
    }
    if (*(s32*)(self + 0xbc) >= 3) {
        respawn_69574(owner_69574(self), 9);
        *(s32*)(self + 0xbc) = 0;
        goto end;
    }
relink:
    if (Player_IsInState39(owner_69574(self))) goto afterRelink;
    {
        s32 room = *(s32*)(owner_69574(self) + 0x3b4);
        if (*(u8*)((u32)GetAreaManager() + 0x131df + room)) goto afterRelink;
    }
    if (isBusy_69574(self) == 1) goto afterRelink;
    if (owner_69574(self)[0x1216] == 1) goto afterRelink;
    if (*(s32*)(owner_69574(self) + 0x1228) > 0) goto afterRelink;
    if (isCarried_69574(self)) goto afterRelink;
    if (Player_IsLinked(owner_69574(self)) && Player_GetFormation(owner_69574(self)) != 4) {
        for (i = 0; i < 8; i++) {
            if (!self[0x68 + i] && !self[0x88 + i] && !self[0x38 + i]) goto afterRelink;
        }
        JGeometry::TVec3<f32>* pos;
        u8* pl = owner_69574(self);
        pos = (JGeometry::TVec3<f32>*)(pl + 8);
        canLinkAtP_69574(pl, pos);
    } else {
        s32 tries = *(s32*)(self + 0xb0);
        u8* pl = owner_69574(self);
        if (tries > 1) goto afterRelink;
        if ((self[0x88] == 1 || self[0x68] == 1) && self[0x89] == 0 && self[0x69] == 0) {
            s32 x = (s32)*(f32*)(pl + 8);
            if (!(x & 8)) {
                *(f32*)(owner_69574(self) + 8) = (f32)(x / 16 * 16 + 8);
                owner_69574(self)[0x3c1] = 1;
            }
        }
        if ((self[0x89] == 1 || self[0x69] == 1) && self[0x88] == 0 && self[0x68] == 0) {
            s32 x = (s32)*(f32*)(owner_69574(self) + 8);
            if (x & 8) {
                *(f32*)(owner_69574(self) + 8) = (f32)(x / 16 * 16 + 8);
                owner_69574(self)[0x3c1] = 1;
            }
        }
        if ((self[0x8a] == 1 || self[0x6a] == 1) && self[0x8b] == 0 && self[0x6b] == 0) {
            s32 y = (s32)*(f32*)(owner_69574(self) + 0xc);
            if (!(y & 8)) {
                *(f32*)(owner_69574(self) + 0xc) = (f32)(y / 16 * 16 + 8);
                owner_69574(self)[0x3c2] = 1;
            }
        }
        if ((self[0x8b] == 1 || self[0x6b] == 1) && self[0x8a] == 0 && self[0x6a] == 0) {
            s32 y = (s32)*(f32*)(owner_69574(self) + 0xc);
            if (y & 8) {
                *(f32*)(owner_69574(self) + 0xc) = (f32)(y / 16 * 16 + 8);
                owner_69574(self)[0x3c2] = 1;
            }
        }
    }
afterRelink:
    s32 probeRoom = *(s32*)(owner_69574(self) + 0x3b4);
    if (*(u8*)((u32)GetAreaManager() + 0x131df + probeRoom)) {
        probe.x = lbl_8046BA88[2][0];
        probe.y = lbl_8046BA88[2][1];
        probe.z = lbl_8046BA88[2][2];
        probe.add(*(JGeometry::TVec3<f32>*)(owner_69574(self) + 8));
        probe.z += lbl_80540260;
        u16 t = getMapTileId((Vec2f*)&probe, *(s32*)(owner_69574(self) + 0x3b4));
        if (t == 0x3eb || t == 0x34) goto setB7;
    } else {
        if (getMapCellType((JGeometry::TVec3<f32>*)(owner_69574(self) + 8), *(s32*)(owner_69574(self) + 0x3b4)) == 0x50) {
setB7:
            self[0xb7] = 1;
        }
    }
    if (!isRiding_69574(self) && !isCarried_69574(self) && countHits_69574(self) < 6 && !fn_80240B00(owner_69574(self))) {
        for (i = 0; i < 8; i++) {
            if ((!self[0x78 + i] && !self[0x38 + i]) || isBusy_69574(self) == 1) goto climbDone;
        }
        s32 climbRoom;
        u8* pl = owner_69574(self);
        climbRoom = *(s32*)(pl + 0x3b4);
        if (*(u8*)((u32)GetAreaManager() + 0x131df + climbRoom)) {
            Player_RequestState(pl, 0x4b);
        } else {
            Player_RequestState(pl, 0x4a);
        }
    }
climbDone:
    if (!isRiding_69574(self) && !isCarried_69574(self) && countHits_69574(self) < 6) {
        for (i = 0; i < 8; i++) {
            if ((!self[0x88 + i] && !self[0x38 + i]) || isBusy_69574(self) == 1) goto dropDone;
        }
        if (((u8 (*)())fn_802DEB58)()) {
            respawn_69574(owner_69574(self), 0xd);
        } else {
            respawn_69574(owner_69574(self), 0xc);
        }
    }
dropDone:
    s32 dropRoom = *(s32*)(owner_69574(self) + 0x3b4);
    if (*(u8*)((u32)GetAreaManager() + 0x131df + dropRoom) && !checkLedge_69574(self)) {
        if (Player_IsLinked(owner_69574(self)) || fn_80240D50(owner_69574(self))) {
            if (self[0x3a] == 1 || self[0x2a] == 1) {
                self[0xb4] = 0;
                self[0xb6] = 0;
                goto ledgeDone;
            }
        } else if (self[0x3a] == 1 || self[0x2a] == 1 ||
                   ((self[0x3c] == 1 || self[0x2c] == 1) && self[0x38] != 1 && self[0x28] != 1) ||
                   ((self[0x3d] == 1 || self[0x2d] == 1) && self[0x39] != 1 && self[0x29] != 1)) {
            self[0xb4] = 0;
            self[0xb6] = 0;
            goto ledgeDone;
        }
        for (i = 0; i < 8; i++) {
            if (!self[0x38 + i] && !self[0x58 + i] && !self[0x78 + i]) goto ledgeDone;
        }
        if (Player_GetFormation(owner_69574(self)) == 4 || !Player_IsLinked(owner_69574(self)) || fn_80270A8C(owner_69574(self))) {
            self[0xb4] = 1;
            self[0xb6] = 1;
            if (!(isRiding_69574(self) && (*(s32*)(owner_69574(self) + 0x3dc) == 0 || *(s32*)(owner_69574(self) + 0x3dc) == 1))) {
                if (!fn_80240B34(owner_69574(self)) && !fn_80240D64(owner_69574(self)) && !GetField_0x436(owner_69574(self)) &&
                    !(fn_80270A8C(owner_69574(self)) && *(s32*)(owner_69574(self) + 0xd08) >= 0) &&
                    !Player_GetField_0xce8(owner_69574(self))) {
                    *(f32*)(owner_69574(self) + 0xc) += lbl_80540264;
                }
            }
            self[0x9a] = 1;
        }
    }
ledgeDone:
    if (self[0xba] == 1) {
        u8* pl = owner_69574(self);
        fn_80290070(pl, *(s32*)(pl + 0x3b4), pl + 8, pl + 0xcbc, 0xd);
    }
    for (i = 0; i < 8; i++) {
        if (self[0x60 + i] == 1) goto pushed;
    }
    goto pushDone;
pushed:
    if (!isRiding_69574(self) && !fn_80240B34(owner_69574(self)) && !fn_80240D64(owner_69574(self)) &&
        !GetField_0x436(owner_69574(self))) {
        *(f32*)(owner_69574(self) + 0xc) += lbl_80540268;
        PlayPlayerSound(owner_69574(self), 0x20045);
    }
    self[0xb9] = 1;
    self[0x9a] = 1;
pushDone:
    if (fn_8026FC20(owner_69574(self)) <= 0) {
        for (i = 0; i < 4; i++) {
            if (!self[0x28 + i] && !self[0x38 + i]) goto latch;
        }
        goto latchDone;
latch:
        for (i = 0; i < 8; i++) {
            if (self[0x28 + i] == 1) {
                self[0x30 + i] = 1;
                self[0x38 + i] = 1;
            }
        }
latchDone:
        if (*(s32*)(self + 0xb0) <= 1 && countHits_69574(self) >= 6) {
            if (*(s32*)(self + 0xa8) < 0x3c) {
                *(s32*)(self + 0xa8) += 1;
            }
        } else {
            *(s32*)(self + 0xa8) = 0;
        }
        if ((fn_80241230(owner_69574(self)) && countHits_69574(self) >= 7) ||
            (!fn_80241230(owner_69574(self)) && allHits_69574(self)) || *(s32*)(self + 0xa8) >= 0x3c) {
            respawn_69574(owner_69574(self), 0x22);
        } else {
            static const Vec sPushTbl[8] = {
                {-0.5f, 0.0f, 0.0f}, {0.5f, 0.0f, 0.0f}, {0.0f, -0.5f, 0.0f}, {0.0f, 0.5f, 0.0f},
                {-0.3f, -0.3f, 0.0f}, {0.3f, -0.3f, 0.0f}, {-0.3f, 0.3f, 0.0f}, {0.3f, 0.3f, 0.0f},
            };
            u32 row = 0;
            for (s32 i = 0; i < 8; row += sizeof(Vec), ++i) {
                if (self[0x38 + i]) {
                    const Vec* offset = (const Vec*)((const u8*)sPushTbl + row);
                    self[0x48 + i] = 1;
                    self[0x9a] = 1;
                    push.x = offset->x;
                    push.y = offset->y;
                    push.z = offset->z;
                    if (self[0xb7]) {
                        push.scale(lbl_8054026C);
                    }
                    if (i >= 4) {
                        if (i == 4) {
                            s32 room = *(s32*)(owner_69574(self) + 0x3b4);
                            u8* area = GetAreaManager();
                            if (area[room + 0x131df] && self[0x3a] == 1) {
                                push.x = lbl_80540228;
                            } else if (self[0x38] == 1 || self[0x3a] == 1) {
                                push.scale(lbl_8054026C);
                            }
                        } else if (i == 5) {
                            s32 room = *(s32*)(owner_69574(self) + 0x3b4);
                            u8* area = GetAreaManager();
                            if (area[room + 0x131df] && self[0x3a] == 1) {
                                push.x = lbl_80540228;
                            } else if (self[0x39] == 1 || self[0x3a] == 1) {
                                push.scale(lbl_8054026C);
                            }
                        } else if (i == 6) {
                            if (self[0x38] == 1 || self[0x3b] == 1) {
                                push.scale(lbl_8054026C);
                            }
                        } else if (i == 7) {
                            if (self[0x39] == 1 || self[0x3b] == 1) {
                                push.scale(lbl_8054026C);
                            }
                        }
                    }
                    ((JGeometry::TVec3<f32>*)(owner_69574(self) + 8))->add(push);
                }
            }
        }
    }
    if (fn_80241230(owner_69574(self)) && !(*(f32*)(owner_69574(self) + 0x10) <= lbl_80540228)) goto end;
    if (allGround_69574(self) && !Tile_IsBlockedAt(owner_69574(self) + 8, *(s32*)(owner_69574(self) + 0x3b4), 1)) {
        ((JGeometry::TVec3<f32>*)(owner_69574(self) + 0xd1c))->set(*(JGeometry::TVec3<f32>*)(owner_69574(self) + 8));
        *(f32*)(owner_69574(self) + 0xd24) = lbl_80540228;
        goto end;
    }
    s32 groundRoom = *(s32*)(owner_69574(self) + 0x3b4);
    if (*(u8*)((u32)GetAreaManager() + 0x131df + groundRoom)) goto end;
    if (self[0x4a] != 1) goto end;
    if (self[0x4b] == 1) goto end;
    if (sidePushed_69574(self)) goto end;
    if (anyLatched_69574(self)) goto end;
    if (tileAt_69574(JGeometry::TVec2<f32>(*(f32*)(owner_69574(self) + 8), lbl_8054025C + *(f32*)(owner_69574(self) + 0xc)), *(s32*)(owner_69574(self) + 0x3b4)) != 1) goto end;
    if (tileAt_69574(JGeometry::TVec2<f32>(*(f32*)(owner_69574(self) + 8) - lbl_80540258, lbl_8054025C + *(f32*)(owner_69574(self) + 0xc)), *(s32*)(owner_69574(self) + 0x3b4)) != 1) goto end;
    if (tileAt_69574(JGeometry::TVec2<f32>(lbl_80540258 + *(f32*)(owner_69574(self) + 8), lbl_8054025C + *(f32*)(owner_69574(self) + 0xc)), *(s32*)(owner_69574(self) + 0x3b4)) != 1) goto end;
    ((JGeometry::TVec3<f32>*)(owner_69574(self) + 0xd1c))->set(*(JGeometry::TVec3<f32>*)(owner_69574(self) + 8));
    *(f32*)(owner_69574(self) + 0xd24) = lbl_80540228;
end:;
}
#pragma pop
static inline s32 tileX_8026B81C(u8* p) { return (s32)*(f32*)(p + 0xc) % 16; }
static inline s32 tileY_8026B81C(u8* p) { return (s32)*(f32*)(p + 0x8) % 16; }
static inline void setHit_8026B81C(u8* p) { p[*(s32*)(p + 0x1c) + 0x38] = 1; }

extern "C" void fn_8026B81C(u8* p, u16 k) {
    switch (k) {
    case 0x01:
        setHit_8026B81C(p);
        break;
    case 0x04:
        if (tileX_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x05:
        if (tileX_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x06:
        if (tileY_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x07:
        if (tileY_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x08:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) setHit_8026B81C(p);
        break;
    case 0x09:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) setHit_8026B81C(p);
        break;
    case 0x0A:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) setHit_8026B81C(p);
        break;
    case 0x0B:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) setHit_8026B81C(p);
        break;
    case 0x18:
        if (tileX_8026B81C(p) < 8 && tileY_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x19:
        if (tileX_8026B81C(p) < 8 && tileY_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x1A:
        if (tileX_8026B81C(p) > 8 && tileY_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x1B:
        if (tileX_8026B81C(p) > 8 && tileY_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x1C:
        if (tileX_8026B81C(p) > 8 || tileY_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x1D:
        if (tileX_8026B81C(p) > 8 || tileY_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x1E:
        if (tileX_8026B81C(p) < 8 || tileY_8026B81C(p) > 8) setHit_8026B81C(p);
        break;
    case 0x1F:
        if (tileX_8026B81C(p) < 8 || tileY_8026B81C(p) < 8) setHit_8026B81C(p);
        break;
    case 0x20:
        setHit_8026B81C(p);
        break;
    case 0x21:
        setHit_8026B81C(p);
        break;
    case 0x22:
        setHit_8026B81C(p);
        break;
    case 0x24:
        setHit_8026B81C(p);
        break;
    case 0x25:
        if (GetAreaManager()[0x171] == 0) setHit_8026B81C(p);
        break;
    case 0x26:
        if (GetAreaManager()[0x171] == 1) setHit_8026B81C(p);
        break;
    case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
        setHit_8026B81C(p);
        break;
    case 0x30:
        setHit_8026B81C(p);
        break;
    case 0x31: case 0x32: case 0x33: case 0x34:
        setHit_8026B81C(p);
        break;
    case 0x35:
        setHit_8026B81C(p);
        break;
    case 0x36:
        setHit_8026B81C(p);
        break;
    case 0x37:
        setHit_8026B81C(p);
        break;
    case 0x38:
        setHit_8026B81C(p);
        break;
    case 0x3C:
        setHit_8026B81C(p);
        break;
    case 0x3D:
        setHit_8026B81C(p);
        break;
    case 0x3E:
        setHit_8026B81C(p);
        break;
    case 0x40: case 0x41: case 0x42: case 0x43:
        setHit_8026B81C(p);
        break;
    case 0x51:
        setHit_8026B81C(p);
        break;
    case 0x52:
        setHit_8026B81C(p);
        break;
    case 0x53:
        setHit_8026B81C(p);
        break;
    case 0x58:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) setHit_8026B81C(p);
        break;
    case 0x59:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) setHit_8026B81C(p);
        break;
    case 0x5A:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) setHit_8026B81C(p);
        break;
    case 0x5B:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) setHit_8026B81C(p);
        break;
    case 0x5C:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) setHit_8026B81C(p);
        break;
    case 0x5D:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) setHit_8026B81C(p);
        break;
    case 0x5E:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) setHit_8026B81C(p);
        break;
    case 0x5F:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) setHit_8026B81C(p);
        break;
    case 0x00: case 0x02: case 0x03: case 0x60:
        break;
    }
}

extern "C" u8 fn_802413F0(void*);
extern "C" u8 fn_802DEB58(void*);
extern "C" void fn_8026E68C(u8*, u16);
extern "C" u8 fn_80241230(void*);
extern "C" u8 Player_ShouldResolveLink(void*);
extern "C" u8 fn_80240F14(void*);
extern "C" u8 fn_80237A80(void*);
extern "C" void fn_8026EE60(u8* p);
extern "C" void fn_8026EC88(u8* p, s32 param);
extern "C" void fn_8026F54C(u8* p);
extern "C" void fn_8026F388(u8* p);
extern "C" void fn_8026F1C4(u8* p);
extern "C" void fn_8026F000(u8* p);
static inline void setHitAt_8026C350(u8* p, s32 off) { p[*(s32*)(p + 0x1c) + off] = 1; }
static inline bool isOtherPlayer_8026C350(u8* o, s32 no) { return no != *(s32*)(o + 4); }
static inline s32 playerNo_8026C350(u8* o) { return *(s32*)(o + 4); }
static inline BOOL canGrab_8026C350(u8* p) {
    void* o = *(void**)(p + 4);
    return (!Player_HasCarryAttachment(o) && *(f32*)((u8*)o + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) ||
           (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4)));
}
static inline void tileCheck0_8026C350(u8* p) {
    u16 t = getMapTileId((Vec2f*)(p + 8), *(s32*)(*(u8**)(p + 4) + 0x3b4));
    if (t == 6 || t == 0xb8) return;
    if (getMapTileId((Vec2f*)(p + 8), *(s32*)(*(u8**)(p + 4) + 0x3b4)) == 0x59) return;
    setHitAt_8026C350(p, 0x20);
}
static inline void ladder_8026C350(u8* p) {
    if (fn_80241230(*(void**)(p + 4))) {
        setHitAt_8026C350(p, 0x38);
    } else if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1) {
        setHitAt_8026C350(p, 0x78);
    }
}
extern "C" u8 fn_80270C88(void*);
extern "C" void fn_80272160(void*, s32, void*, s32);
extern "C" void Map_SetTileAndSetFlagAtPosition(void*, void*, s32, s32, s32);
extern "C" void PlayPlayerSoundByIndex(s32, u32);
extern "C" void SpawnParticleEffect(s32, Vec*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void* lbl_8053AC98;
extern "C" void fn_8026C350(u8* p, u16 param) {
    if (fn_8026FC20(*(void**)(p + 4)) >= 1) {
        switch ((int)param) {
        case 0x10: case 0x11: case 0x12: case 0x13:
            p[0xb8] = 1;
            break;
        }
        return;
    }
    u16 k = param;
    switch (k) {
    case 0x00:
        tileCheck0_8026C350(p);
        break;
    case 0x01:
        setHitAt_8026C350(p, 0x38);
        break;
    case 0x02:
        if (*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540228) break;
        if (*(s32*)(p + 0xb0) > 1) break;
        setHitAt_8026C350(p, 0x58);
        break;
    case 0x03:
        if (!fn_802413F0(*(void**)(p + 4))) break;
        if (*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) break;
        if (Player_GetField_0xce8(*(void**)(p + 4))) break;
        if (*(s32*)(p + 0xb0) > 1) break;
        setHitAt_8026C350(p, 0x68);
        break;
    case 0x04:
        if (tileX_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x05:
        if (tileX_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x06:
        if (tileY_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x07:
        if (tileY_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x08:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) setHitAt_8026C350(p, 0x38);
        break;
    case 0x09:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) setHitAt_8026C350(p, 0x38);
        break;
    case 0x0A:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) setHitAt_8026C350(p, 0x38);
        break;
    case 0x0B:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) setHitAt_8026C350(p, 0x38);
        break;
    case 0x0D:
        ladder_8026C350(p);
        break;
    case 0x0E:
        if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        } else {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        }
        break;
    case 0x10: case 0x11: case 0x12: case 0x13:
        p[0xb8] = 1;
    case 0x14: case 0x15: case 0x16: case 0x17:
        fn_8026E68C(p, param);
        break;
    case 0x18:
        if (tileX_8026B81C(p) < 8 && tileY_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x19:
        if (tileX_8026B81C(p) < 8 && tileY_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1A:
        if (tileX_8026B81C(p) > 8 && tileY_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1B:
        if (tileX_8026B81C(p) > 8 && tileY_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1C:
        if (tileX_8026B81C(p) > 8 || tileY_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1D:
        if (tileX_8026B81C(p) > 8 || tileY_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1E:
        if (tileX_8026B81C(p) < 8 || tileY_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x1F:
        if (tileX_8026B81C(p) < 8 || tileY_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x20:
        if (fn_802413F0(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) < lbl_80540254) setHitAt_8026C350(p, 0x50);
        break;
    case 0x21:
        setHitAt_8026C350(p, 0x38);
        break;
    case 0x22:
        if (GetAreaManager()[0x170] != 0) setHitAt_8026C350(p, 0x38);
        break;
    case 0x23:
        if (tileX_8026B81C(p) < 12) {
            if (*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540228) break;
            if (*(s32*)(p + 0xb0) > 1) break;
            setHitAt_8026C350(p, 0x58);
        } else if (*(s32*)(p + 0x1c) == 2) {
            setHitAt_8026C350(p, 0x38);
        }
        break;
    case 0x24:
        setHitAt_8026C350(p, 0x38);
        break;
    case 0x25:
        if (GetAreaManager()[0x171] == 0) setHitAt_8026C350(p, 0x38);
        break;
    case 0x26:
        if (GetAreaManager()[0x171] == 1) setHitAt_8026C350(p, 0x38);
        break;
    case 0x27:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4)))) setHitAt_8026C350(p, 0x38);
        break;
    case 0x28:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || tileX_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x29:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || tileX_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x2A:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || (tileY_8026B81C(p) < 8 && (*(s32*)(*(u8**)(p + 4) + 0x3dc) != 3 || *(f32*)(*(u8**)(p + 4) + 0x10) <= lbl_80540228)))
            setHitAt_8026C350(p, 0x38);
        break;
    case 0x2B:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || (tileY_8026B81C(p) > 8 && (*(s32*)(*(u8**)(p + 4) + 0x3dc) != 3 || *(f32*)(*(u8**)(p + 4) + 0x10) <= lbl_80540228)))
            setHitAt_8026C350(p, 0x38);
        break;
    case 0x2C:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || tileX_8026B81C(p) < 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x2D:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || tileX_8026B81C(p) > 8) setHitAt_8026C350(p, 0x38);
        break;
    case 0x2E:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || (tileY_8026B81C(p) < 8 && (*(s32*)(*(u8**)(p + 4) + 0x3dc) != 2 || *(f32*)(*(u8**)(p + 4) + 0x10) <= lbl_80540228)))
            setHitAt_8026C350(p, 0x38);
        break;
    case 0x2F:
        if ((!Player_HasCarryAttachment(*(void**)(p + 4)) && *(f32*)(*(u8**)(p + 4) + 0x10) >= lbl_8054025C) || fn_80240F14(*(void**)(p + 4)) || (Player_GetFormation(*(void**)(p + 4)) == 4 && Player_ShouldResolveLink(*(void**)(p + 4))) || (tileY_8026B81C(p) > 8 && (*(s32*)(*(u8**)(p + 4) + 0x3dc) != 2 || *(f32*)(*(u8**)(p + 4) + 0x10) <= lbl_80540228)))
            setHitAt_8026C350(p, 0x38);
        break;
    case 0x30:
        fn_8026EE60(p);
    case 0x31: case 0x32: case 0x33: case 0x34:
        fn_8026EC88(p, k - 0x31);
        break;
    case 0x35:
        fn_8026F54C(p);
        break;
    case 0x36:
        fn_8026F388(p);
        break;
    case 0x37:
        fn_8026F1C4(p);
        break;
    case 0x38:
        fn_8026F000(p);
        break;
    case 0x39:
        break;
    case 0x3A:
        if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
            setHitAt_8026C350(p, 0x88);
        break;
    case 0x3B:
        ladder_8026C350(p);
        break;
    case 0x3C:
        if (tileX_8026B81C(p) > 8) {
            ladder_8026C350(p);
        } else if (tileY_8026B81C(p) < 8) {
            setHitAt_8026C350(p, 0x38);
        } else if (*(s32*)(p + 0x1c) == 3) {
            fn_8026E68C(p, 0x10);
        } else if (*(s32*)(p + 0x1c) == 2) {
            fn_8026E68C(p, 0x11);
        } else {
            tileCheck0_8026C350(p);
        }
        break;
    case 0x3D:
        if (tileX_8026B81C(p) > 8) {
            ladder_8026C350(p);
        } else if (tileY_8026B81C(p) < 8) {
            if (*(s32*)(p + 0x1c) == 3) {
                fn_8026E68C(p, 0x10);
            } else if (*(s32*)(p + 0x1c) == 2) {
                fn_8026E68C(p, 0x11);
            } else {
                tileCheck0_8026C350(p);
            }
        } else {
            setHitAt_8026C350(p, 0x38);
        }
        break;
    case 0x3E:
        if (!fn_80237A80(*(void**)(*(u8**)(p + 4) + 4))) setHitAt_8026C350(p, 0x38);
        break;
    case 0x40: case 0x41: case 0x42: case 0x43:
        setHitAt_8026C350(p, 0x38);
        break;
    case 0x4C: case 0x4D: case 0x4E: case 0x4F:
        if ((Player_GetFormation(*(void**)(p + 4)) != 4 && ((bool)(gGameContext[0x82] & (u8)(1 << *(s32*)(*(u8**)(p + 4) + 4))) == true)) ||
            (Player_GetFormation(*(void**)(p + 4)) == 4 && fn_80240888(*(void**)(p + 4)) == fn_80248778(*(void**)(p + 4)))) {
            if (k - 0x4c != playerNo_8026C350(*(u8**)(p + 4)) && !fn_80270A8C(*(void**)(p + 4)) &&
                !fn_80241230(*(void**)(p + 4)) && fn_802413F0(*(void**)(p + 4)) &&
                !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && !Player_GetField_0xce8(*(void**)(p + 4)) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x68);
        }
        break;
    case 0x50:
        setHitAt_8026C350(p, 0x70);
        break;
    case 0x51:
        setHitAt_8026C350(p, 0x38);
        if (!fn_80270C88(*(void**)(p + 4))) {
            u16 tile;
            if (*(s32*)(*(u8**)(p + 4) + 0x3b4) >= 8) tile = getMapCellType((JGeometry::TVec3<f32>*)(p + 8), *(s32*)(*(u8**)(p + 4) + 0x3b4) + 8);
            else tile = getMapCellType((JGeometry::TVec3<f32>*)(p + 8), 1);
            if (tile == 0x60) p[0xba] = 1;
            else fn_80272160(*(void**)(p + 4), 1, p + 8, 4);
        }
        break;
    case 0x52:
        setHitAt_8026C350(p, 0x38);
        if (*(s32*)(p + 0xb0) <= 1 && Player_IsInState39(*(void**)(p + 4))) {
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, p + 8, *(s32*)(*(u8**)(p + 4) + 4), tableRoom(*(HitRectTable**)(p + 4)), 0x9d);
            s32 room = *(s32*)(*(u8**)(p + 4) + 0x3b4);
            if (room >= 8) {
                Actor_CreateByID(GetActorPool(), 'KMRI', room, (JGeometry::TVec3<f32>*)(p + 8), 0, -1, -1);
            } else {
                SpawnParticleEffect(room, (Vec*)(p + 8), lbl_80540254, 0xf9, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(*(u8**)(p + 4) + 0x3b4), (Vec*)(p + 8), lbl_80540254, 0xfa, 1, 0, 0, 0, 1);
            }
        }
        break;
    case 0x53:
        setHitAt_8026C350(p, 0x38);
        if (*(s32*)(p + 0xb0) <= 1 && Player_IsInState39(*(void**)(p + 4))) {
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, p + 8, *(s32*)(*(u8**)(p + 4) + 4), tableRoom(*(HitRectTable**)(p + 4)), 0x3e0);
            PlayPlayerSoundByIndex(*(s32*)(*(u8**)(p + 4) + 4), 0x20025);
            s32 room = *(s32*)(*(u8**)(p + 4) + 0x3b4);
            if (room >= 8) {
                Actor_CreateByID(GetActorPool(), 'KMRI', room, (JGeometry::TVec3<f32>*)(p + 8), 0, -1, -1);
            } else {
                SpawnParticleEffect(room, (Vec*)(p + 8), lbl_80540254, 0xf9, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(*(u8**)(p + 4) + 0x3b4), (Vec*)(p + 8), lbl_80540254, 0xfa, 1, 0, 0, 0, 1);
            }
        }
        break;
    case 0x58:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        }
        break;
    case 0x59:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        }
        break;
    case 0x5a:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        }
        break;
    case 0x5b:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        }
        break;
    case 0x5c:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) >= 16) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        } else {
            ladder_8026C350(p);
        }
        break;
    case 0x5d:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) < 0) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        } else {
            ladder_8026C350(p);
        }
        break;
    case 0x5e:
        if (tileY_8026B81C(p) - tileX_8026B81C(p) >= 0) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        } else {
            ladder_8026C350(p);
        }
        break;
    case 0x5f:
        if (tileY_8026B81C(p) + tileX_8026B81C(p) < 16) {
            setHitAt_8026C350(p, 0x38);
        } else if (((u8(*)())fn_802DEB58)()) {
            if (fn_802413F0(*(void**)(p + 4)) && !(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540254) && *(s32*)(p + 0xb0) <= 1)
                setHitAt_8026C350(p, 0x88);
        } else {
            ladder_8026C350(p);
        }
        break;
    case 0x60:
        if (!(*(f32*)(*(u8**)(p + 4) + 0x10) > lbl_80540228) && *(s32*)(p + 0xb0) <= 1)
            setHitAt_8026C350(p, 0x60);
        break;
    default:
        tileCheck0_8026C350(p);
        break;
    case 0x0C:
        break;
    }
}

extern "C" u8 Player_ShouldResolveLink(void*);
extern "C" u8 fn_802412A4(void*);
extern "C" u8 fn_8023EAC4(void*);
extern "C" f32 fn_80247330();
extern "C" f32 fn_8024712C();
extern "C" u8 Player_UpdatePlayerPush(void*);
extern "C" u8 fn_80241478(void*);
// Updates the player's wall-push and release timers from solid-wall hits, facing, and move
// input; clears active push targets after 5 frames of not pushing.
extern "C" void PlayerMapCollision_UpdateWallPush(u8* collisionPtr) {
    enum {
        PLAYER_DIR_RIGHT = 0, // +X
        PLAYER_DIR_LEFT = 1,  // -X
        PLAYER_DIR_DOWN = 2,  // -Y
        PLAYER_DIR_UP = 3,    // +Y
        WALL_PUSH_MAX_FRAMES = 20,
        WALL_RELEASE_MAX_FRAMES = 5,
    };
    struct PlayerPushFields {
        /* 0x0000 */ u8 pad_0000[0x0004];
        /* 0x0004 */ void* mPlayerIndex;
        /* 0x0008 */ f32 mPosX;
        /* 0x000C */ f32 mPosY;
        /* 0x0010 */ f32 mPosZ;
        /* 0x0014 */ u8 pad_0014[0x03DC - 0x0014];
        /* 0x03DC */ s32 mFacingDir;
        /* 0x03E0 */ u8 pad_03E0[0x0D94 - 0x03E0];
        /* 0x0D94 */ s32 mPushBlockHandle; // 'BLCK' actor handle, or -1
        /* 0x0D98 */ s32 mPushTargetKind;  // 0 none, 3 pushing another player
        /* 0x0D9C */ s32 mPushPlayerIndex; // index of player being pushed, or -1
        /* 0x0DA0 */ u8 pad_0DA0[0x1218 - 0x0DA0];
        /* 0x1218 */ s32 mField1218;
    };
    struct MapCollision {
        /* 0x00 */ u8 pad_00[0x04];
        /* 0x04 */ PlayerPushFields* mPlayer;
        /* 0x08 */ u8 pad_08[0x38 - 0x08];
        /* 0x38 */ u8 mSolidWallHits[4];
        /* 0x3C */ u8 pad_3C[0xA0 - 0x3C];
        /* 0xA0 */ s32 mWallPushTimer;
        /* 0xA4 */ s32 mWallReleaseTimer;
    };

    MapCollision* col = (MapCollision*)collisionPtr;

    if (Player_ShouldResolveLink(col->mPlayer) && (fn_802412A4(col->mPlayer) || col->mPlayer->mField1218 > 0)) {
        col->mWallPushTimer = 0;
        col->mWallReleaseTimer = 0;
    } else {
        if (fn_8023EAC4(col->mPlayer->mPlayerIndex)) {
            col->mWallPushTimer = 0;
            col->mWallReleaseTimer = 0;
        } else if (col->mPlayer->mPosZ > 0.0f) {
            col->mWallPushTimer = 0;
            col->mWallReleaseTimer = 0;
        } else if (col->mSolidWallHits[PLAYER_DIR_RIGHT] == 1 && col->mPlayer->mFacingDir == PLAYER_DIR_RIGHT && fn_80247330() > 0.0f) {
            // Note: fn_80247330/fn_8024712C take Player* in r3, which still holds col->mPlayer from mFacingDir.
            col->mWallPushTimer = col->mWallPushTimer + 1;
            if (col->mWallPushTimer > WALL_PUSH_MAX_FRAMES) {
                col->mWallPushTimer = WALL_PUSH_MAX_FRAMES;
            }
            col->mWallReleaseTimer = 0;
        } else if (col->mSolidWallHits[PLAYER_DIR_LEFT] == 1 && col->mPlayer->mFacingDir == PLAYER_DIR_LEFT && fn_80247330() < 0.0f) {
            col->mWallPushTimer = col->mWallPushTimer + 1;
            if (col->mWallPushTimer > WALL_PUSH_MAX_FRAMES) {
                col->mWallPushTimer = WALL_PUSH_MAX_FRAMES;
            }
            col->mWallReleaseTimer = 0;
        } else if (col->mSolidWallHits[PLAYER_DIR_DOWN] == 1 && col->mPlayer->mFacingDir == PLAYER_DIR_DOWN && fn_8024712C() < 0.0f) {
            col->mWallPushTimer = col->mWallPushTimer + 1;
            if (col->mWallPushTimer > WALL_PUSH_MAX_FRAMES) {
                col->mWallPushTimer = WALL_PUSH_MAX_FRAMES;
            }
            col->mWallReleaseTimer = 0;
        } else if (col->mSolidWallHits[PLAYER_DIR_UP] == 1 && col->mPlayer->mFacingDir == PLAYER_DIR_UP && fn_8024712C() > 0.0f) {
            col->mWallPushTimer = col->mWallPushTimer + 1;
            if (col->mWallPushTimer > WALL_PUSH_MAX_FRAMES) {
                col->mWallPushTimer = WALL_PUSH_MAX_FRAMES;
            }
            col->mWallReleaseTimer = 0;
        } else if (Player_UpdatePlayerPush(col->mPlayer)) {
            col->mWallPushTimer = WALL_PUSH_MAX_FRAMES;
            col->mWallReleaseTimer = 0;
        } else if (!fn_80241478(col->mPlayer)) {
            col->mWallReleaseTimer = col->mWallReleaseTimer + 1;
            if (col->mWallReleaseTimer >= WALL_RELEASE_MAX_FRAMES) {
                col->mWallReleaseTimer = WALL_RELEASE_MAX_FRAMES;
                col->mWallPushTimer = 0;
                col->mPlayer->mPushBlockHandle = -1;
                col->mPlayer->mPushPlayerIndex = -1;
                col->mPlayer->mPushTargetKind = 0;
            }
        }
    }
}

extern "C" void fn_8026E464(u8* p) {
    s32 i;
    u32 j;
    for (i = 0; i < 8; i++) {
        p[0x40 + i] = p[0x48 + i];
        p[0x48 + i] = 0;
        p[0x30 + i] = 0;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 16; j++) {
            *(s32*)(*(u8**)(p + 4) + i * 0x40 + j * 4 + 0xef0) = -1;
        }
    }
    p[0xb5] = p[0xb4]; p[0xb4] = 0; p[0xb6] = 0; p[0xb7] = 0; p[0xb8] = 0; p[0xb9] = 0; p[0xba] = 0;
    *(s32*)(p + 0xac) = 0;
}

#pragma opt_propagation off
extern "C" u8 fn_8026E5F8(u8* p, Vec2f* pos) {
    if (!p[0xd64]) {
        if (Player_RequestState(p, 0x38)) {
            f32 y;
            f32 x;
            x = pos->x;
            y = pos->y;
            *(f32*)(p + 0x324) = x;
            *(f32*)(p + 0x328) = y;
            return 1;
        }
    } else {
        if (Player_RequestState(p, 0x13)) {
            f32 y;
            f32 x;
            x = pos->x;
            y = pos->y;
            *(f32*)(p + 0x324) = x;
            *(f32*)(p + 0x328) = y;
            return 1;
        }
    }
    return 0;
}
#pragma opt_propagation reset
extern "C" void fn_802381B8(void*);
extern "C" u8 fn_80241230(void*);
extern "C" u8 Player_IsInState39(void*);
extern "C" s32 Player_GetEquippedItemLevel(void*);
extern "C" u8 fn_8024F5E4(void*);
extern "C" u8 fn_8026EB1C(u8* p, u16 param);
extern "C" u16 Map_GetTerrainAtPosition(Vec2f*, s32);
extern "C" u16 fn_80226998(Vec2f*, s32);
extern "C" u8* gGameContext;
extern "C" u8 gGameSharedState[];
extern Vec2f lbl_8046B9C8[];
// Searches for a valid landing tile in the requested direction and queues the player's move.
extern "C" void fn_8026E68C(u8* moveContext, u16 direction) {
    u8* player;
    fn_802381B8(*(void**)(*(u8**)(moveContext + 4) + 4));
    if (fn_80241230(*(void**)(moveContext + 4))) {
        moveContext[*(s32*)(moveContext + 0x1c) + 0x38] = 1;
        return;
    }
    if (Player_IsInState39(*(void**)(moveContext + 4)) && Player_GetEquippedItemLevel(*(void**)(moveContext + 4)) >= 2) {
        moveContext[*(s32*)(moveContext + 0x1c) + 0x38] = 1;
        return;
    }
    if (!Player_ShouldResolveLink(*(void**)(moveContext + 4)) &&
        (fn_8026EB1C(moveContext, direction) || fn_8024F5E4(*(void**)(moveContext + 4)) || Player_IsInState39(*(void**)(moveContext + 4)) ||
         (gGameContext[0x7f] && *(s32*)(gGameSharedState + SHARED_STAGE) == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1))) {
        Vec2f landingPos;
        landingPos.x = *(f32*)(moveContext + 8);
        landingPos.y = *(f32*)(moveContext + 0xc);
        if (direction == 0x12 || direction == 0x13) {
            landingPos.y += 16.0f;
        }
        bool foundLanding = false;
        do {
            landingPos.x += lbl_8046B9C8[direction - 0x10].x;
            landingPos.y += lbl_8046B9C8[direction - 0x10].y;
            s32 room = *(s32*)(*(u8**)(moveContext + 4) + 0x3b4);
            u8* area = GetAreaManager();
            HitRect* bounds = (room < 8) ? (HitRect*)(area + 0xcc) : (HitRect*)(area + 0xdc);
            if (!rectContains(*bounds, &landingPos)) {
                break;
            }
            u16 tileKind = Map_GetTerrainAtPosition(&landingPos, *(s32*)(*(u8**)(moveContext + 4) + 0x3b4));
            if (tileKind == 0 || tileKind == 3 || tileKind == 0xd || tileKind == 0x39 || tileKind == 0x3a) {
                foundLanding = true;
            }
        } while (!foundLanding);
        if (!foundLanding) {
            if (direction == 0x12 || direction == 0x13) {
                landingPos.x = *(f32*)(moveContext + 8);
                landingPos.y = *(f32*)(moveContext + 0xc);
                do {
                    landingPos.x += lbl_8046B9C8[direction - 0x10].x;
                    landingPos.y += lbl_8046B9C8[direction - 0x10].y;
                    s32 room = *(s32*)(*(u8**)(moveContext + 4) + 0x3b4);
                    u8* area = GetAreaManager();
                    HitRect* bounds = (room < 8) ? (HitRect*)(area + 0xcc) : (HitRect*)(area + 0xdc);
                    if (!rectContains(*bounds, &landingPos)) {
                        return;
                    }
                    u16 tileKind = Map_GetTerrainAtPosition(&landingPos, *(s32*)(*(u8**)(moveContext + 4) + 0x3b4));
                    if (tileKind == 0 || tileKind == 3 || tileKind == 0xd || tileKind == 0x39 || tileKind == 0x3a) {
                        foundLanding = true;
                    }
                } while (!foundLanding);
            } else {
                return;
            }
        }
        landingPos.x = 8.0f + (f32)((u32)(s32)landingPos.x & ~0xf);
        landingPos.y = 8.0f + (f32)((u32)(s32)landingPos.y & ~0xf);
        if (fn_80226998(&landingPos, *(s32*)(*(u8**)(moveContext + 4) + 0x3b4)) == 0x17e) {
            landingPos.x += 8.0f;
        } else if (fn_80226998(&landingPos, *(s32*)(*(u8**)(moveContext + 4) + 0x3b4)) == 0x17f) {
            landingPos.x -= 8.0f;
        }
        player = *(u8**)(moveContext + 4);
        bool queuedMove;
        if (!player[0xd64]) {
            if (Player_RequestState(player, 0x38)) {
                *(f32*)(player + 0x324) = landingPos.x;
                *(f32*)(player + 0x328) = landingPos.y;
                queuedMove = true;
                goto moveResult;
            }
        } else {
            if (Player_RequestState(player, 0x13)) {
                *(f32*)(player + 0x324) = landingPos.x;
                *(f32*)(player + 0x328) = landingPos.y;
                queuedMove = true;
                goto moveResult;
            }
        }
        queuedMove = false;
    moveResult:
        if (queuedMove && direction == 0x11) {
            (*(u8**)(moveContext + 4))[0x441] = 1;
        }
    } else {
        moveContext[*(s32*)(moveContext + 0x1c) + 0x38] = 1;
    }
}

extern "C" u8 Player_IsPushing(void*);
extern "C" u8 fn_8026EB1C(u8* p, u16 param) {
    if (!Player_IsPushing(*(void**)(p + 4))) {
        return 0;
    }
    switch (param) {
    case 0x10:
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 3;
    case 0x11:
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 2;
    case 0x12:
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 1;
    case 0x13:
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 0;
    case 0x14:
        if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 3) {
            return 1;
        }
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 1;
    case 0x15:
        if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 3) {
            return 1;
        }
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 0;
    case 0x16:
        if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 2) {
            return 1;
        }
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 1;
    case 0x17:
        if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 2) {
            return 1;
        }
        return *(s32*)(*(u8**)(p + 4) + 0x3dc) == 0;
    }
    return 0;
}

extern "C" s32 GetPtrField_0x4(void*);
#pragma opt_propagation off
extern "C" void fn_8026EC88(u8* p, s32 param) {
    JGeometry::TVec3<f32> pos;
    *(s32*)(p + 0xac) = 1;
    if (param != GetPtrField_0x4(*(void**)(p + 4))) {
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
        return;
    }
    bool ok;
    s32 dir;
    if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
        JGeometry::TVec3<f32> off;
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(p + 8);
        JGeometry::TVec3<f32>* o = &lbl_8046B998[*(s32*)(*(u8**)(p + 4) + 0x3dc)];
        off.x = o->x;
        off.y = o->y;
        off.z = o->z;
        v.add(off);
        u16 t = getMapCellType(&v, *(s32*)(*(u8**)(p + 4) + 0x3b4));
        if (t == 0 || t == 2 || t == 0x50) {
            ok = true;
        } else {
            ok = false;
        }
    } else {
        ok = false;
    }
    if (ok) {
        pos = *(JGeometry::TVec3<f32>*)(p + 8);
        pos.z = lbl_80540228;
        s32 idx;
        void* id;
        u8* a = *(u8**)(p + 4);
        idx = *(s32*)(a + 0x3dc);
        id = Actor_CreateByID(GetActorPool(), 0x424c434b, *(s32*)(a + 0x3b4), &pos, ((idx & 3) << 2) | (((param + 1) & 7) << 4), -1, -1);
        if (getMapCellType(&pos, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
            if (ActorPool_GetByHandle(GetActorPool(), id) != 0) {
                *(void**)(*(u8**)(p + 4) + 0xd94) = id;
            }
        }
        return;
    }
    p[*(s32*)(p + 0x1c) + 0x38] = 1;
}
extern "C" void fn_8026EE60(u8* p) {
    JGeometry::TVec3<f32> pos;
    *(s32*)(p + 0xac) = 1;
    bool ok;
    s32 dir;
    if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
        JGeometry::TVec3<f32> off;
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(p + 8);
        JGeometry::TVec3<f32>* o = &lbl_8046B998[*(s32*)(*(u8**)(p + 4) + 0x3dc)];
        off.x = o->x;
        off.y = o->y;
        off.z = o->z;
        v.add(off);
        u16 t = getMapCellType(&v, *(s32*)(*(u8**)(p + 4) + 0x3b4));
        if (t == 0 || t == 2 || t == 0x50) {
            ok = true;
        } else {
            ok = false;
        }
    } else {
        ok = false;
    }
    if (ok) {
        pos = *(JGeometry::TVec3<f32>*)(p + 8);
        pos.z = lbl_80540228;
        void* id;
        u8* a = *(u8**)(p + 4);
        id = (void*)*(s32*)(a + 0x3dc);
        id = Actor_CreateByID(GetActorPool(), 0x424c434b, *(s32*)(a + 0x3b4), &pos, ((s32)id & 3) << 2, -1, -1);
        if (getMapCellType(&pos, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
            if (ActorPool_GetByHandle(GetActorPool(), id) != 0) {
                *(void**)(*(u8**)(p + 4) + 0xd94) = id;
            }
        }
        return;
    }
    p[*(s32*)(p + 0x1c) + 0x38] = 1;
}
extern "C" void fn_8026F000(u8* p) {
    JGeometry::TVec3<f32> pos;
    if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 1) {
        *(s32*)(p + 0xac) = 1;
        bool ok;
        s32 dir;
        if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
            JGeometry::TVec3<f32> off;
            JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(p + 8);
            JGeometry::TVec3<f32>* o = &lbl_8046B998[*(s32*)(*(u8**)(p + 4) + 0x3dc)];
            off.x = o->x;
            off.y = o->y;
            off.z = o->z;
            v.add(off);
            u16 t = getMapCellType(&v, *(s32*)(*(u8**)(p + 4) + 0x3b4));
            if (t == 0 || t == 2 || t == 0x50) {
                ok = true;
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
        if (ok) {
            pos = *(JGeometry::TVec3<f32>*)(p + 8);
            pos.z = lbl_80540228;
            void* id;
            u8* a = *(u8**)(p + 4);
            id = (void*)*(s32*)(a + 0x3dc);
            id = Actor_CreateByID(GetActorPool(), 0x424c434b, *(s32*)(a + 0x3b4), &pos, ((s32)id & 3) << 2, -1, -1);
            if (getMapCellType(&pos, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
                if (ActorPool_GetByHandle(GetActorPool(), id) != 0) {
                    *(void**)(*(u8**)(p + 4) + 0xd94) = id;
                }
            }
            return;
        }
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    } else {
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    }
}
#pragma opt_propagation off
extern "C" void fn_8026F1C4(u8* p) {
    JGeometry::TVec3<f32> pos;
    if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 0) {
        *(s32*)(p + 0xac) = 1;
        bool ok;
        s32 dir;
        if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
            JGeometry::TVec3<f32> off;
            JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(p + 8);
            JGeometry::TVec3<f32>* o = &lbl_8046B998[*(s32*)(*(u8**)(p + 4) + 0x3dc)];
            off.x = o->x;
            off.y = o->y;
            off.z = o->z;
            v.add(off);
            u16 t = getMapCellType(&v, *(s32*)(*(u8**)(p + 4) + 0x3b4));
            if (t == 0 || t == 2 || t == 0x50) {
                ok = true;
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
        if (ok) {
            pos = *(JGeometry::TVec3<f32>*)(p + 8);
            pos.z = lbl_80540228;
            void* id;
            u8* a = *(u8**)(p + 4);
            id = (void*)*(s32*)(a + 0x3dc);
            id = Actor_CreateByID(GetActorPool(), 0x424c434b, *(s32*)(a + 0x3b4), &pos, ((s32)id & 3) << 2, -1, -1);
            if (getMapCellType(&pos, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
                if (ActorPool_GetByHandle(GetActorPool(), id) != 0) {
                    *(void**)(*(u8**)(p + 4) + 0xd94) = id;
                }
            }
            return;
        }
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    } else {
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    }
}
#pragma opt_propagation reset
extern "C" void fn_8026F388(u8* p) {
    JGeometry::TVec3<f32> pos;
    if (*(s32*)(*(u8**)(p + 4) + 0x3dc) == 2) {
        *(s32*)(p + 0xac) = 1;
        bool ok;
        s32 dir;
        if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
            JGeometry::TVec3<f32> off;
            JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(p + 8);
            JGeometry::TVec3<f32>* o = &lbl_8046B998[*(s32*)(*(u8**)(p + 4) + 0x3dc)];
            off.x = o->x;
            off.y = o->y;
            off.z = o->z;
            v.add(off);
            u16 t = getMapCellType(&v, *(s32*)(*(u8**)(p + 4) + 0x3b4));
            if (t == 0 || t == 2 || t == 0x50) {
                ok = true;
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
        if (ok) {
            pos = *(JGeometry::TVec3<f32>*)(p + 8);
            pos.z = lbl_80540228;
            void* id;
            u8* a = *(u8**)(p + 4);
            id = (void*)*(s32*)(a + 0x3dc);
            id = Actor_CreateByID(GetActorPool(), 0x424c434b, *(s32*)(a + 0x3b4), &pos, ((s32)id & 3) << 2, -1, -1);
            if (getMapCellType(&pos, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
                if (ActorPool_GetByHandle(GetActorPool(), id) != 0) {
                    *(void**)(*(u8**)(p + 4) + 0xd94) = id;
                }
            }
            return;
        }
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    } else {
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    }
}
extern "C" void fn_8026F54C(u8* p) {
    JGeometry::TVec3<f32> cp;
    u8* pl = *(u8**)(p + 4);
    if (*(s32*)(pl + 0x3dc) == 3) {
        *(s32*)(p + 0xac) = 1;
        s32 dir;
        bool ok;
        if (Player_IsPushing(*(void**)(p + 4)) && (dir = *(s32*)(*(u8**)(p + 4) + 0x3dc), *(s32*)(p + 0x1c) == dir) && ((s32 (*)(void*))Player_GetPushedActorHandle)(*(void**)(p + 4)) < 0) {
            JGeometry::TVec3<f32> off;
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 8);
            u8* pl2 = *(u8**)(p + 4);
            JGeometry::TVec3<f32>& src = lbl_8046B998[*(s32*)(pl2 + 0x3dc)];
            off.x = src.x;
            off.y = src.y;
            off.z = src.z;
            pos += off;
            u16 r = getMapCellType(&pos, *(s32*)(pl2 + 0x3b4));
            if (r == 0 || r == 2 || r == 0x50) {
                ok = true;
            } else {
                ok = false;
            }
        } else {
            ok = false;
        }
        if (ok) {
            void* act;
            s32 idx;
            u8* a;
            cp = *(JGeometry::TVec3<f32>*)(p + 8);
            cp.z = lbl_80540228;
            a = *(u8**)(p + 4);
            idx = *(s32*)(a + 0x3dc);
            void* mgr = GetActorPool();
            act = Actor_CreateByID(mgr, 0x424c434b, *(s32*)(a + 0x3b4), &cp, (idx & 3) << 2, -1, -1);
            if (getMapCellType(&cp, *(s32*)(*(u8**)(p + 4) + 0x3b4)) != 0x50) {
                if (ActorPool_GetByHandle(GetActorPool(), act)) {
                    *(void**)(*(u8**)(p + 4) + 0xd94) = act;
                }
            }
            return;
        }
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    } else {
        p[*(s32*)(p + 0x1c) + 0x38] = 1;
    }
}
#pragma opt_propagation reset

// Resets all per-direction terrain/hazard collision flags, push timers, offsets, and
// the owning player's 5x16 room-rect hit table (+0xef0) back to their initial state.
extern "C" void PlayerMapCollision_Reset(u8* collision) {
    enum {
        COL_PLAYER_PTR = 0x04,
        COL_OFFSET_X = 0x14,
        COL_OFFSET_Y = 0x18,
        COL_PROBE_DIR = 0x1c,
        COL_OPEN_FLOOR_HITS = 0x20,
        COL_HIT_FLAGS_28 = 0x28,
        COL_HIT_FLAGS_30 = 0x30,
        COL_SOLID_WALL_HITS = 0x38,
        COL_PREV_HIT_FLAGS_48 = 0x40,
        COL_HIT_FLAGS_48 = 0x48,
        COL_TILE_20_HITS = 0x50,
        COL_TILE_02_HITS = 0x58,
        COL_TILE_60_HITS = 0x60,
        COL_PIT_HITS = 0x68,
        COL_HIT_FLAGS_70 = 0x70,
        COL_WATER_HITS = 0x78,
        COL_HIT_FLAGS_80 = 0x80,
        COL_HAZARD_PIT_HITS = 0x88,
        COL_FLAG_98 = 0x98,
        COL_FLAG_99 = 0x99,
        COL_FLAG_9A = 0x9a,
        COL_WALL_PUSH_TIMER = 0xa0,
        COL_WALL_RELEASE_TIMER = 0xa4,
        COL_FIELD_A8 = 0xa8,
        COL_BLOCK_PUSH_FLAG = 0xac,
        COL_FIELD_B0 = 0xb0,
        COL_FLAG_B4 = 0xb4,
        COL_PREV_FLAG_B4 = 0xb5,
        COL_FLAG_B6 = 0xb6,
        COL_FLAG_B7 = 0xb7,
        COL_LEDGE_FLAG = 0xb8,
        COL_FLAG_B9 = 0xb9,
        COL_FLAG_BA = 0xba,
        COL_FIELD_BC = 0xbc,
        PLAYER_ROOM_RECT_HITS = 0xef0,
        DIR_COUNT = 8,
        HIT_GROUP_COUNT = 5,
        HIT_GROUP_SLOTS = 16
    };

    s32 i;
    u32 slot;
    for (i = 0; i < DIR_COUNT; i++) {
        collision[COL_HIT_FLAGS_48 + i] = 0;
        collision[COL_HIT_FLAGS_30 + i] = 0;
    }
    collision[COL_FLAG_B4] = 0;
    collision[COL_FLAG_B6] = 0;
    for (i = 0; i < DIR_COUNT; i++) {
        collision[COL_PREV_HIT_FLAGS_48 + i] = collision[COL_HIT_FLAGS_48 + i];
        collision[COL_HIT_FLAGS_48 + i] = 0;
        collision[COL_HIT_FLAGS_30 + i] = 0;
    }
    for (i = 0; i < HIT_GROUP_COUNT; i++) {
        for (slot = 0; slot < HIT_GROUP_SLOTS; slot++) {
            *(s32*)(*(u8**)(collision + COL_PLAYER_PTR) + i * 0x40 + slot * 4 + PLAYER_ROOM_RECT_HITS) = -1;
        }
    }
    collision[COL_PREV_FLAG_B4] = collision[COL_FLAG_B4];
    collision[COL_FLAG_B4] = 0;
    collision[COL_FLAG_B6] = 0;
    collision[COL_FLAG_B7] = 0;
    collision[COL_LEDGE_FLAG] = 0;
    collision[COL_FLAG_B9] = 0;
    collision[COL_FLAG_BA] = 0;
    *(s32*)(collision + COL_BLOCK_PUSH_FLAG) = 0;
    collision[COL_FLAG_9A] = 0;
    *(s32*)(collision + COL_PROBE_DIR) = 0;
    for (i = 0; i < DIR_COUNT; i++) {
        collision[i + COL_OPEN_FLOOR_HITS] = 0;
        collision[i + COL_HIT_FLAGS_28] = 0;
        collision[i + COL_SOLID_WALL_HITS] = 0;
        collision[i + COL_TILE_20_HITS] = 0;
        collision[i + COL_TILE_02_HITS] = 0;
        collision[i + COL_TILE_60_HITS] = 0;
        collision[i + COL_PIT_HITS] = 0;
        collision[i + COL_HIT_FLAGS_70] = 0;
        collision[i + COL_WATER_HITS] = 0;
        collision[i + COL_HIT_FLAGS_80] = 0;
        collision[i + COL_HAZARD_PIT_HITS] = 0;
    }
    collision[COL_FLAG_98] = 0;
    collision[COL_FLAG_99] = 0;
    *(s32*)(collision + COL_WALL_PUSH_TIMER) = 0;
    *(s32*)(collision + COL_WALL_RELEASE_TIMER) = 0;
    *(s32*)(collision + COL_FIELD_A8) = 0;
    *(s32*)(collision + COL_FIELD_BC) = 0;
    *(s32*)(collision + COL_FIELD_B0) = 0;
    *(s32*)(collision + COL_BLOCK_PUSH_FLAG) = 0;
    *(f32*)(collision + COL_OFFSET_X) = 0.0f;
    *(f32*)(collision + COL_OFFSET_Y) = 0.0f;
}

struct Obj8026F998 {
    void* vtbl;
    void* m4;
};

extern "C" Obj8026F998* fn_8026F998(Obj8026F998* o, s16 flag) {
    if (o) {
        o->vtbl = lbl_804A71A8;
        o->m4 = 0;
        if (flag > 0) {
            __dl__FPv(o);
        }
    }
    return o;
}

extern "C" void fn_8026F9E8(Obj8026F998* o, void* p) {
    o->vtbl = lbl_804A71A8;
    o->m4 = p;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
