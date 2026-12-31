#include "Game/WaveController.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/WaveTileState.h"



struct WaveSubBase { u8 pad[8]; };
struct WaveSub : WaveSubBase {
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
    virtual void release(s32 how);
};

// Actor virtual slot 7 (vtable +0x24): start/activate.
struct ActorVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void activate();
};

// Message sink at mpSub (vtable at +8), slot 3 (vtable +0x14) takes a message id.
struct WaveMsgSink : WaveSubBase {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void post(u32* msg);
};

struct WaveOwner {
    void* vtbl;
    void* mpSub;
};

extern char lbl_804A7C98[];
extern void* lbl_8053AC98;
extern char* gGraphicsMgr;
// Offsets of the background animation frames in their tile data.
static const u16 sBgAnimFrameOffsets[16] = {
    0x0000, 0x0400, 0x0800, 0x0c00, 0x1000, 0x1400, 0x1800, 0x1c00,
    0x2000, 0x2400, 0x2800, 0x2c00, 0x3000, 0x3400, 0x3800, 0x3c00,
};
static const u32 lbl_8046C4C8[16] = {15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
// One tile to the right, left, down and up.
static const f32 sWaveNeighborOffsets[4][2] = {{16.0f, 0.0f}, {-16.0f, 0.0f}, {0.0f, 16.0f}, {0.0f, -16.0f}};
// 4x4 tile blocks, lower and upper layer.
static const u16 sWaveLowerTileBlocks[3][20] = {
    {0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0,
     0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0, 0x1b0},
    {0x1b0, 0x1e1, 0x1e2, 0x1b0, 0x1b0, 0x1f1, 0x1f2, 0x1b0,
     0x1fc, 0x1fd, 0x1fe, 0x1ff, 0x20c, 0x20d, 0x20e, 0x20f},
    {0x1b0, 0x04a, 0x04a, 0x1b0, 0x1b0, 0x04a, 0x04a, 0x1b0,
     0x04b, 0x04a, 0x04a, 0x04c, 0x1b0, 0x04d, 0x04d, 0x1b0},
};
static const u16 sWaveUpperTileBlocks[3][20] = {
    {0},
    {0x1d0, 0x1d1, 0x1d2, 0x1d3, 0x1e0, 0x1e1, 0x1e2, 0x1e3,
     0x1f0, 0x1f1, 0x1f2, 0x1f3, 0x200, 0x201, 0x202, 0x203},
    {0},
};
// Frame timers of the animated background tiles (lbl_8053AC98).
struct BgTileAnim {
    u8 unk_0x0[8];
    s32 layerBTimer; // frames until the next bg_anim_b frame
    s32 layerBFrame; // steps by 2, wraps at 16
    u8 unk_0x10[8];
    s32 layerTimer;  // frames until the next bg_anim frame
    s32 layerFrame;  // wraps at 8 (4 on some stages)
};

static const char sBgAnimBSch[] = "bg_anim_b_sch.bin";
static const char sBgAnimSch[] = "bg_anim_sch.bin";
extern "C" s32 Map_GetTileIndexAtPosition(JGeometry::TVec2<f32>* pos, s32 room);
extern "C" void MapData_SetTile(void* mgr, u32 room, s32 idx, u16 value);

extern "C" void* GetAreaManager(void);
class Actor {
public:
    void detach();
};
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, void*);
extern "C" void fn_802D782C(void* mgr, s32 v);
extern "C" s32 fn_802D4C10(void* mgr, u32 room, u16 v);
extern "C" void fn_802D7D00(void* mgr, u32 room, s32 idx, s32 v);
extern "C" u16 MapData_GetTile(void* mgr, u32 room, s32 idx);
extern "C" void fn_802D7970(void* p, s32 v);
extern "C" void fn_80226CA8(s32, u32, JGeometry::TVec3<f32>*);
extern "C" u8 fn_802D6AC4(void*, s32);
extern "C" void fn_802D6B24(void*, s32, s32);
extern f32 lbl_80540784, lbl_80540788, lbl_8054078C, lbl_80540794;
extern "C" void fn_80138B7C(void* p);
extern "C" void* GetPlayerPosition(void* p);
typedef s32 PlayerSlotArg;
extern "C" u32 fn_802A0800(char* self, PlayerSlotArg p3, u32 room);
extern void* gGameContext;
extern u16 gTerrainByTileId[];
extern "C" u16 getMapCellType(JGeometry::TVec2<f32>* pos, s32 flag);
extern "C" void SpawnParticleEffect(u32 room, JGeometry::TVec2<f32>* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f);
extern "C" void* Actor_CreateByID(void* mgr, u32 id, u32 room, JGeometry::TVec2<f32>* pos, s32 a, s32 b, s32 c);
extern f32 lbl_80540790;
extern "C" void PlayPlayerSoundByIndex(s32 h, s32 id);
extern "C" void PlayMenuSound(void* p, s32 a, s32 b);
extern void* gSoundMgr;
// Shared tail of the fn_802A02A8 tile cases: re-tile pos with value, then refresh.
static inline s32 fn_802A02A8_Refresh(JGeometry::TVec2<f32>* pos, u32 room, u16 value, s32 p3) {
    JGeometry::TVec2<f32> t = *pos;
    void* mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)((u8*)mgr + 0x20), value);
    s32 idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
        PlayPlayerSoundByIndex(p3, 0x20007);
    }
    return idx;
}

static inline void fn_8029E9EC_sub(const JGeometry::TVec2<f32>* pos, s32 room, u16 param) {
    JGeometry::TVec2<f32> t;
    t.y=pos->y;
    t.x=pos->x;
    void* mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    s32 tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, param);
    s32 idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
    }
}
static inline void WaveCopyPos(JGeometry::TVec2<f32>& dst, const f32 x, const f32 y);
// Same as fn_802A3164_sub for the tile under an actor that gets removed (refresh flag 0).
static inline void fn_802A3164_clear(const volatile JGeometry::TVec2<f32>* pos, s32 room, u16 param) {
    s32 idx;
    s32 tile;
    void* mgr;
    JGeometry::TVec2<f32> t;
    f32 y, x;
    y = pos->y;
    x = pos->x;
    t.y = y;
    t.x = x;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, param);
    idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 0);
    }
}
static inline void fn_802A3164_sub(const volatile JGeometry::TVec2<f32>* pos, s32 room, u16 param, s32 flag) {
    void* mgr;
    s32 idx;
    s32 tile;
    JGeometry::TVec2<f32> t;
    f32 y, x;
    y = pos->y;
    x = pos->x;
    t.y = y;
    t.x = x;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, param);
    idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, flag);
    }
}
static inline void WaveCopyPos(JGeometry::TVec2<f32>& dst, const f32 x, const f32 y) {
    dst.y = y;
    dst.x = x;
}

static inline void WaveRetileAt(const JGeometry::TVec2<f32>* pos, s32 room, u16 param) {
    s32 idx;
    s32 tile;
    void* mgr;
    JGeometry::TVec2<f32> t;
    WaveCopyPos(t, pos->x, pos->y);
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, param);
    idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
    }
}

// Sets the tile under pos to `value` and refreshes it, remembering its index in the manager.
static inline void WaveMgrSetTile(char* mgr, JGeometry::TVec2<f32>* pos, s32 room, u16 value) {
    *(s32*)(mgr + 0x20) = Map_GetTileIndexAtPosition(pos, room & 0xfe);
    s32 tile = *(s32*)(mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, value);
    s32 idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
    }
}

static inline void WaveMgrSetTileAt(const JGeometry::TVec2<f32>* pos, s32 room, u16 value) {
    JGeometry::TVec2<f32> t;
    WaveCopyPos(t, pos->x, pos->y);
    WaveMgrSetTile((char*)lbl_8053AC98, &t, room, value);
}

// Sets the tile under pos to `value` and refreshes it.
static inline void WaveSetTile(const JGeometry::TVec2<f32>* pos, s32 room, u32 value) {
    void* mgr;
    s32 tile;
    JGeometry::TVec2<f32> t;
    t.y = pos->y;
    t.x = pos->x;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, value);
    tile = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (tile != -1) {
        fn_802D7D00(GetAreaManager(), room, tile, 1);
    }
}

// Same, with the tile declared before the manager (the order decides their registers).
static inline void WaveSetTile2(const JGeometry::TVec2<f32>* pos, s32 room, u32 value) {
    s32 tile;
    void* mgr;
    JGeometry::TVec2<f32> t;
    t.y = pos->y;
    t.x = pos->x;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, value);
    tile = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (tile != -1) {
        fn_802D7D00(GetAreaManager(), room, tile, 1);
    }
}

// Same, at the given coordinates.
static inline void WaveSetTileXY(f32 x, f32 y, s32 room, u16 value) {
    s32 idx;
    void* mgr;
    s32 tile;
    JGeometry::TVec2<f32> t;
    t.y = y;
    t.x = x;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, value);
    idx = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
    }
}

static inline void WaveCopyBounds(JGeometry::TBox2f& dst, const JGeometry::TBox2f& src) { dst=src; }

static inline void WaveLiftRetile(const JGeometry::TVec3<f32>* pos, u32 room, u16 value, s32 flag) {
    JGeometry::TVec2<f32> t;
    s32 tile;
    void* mgr;
    t.x=pos->x; t.y=pos->y;
    mgr=lbl_8053AC98;
    *(s32*)((u8*)mgr+0x20)=Map_GetTileIndexAtPosition(&t,room&0xfe);
    tile=*(s32*)((u8*)mgr+0x20);
    fn_802D782C(GetAreaManager(),1);
    MapData_SetTile(*(void**)(gGraphicsMgr+0x20),room,tile,value);
    s32 n=fn_802D4C10(GetAreaManager(),room,(u16)*(s32*)((u8*)mgr+0x20));
    if(n!=-1)fn_802D7D00(GetAreaManager(),room,n,flag);
}

// Sets the tile under pos to `value` and refreshes it with `flag`.
static inline void WaveLiftRetileAt(const JGeometry::TVec3<f32>* pos, s32 room, u16 value, s32 flag) {
    JGeometry::TVec2<f32> t;
    s32 tile;
    void* mgr;
    t.x = pos->x;
    t.y = pos->y;
    mgr = lbl_8053AC98;
    *(s32*)((u8*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, room & 0xfe);
    tile = *(s32*)((u8*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tile, value);
    s32 n = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)((u8*)mgr + 0x20));
    if (n != -1) {
        fn_802D7D00(GetAreaManager(), room, n, flag);
    }
}

// Same, with the tile picked in the area's base room `area` (room & ~1 there).
static inline void WaveLiftRetileIn(const JGeometry::TVec3<f32>* pos, s32 area, u32 room, u16 value, s32 flag) {
    JGeometry::TVec2<f32> t;
    s32 tile;
    void* mgr;
    t.x=pos->x; t.y=pos->y;
    mgr=lbl_8053AC98;
    *(s32*)((u8*)mgr+0x20)=Map_GetTileIndexAtPosition(&t,area&0xfe);
    tile=*(s32*)((u8*)mgr+0x20);
    fn_802D782C(GetAreaManager(),1);
    MapData_SetTile(*(void**)(gGraphicsMgr+0x20),room,tile,value);
    s32 n=fn_802D4C10(GetAreaManager(),room,(u16)*(s32*)((u8*)mgr+0x20));
    if(n!=-1)fn_802D7D00(GetAreaManager(),room,n,flag);
}

// Bounds of the screen `room` is on: the TV's (rooms 0-7) or a GBA's.
static inline JGeometry::TBox2f* WaveScreenBounds(void* areaMgr, u32 room) {
    JGeometry::TBox2f* bounds;
    if ((s32)room < 8) {
        bounds = (JGeometry::TBox2f*)((u8*)areaMgr + 0xcc);
    } else {
        bounds = (JGeometry::TBox2f*)((u8*)areaMgr + 0xdc);
    }
    return bounds;
}

// Replaces the room-0 tile at pos with tile `value` and refreshes it.
static inline void SetTile0(JGeometry::TVec2<f32>* pos, u16 value) {
    JGeometry::TVec2<f32> t;
    f32 y = pos->y;
    f32 x = pos->x;
    t.y = y;
    t.x = x;
    void* mgr = lbl_8053AC98;
    *(s32*)((char*)mgr + 0x20) = Map_GetTileIndexAtPosition(&t, 0);
    s32 idx = *(s32*)((char*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), 0, idx, value);
    s32 n = fn_802D4C10(GetAreaManager(), 0, (u16)*(s32*)((char*)mgr + 0x20));
    if (n != -1) {
        fn_802D7D00(GetAreaManager(), 0, n, 1);
    }
}

// Sets tile `idx` of room to `value` and refreshes it.
static inline void SetTileAt(u32 room, s32 idx, u16 value) {
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, value);
    idx = fn_802D4C10(GetAreaManager(), room, idx);
    if (idx != -1) {
        fn_802D7D00(GetAreaManager(), room, idx, 1);
    }
}

// Tile maps are 2x2 screens of 16x16 tiles: stepping off a screen's edge lands on the next one.
static inline s32 NextTileRow(s32 tile) {
    s32 next = tile + 0x10;
    if ((tile & 0x100) != (next & 0x100)) {
        next = tile + 0x110;
    }
    return next;
}

// Same as PutTileBlock, with the caller's counters.
static inline void PutTileBlockLower(u32 room, s32& rowTile, const u16* src, s32& i, s32& j, s32& column, s32& start) {
    const u16* row;
    const u16* cursor;
    u16 value;

    start = rowTile;
    row = src;
    for (i = 0; i < 4; i++) {
        column = rowTile;
        cursor = row;
        for (j = 0; j < 4; j++) {
            value = *cursor;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, column, value);
            column++;
            if ((column & 0xf) == 0) {
                column += 0xf0;
            }
            cursor++;
        }
        rowTile = NextTileRow(rowTile);
        row += 4;
    }
}

// Same as PutTileBlockLower, returning the block's first tile.
static inline void PutTileBlockFrom(u32 room, s32& rowTile, u16*& row, s32& i, s32& j, s32& column, s32& start) {
    const u16* cursor;
    u16 value;

    start = rowTile;
    for (i = 0; i < 4; i++) {
        column = rowTile;
        cursor = row;
        for (j = 0; j < 4; j++) {
            value = *cursor;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, column, value);
            column++;
            if ((column & 0xf) == 0) {
                column += 0xf0;
            }
            cursor++;
        }
        rowTile = NextTileRow(rowTile);
        row += 4;
    }
}

// Writes a 4x4 block of tiles from `row` into room, starting at rowTile.
static inline void PutTileBlock(u32 room, s32 startTile, const u16* src) {
    s32 j;
    s32 i;
    s32 column;
    s32 rowTile = startTile;
    const u16* row = src;
    const u16* cursor;
    u16 value;

    for (i = 0; i < 4; i++) {
        column = rowTile;
        cursor = row;
        for (j = 0; j < 4; j++) {
            value = *cursor;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, column, value);
            column++;
            if ((column & 0xf) == 0) {
                column += 0xf0;
            }
            cursor++;
        }
        rowTile = NextTileRow(rowTile);
        row += 4;
    }
}




extern "C" void fn_8029D898(void* a, s32 b) {
    s32 v = *(s32*)((char*)GetAreaManager() + 0x34);
    fn_802D7970(GetAreaManager(), b);
    fn_80138B7C(gGameContext);
    fn_802D7970(GetAreaManager(), v);
}

#pragma opt_propagation off
#pragma opt_common_subs on
// Write both 4x4 tile blocks, starting the lower layer one row below the upper layer.
extern "C" void WaveMgr_SetTileBlock(void* waveMgr, JGeometry::TVec2<f32>* position, s32 room, s32 layerOffset, s32 pattern) {
    s32 lowerRowStart;
    const u16* lowerRow;
    s32 lowerTileIndex;
    s32 lowerCol;
    u16 lowerTileId;
    u32 lowerMap;
    const u16* lowerCursor;
    s32 lowerRowIndex;
    s32 upperRowStart;
    const u16* upperRow;
    const u16* upperCursor;
    u16 upperTileId;
    u32 upperMap;
    u32 patternOffset;
    s32 upperTileIndex;
    s32 upperRowIndex;
    s32 upperCol;
    s32 firstTile;
    void* areaMgr = GetAreaManager();
    JGeometry::TBox2f* bounds;
    JGeometry::TBox2f roomBounds;
    s32 localX;
    s32 localY;

    if ((room & 0xfe) < 8) {
        bounds = (JGeometry::TBox2f*)((u8*)areaMgr + 0xcc);
    } else {
        bounds = (JGeometry::TBox2f*)((u8*)areaMgr + 0xdc);
    }
    roomBounds = *bounds;
    localX = (s32)(position->x - roomBounds.i.x);
    localY = (s32)(position->y - roomBounds.i.y);
    if (localX < 0) {
        localX = 0;
    } else if (localX >= WAVE_MAP_SIZE_PIXELS) {
        localX = WAVE_MAP_SIZE_PIXELS - 1;
    }
    if (localY < 0) {
        localY = 0;
    } else if (localY >= WAVE_MAP_SIZE_PIXELS) {
        localY = WAVE_MAP_SIZE_PIXELS - 1;
    }
    upperMap = room + layerOffset;
    upperRowStart = (((localY - 0x30) & 0x100) << 1) | ((localX - 0x10) & 0x100) | ((localY - 0x30) & 0xf0) | (((localX - 0x10) >> 4) & 0xf);
    patternOffset = pattern * sizeof(sWaveUpperTileBlocks[0]);
    firstTile = upperRowStart;
    upperRow = (const u16*)((const u8*)sWaveUpperTileBlocks + patternOffset);
    for (upperRowIndex = 0; upperRowIndex < WAVE_BLOCK_SIDE; upperRowIndex++) {
        upperTileIndex = upperRowStart;
        upperCursor = upperRow;
        for (upperCol = 0; upperCol < WAVE_BLOCK_SIDE; upperCol++) {
            upperTileId = *upperCursor;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), upperMap, upperTileIndex, upperTileId);
            upperTileIndex++;
            if ((upperTileIndex & 0xf) == 0) {
                upperTileIndex += 0xf0;
            }
            upperCursor++;
        }
        upperRowStart = NextTileRow(upperRowStart);
        upperRow += WAVE_BLOCK_SIDE;
    }
    lowerRowStart = firstTile + 0x10;
    if ((firstTile & 0x100) != (lowerRowStart & 0x100)) {
        lowerRowStart = firstTile + 0x110;
    }
    lowerMap = room;
    lowerRow = (const u16*)((const u8*)sWaveLowerTileBlocks + patternOffset);
    for (lowerRowIndex = 0; lowerRowIndex < WAVE_BLOCK_SIDE; lowerRowIndex++) {
        lowerTileIndex = lowerRowStart;
        lowerCursor = lowerRow;
        for (lowerCol = 0; lowerCol < WAVE_BLOCK_SIDE; lowerCol++) {
            lowerTileId = *lowerCursor;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), lowerMap, lowerTileIndex, lowerTileId);
            lowerTileIndex++;
            if ((lowerTileIndex & 0xf) == 0) {
                lowerTileIndex += 0xf0;
            }
            lowerCursor++;
        }
        lowerRowStart = NextTileRow(lowerRowStart);
        lowerRow += WAVE_BLOCK_SIDE;
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation off
extern "C" void fn_8029DB2C(void* p, u32 a, u32 room, s32 flag, u32 v1, u32 v2, u32 v3, u32 v4, u16 v5, u16 v6) {
    u32 a1;
    u32 n;
    u32 a0;
    if (flag == 0) {
        a0 = a;
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, (u16)v1);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, (u16)v2);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, (u16)v3);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, (u16)v4);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, v5);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a0, room, v6);
    } else {
        a1 = a;
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, room, (u16)v1);
        n = room + 0x10;
        if ((s32)(room & 0x100) != (s32)(n & 0x100)) {
            n = room + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, n, (u16)v2);
        room = n + 0x10;
        if ((s32)(n & 0x100) != (s32)(room & 0x100)) {
            room = n + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, room, (u16)v3);
        n = room + 0x10;
        if ((s32)(room & 0x100) != (s32)(n & 0x100)) {
            n = room + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, n, (u16)v4);
        room = n + 0x10;
        if ((s32)(n & 0x100) != (s32)(room & 0x100)) {
            room = n + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, room, v5);
        n = room + 0x10;
        if ((s32)(room & 0x100) != (s32)(n & 0x100)) {
            n = room + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a1, n, v6);
    }
}
#pragma opt_propagation off
#pragma opt_lifetimes off
static inline void BgTile_Set(u32 layer, s32 tile, u16 value) {
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), layer, tile, value);
}
extern "C" void fn_8029DD50(void* p, u32 layer, s32 tile, s32 vertical, u32 first, u32 second, u32 v3, u32 v4) {
    u32 column, fourth = 0, third = 0;
    s32 newBlock, oldBlock;
    s32 rm = tile;
    s32 next, last;
    u32 row;
    third += v3;
    fourth += v4;
    if (vertical == 0) {
        row = layer;
        BgTile_Set(row, rm, first);
        if (!(++rm & 15)) rm += 0xf0;
        BgTile_Set(row, rm, second);
        if (!(++rm & 15)) rm += 0xf0;
        BgTile_Set(row, rm, third);
        if (!(++rm & 15)) rm += 0xf0;
        BgTile_Set(row, rm, fourth);
    } else {
        column = layer;
        BgTile_Set(column, rm, first);
        next = rm + 0x10;
        oldBlock = rm & 0x100;
        newBlock = next & 0x100;
        if (oldBlock != newBlock) next = rm + 0x110;
        BgTile_Set(column, next, second);
        rm = next + 0x10;
        oldBlock = next & 0x100;
        newBlock = rm & 0x100;
        if (oldBlock != newBlock) rm = next + 0x110;
        BgTile_Set(column, rm, third);
        last = rm + 0x10;
        oldBlock = rm & 0x100;
        newBlock = last & 0x100;
        if (oldBlock != newBlock) last = rm + 0x110;
        BgTile_Set(column, last, fourth);
    }
}
#pragma opt_lifetimes reset
#pragma opt_propagation on
extern "C" void fn_8029DEBC(void* p, s32 a, s32 room, s32 flag, s32 c, s32 value) {
    if (flag == 0) {
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a, room, c);
        room += 1;
        if ((room & 0xf) == 0) {
            room += 0xf0;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a, room, value);
    } else {
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a, room, c);
        s32 idx = room + 0x10;
        if ((room & 0x100) != (idx & 0x100)) {
            idx = room + 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), a, idx, value);
    }
}

#pragma opt_propagation off
extern "C" void fn_8029DF80(void* p, s32 x, u32 y, s32 a, s32 b, s32 c, s32 d) {
    s32 bb;
    s32 cc;
    s32 dd;
    u32 yy;
    s32 xx;
    s32 n;
    xx = x; yy = y; bb = b; cc = c; dd = d; n = xx;
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), yy, n, (u16)a);
    n++;
    if ((n & 0xf) == 0) n += 0xf0;
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), yy, n, (u16)bb);
    n = xx + 0x10;
    if ((xx & 0x100) != (n & 0x100)) n = xx + 0x110;
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), yy, n, (u16)cc);
    s32 last = n + 1;
    if ((last & 0xf) == 0) last += 0xf0;
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), yy, last, (u16)dd);
}
#pragma opt_propagation reset
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma auto_inline off
extern "C" void fn_8029E050(void* self, const JGeometry::TVec2<f32>* __restrict pos, s32 room, s32 a, s32 b, s32 c, s32 d)
{
    u32 rm = room;
    s32 v;
    s32 next;
    WaveRetileAt(pos, rm, a);

    v = *(s32*)((char*)self + 0x20);
    v += 1;
    if ((v & 0xf) == 0) {
        v += 0xf0;
    }
    SetTileAt(rm, v, b);

    v = *(s32*)((char*)self + 0x20);
    if ((v & 0x100) != ((v + 0x10) & 0x100)) {
        next = v + 0x110;
    } else {
        next = v + 0x10;
    }
    SetTileAt(rm, next, c);

    v = next + 1;
    if ((v & 0xf) == 0) {
        v += 0xf0;
    }
    SetTileAt(rm, v, d);
}
#pragma auto_inline reset

extern f32 lbl_80540780;
extern "C" void PlayPlayerSoundByIndex(s32 h, s32 id);
#pragma opt_propagation off
#pragma opt_lifetimes reset
// If the map tile under `pos` is either half of the two-tile 0x19c (left) / 0x19d (right) pair,
// replaces the pair with 0x19e / 0x19f (the neighbour is one half-step lbl_80540780 away),
// plays sound 0x30007 and returns 1; otherwise returns 0. Caches the tile index and id at 0x20/0x24.
extern "C" u32 TileMgr_TrySwapPairTile(char* tileMgr, const JGeometry::TVec2<f32>* __restrict pos, s32 room) {
    u32 swapped = 0;
    JGeometry::TVec2<f32> at;
    at.y = pos->y;
    at.x = pos->x;
    *(s32*)(tileMgr + 0x20) = Map_GetTileIndexAtPosition(&at, room);
    *(u16*)(tileMgr + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)(tileMgr + 0x20));
    u16 tile = *(u16*)(tileMgr + 0x24);
    if (tile == 0x19c || tile == 0x19d) {
        if (tile == 0x19d) {
            WaveSetTile2(pos, room, 0x19f);
            WaveSetTileXY(pos->x - lbl_80540780, pos->y, room, 0x19e);
        } else {
            WaveSetTile(pos, room, 0x19e);
            WaveSetTileXY(lbl_80540780 + pos->x, pos->y, room, 0x19f);
        }
        PlayPlayerSoundByIndex(0, 0x30007);
        swapped = 1;
    }
    return swapped;
}
#pragma opt_propagation reset
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" u8 fn_80303750(s32 i);
extern "C" u8 fn_8022C8EC(s32 i);
extern "C" BOOL fn_8029E508(char* self, const JGeometry::TVec2<f32>* pos, void* p3, u32 room) {
    u32 area = room;
    BOOL found;
    s32 i;
    JGeometry::TVec2<f32> p;
    p.y = pos->y;
    p.x = pos->x;
    *(s32*)(self + 0x20) = Map_GetTileIndexAtPosition(&p, area);
    *(u16*)(self + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), area, *(s32*)(self + 0x20));
    JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)GetPlayerPosition(p3);
    if (*(u16*)(self + 0x24) == 0x19c || *(u16*)(self + 0x24) == 0x19d) {
        found = FALSE;
        if (*((u8*)gGameContext + 0x7e) == 1) {
            for (i = 0; i < 4; i++) {
                if ((bool)(*((u8*)gGameContext + 0x82) & (u8)(1 << i)) == TRUE) {
                    if (Player_IsEnabled(i) == TRUE && fn_80303750(i) == TRUE && fn_8022C8EC(i) == TRUE) {
                        found = TRUE;
                    }
                }
            }
        } else if (fn_80303750(0) == TRUE && fn_8022C8EC(0) == TRUE) {
            found = TRUE;
        }
        if (!found) {
        if (*(u16*)(self + 0x24) == 0x19d) {
            s32 idx = *(s32*)(self + 0x20);
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), area, idx, 0x19f);
            s32 n = fn_802D4C10(GetAreaManager(), area, (u16)idx);
            if (n != -1) {
                fn_802D7D00(GetAreaManager(), area, n, 1);
            }
            v.x = pos->x - 16.0f;
            v.y = pos->y;
            v.z = 0.0f;
            JGeometry::TVec2<f32> q;
            q.x = v.x;
            q.y = v.y;
            void* mgr = lbl_8053AC98;
            *(s32*)((char*)mgr + 0x20) = Map_GetTileIndexAtPosition(&q, area & 0xfe);
            s32 idx2 = *(s32*)((char*)mgr + 0x20);
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), area, idx2, 0x19e);
            s32 n2 = fn_802D4C10(GetAreaManager(), area, (u16)*(s32*)((char*)mgr + 0x20));
            if (n2 != -1) {
                fn_802D7D00(GetAreaManager(), area, n2, 1);
            }
        } else {
            s32 idx = *(s32*)(self + 0x20);
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), area, idx, 0x19e);
            s32 n = fn_802D4C10(GetAreaManager(), area, (u16)idx);
            if (n != -1) {
                fn_802D7D00(GetAreaManager(), area, n, 1);
            }
            v.x = 16.0f + pos->x;
            v.y = pos->y;
            v.z = 0.0f;
            JGeometry::TVec2<f32> q;
            q.x = v.x;
            q.y = v.y;
            void* mgr = lbl_8053AC98;
            *(s32*)((char*)mgr + 0x20) = Map_GetTileIndexAtPosition(&q, area & 0xfe);
            s32 idx2 = *(s32*)((char*)mgr + 0x20);
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), area, idx2, 0x19f);
            s32 n2 = fn_802D4C10(GetAreaManager(), area, (u16)*(s32*)((char*)mgr + 0x20));
            if (n2 != -1) {
                fn_802D7D00(GetAreaManager(), area, n2, 1);
            }
        }
        PlayPlayerSoundByIndex((s32)p3, 0x30007);
        } else {
            PlayPlayerSoundByIndex((s32)p3, 0x30017);
        }
        return TRUE;
    }
    return FALSE;
}

#pragma opt_propagation off
extern "C" u32 fn_8029E888(char* self, const volatile JGeometry::TVec2<f32>* pos, void* p3, u32 room) {
    f32 x;
    f32 y;
    y = pos->y;
    x = pos->x;
    JGeometry::TVec2<f32> p;
    p.y = y;
    p.x = x;
    *(s32*)(self + 0x20) = Map_GetTileIndexAtPosition(&p, room);
    *(u16*)(self + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)(self + 0x20));
    JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)GetPlayerPosition(p3);
    return *(u16*)(self + 0x24) == 0x30;
}
#pragma opt_propagation reset
extern "C" void fn_8029E928(void* self, JGeometry::TVec2<f32> const* pos, u32 room, u32 value) {
    JGeometry::TVec2<f32> p;
    p.y = pos->y;
    void* mgr = lbl_8053AC98;
    p.x = pos->x;
    s32 r = Map_GetTileIndexAtPosition(&p, room & 0xfe);
    *(s32*)((char*)mgr + 0x20) = r;
    s32 idx = *(s32*)((char*)mgr + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, value);
    s32 n = fn_802D4C10(GetAreaManager(), room, *(s32*)((char*)mgr + 0x20));
    if (n != -1) {
        fn_802D7D00(GetAreaManager(), room, n, 1);
    }
}

#pragma opt_common_subs on
extern "C" void Wave_ReplaceTile(void* controller, const JGeometry::TVec2<f32>* __restrict pos, s32 room, u32 tileId, s32 forceTileId, u8 direction) {
    // For select tile IDs, copy the neighbor in the specified direction unless forced to use the ID.
    WaveTileState* wave = (WaveTileState*)controller;
    JGeometry::TVec2<f32> tilePos;
    tilePos.y = pos->y;
    tilePos.x = pos->x;
    wave->mTileIndex = Map_GetTileIndexAtPosition(&tilePos, room);
    wave->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, wave->mTileIndex);
    if (forceTileId == 0) {
        if (!(((u16)tileId < 0x21 || (u16)tileId > 0x25) &&
              (u16)(tileId - 0x26) > 1 &&
              (u16)tileId != 0x36 && (u16)tileId != 0x37)) {
            JGeometry::TVec2<f32> neighborPos;
            u32 byteOffset = (direction & 0xff) * 8;
            const f32* __restrict offsets = (const f32*)sWaveNeighborOffsets;
            neighborPos.y = pos->y + offsets[byteOffset / 4 + 1];
            neighborPos.x = pos->x + offsets[byteOffset / 4];
            wave->mTileIndex = Map_GetTileIndexAtPosition(&neighborPos, room);
            wave->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, wave->mTileIndex);
            tileId = wave->mTileId;
            WaveSetTile2(pos, room, tileId);
        } else {
            WaveSetTile(pos, room, tileId);
        }
    } else {
        WaveSetTile(pos, room, tileId);
    }
}
#pragma opt_common_subs reset
extern "C" void fn_802D7BE8(void* mgr, s32 room, u32 value, s32 x);
extern "C" void TileMgr_ReplaceVerticalTilePair(void* p, u32 p2, u32 p3, u32 p4, u16 p5, u16 p6) {
    s32 idx = p2;
    u32 room = p3 + p4;
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, (s16)p6);
    if ((idx & 0x100) != ((idx - 0x10) & 0x100)) {
        idx -= 0x110;
    } else {
        idx -= 0x10;
    }
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, (s16)p5);
    u32 val = *(u32*)((u8*)lbl_8046C4C8 + (fn_802D4C10(GetAreaManager(), (s32)p3, (u16)p2) & ~3));
    switch (p5) {
    case 0:
    default:
        fn_802D7BE8(GetAreaManager(), (s32)p3, val, 1);
        break;
    case 0x18: case 0x19: case 0x1a: case 0x1b:
    case 0x1c: case 0x1d: case 0x1e: case 0x1f:
        fn_802D7BE8(GetAreaManager(), (s32)p3, val, p5 - 0x16);
        break;
    case 0xa0: case 0xa1: case 0xa2: case 0xa3: case 0xfff:
        fn_802D7BE8(GetAreaManager(), (s32)p3, val, p5 - 0x96);
        break;
    }
}

#pragma opt_propagation off
extern "C" u32 fn_8029EDB8(u8* self, JGeometry::TVec3<f32>* __restrict pos, s32 h, s32 room, JGeometry::TVec3<f32>* out) {
    f32 baseX, half, startX, baseY;
    s32 result = 0;
    if (pos->z < lbl_80540788) {
        JGeometry::TBox2f* src = WaveScreenBounds(GetAreaManager(), room);
        JGeometry::TVec3<f32> p;
        JGeometry::TBox2f base;
        base = *src;
        half = lbl_80540780;
        baseY = base.i.y;
        baseX = base.i.x;
        startX = pos->x - half;
        f32 z = pos->z;
        f32 startY = pos->y;
        p.y = startY - half;
        p.z = z;
        s32 created;
        for (s32 row = 0; row < 3; row++) {
            p.x = startX;
            for (s32 col = 0; col < 3; col++) {
                s32 x = (s32)(p.x - baseX), y = (s32)(p.y - baseY);
                if (x < 0) x = 0; else if (x >= 512) x = 511;
                if (y < 0) y = 0; else if (y >= 512) y = 511;
                s32 cell = ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
                u32 cellCopy = cell;
                u32 tile = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, cell);
                JGeometry::TVec3<f32> center;
                JGeometry::TVec3<f32> actorPos;
                JGeometry::TVec3<f32> lifted;
                fn_80226CA8(cell, room, &center);
                if (tile >= 0x40 && tile <= 0x44) {
                    if (tile == 0x41) {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x12, 0);
                        created = *(s32*)((u8*)GetActorPool() + 0x1008);
                        u8* a;
                        s32 offset;
                        s32 i;
                        i = 0;
                        offset = i;
                        for (; i < created; offset += 4, i++) {
                            a = *(u8**)((u8*)GetActorPool() + 8 + offset);
                            if (a && *(u32*)(a + 0x1a0) == 'TBO2' && room == *(s32*)(a + 4)) {
                                actorPos = *(JGeometry::TVec3<f32>*)(a + 0xc);
                                JGeometry::TVec2<f32> q;
                                q.x = actorPos.x;
                                q.y = actorPos.y;
                                if (cell == Map_GetTileIndexAtPosition(&q, room)) {
                                    ((Actor*)a)->detach();
                                    break;
                                }
                            }
                        }
                    } else if (tile == 0x43) {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x50, 0);
                    } else {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x11, 1);
                    }
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'TUBO', room, (JGeometry::TVec2<f32>*)&p, tile - 0x40, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    PlayPlayerSoundByIndex(h, 0x20025);
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile >= 0x45 && tile <= 0x49) {
                    if (tile == 0x46) {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x14, 1);
                    } else if (tile == 0x48) {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x52, 1);
                    } else {
                        WaveLiftRetileIn(&p, room & 0xfe, room, 0x15, 1);
                    }
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'TUBO', room, (JGeometry::TVec2<f32>*)&p, *(u16*)(self + 0x24) - 0x45, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    PlayPlayerSoundByIndex(h, 0x20025);
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x69) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x7a, 1);
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 0, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    PlayMenuSound(gSoundMgr, 3, -1);
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x68) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x12, 1);
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 0, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x6a) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x50, 1);
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 0, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x70 || tile == 0x75 || tile == 0x6b) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x79, 1);
                    if (tile == 0x70) {
                        created = (s32)Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 0, -1, -1);
                    } else if (tile == 0x75) {
                        created = (s32)Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 1, -1, -1);
                    } else if (tile == 0x6b) {
                        if (fn_802D6AC4(GetAreaManager(), *(s32*)(self + 0x20))) {
                            created = (s32)Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 2, -1, -1);
                        } else {
                            created = (s32)Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 3, -1, -1);
                            fn_802D6B24(GetAreaManager(), *(s32*)(self + 0x20), 1);
                        }
                    }
                    {
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), (void*)created);
                        if (actor) actor->activate();
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x74 || tile == 0x146) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x7d, 1);
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'GRAS', room, (JGeometry::TVec2<f32>*)&p, 0x100000, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x71) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x7b, 1);
                    {
                        void* handle = Actor_CreateByID(GetActorPool(), 'BORD', room, (JGeometry::TVec2<f32>*)&p, 0, -1, -1);
                        created = (s32)handle;
                        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), handle);
                        if (actor) actor->activate();
                    }
                    Actor_CreateByID(GetActorPool(), 'BLZE', room, (JGeometry::TVec2<f32>*)&p, 15, -1, -1);
                } else if (tile == 0x81) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x9d, 1);
                    PlayPlayerSoundByIndex(h, 0x20025);
                    if (room >= 8) {
                        JGeometry::TVec3<f32> v;
                        v.x = lbl_8054078C + center.x;
                        v.y = lbl_8054078C + center.y;
                        v.z = lbl_80540784;
                        Actor_CreateByID(GetActorPool(), 'KMRI', room, (JGeometry::TVec2<f32>*)&v, 0, -1, -1);
                    } else {
                        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0xf9, 1, 0, 0, 0, 1, lbl_80540790);
                        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0xfa, 1, 0, 0, 0, 1, lbl_80540790);
                    }
                } else if (tile == 0x90) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x91, 1);
                    PlayPlayerSoundByIndex(h, 0x20025);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24a, 1, 0, 0, 0, 1, lbl_80540790);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24b, 1, 0, 0, 0, 1, lbl_80540790);
                } else if (tile == 0x91 || tile == 0x22e) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x92, 1);
                    PlayPlayerSoundByIndex(h, 0x20025);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24a, 1, 0, 0, 0, 1, lbl_80540790);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24b, 1, 0, 0, 0, 1, lbl_80540790);
                } else if (tile == 1) {
                    WaveLiftRetileIn(&p, room & 0xfe, room, 0x3e0, 1);
                    PlayPlayerSoundByIndex(h, 0x20025);
                    if (room >= 8) {
                        JGeometry::TVec3<f32> v;
                        v.x = lbl_8054078C + center.x;
                        v.y = lbl_8054078C + center.y;
                        v.z = lbl_80540784;
                        Actor_CreateByID(GetActorPool(), 'KMRI', room, (JGeometry::TVec2<f32>*)&v, 0, -1, -1);
                    } else {
                        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)&center, 0xf9, 1, 0, 0, 0, 1, lbl_80540790);
                        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)&center, 0xfa, 1, 0, 0, 0, 1, lbl_80540790);
                    }
                } else if (tile == 0x9b || tile == 0x9c) {
                    fn_80226CA8(cellCopy, room, &lifted);
                    *out = lifted;
                    result = 1;
                    if (tile == 0x9b) {
                        lifted.y -= lbl_80540780;
                    } else if (tile == 0x9c) {
                        lifted.x -= lbl_80540780;
                        lifted.y -= lbl_80540780;
                    }
                    fn_8029E050(self, (JGeometry::TVec2<f32>*)&lifted, room, 0x6e, 0x6f, 0x7e, 0x7f);
                    JGeometry::TVec3<f32> effect;
                    effect.x = lbl_80540780 + lifted.x;
                    effect.y = lbl_80540794 + lifted.y;
                    effect.z = lbl_80540784;
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)&effect, 0x60, 0, 0, 0, 0, 1, lbl_80540790);
                    int delta = room < 8 ? 1 : 8;
                    s32 c = *(s32*)(self + 0x20);
                    fn_802D782C(GetAreaManager(), 1);
                    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room + delta, c, 0x6c);
                    s32 n = fn_802D4C10(GetAreaManager(), room + delta, (u16)c);
                    if (n != -1) {
                        fn_802D7D00(GetAreaManager(), room + delta, n, 1);
                    }
                    c++;
                    if (!(c & 15)) {
                        c += 0xf0;
                    }
                    fn_802D782C(GetAreaManager(), 1);
                    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room + delta, c, 0x6d);
                    n = fn_802D4C10(GetAreaManager(), room + delta, (u16)c);
                    if (n != -1) {
                        fn_802D7D00(GetAreaManager(), room + delta, n, 1);
                    }
                    Actor_CreateByID(GetActorPool(), 'SEN2', room, (JGeometry::TVec2<f32>*)&lifted, 0x3c00, -1, -1);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24a, 1, 0, 0, 0, 1, lbl_80540790);
                    SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24b, 1, 0, 0, 0, 1, lbl_80540790);
                }
                p.x += half;
            }
            p.y += half;
        }
    }
    return result;
}

#pragma opt_propagation reset
extern "C" u32 fn_802A01F0(char* self, const volatile JGeometry::TVec2<f32>* pos, void* p3, u32 room) {
    f32 x;
    f32 y;
    y = pos->y;
    x = pos->x;
    JGeometry::TVec2<f32> p;
    p.y = y;
    p.x = x;
    *(s32*)(self + 0x20) = Map_GetTileIndexAtPosition(&p, room);
    *(u16*)(self + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)(self + 0x20));
    u32 ret = 0;
    switch (*(u16*)(self + 0x24)) {
    case 0x16:
    case 0x17:
        ret = fn_802A0800(self, (PlayerSlotArg)p3, room);
        break;
    case 0x71:
        ret = 1;
        break;
    }
    return ret;
}

#pragma opt_lifetimes off
// Handles lifting a tile, replacing it on the map and returning the kind of object to spawn.
extern "C" s32 fn_802A02A8(char* waveController, const volatile JGeometry::TVec2<f32>* liftPosition, void* playerSlot, s32 room) {
    s32 flagSlotOrActorCount;
    u32 tileIndexOrActor;
    f32 x, y;
    JGeometry::TVec2<f32> actorPosition2D;
    y = liftPosition->y;
    x = liftPosition->x;
    JGeometry::TVec2<f32> tilePosition;
    tilePosition.y = y;
    tilePosition.x = x;
    *(s32*)(waveController + 0x20) = Map_GetTileIndexAtPosition(&tilePosition, room);
    *(u16*)(waveController + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)(waveController + 0x20));
    s32 pickupKind = -1;
    s32 replacementTile = 0x79;
    switch (*(u16*)(waveController + 0x24)) {
    case 0x69: {
        JGeometry::TVec2<f32> flagPosition;
        f32 x, y;
        y = liftPosition->y;
        x = liftPosition->x;
        flagPosition.y = y;
        flagPosition.x = x;
        waveController = (char*)lbl_8053AC98;
        *(s32*)(waveController + 0x20) = Map_GetTileIndexAtPosition(&flagPosition, room & 0xfe);
        tileIndexOrActor = *(s32*)(waveController + 0x20);
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndexOrActor, 0x7a);
        flagSlotOrActorCount = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(waveController + 0x20));
        if (flagSlotOrActorCount != -1) {
            fn_802D7D00(GetAreaManager(), room, flagSlotOrActorCount, 1);
        }
        PlayPlayerSoundByIndex((s32)playerSlot, 0x20007);
        PlayMenuSound(gSoundMgr, 3, -1);
        return 0;
    }
    case 0x16:
    case 0x17:
        if ((u8)fn_802A0800(waveController, (PlayerSlotArg)playerSlot, room) == 1) {
            return 0x25;
        }
        return -1;
    case 0x68: {
        JGeometry::TVec2<f32> flagPosition;
        f32 x, y;
        y = liftPosition->y;
        x = liftPosition->x;
        flagPosition.y = y;
        flagPosition.x = x;
        waveController = (char*)lbl_8053AC98;
        *(s32*)(waveController + 0x20) = Map_GetTileIndexAtPosition(&flagPosition, room & 0xfe);
        tileIndexOrActor = *(s32*)(waveController + 0x20);
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndexOrActor, 0x12);
        flagSlotOrActorCount = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(waveController + 0x20));
        if (flagSlotOrActorCount != -1) {
            fn_802D7D00(GetAreaManager(), room, flagSlotOrActorCount, 1);
        }
        PlayPlayerSoundByIndex((s32)playerSlot, 0x20007);
        return 0;
    }
    case 0x70:
        pickupKind = 0;
        break;
    case 0x75:
        pickupKind = 1;
        break;
    case 0x6a: {
        JGeometry::TVec2<f32> flagPosition;
        f32 x, y;
        y = liftPosition->y;
        x = liftPosition->x;
        flagPosition.y = y;
        flagPosition.x = x;
        waveController = (char*)lbl_8053AC98;
        *(s32*)(waveController + 0x20) = Map_GetTileIndexAtPosition(&flagPosition, room & 0xfe);
        tileIndexOrActor = *(s32*)(waveController + 0x20);
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndexOrActor, 0x50);
        flagSlotOrActorCount = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(waveController + 0x20));
        if (flagSlotOrActorCount != -1) {
            fn_802D7D00(GetAreaManager(), room, flagSlotOrActorCount, 1);
        }
        PlayPlayerSoundByIndex((s32)playerSlot, 0x20007);
        return 0;
    }
    case 0x6b:
        pickupKind = 3;
        break;
    case 0x72:
    case 0x82:
        pickupKind = 5;
        if (*(u16*)(waveController + 0x24) == 0x72) {
            replacementTile = 0x7c;
        } else {
            replacementTile = 0x83;
        }
        break;
    case 0x5f:
        pickupKind = 0x27;
        replacementTile = 0x83;
        break;
    case 0x71:
        pickupKind = 7;
        replacementTile = 0x7b;
        break;
    case 0x40:
        pickupKind = 0x18;
        replacementTile = 0x11;
        break;
    case 0x41:
        pickupKind = 0x19;
        replacementTile = 0x12;
        break;
    case 0x42:
        pickupKind = 0x1a;
        replacementTile = 0x11;
        break;
    case 0x43:
        pickupKind = 0x1b;
        replacementTile = 0x50;
        break;
    case 0x44:
        pickupKind = 0x1c;
        replacementTile = 0x11;
        break;
    case 0x45:
        pickupKind = 0x1d;
        replacementTile = 0x15;
        break;
    case 0x46:
        pickupKind = 0x1e;
        replacementTile = 0x14;
        break;
    case 0x47:
        pickupKind = 0x1f;
        replacementTile = 0x15;
        break;
    case 0x48:
        pickupKind = 0x20;
        replacementTile = 0x52;
        break;
    case 0x49:
        pickupKind = 0x21;
        replacementTile = 0x15;
        break;
    case 0x4e:
        pickupKind = 0x22;
        replacementTile = 0x11;
        break;
    case 0x4f:
        pickupKind = 0x23;
        replacementTile = 0x11;
        break;
    }
    if (pickupKind != -1 && pickupKind != 0x25 && pickupKind != 0xc) {
        if (pickupKind == 0x19) {
            s32 actorIndex;
            s32 actorSlotOffset;
            WaveRetileAt((const JGeometry::TVec2<f32>*)liftPosition, room, replacementTile);
            PlayPlayerSoundByIndex((s32)playerSlot, 0x20007);
            flagSlotOrActorCount = *(s32*)((char*)GetActorPool() + 0x1008);
            for (actorIndex = 0, actorSlotOffset = 0; actorIndex < flagSlotOrActorCount; actorSlotOffset += 4, actorIndex++) {
                tileIndexOrActor = *(u32*)((char*)GetActorPool() + actorSlotOffset + 8);
                if (tileIndexOrActor != 0 && *(u32*)(tileIndexOrActor + 0x1a0) == 'TBO2' && room == *(s32*)(tileIndexOrActor + 4)) {
                    JGeometry::TVec3<f32> actorPosition = *(JGeometry::TVec3<f32>*)(tileIndexOrActor + 0xc);
                    actorPosition2D.x = actorPosition.x;
                    actorPosition2D.y = actorPosition.y;
                    if (*(s32*)(waveController + 0x20) == Map_GetTileIndexAtPosition(&actorPosition2D, room)) {
                        ((Actor*)tileIndexOrActor)->detach();
                        break;
                    }
                }
            }
        } else {
            WaveMgrSetTileAt((const JGeometry::TVec2<f32>*)liftPosition, room, replacementTile);
            PlayPlayerSoundByIndex((s32)playerSlot, 0x20007);
        }
    }
    return pickupKind;
}
#pragma opt_lifetimes reset
extern "C" u8 IsPlayerLinked(s32 a);
extern "C" s32 GetPlayerLinkTargetIndex(s32 a);
extern "C" s32 fn_802373EC(s32 a);
extern "C" s32 ResolveLinkedPlayerIndex(s32 a);
extern "C" u8 fn_802308E0(s32);
extern "C" u8 Players_TryHoldAll(void);
extern "C" void fn_8037AE30(void*);
extern void* lbl_8053AD70;
extern "C" void fn_802372F8(s32, s32, s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void SetPlayerPoseAtPosition(s32, void*, s32, s32, s32, s32, s32);
static inline void* GetPlayerPos(s32 p) { return GetPlayerPosition((void*)p); }
extern f32 lbl_80540798;

#pragma opt_propagation on
extern "C" u32 fn_802A0800(char* self, PlayerSlotArg p3, u32 room) {
    s32 i;
    JGeometry::TVec3f pos;
    JGeometry::TVec3f effectPos;
    s32 root;
    u32 power;
    int player = (int)p3;
    s32 kind;
    u8 layer;
    u32 tile;
    s32 roomIndex = (s32)room;
    root = (s32)player;
    if (IsPlayerLinked(player)) {
        root = GetPlayerLinkTargetIndex(player);
    }
    pos = *(JGeometry::TVec3f*)GetPlayerPos(player);
    layer = 8;
    if (roomIndex < 8) {
        layer = 1;
    }
    kind = fn_802373EC(root);
    tile = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), roomIndex + layer, *(s32*)(self + 0x20));
    if (tile == 14) {
        return 0;
    }
    if (player != ResolveLinkedPlayerIndex(player)) {
        return 0;
    }
    if (tile != 0 || kind != 0) {
        if (*((u8*)gGameContext + 0x7e) == 1) {
            if (!fn_802308E0(root)) {
                return 0;
            }
        } else {
            if (!Players_TryHoldAll()) {
                return 0;
            }
            fn_8037AE30(lbl_8053AD70);
        }
    }
    if (kind != 0) {
        if (kind >= 0 && kind < 14) {
            s32 bits;
            s32 idx = *(s32*)(self + 0x20);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomIndex + layer, idx, 14);
            s32 next = idx - 16;
            if ((idx & 0x100) != (next & 0x100)) {
                next = idx - 0x110;
            }
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomIndex + layer, next, 14);
            bits = *(u32*)((u8*)lbl_8046C4C8 + (fn_802D4C10(GetAreaManager(), roomIndex, (u16)idx) & ~3));
            fn_802D7BE8(GetAreaManager(), roomIndex, bits, 1);
            if (tile == 0) {
                Actor_CreateByID(GetActorPool(), 'ITMS', roomIndex, (JGeometry::TVec2f*)&pos, (*(s32*)(self + 0x20) << 16) + (s32)(player << 12) + (layer << 8) + kind + 0x10, -1, -1);
            } else {
                Actor_CreateByID(GetActorPool(), 'ITMS', roomIndex, (JGeometry::TVec2f*)&pos, (*(s32*)(self + 0x20) << 16) + (s32)(player << 12) + (layer << 8) + kind, -1, -1);
            }
        }
    } else {
        s32 idx = *(s32*)(self + 0x20);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomIndex + layer, idx, 0);
        s32 next = idx - 16;
        if ((idx & 0x100) != (next & 0x100)) {
            next = idx - 0x110;
        }
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomIndex + layer, next, 0);
        s32 bits = *(u32*)((u8*)lbl_8046C4C8 + (fn_802D4C10(GetAreaManager(), roomIndex, (u16)idx) & ~3));
        fn_802D7BE8(GetAreaManager(), roomIndex, bits, 1);
    }
    effectPos.x = 1.0f + pos.x;
    effectPos.y = pos.y - 12.0f;
    effectPos.z = pos.z;
    s32 item = 0;
    switch ((s32)tile) {
    case 0x28: item = 1; power = 0x30; break;
    case 0x29: item = 2; power = 0x31; break;
    case 0x2a: item = 3; power = 0x32; break;
    case 0x2b: item = 4; power = 0x33; break;
    case 0x2c: item = 5; power = 0x34; break;
    case 0x2d: item = 6; power = 0x35; break;
    case 0x2e: item = 7; power = 0x36; break;
    case 0x2f: item = 8; power = 0x37; break;
    case 0xb0: item = 9; power = 0x38; break;
    case 0xb1: item = 10; power = 0x39; break;
    case 0xb2: item = 11; power = 0x1000a; break;
    case 0xb3: item = 12; power = 0x1000b; break;
    case 0x100f: item = 13; power = 0x1000c; break;
    case 0: default: item = 0; break;
    }
    if (item == 0) {
        if (kind != 0) {
            PlayPlayerSoundByIndex(player, 0x2002c);
            fn_802372F8(player, 0, 1);
            if (*((u8*)gGameContext + 0x7e) == 1) {
                for (i = 0; i < 4; i++) {
                    if (IsPlayerLinked(i) == 1 && root == GetPlayerLinkTargetIndex(i)) {
                        s32 r = GetPlayerRoom(i);
                        Actor_CreateByID(GetActorPool(), 'DMYK', r, (JGeometry::TVec2f*)&effectPos, (s32)(player << 16) + (i << 12) + 0xd5, -1, -1);
                    } else if (i == root) {
                        s32 r = GetPlayerRoom(i);
                        Actor_CreateByID(GetActorPool(), 'DMYK', r, (JGeometry::TVec2f*)&effectPos, (s32)(player << 16) + (i << 12) + 0xd5, -1, -1);
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    s32 r = GetPlayerRoom(i);
                    Actor_CreateByID(GetActorPool(), 'DMYK', r, (JGeometry::TVec2f*)&effectPos, (s32)(player << 16) + (i << 12) + 0xd5, -1, -1);
                }
            }
        } else {
            PlayMenuSound(gSoundMgr, 6, -1);
        }
        return 0;
    }
    if (*((u8*)gGameContext + 0x7e) == 1) {
        for (i = 0; i < 4; i++) {
            pos = *(JGeometry::TVec3f*)GetPlayerPos(i);
            effectPos.x = 1.0f + pos.x;
            effectPos.y = pos.y - 12.0f;
            effectPos.z = pos.z;
            if (IsPlayerLinked(i) == 1 && root == GetPlayerLinkTargetIndex(i)) {
                if (i == player) {
                    s32 r = GetPlayerRoom(i);
                    Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x10000000, -1, -1);
                } else {
                    s32 r = GetPlayerRoom(i);
                    Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x30000000, -1, -1);
                }
                SetPlayerPoseAtPosition(i, &pos, 0xe9, 255, -128, -128, 1);
            } else if (i == root) {
                if (i == player) {
                    s32 r = GetPlayerRoom(i);
                    Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x10000000, -1, -1);
                } else {
                    s32 r = GetPlayerRoom(i);
                    Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x30000000, -1, -1);
                }
                SetPlayerPoseAtPosition(i, &pos, 0xe9, 255, -128, -128, 1);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            pos = *(JGeometry::TVec3f*)GetPlayerPos(i);
            effectPos.x = 1.0f + pos.x;
            effectPos.y = pos.y - 12.0f;
            effectPos.z = pos.z;
            if (i == player) {
                s32 r = GetPlayerRoom(i);
                Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x10000000, -1, -1);
            } else {
                s32 r = GetPlayerRoom(i);
                Actor_CreateByID(GetActorPool(), 'IMUP', r, (JGeometry::TVec2f*)&effectPos, power + (i << 24) + (player << 26) + 0x30000000, -1, -1);
            }
            SetPlayerPoseAtPosition(i, &pos, 0xe9, 255, -128, -128, 1);
        }
    }
    return 1;
}
#pragma opt_propagation reset
// Replace affected tiles in room zero and activate their actors or play the tile effect.
extern "C" void fn_802A1050(WaveTileState* tileState, const JGeometry::TVec2<f32>* worldPosition) {
    JGeometry::TVec2<f32> samplePosition;
    WaveCopyPos(samplePosition, worldPosition->x, worldPosition->y);
    tileState->mTileIndex = Map_GetTileIndexAtPosition(&samplePosition, 0);
    tileState->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), 0, tileState->mTileIndex);
    if (tileState->mTileId == 0x69 || tileState->mTileId == 0x68 || tileState->mTileId == 0x75 ||
        (u16)(tileState->mTileId - 0x6a) <= 1 || tileState->mTileId == 0x82 || tileState->mTileId == 0x5f ||
        (u16)(tileState->mTileId - 0x70) <= 3 || (u16)(tileState->mTileId - 0x40) <= 4 ||
        tileState->mTileId == 0xe5) {
        u16 tileId = tileState->mTileId;

        switch (tileId) {
        case 0x72:
        case 0x73:
        case 0x82: {
            if (tileId == 0x72 || tileId == 0x73) {
                WaveSetTile2(worldPosition, 0, WAVE_TILE_DEFAULT_REPLACEMENT);
            } else {
                WaveSetTile(worldPosition, 0, 0x83);
            }
            void* actorHandle = Actor_CreateByID(GetActorPool(), 'STON', 0, (JGeometry::TVec2<f32>*)worldPosition, 0, -1, -1);
            ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), actorHandle);
            if (actor != 0) {
                actor->activate();
            }
            break;
        }
        case 0x5f: {
            WaveSetTile(worldPosition, 0, 0x83);
            void* actorHandle = Actor_CreateByID(GetActorPool(), 'YASI', 0, (JGeometry::TVec2<f32>*)worldPosition, 0, -1, -1);
            ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), actorHandle);
            if (actor != 0) {
                actor->activate();
            }
            break;
        }
        case 0xe5: {
            WaveSetTile2(worldPosition, 0, 0x9d);
            SpawnParticleEffect(0, (JGeometry::TVec2<f32>*)worldPosition, 0xf9, 1, 0, 0, 0, 1, lbl_80540790);
            SpawnParticleEffect(0, (JGeometry::TVec2<f32>*)worldPosition, 0xfa, 1, 0, 0, 0, 1, lbl_80540790);
            u32 messageId = 0x50045;
            ((WaveMsgSink*)((WaveOwner*)tileState)->mpSub)->post(&messageId);
            break;
        }
        }
    }
}

extern "C" BOOL fn_802A1490(void* this_, const volatile JGeometry::TVec2<f32>* param_2) {
    f32 x;
    f32 y;
    y = param_2->y;
    x = param_2->x;
    JGeometry::TVec2<f32> tmp;
    tmp.y = y;
    tmp.x = x;
    *(u32*)((u8*)this_ + 0x20) = Map_GetTileIndexAtPosition(&tmp, 0);
    *(u16*)((u8*)this_ + 0x24) = MapData_GetTile(*(void**)((u8*)gGraphicsMgr + 0x20), 0, *(u32*)((u8*)this_ + 0x20));
    if (gTerrainByTileId[*(u16*)((u8*)this_ + 0x24)] == 0) {
        return TRUE;
    }
    s32 kind = (u16)getMapCellType((JGeometry::TVec2<f32>*)param_2, 0);
    if (kind == 0x22 && *(u8*)((u8*)GetAreaManager() + 0x170) == 0) {
        return TRUE;
    }
    return FALSE;
}

extern "C" u32 fn_802A1554(char* self, const volatile JGeometry::TVec2<f32>* pos) {
    f32 x;
    f32 y;
    y = pos->y;
    x = pos->x;
    JGeometry::TVec2<f32> p;
    p.y = y;
    p.x = x;
    *(s32*)(self + 0x20) = Map_GetTileIndexAtPosition(&p, 0);
    *(u16*)(self + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), 0, *(s32*)(self + 0x20));
    u16 kind = *(u16*)(self + 0x24);
    if (gTerrainByTileId[kind] == 0) {
        return 1;
    }
    if (kind == 0x75 || (u16)(kind - 0x68) <= 3 || kind == 0x82 || kind == 0x5f || (u16)(kind - 0x70) <= 2 || (u16)(kind - 0x40) <= 4 || kind == 0xe5 || kind == 0x58) {
        return 1;
    }
    int t = (u16)getMapCellType((JGeometry::TVec2<f32>*)pos, 0);
    if (t == 0xe || t == 3 || (t == 0x22 && ((u8*)GetAreaManager())[0x170] == 0)) {
        return 1;
    }
    return 0;
}

extern "C" void SpawnParticleEffect(u32 room, JGeometry::TVec2<f32>* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f);
extern "C" void* GetActorPool(void);
extern "C" void* Actor_CreateByID(void* mgr, u32 id, u32 room, JGeometry::TVec2<f32>* pos, s32 a, s32 b, s32 c);
extern "C" u8 fn_802A3164(char* self, const volatile JGeometry::TVec2<f32>* pos, s32 a, u32 room);
extern f32 lbl_80540790;
extern f32 lbl_8054079C;
#pragma opt_propagation off
extern "C" void fn_802A1688(char* self, const JGeometry::TVec2<f32>* pos, u32 room, u32 kind) {
    JGeometry::TVec2<f32>* at = (JGeometry::TVec2<f32>*)pos;
    char* obj = self;
    s32 r = room;
    JGeometry::TVec2<f32> p;
    WaveCopyPos(p, pos->x, pos->y);
    *(s32*)(obj + 0x20) = Map_GetTileIndexAtPosition(&p, r);
    *(u16*)(obj + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), r, *(s32*)(obj + 0x20));
    if (*(u16*)(obj + 0x24) == 0x81) {
        if (kind != 0x5342414c) {
            WaveRetileAt(at, r, 0x9d);
            if (r >= 8) {
                Actor_CreateByID(GetActorPool(), 0x4b4d5249, r, at, 0, -1, -1);
            } else {
                SpawnParticleEffect(r, at, 0xf9, 1, 0, 0, 0, 1, lbl_80540790);
                SpawnParticleEffect(r, at, 0xfa, 1, 0, 0, 0, 1, lbl_80540790);
            }
        }
        u32 msg = 0x50045;
        ((WaveMsgSink*)((WaveOwner*)obj)->mpSub)->post(&msg);
    }
    fn_802A3164(obj, at, -1, r);
}
#pragma opt_propagation reset
// Update a tile disturbed by the player, record the change, and return its interaction class.
extern "C" s32 fn_802A1844(WaveTileState* tileState, const JGeometry::TVec2<f32>* worldPosition, s32 playerIndex, s32 room) {
    s32 tileIndex;
    WaveTileState* sharedTileState;
    s32 persistentFlag;
    JGeometry::TVec2<f32> samplePosition;
    WaveCopyPos(samplePosition, worldPosition->x, worldPosition->y);
    tileState->mTileIndex = Map_GetTileIndexAtPosition(&samplePosition, room);
    u32 roomId = room;
    tileState->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, tileState->mTileIndex);
    if ((room == 0 && tileState->mTileId >= 0x1b0 && tileState->mTileId <= 0x1cf) || tileState->mTileId == 0x231 || tileState->mTileId == 0x8a || tileState->mTileId == 0x79 || tileState->mTileId == 0x7b || tileState->mTileId == 0x7d) {
        if (tileState->mTileId == 0x231) {
            JGeometry::TVec2<f32> replacementPosition;
            WaveCopyPos(replacementPosition, worldPosition->x, worldPosition->y);
            sharedTileState = (WaveTileState*)lbl_8053AC98;
            sharedTileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
            tileIndex = sharedTileState->mTileIndex;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomId, tileIndex, WAVE_TILE_SPECIAL_REPLACEMENT);
            persistentFlag = fn_802D4C10(GetAreaManager(), roomId, (u16)sharedTileState->mTileIndex);
            if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
                fn_802D7D00(GetAreaManager(), roomId, persistentFlag, 1);
            }
        } else if (!((tileState->mTileId < 0x1b5 || tileState->mTileId > 0x1ba) && (u16)(tileState->mTileId - 0x1bc) > 1 && tileState->mTileId != 0x8a && (tileState->mTileId < 0x1c5 || tileState->mTileId > 0x1cd))) {
            JGeometry::TVec2<f32> replacementPosition;
            WaveCopyPos(replacementPosition, worldPosition->x, worldPosition->y);
            sharedTileState = (WaveTileState*)lbl_8053AC98;
            sharedTileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
            tileIndex = sharedTileState->mTileIndex;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomId, tileIndex, WAVE_TILE_ALTERNATE_REPLACEMENT);
            persistentFlag = fn_802D4C10(GetAreaManager(), roomId, (u16)sharedTileState->mTileIndex);
            if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
                fn_802D7D00(GetAreaManager(), roomId, persistentFlag, 1);
            }
        } else if (tileState->mTileId == 0x79 || tileState->mTileId == 0x7b || tileState->mTileId == 0x7d) {
            JGeometry::TVec2<f32> replacementPosition;
            WaveCopyPos(replacementPosition, worldPosition->x, worldPosition->y);
            sharedTileState = (WaveTileState*)lbl_8053AC98;
            sharedTileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
            tileIndex = sharedTileState->mTileIndex;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomId, tileIndex, WAVE_TILE_DEFAULT_REPLACEMENT);
            persistentFlag = fn_802D4C10(GetAreaManager(), roomId, (u16)sharedTileState->mTileIndex);
            if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
                fn_802D7D00(GetAreaManager(), roomId, persistentFlag, 1);
            }
        } else {
            JGeometry::TVec2<f32> replacementPosition;
            WaveCopyPos(replacementPosition, worldPosition->x, worldPosition->y);
            sharedTileState = (WaveTileState*)lbl_8053AC98;
            sharedTileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
            tileIndex = sharedTileState->mTileIndex;
            fn_802D782C(GetAreaManager(), 1);
            MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), roomId, tileIndex, WAVE_TILE_DEFAULT_REPLACEMENT);
            persistentFlag = fn_802D4C10(GetAreaManager(), roomId, (u16)sharedTileState->mTileIndex);
            if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
                fn_802D7D00(GetAreaManager(), roomId, persistentFlag, 1);
            }
        }
        char* gameState = (char*)gGameContext;
        *(u32*)(gameState + GAME_RNG_SEED) = *(u32*)(gameState + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 randomFloatBits = (*(u32*)(gameState + GAME_RNG_SEED) >> 9) | 0x3f800000;
        f32 dropRoll = *(f32*)&randomFloatBits - 1.0f;
        if (dropRoll < 0.2f) {
            Actor_CreateByID(GetActorPool(), 'HART', roomId, (JGeometry::TVec2<f32>*)worldPosition, 0, -1, -1);
        }
        if (*(s32*)((char*)GetAreaManager() + 0x40) == 0x14) {
            return 3;
        }
        if (*(s32*)((char*)GetAreaManager() + 0x40) == 0x11 || *(s32*)((char*)GetAreaManager() + 0x40) == 0x18) {
            return 4;
        }
        if (!((tileState->mTileId < 0x1b5 || tileState->mTileId > 0x1ba) && (u16)(tileState->mTileId - 0x1bc) > 1 && (tileState->mTileId < 0x1c5 || tileState->mTileId > 0x1cd))) {
            return 2;
        }
        return 1;
    } else {
        if (*(s32*)((char*)GetAreaManager() + 0x4) == 4 && *(s32*)((char*)GetAreaManager() + 0x8) == 3) {
            return 8;
        }
        if ((*(s32*)((char*)GetAreaManager() + 0x4) == 1 && *(s32*)((char*)GetAreaManager() + 0x8) == 1 && tileState->mTileId == 0x270) || tileState->mTileId == 0x271 || tileState->mTileId == 0x361) {
            return 8;
        }
        if ((u16)(tileState->mTileId - 0x11) <= 2 || tileState->mTileId == 0x38 || tileState->mTileId == 0x3b || (u16)(tileState->mTileId - 0x50) <= 1 || tileState->mTileId == 0x78 || tileState->mTileId == 0x8f || (u16)(tileState->mTileId - 0x9d) <= 1 || tileState->mTileId == 0x1ae || tileState->mTileId == 0x1af) {
            return 8;
        }
        if (tileState->mTileId == 0x7c || tileState->mTileId == 0x83) {
            return 9;
        }
        return 0;
    }
}
#pragma opt_propagation reset
// A player's heavy blow lands on the ground at pos. If the map tile there reacts to it, replace it with its struck
// version, set its room flag when it has one, and play a sound; other tiles are left to fn_802A3164.
// Returns 0 when nothing happened.
extern "C" s32 fn_802A1D44(WaveTileState* tileState, const volatile JGeometry::TVec2<f32>* pos, s32 playerIndex, u32 room) {
    s32 tileIndex;
    s32 persistentFlag;
    f32 x, y;
    y = pos->y;
    x = pos->x;
    JGeometry::TVec2<f32> samplePosition;
    samplePosition.y=y;
    samplePosition.x=x;
    tileState->mTileIndex = Map_GetTileIndexAtPosition(&samplePosition, room);
    tileState->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, tileState->mTileIndex);
    s32 changed = 1;
    u16 tileId = tileState->mTileId;
    if (tileId == 0x76) {
        JGeometry::TVec2<f32> replacementPosition;
        f32 x,y;
        y=pos->y;
        x=pos->x;
        replacementPosition.y=y;
        replacementPosition.x=x;
        tileState = (WaveTileState*)lbl_8053AC98;
        tileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
        tileIndex = tileState->mTileIndex;
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, 0x77);
        persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)tileState->mTileIndex);
        if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
            fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
        }
        PlayPlayerSoundByIndex(playerIndex, 0x20026);
    } else if (tileId == 0x3a) {
        JGeometry::TVec2<f32> replacementPosition;
        f32 x,y;
        y=pos->y;
        x=pos->x;
        replacementPosition.y=y;
        replacementPosition.x=x;
        tileState = (WaveTileState*)lbl_8053AC98;
        tileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
        tileIndex = tileState->mTileIndex;
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, 0x3b);
        persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)tileState->mTileIndex);
        if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
            fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
        }
        PlayPlayerSoundByIndex(playerIndex, 0x20026);
    } else if (tileId == 0x3f) {
        JGeometry::TVec2<f32> replacementPosition;
        f32 x,y;
        y=pos->y;
        x=pos->x;
        replacementPosition.y=y;
        replacementPosition.x=x;
        tileState = (WaveTileState*)lbl_8053AC98;
        tileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
        tileIndex = tileState->mTileIndex;
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, 0x3e);
        persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)tileState->mTileIndex);
        if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
            fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
        }
        PlayPlayerSoundByIndex(playerIndex, 0x20026);
    } else if (tileId == WAVE_TILE_NOT_STRUCK) {
        JGeometry::TVec2<f32> replacementPosition;
        f32 x,y;
        y=pos->y;
        x=pos->x;
        replacementPosition.y=y;
        replacementPosition.x=x;
        tileState = (WaveTileState*)lbl_8053AC98;
        tileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
        tileIndex = tileState->mTileIndex;
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, WAVE_TILE_STRUCK_ONCE);
        persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)tileState->mTileIndex);
        if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
            fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
        }
        PlayPlayerSoundByIndex(playerIndex, 0x50013);
    } else if (tileId == WAVE_TILE_STRUCK_ONCE || tileId == 0x22e) {
        JGeometry::TVec2<f32> replacementPosition;
        f32 x,y;
        y=pos->y;
        x=pos->x;
        replacementPosition.y=y;
        replacementPosition.x=x;
        tileState = (WaveTileState*)lbl_8053AC98;
        tileState->mTileIndex = Map_GetTileIndexAtPosition(&replacementPosition, room & 0xfe);
        tileIndex = tileState->mTileIndex;
        fn_802D782C(GetAreaManager(), 1);
        MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, WAVE_TILE_STRUCK_TWICE);
        persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)tileState->mTileIndex);
        if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
            fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
        }
        PlayPlayerSoundByIndex(playerIndex, 0x50012);
    } else {
        if (fn_802A3164((char*)tileState, (JGeometry::TVec2<f32>*)pos, playerIndex, room) == 0) {
            changed = 0;
        }
    }
    return changed;
}

#pragma opt_common_subs off
static inline void WaveCutTile(const volatile JGeometry::TVec2<f32>* pos, s32 room, u16 param) {
    s32 n;
    s32 tile;
    void* mgr;
    JGeometry::TVec2<f32> t;
    f32 y,x;
    y=pos->y;x=pos->x;t.y=y;t.x=x;
    mgr=lbl_8053AC98;
    *(s32*)((u8*)mgr+0x20)=Map_GetTileIndexAtPosition(&t,room&0xfe);
    tile=*(s32*)((u8*)mgr+0x20);
    fn_802D782C(GetAreaManager(),1);
    MapData_SetTile(*(void**)(gGraphicsMgr+0x20),room,tile,param);
    n=fn_802D4C10(GetAreaManager(),room,(u16)*(s32*)((u8*)mgr+0x20));
    if(n!=-1)fn_802D7D00(GetAreaManager(),room,n,1);
}
// Sets the room flag of a replaced tile when it has one.
static inline void WaveSetTileFlag(s32 room, WaveTileState* shared) {
    s32 persistentFlag = fn_802D4C10(GetAreaManager(), room, (u16)shared->mTileIndex);
    if (persistentFlag != WAVE_TILE_NO_PERSISTENT_FLAG) {
        fn_802D7D00(GetAreaManager(), room, persistentFlag, 1);
    }
}
// Replaces the tile the shared state points at and sets its room flag.
static inline void WaveStoreTile(WaveTileState* shared, s32 room, u16 value) {
    s32 tileIndex = shared->mTileIndex;
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, tileIndex, value);
    WaveSetTileFlag(room, shared);
}
// Replaces the tile under pos.
static inline void WaveChangeTileAt(const volatile JGeometry::TVec2<f32>* pos, s32 room, u16 value) {
    WaveTileState* shared;
    JGeometry::TVec2<f32> cutPosition;
    f32 y, x;
    y = pos->y;
    x = pos->x;
    cutPosition.y = y;
    cutPosition.x = x;
    shared = (WaveTileState*)lbl_8053AC98;
    shared->mTileIndex = Map_GetTileIndexAtPosition(&cutPosition, room & 0xfe);
    WaveStoreTile(shared, room, value);
}
#pragma opt_common_subs reset
extern "C" s32 fn_80226AE0(JGeometry::TVec2<f32>*, s32);
extern "C" u8 fn_802D6AC4(void*, s32);
extern "C" void fn_802D6B24(void*, s32, s32);
extern "C" u8 fn_802D72BC(void*, s32);
extern "C" void fn_802D7310(void*, s32, s32);
extern "C" void fn_80226CA8(s32, u32, JGeometry::TVec3<f32>*);
extern "C" void Breakable_SpawnDrop(void*);
extern "C" u8 fn_802353AC(s32);
extern f32 lbl_8054078C;
// Spawns the 'GRAS' actor of a cut tile and returns its handle.
static inline void* WaveSpawnCutActor(u32 room, const volatile JGeometry::TVec2<f32>* pos, s32 param) {
    return Actor_CreateByID(GetActorPool(), 0x47524153, room, (JGeometry::TVec2<f32>*)pos, param, -1, -1);
}
static inline u8 WaveIsCutFlagSet(s32 handle) {
    return fn_802D6AC4(GetAreaManager(), handle);
}
static inline void WaveSetCutFlag(s32 handle) {
    fn_802D6B24(GetAreaManager(), handle, 1);
}
#pragma opt_lifetimes off
extern "C" void fn_802A20F0(WaveTileState* tileState, const volatile JGeometry::TVec2<f32>* pos, s32 who, u32 room, s32 param, s32 extra) {
    void* spawnId;
    ActorVt* spawned;
    f32 x, y;
    y = pos->y;
    x = pos->x;
    JGeometry::TVec2<f32> samplePosition;
    samplePosition.y = y;
    samplePosition.x = x;
    tileState->mTileIndex = Map_GetTileIndexAtPosition(&samplePosition, room);
    tileState->mTileId = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), (s32)room, tileState->mTileIndex);
    s32 handle = fn_80226AE0((JGeometry::TVec2<f32>*)pos, room);
    if (tileState->mTileId == 0x69) {
        WaveChangeTileAt(pos, (s32)room, 0x7a);
        void* id = WaveSpawnCutActor(room, pos, param);
        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor) actor->activate();
        PlayMenuSound(gSoundMgr, 3, -1);
    } else if (tileState->mTileId == 0x68) {
        WaveChangeTileAt(pos, (s32)room, 0x12);
        void* id = WaveSpawnCutActor(room, pos, param);
        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor) actor->activate();
    } else if (tileState->mTileId == 0x6a) {
        WaveChangeTileAt(pos, (s32)room, 0x50);
        void* id = WaveSpawnCutActor(room, pos, param);
        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor) actor->activate();
    } else if (tileState->mTileId == 0x70 || tileState->mTileId == 0x75 || tileState->mTileId == 0x6b) {
        void* id;
        if (param == 0x10000) {
            WaveChangeTileAt(pos, (s32)room, 0x5a);
            if (!WaveIsCutFlagSet(handle)) {
                if (tileState->mTileId == 0x6b) {
                    id = WaveSpawnCutActor(room, pos, param + 3);
                } else {
                    id = WaveSpawnCutActor(room, pos, param);
                }
                ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
                if (actor) Breakable_SpawnDrop(actor);
                WaveSetCutFlag(handle);
            }
        } else {
            WaveChangeTileAt(pos, (s32)room, 0x79);
            if (tileState->mTileId == 0x70) {
                id = WaveSpawnCutActor(room, pos, param);
            } else if (tileState->mTileId == 0x75) {
                id = WaveSpawnCutActor(room, pos, param + 1);
            } else if (tileState->mTileId == 0x6b) {
                if (WaveIsCutFlagSet(handle)) {
                    id = WaveSpawnCutActor(room, pos, param + 4);
                } else {
                    id = WaveSpawnCutActor(room, pos, param + 3);
                    WaveSetCutFlag(handle);
                }
            }
            ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
            if (actor) actor->activate();
        }
    } else if (tileState->mTileId == 0x74) {
        if (param == 0x10000) {
            WaveChangeTileAt(pos, room, 0x5a);
            if (!WaveIsCutFlagSet(handle)) {
                spawnId = WaveSpawnCutActor(room, pos, param + 0x100000);
                spawned = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), spawnId);
                if (spawned) Breakable_SpawnDrop(spawned);
                WaveSetCutFlag(handle);
            }
        } else {
            WaveChangeTileAt(pos, room, 0x7d);
            spawnId = WaveSpawnCutActor(room, pos, param + 0x100000);
            spawned = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), spawnId);
            if (spawned) spawned->activate();
        }
    } else if (tileState->mTileId == 0x146) {
        if (param == 0x10000) {
            WaveChangeTileAt(pos, room, 0x147);
            if (!WaveIsCutFlagSet(handle)) {
                spawnId = WaveSpawnCutActor(room, pos, param + 0x100000);
                spawned = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), spawnId);
                if (spawned) Breakable_SpawnDrop(spawned);
                WaveSetCutFlag(handle);
            }
        } else {
            WaveChangeTileAt(pos, room, 0x7d);
            spawnId = WaveSpawnCutActor(room, pos, param + 0x100000);
            spawned = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), spawnId);
            if (spawned) spawned->activate();
        }
    } else if (tileState->mTileId == 0xfa) {
        if (param == 0x10000) {
            WaveChangeTileAt(pos, room, 0x5a);
            if (!WaveIsCutFlagSet(handle)) {
                spawnId = WaveSpawnCutActor(room, pos, param + 0x200000);
                spawned = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), spawnId);
                if (spawned) Breakable_SpawnDrop(spawned);
                WaveSetCutFlag(handle);
            }
        } else if (!fn_802D72BC(GetAreaManager(), handle)) {
            fn_802D7310(GetAreaManager(), handle, 1);
            JGeometry::TVec3<f32> center;
            fn_80226CA8(handle, room, &center);
            center.x += lbl_8054078C;
            center.y += lbl_8054078C;
            Actor_CreateByID(GetActorPool(), 0x47524153, room, (JGeometry::TVec2<f32>*)&center, param + 0x200000, -1, -1);
        }
    } else if (tileState->mTileId == 0x71) {
        if (param == 0) {
            if (fn_802353AC(who) == 1) {
                WaveChangeTileAt(pos, room, 0x7b);
            } else {
                WaveChangeTileAt(pos, room, 0x7b);
            }
        } else {
            WaveChangeTileAt(pos, room, 0x5a);
        }
        void* id = Actor_CreateByID(GetActorPool(), 0x424f5244, room, (JGeometry::TVec2<f32>*)pos, 0, -1, -1);
        ActorVt* actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor) actor->activate();
        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24a, 1, 0, 0, 0, 1, lbl_80540790);
        SpawnParticleEffect(room, (JGeometry::TVec2<f32>*)pos, 0x24b, 1, 0, 0, 0, 1, lbl_80540790);
    }
    fn_802A3164((char*)tileState, pos, who, (s32)room);
    if (extra) {
        if (tileState->mTileId == 0xea) {
            WaveChangeTileAt(pos, room, 0x252);
            PlayPlayerSoundByIndex(who, 0x30006);
        } else if (tileState->mTileId == 0xeb) {
            WaveChangeTileAt(pos, room, 0x253);
            PlayPlayerSoundByIndex(who, 0x30006);
        } else if (tileState->mTileId == 0xec) {
            WaveChangeTileAt(pos, room, 0x254);
            PlayPlayerSoundByIndex(who, 0x30006);
        } else if (tileState->mTileId == 0xf9) {
            WaveChangeTileAt(pos, room, 0x25b);
            PlayPlayerSoundByIndex(who, 0x30006);
        } else if (tileState->mTileId == 0x159 && param == 0x10000) {
            WaveChangeTileAt(pos, room, 0x5a);
        }
    }
}
extern "C" u8 fn_802A3164(char* this_, const volatile JGeometry::TVec2<f32>* pos, s32 param_3, u32 room_) {
    JGeometry::TVec3<f32> ap;
    JGeometry::TVec2<f32> r;
    void* id;
    ActorVt* actor;
    f32 x, y;
    y = pos->y;
    x = pos->x;
    s32 room = room_;
    JGeometry::TVec2<f32> p;
    p.y = y;
    p.x = x;
    *(s32*)(this_ + 0x20) = Map_GetTileIndexAtPosition(&p, room);
    *(u16*)(this_ + 0x24) = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room, *(s32*)(this_ + 0x20));
    u8 ret = 1;
    if (*(u16*)(this_ + 0x24) >= 0x40 && *(u16*)(this_ + 0x24) <= 0x44) {
        if (*(u16*)(this_ + 0x24) == 0x41) {
            fn_802A3164_clear(pos, room, 0x12);
            s32 count = *(s32*)((char*)GetActorPool() + 0x1008);
            Actor* a;
            s32 off, i;
            for (i = 0, off = 0; i < count; off += 4, i++) {
                a = *(Actor**)((char*)GetActorPool() + off + 8);
                if (a != 0 && *(s32*)((char*)a + 0x1a0) == 0x54424f32 && room == *(s32*)((char*)a + 4)) {
                    ap = *(JGeometry::TVec3<f32>*)((char*)a + 0xc);
                    r.x = ap.x;
                    r.y = ap.y;
                    if (*(s32*)(this_ + 0x20) == Map_GetTileIndexAtPosition(&r, room)) {
                        a->detach();
                        break;
                    }
                }
            }
        } else if (*(u16*)(this_ + 0x24) == 0x43) {
            fn_802A3164_sub(pos, room, 0x50, 1);
        } else {
            fn_802A3164_sub(pos, room, 0x11, 1);
        }
        id = Actor_CreateByID(GetActorPool(), 0x5455424f, room, (JGeometry::TVec2<f32>*)pos, *(u16*)(this_ + 0x24) - 0x40, -1, -1);
        actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor != 0) {
            actor->activate();
        }
    } else if (*(u16*)(this_ + 0x24) >= 0x45 && *(u16*)(this_ + 0x24) <= 0x49) {
        if (*(u16*)(this_ + 0x24) == 0x46) {
            fn_802A3164_sub(pos, room, 0x14, 1);
        } else if (*(u16*)(this_ + 0x24) == 0x48) {
            fn_802A3164_sub(pos, room, 0x52, 1);
        } else {
            fn_802A3164_sub(pos, room, 0x15, 1);
        }
        id = Actor_CreateByID(GetActorPool(), 0x5455424f, room, (JGeometry::TVec2<f32>*)pos, *(u16*)(this_ + 0x24) - 0x45, -1, -1);
        actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor != 0) {
            actor->activate();
        }
    } else if (*(u16*)(this_ + 0x24) == 0x4e) {
        fn_802A3164_sub(pos, room, 0x11, 1);
        id = Actor_CreateByID(GetActorPool(), 0x5455424f, room, (JGeometry::TVec2<f32>*)pos, 0x80, -1, -1);
        actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor != 0) {
            actor->activate();
        }
    } else if (*(u16*)(this_ + 0x24) == 0x4f) {
        fn_802A3164_sub(pos, room, 0x11, 1);
        id = Actor_CreateByID(GetActorPool(), 0x5455424f, room, (JGeometry::TVec2<f32>*)pos, 0x100, -1, -1);
        actor = (ActorVt*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor != 0) {
            actor->activate();
        }
    } else {
        ret = 0;
    }
    return ret;
}

extern "C" void fn_802A381C(void* self, const JGeometry::TVec2<f32>* pos, u32 room, u32 value) {
    JGeometry::TVec2<f32> p;
    p.set(pos->x, pos->y);
    s32 r = Map_GetTileIndexAtPosition(&p, room & 0xfe);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, r, value);
}

#pragma opt_propagation off
extern "C" void Map_SetTileAndClearFlagAtPosition(char* self, const JGeometry::TVec2<f32>* __restrict pos, void* p3, u32 room, u32 value) {
    JGeometry::TVec2<f32> p;
    f32 x;
    f32 y;
    y = pos->y;
    x = pos->x;
    p.y = y;
    p.x = x;
    s32 r = Map_GetTileIndexAtPosition(&p, room & 0xfe);
    *(s32*)(self + 0x20) = r;
    s32 idx = *(s32*)(self + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, value);
    s32 n = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(self + 0x20));
    if (n != -1) {
        fn_802D7D00(GetAreaManager(), room, n, 0);
    }
}
#pragma opt_propagation off
extern "C" void Map_SetTileAndSetFlagAtPosition(char* self, const JGeometry::TVec2<f32>* __restrict pos, void* p3, u32 room, u32 value) {
    JGeometry::TVec2<f32> p;
    f32 x;
    f32 y;
    y = pos->y;
    x = pos->x;
    p.y = y;
    p.x = x;
    s32 r = Map_GetTileIndexAtPosition(&p, room & 0xfe);
    *(s32*)(self + 0x20) = r;
    s32 idx = *(s32*)(self + 0x20);
    fn_802D782C(GetAreaManager(), 1);
    MapData_SetTile(*(void**)(gGraphicsMgr + 0x20), room, idx, value);
    s32 n = fn_802D4C10(GetAreaManager(), room, (u16)*(s32*)(self + 0x20));
    if (n != -1) {
        fn_802D7D00(GetAreaManager(), room, n, 1);
    }
}

extern "C" const char* GetStageTypeName(void*);
extern "C" void LoadBgCharData(void*,void*,s32,s32,s32,s32);
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_lifetimes off
// Steps the animated background tiles: every few frames copies the next frame's
// character data from bg_anim_b_sch.bin and bg_anim_sch.bin into BG VRAM,
// picking the frame set from the current stage type.
extern "C" void UpdateBgTileAnimation(BgTileAnim* anim) {
    --anim->layerBTimer;
    if (anim->layerBTimer==0) {
        anim->layerBTimer=10;
        anim->layerBFrame+=2;
        if (anim->layerBFrame>=16) anim->layerBFrame=0;
        if (*(s32*)((u8*)GetAreaManager()+0x40)==16) {
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerBFrame]+0x4000;
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimBSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x3800,0x800);
        } else {
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerBFrame];
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimBSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x3800,0x800);
        }
    }
    --anim->layerTimer;
    if (anim->layerTimer==0) {
        anim->layerTimer=10;
        ++anim->layerFrame;
        if (anim->layerFrame>=8) anim->layerFrame=0;
        const char* stageType=GetStageTypeName(GetAreaManager());
        char kind=*stageType;
        if (kind=='l') {
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerFrame]+0x2000;
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x5800,0x400);
            anim->layerTimer=20;
        } else if (kind=='s'||kind=='w') {
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerFrame]+0x6000;
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x1c00,0x400);
        } else if (kind=='k'||kind=='v') {
            if (anim->layerFrame>=4) anim->layerFrame=0;
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerFrame]+0x1000;
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x5c00,0x400);
        } else if (*(s32*)((u8*)GetAreaManager()+0x40)==0x1b || *(const u8*)stageType=='y') {
            if (anim->layerFrame>=4) anim->layerFrame=0;
            s32 srcOffset=sBgAnimFrameOffsets[anim->layerFrame*2]+0x4000;
            void* res=(*(JKRArchive**)((u8*)gGameContext+GAME_UI_ARCHIVE))->getResource('SCH ',sBgAnimSch);
            LoadBgCharData(*(void**)(gGraphicsMgr+0x20),res,srcOffset,0,0x5800,0x800);
        }
    }
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
extern "C" void fn_802A3D80(char* p) {
    *(s32*)(p + 0x8) = 10;
    *(s32*)(p + 0xc) = 0;
    *(s32*)(p + 0x10) = 10;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x18) = 10;
    *(s32*)(p + 0x1c) = 0;
}

extern "C" WaveOwner* fn_802A3DA4(WaveOwner* this_, s16 del) {
    if (this_ != 0) {
        this_->vtbl = lbl_804A7C98;
        lbl_8053AC98 = 0;
        if (this_->mpSub != 0) {
            ((WaveSub*)this_->mpSub)->release(1);
        }
        this_->mpSub = 0;
        if (del > 0) {
            delete this_;
        }
    }
    return this_;
}

extern "C" WaveOwner* fn_802A3E2C(WaveOwner* this_) {
    this_->vtbl = lbl_804A7C98;
    lbl_8053AC98 = this_;
    WaveController* w = new WaveController(0, 0, 8);
    this_->mpSub = w;
    return this_;
}

extern "C" char lbl_804D0968[];
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_802A3E94(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}
// Register this file's static initialiser.
__declspec(section ".ctors") extern void (*const fn_802A3E94_reference)(void) = fn_802A3E94;
