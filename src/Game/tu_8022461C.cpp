#include "Game/RegionalOffsets.h"
#include "Game/TileCollision.h"
// TU 0x8022461c-0x80226fc8.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" u8* GetAreaManager(void);
extern "C" u16 MapData_GetTile(void* mgr, s32 room, s32 idx);
extern char* gGraphicsMgr;
extern char* gGameContext;
extern const u16 gTerrainByTileId[];
extern const f32 sStage7TerrainBoundaryY;
static const u16 lbl_8046AAB0[12] = {0x95, 0x96, 0x97, 0x98, 0xa4, 0xa5, 0xa6, 0xa7, 0xb4, 0xb5, 0xb6, 0xb7};
static const u16 sSwimmableTileKinds[9] = {0xd, 0x3b, 0x3c, 0x3d, 0x5c, 0x5d, 0x5e, 0x5f, 0x3e};
static const u16 sShallowWaterTileKinds[5] = {0x39, 0x58, 0x59, 0x5a, 0x5b};
static const u16 lbl_8046AAE8[13] = {0x270, 0x271, 0x272, 0x274, 0x275, 0x27b, 0x27d, 0x27f, 0x2a0, 0x2a1, 0x2a2, 0x2a5, 0x2a7};
static const u16 lbl_8046AB04[13] = {0x270, 0x271, 0x272, 0x27d, 0x27f, 0x2a0, 0x2a1, 0x2a2, 0x2a5, 0x2a7, 0x56, 0x57, 0x361};
static const u16 lbl_8046AB20[5] = {0x262, 0x265, 0x267, 0x26a, 0x26d};
extern char gGameSharedState[];

// ---- Tile_IsBlockedAt.cpp ----
// Tile_IsBlockedAt - trivial thin wrapper: tail-calls not-yet-seen fn_802260DC
// with its arguments unchanged and returns its result. Sibling of
// fn_801CE800's Map_GetTerrainAtPosition (extab_801ce800.s) - both sit in the same
// 0x80226xxx cluster.
extern "C" s32 fn_802260DC(f32* pos, s32 room, u8 kind);
static inline BOOL tileTableHas5(u16 tile, const u16* p) {
    for (u32 i = 5; i != 0; i--, p++) {
        if (tile == *p) return TRUE;
    }
    return FALSE;
}
extern "C" BOOL IsFootstepEffectTileAt(f32* pos, s32 room);

extern "C" s32 fn_802255F4(f32* pos, s32 room) {
return IsFootstepEffectTileAt(pos, room);
}

// Whether the map tile kind under `pos` in `room` is one of sShallowWaterTileKinds; together with
// the swimmable test it picks splash effects instead of dust. The kind lookup is the same as
// Tile_IsSwimmable's (0xf outside the room, 0xe becomes 0x51 in stage 7's alternate-mode areas).
extern "C" BOOL Tile_IsShallowWater(f32* pos, s32 room) {
    struct TileRect { f32 x0, y0, x1, y1; };
    struct TileStageMap {
        u8 pad[0x60];
        u8 cells[10][10];
    };
    struct Lookup {
        // The tile id at pos, from the room's rectangle (TV rooms < 8 and GBA rooms differ).
        static inline u16 tileAtOrdered(const f32* pos, u32 room) {
            u8* stage = GetAreaManager();
            const TileRect rect = *(TileRect*)(((s32)room < 8) ? stage + 0xcc : stage + 0xdc);
            f32 left;
            f32 px = pos[0];
            left = rect.x0;
            u8 inside = (px >= left && pos[1] >= rect.y0 && px < rect.x1 && pos[1] < rect.y1);
            if (!inside) return 0xf;
            s32 x = px - left;
            s32 y = pos[1] - rect.y0;
            if (x < 0) x = 0;
            else if (x >= 0x200) x = 0x1ff;
            if (y < 0) y = 0;
            else if (y >= 0x200) y = 0x1ff;
            return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
        }
        static inline u32 tileKindAt(const f32* pos, u32 room) {
            u16 kind = gTerrainByTileId[tileAtOrdered(pos, room)];
            u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            if (regions[1][room + 0x31df] != 0) {
                if (kind == 0) return 2;
                if (kind == 0x61) return 0;
                return kind;
            }
            if (kind == 0xe && (u8)gGameContext[0x7f] != 0) {
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
                    s32 cellX = *(s32*)(GetAreaManager() + 0x14);
                    u8* stage = GetAreaManager();
                    u8* map = GetAreaManager();
                    s32 cell = ((TileStageMap*)map)->cells[*(s32*)(stage + 0x18)][cellX];
                    if (cell == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
                }
            }
            goto normal;
        special:
            return 0x51;
        normal:
            return kind;
        }
    };
    u32 kind = Lookup::tileKindAt(pos, room);
    for (s32 i = 0; i < 5; i++) {
        if ((u16)kind == sShallowWaterTileKinds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the map tile under `pos` in `room` is one of the nine tile kinds in sSwimmableTileKinds.
// The kind comes from the tile id through gTerrainByTileId; outside the room's rectangle it is 0xf,
// and stage 7 areas 2 and 3 (the latter only on cell kind 0x10 past sStage7TerrainBoundaryY) turn kind
// 0xe into 0x51 in the alternate mode (gGameContext[0x7f]).
extern "C" BOOL fn_802258D4(f32* pos, s32 room) {
    struct TileRect { f32 x0, y0, x1, y1; };
    struct TileStageMap {
        u8 pad[0x60];
        u8 cells[10][10];
    };
    struct Lookup {
        // The tile id at pos, from the room's rectangle (TV rooms < 8 and GBA rooms differ).
        static inline u16 tileAtOrdered(const f32* pos, u32 room) {
            u8* stage = GetAreaManager();
            const TileRect rect = *(TileRect*)(((s32)room < 8) ? stage + 0xcc : stage + 0xdc);
            f32 left;
            f32 px = pos[0];
            left = rect.x0;
            u8 inside = (px >= left && pos[1] >= rect.y0 && px < rect.x1 && pos[1] < rect.y1);
            if (!inside) return 0xf;
            s32 x = px - left;
            s32 y = pos[1] - rect.y0;
            if (x < 0) x = 0;
            else if (x >= 0x200) x = 0x1ff;
            if (y < 0) y = 0;
            else if (y >= 0x200) y = 0x1ff;
            return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
        }
        static inline u32 tileKindAt(const f32* pos, u32 room) {
            u16 kind = gTerrainByTileId[tileAtOrdered(pos, room)];
            u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            if (regions[1][room + 0x31df] != 0) {
                if (kind == 0) return 2;
                if (kind == 0x61) return 0;
                return kind;
            }
            if (kind == 0xe && (u8)gGameContext[0x7f] != 0) {
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
                    s32 cellX = *(s32*)(GetAreaManager() + 0x14);
                    u8* stage = GetAreaManager();
                    u8* map = GetAreaManager();
                    s32 cell = ((TileStageMap*)map)->cells[*(s32*)(stage + 0x18)][cellX];
                    if (cell == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
                }
            }
            goto normal;
        special:
            return 0x51;
        normal:
            return kind;
        }
    };
    u32 kind = Lookup::tileKindAt(pos, room);
    for (s32 i = 0; i < 9; i++) {
        if ((u16)kind == sSwimmableTileKinds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the map tile kind under `pos` in `room` is water the player can swim in
// (one of sSwimmableTileKinds); the swim state leaves swimming when this is false.
extern "C" BOOL Tile_IsSwimmable(f32* pos, s32 room) {
    struct TileRect { f32 x0, y0, x1, y1; };
    struct TileStageMap {
        u8 pad[0x60];
        u8 cells[10][10];
    };
    struct Lookup {
        // The tile id at pos, from the room's rectangle (TV rooms < 8 and GBA rooms differ).
        static inline u16 tileAtOrdered(const f32* pos, u32 room) {
            u8* stage = GetAreaManager();
            const TileRect rect = *(TileRect*)(((s32)room < 8) ? stage + 0xcc : stage + 0xdc);
            f32 left;
            f32 px = pos[0];
            left = rect.x0;
            u8 inside = (px >= left && pos[1] >= rect.y0 && px < rect.x1 && pos[1] < rect.y1);
            if (!inside) return 0xf;
            s32 x = px - left;
            s32 y = pos[1] - rect.y0;
            if (x < 0) x = 0;
            else if (x >= 0x200) x = 0x1ff;
            if (y < 0) y = 0;
            else if (y >= 0x200) y = 0x1ff;
            return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
        }
        static inline u32 tileKindAt(const f32* pos, u32 room) {
            u16 kind = gTerrainByTileId[tileAtOrdered(pos, room)];
            u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            if (regions[1][room + 0x31df] != 0) {
                if (kind == 0) return 2;
                if (kind == 0x61) return 0;
                return kind;
            }
            if (kind == 0xe && (u8)gGameContext[0x7f] != 0) {
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
                    s32 cellX = *(s32*)(GetAreaManager() + 0x14);
                    u8* stage = GetAreaManager();
                    u8* map = GetAreaManager();
                    s32 cell = ((TileStageMap*)map)->cells[*(s32*)(stage + 0x18)][cellX];
                    if (cell == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
                }
            }
            goto normal;
        special:
            return 0x51;
        normal:
            return kind;
        }
    };
    u32 kind = Lookup::tileKindAt(pos, room);
    for (s32 i = 0; i < 9; i++) {
        if ((u16)kind == sSwimmableTileKinds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" s32 Tile_IsBlockedAt(f32* pos, s32 room, u8 kind) {
    return fn_802260DC(pos, room, kind);
}

extern "C" u32 Map_GetTerrainAtPosition(f32* pos, s32 room) {
    // Resolve the terrain at a room position, including stage-specific overrides.
    struct TileRect { f32 x0, y0, x1, y1; };
    struct TileStageMap {
        u8 pad[0x60];
        u8 cells[10][10];
    };
    struct Lookup {
        static inline u16 tileAtOrdered(const f32* pos, u32 room) {
            u8* area = GetAreaManager();
            const TileRect bounds = *(TileRect*)(((s32)room < 8) ? area + 0xcc : area + 0xdc);
            f32 x0;
            f32 worldX = pos[0];
            x0 = bounds.x0;
            u8 inside = (worldX >= x0 && pos[1] >= bounds.y0 && worldX < bounds.x1 && pos[1] < bounds.y1);
            if (!inside) return 0xf;
            s32 x = worldX - x0;
            s32 y = pos[1] - bounds.y0;
            if (x < 0) x = 0;
            else if (x >= 0x200) x = 0x1ff;
            if (y < 0) y = 0;
            else if (y >= 0x200) y = 0x1ff;
            return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
        }
        static inline u32 tileKindAt(const f32* pos, u32 room) {
            u16 terrain = gTerrainByTileId[tileAtOrdered(pos, room)];
            u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            if (regions[1][room + 0x31df] != 0) {
                if (terrain == 0) return 2;
                return terrain == 0x61 ? 0 : terrain;
            }
            if (terrain == 0xe && (u8)gGameContext[0x7f] != 0) {
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
                    s32 x = *(s32*)(GetAreaManager() + 0x14);
                    u8* areaManager = GetAreaManager();
                    u8* stageMap = GetAreaManager();
                    s32 cellId = ((TileStageMap*)stageMap)->cells[*(s32*)(areaManager + 0x18)][x];
                    if (cellId == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
                }
            }
            goto normal;
        special:
            return 0x51;
        normal:
            return terrain;
        }
    };
    return Lookup::tileKindAt(pos, room);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

struct TileRect { f32 x0, y0, x1, y1; };
extern "C" u8* GetAreaManager(void);
extern "C" u16 MapData_GetTile(void* mgr, s32 room, s32 idx);
extern char* gGraphicsMgr;
extern char* gGameContext;
extern const u16 gTerrainByTileId[];

static inline s32 tileClamp(s32 v) {
    if (v < 0) {
        v = 0;
    } else if (v >= 0x200) {
        v = 0x1ff;
    }
    return v;
}

static inline u8 tileInRect(const TileRect& r, const f32* pos) {
    u8 in = 0;
    if (pos[0] >= r.x0 && pos[1] >= r.y0 && pos[0] < r.x1 && pos[1] < r.y1) {
        in = 1;
    }
    return in;
}

static inline s32 tileClampI(s32 v) {
    if (v < 0) {
        v = 0;
    } else if (v >= 0x200) {
        v = 0x1ff;
    }
    return v;
}

static inline u16 tileRead(s32 room, s32 x, s32 y) {
    return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                       (x & 0x100) | ((y << 1) & 0x200) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
}

static inline u16 tileAtOrdered(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) return 0xf;
    s32 x = px - x0;
    s32 y = pos[1] - r.y0;
    if (x < 0) x = 0;
    else if (x >= 0x200) x = 0x1ff;
    if (y < 0) y = 0;
    else if (y >= 0x200) y = 0x1ff;
    return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
        ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
}

static inline u16 tileAt(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    if (!tileInRect(r, pos)) {
        return 0xf;
    }
    s32 x = pos[0] - r.x0;
    s32 y = pos[1] - r.y0;
    return tileRead(room, tileClampI(x), tileClampI(y));
}

extern "C" BOOL fn_80224A04(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    if (room < 8 && GetAreaManager()[0x131f1] != 0) {
        if (tile == 0x1b0 || tile == 0x1bb) return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_80224B88(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    if (room < 8 && GetAreaManager()[0x131f1] != 0) {
        if (tile == 0x1b0 || tile == 0x1bb) return TRUE;
    }
    return FALSE;
}

extern const u16 lbl_8053FF48[2];
extern const u16 lbl_8053FF4C[2];

extern "C" BOOL fn_80224D0C(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    for (s32 i = 0; i < 2; i++) {
        if (tile == lbl_8053FF4C[i]) return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_80224E88(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
            u8* g = GetAreaManager();
            const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
            f32 x0;
            f32 px = pos[0];
            x0 = r.x0;
            u32 tile;
            u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
            if (!in) {
                tile = 0xf;
            } else {
                s32 x;
                s32 y;
                x = px - x0;
                y = pos[1] - r.y0;
                if (x < 0) x = 0;
                else if (x >= 0x200) x = 0x1ff;
                if (y < 0) y = 0;
                else if (y >= 0x200) y = 0x1ff;
                tile = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                    ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
            }
            return tile;
        }
    };
    u16 tt = Lookup::get(pos, room);
    BOOL r2 = FALSE;
    for (s32 i = 0; i < 2; i++) {
        if (tt == lbl_8053FF4C[i]) {
            r2 = TRUE;
            break;
        }
    }
    return r2;
}

extern "C" BOOL fn_80225000(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    for (s32 i = 0; i < 2; i++) {
        if (tile == lbl_8053FF48[i]) return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_8022517C(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
            u8* g = GetAreaManager();
            const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
            f32 x0;
            f32 px = pos[0];
            x0 = r.x0;
            u32 tile;
            u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
            if (!in) {
                tile = 0xf;
            } else {
                s32 x;
                s32 y;
                x = px - x0;
                y = pos[1] - r.y0;
                if (x < 0) x = 0;
                else if (x >= 0x200) x = 0x1ff;
                if (y < 0) y = 0;
                else if (y >= 0x200) y = 0x1ff;
                tile = MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                    ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
            }
            return tile;
        }
    };
    u16 tt = Lookup::get(pos, room);
    BOOL r2 = FALSE;
    for (s32 i = 0; i < 2; i++) {
        if (tt == lbl_8053FF48[i]) {
            r2 = TRUE;
            break;
        }
    }
    return r2;
}

#pragma opt_common_subs off
// Whether the map tile under `pos` in `room` is one where the player's steps raise
// effect 0xD7. Only some stages have such tiles: in adventure mode (gGameContext's byte
// 0x7F) stage 7 areas 0 and 2 (side-view rooms use their own list there); otherwise the
// stages whose stage * 4 + area (gGameSharedState +0x128/+0x12C) is 4 or 9.
extern "C" BOOL IsFootstepEffectTileAt(f32* pos, s32 room) {
    u16 tile = tileAtOrdered(pos, room);
    s32 i;

    if (*(u8*)(gGameContext + 0x7f) != 0) {
        // area manager +0x4: stage, +0x8: area
        if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 0) {
            for (i = 0; i < 13; i++) {
                if (tile == lbl_8046AAE8[i]) return TRUE;
            }
            return FALSE;
        }
        if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) {
            u8 (*areaManager)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            // byte 0x131DF + room: the room is seen from the side
            if (areaManager[1][room + 0x31df] != 0) {
                for (i = 0; i < 5; i++) {
                    if (tile == lbl_8046AB20[i]) return TRUE;
                }
            } else {
                for (i = 0; i < 13; i++) {
                    if (tile == lbl_8046AB04[i]) return TRUE;
                }
            }
            return FALSE;
        }
        return FALSE;
    }
    s32 stageIndex = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x12c)) + *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x128)) * 4;
    if (stageIndex == 4 || stageIndex == 9) {
        for (i = 0; i < 13; i++) {
            if (tile == lbl_8046AAE8[i]) return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
#pragma opt_common_subs reset
extern const u16 lbl_8046AB2C[0x5e];

extern "C" BOOL fn_8022486C(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    for (s32 i = 0; i < 0x5e; i++) {
        if (tile == lbl_8046AB2C[i]) {
            return TRUE;
        }
    }
    return FALSE;
}


extern "C" u32 fn_80226AE0(f32* pos, s32 room) {
    u8* g = GetAreaManager();
    TileRect r = *(TileRect*)((room < 8) ? g + 0xcc : g + 0xdc);
    s32 x = pos[0] - r.x0;
    s32 y = pos[1] - r.y0;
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
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
}

extern "C" u32 Map_GetTileIndexAtPosition(f32* pos, s32 room) {
    u8* g = GetAreaManager();
    TileRect r = *(TileRect*)((room < 8) ? g + 0xcc : g + 0xdc);
    s32 x = pos[0] - r.x0;
    s32 y = pos[1] - r.y0;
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
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf);
}

extern "C" u16 getMapTileId(f32* pos, u32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, s32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)((room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    return Lookup::get(pos, room);
}
extern "C" u16 fn_80226998(f32* pos, u32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, s32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)((room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 y;
        s32 x = px - x0;
        y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    return Lookup::get(pos, room);
}

extern const f32 lbl_8053FF54;

#pragma opt_propagation off
extern "C" void fn_80226CA8(s32 idx, s32 room, JGeometry::TVec3<f32>* out) {
    JGeometry::TVec3<f32> v(*out);
    u8* g = GetAreaManager();
    TileRect* src = (TileRect*)((room < 8) ? g + 0xcc : g + 0xdc);
    s32 iy = ((idx >> 1) & 0x100);
    iy += idx & 0xf0;
    s32 ix = (idx & 0x100) + (idx & 0xf) * 16;
    TileRect r = *src;
    v.x = (f32)ix + r.x0;
    v.y = (f32)iy + r.y0;
    v.z = lbl_8053FF54;
    *out = v;
}
#pragma opt_propagation reset

extern "C" BOOL fn_80225EF4(f32* pos, s32 room) {
    struct Lookup {
        static inline u16 get(const f32* pos, u32 room) {
    u8* g = GetAreaManager();
    const TileRect r = *(TileRect*)(((s32)room < 8) ? g + 0xcc : g + 0xdc);
    f32 x0;
    f32 px = pos[0];
    x0 = r.x0;
    u8 in = (px >= x0 && pos[1] >= r.y0 && px < r.x1 && pos[1] < r.y1);
    if (!in) {
        return 0xf;
    } else {
        s32 x = px - x0;
        s32 y = pos[1] - r.y0;
        if (x < 0) x = 0;
        else if (x >= 0x200) x = 0x1ff;
        if (y < 0) y = 0;
        else if (y >= 0x200) y = 0x1ff;
        return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
            ((y & 0x100) << 1) | (x & 0x100) | (y & 0xf0) | ((x >> 4) & 0xf)) & 0x3ff;
    }
        }
    };
    u16 tile = Lookup::get(pos, room);
    for (s32 i = 0; i < 12; i++) {
        if (tile == lbl_8046AAB0[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

struct TileStageMap {
    u8 pad[0x60];
    u8 cells[10][10];
};

static inline u32 tileKindAt(const f32* pos, u32 room) {
    u16 tile = gTerrainByTileId[tileAtOrdered(pos, room)];
    u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
    if (regions[1][room + 0x31df] != 0) {
        if (tile == 0) return 2;
        if (tile == 0x61) return 0;
        return tile;
    }
    if (tile == 0xe && (u8)gGameContext[0x7f] != 0) {
        if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
        if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
            s32 x = *(s32*)(GetAreaManager() + 0x14);
            u8* g2 = GetAreaManager();
            u8* h = GetAreaManager();
            s32 value = ((TileStageMap*)h)->cells[*(s32*)(g2 + 0x18)][x];
            if (value == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
        }
    }
    goto normal;
special:
    return 0x51;
normal:
    return tile;
}

// Tests whether the point falls in the blocking part of its tile for the given room and mode.
extern "C" s32 fn_802260DC(f32* position, s32 room, u8 collisionMode) {
    s32 tileKind = tileKindAt(position, room) & 0xffff;
    if (tileKind == 0 || tileKind == 2 || tileKind == 0x50) return 0;
    if (tileKind == 0x22 && GetAreaManager()[0x170] == 0) return 0;
    if (collisionMode == 1 && (tileKind == 0xc || tileKind == 0x39)) return 0;
    if (collisionMode == 1 && (tileKind == 3 || tileKind == 0xe || tileKind == 0x3a)) return 0;
    if (collisionMode == 1 && tileKind >= 0x4c && tileKind <= 0x4f) return 0;
    if (tileKind == 0x25) return (u8)(GetAreaManager()[0x171] == 0);
    if (tileKind == 0x26) return (u8)(GetAreaManager()[0x171] == 1);
    if (tileKind == TILE_COLLISION_TOP_HALF) {
        if (((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_BOTTOM_HALF) {
        if (((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_LEFT_HALF) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_RIGHT_HALF) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_TOP_LEFT) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2 || ((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_TOP_RIGHT) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2 || ((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_BOTTOM_LEFT) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) >= TILE_COLLISION_CELL_SIZE / 2 || ((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2) return 0;
    } else if (tileKind == TILE_COLLISION_BOTTOM_RIGHT) {
        if (((s32)position[0] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2 || ((s32)position[1] & (TILE_COLLISION_CELL_SIZE - 1)) < TILE_COLLISION_CELL_SIZE / 2) return 0;
    }
    return 1;
}

struct Tu8022G {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[0x8];
    s32 f14;
    s32 f18;
};
extern const u16 gTerrainByTileId[0x400];
extern char* gGameContext;
extern const f32 sStage7TerrainBoundaryY;

#define TG() ((Tu8022G*)GetAreaManager())
// Returns the terrain/cell type at world position `pos` in `room`, applying
// side-view room remapping (0 -> 2, 0x61 -> 0) and Stage 7 alternate-mode
// overrides (0xE -> 0x51). Uses fallback tile 0xF when outside room bounds.
extern "C" u32 getMapCellType(f32* pos, s32 room) {
    struct Lookup {
        // Reads the 10-bit map tile ID at `pos` from the room's TV (< 8) or GBA (>= 8) bounds.
        static inline u16 tileAtOrdered(const f32* pos, u32 room) {
            u8* areaMgr = GetAreaManager();
            const TileRect bounds = *(TileRect*)(((s32)room < 8) ? areaMgr + 0xcc : areaMgr + 0xdc);
            f32 left;
            f32 worldX = pos[0];
            left = bounds.x0;
            u8 inside = (worldX >= left && pos[1] >= bounds.y0 && worldX < bounds.x1 && pos[1] < bounds.y1);
            if (!inside) return 0xf;
            s32 localX = worldX - left;
            s32 localY = pos[1] - bounds.y0;
            if (localX < 0) localX = 0;
            else if (localX >= 0x200) localX = 0x1ff;
            if (localY < 0) localY = 0;
            else if (localY >= 0x200) localY = 0x1ff;
            return MapData_GetTile(*(void**)(gGraphicsMgr + 0x20), room,
                ((localY & 0x100) << 1) | (localX & 0x100) | (localY & 0xf0) | ((localX >> 4) & 0xf)) & 0x3ff;
        }
        // Looks up the terrain type for the tile at `pos` and applies room/stage overrides.
        static inline u32 tileKindAt(const f32* pos, u32 room) {
            u16 terrain = gTerrainByTileId[tileAtOrdered(pos, room)];
            u8 (*regions)[0x10000] = (u8 (*)[0x10000])GetAreaManager();
            if (regions[1][room + 0x31df] != 0) {
                if (terrain == 0) return 2;
                if (terrain == 0x61) return 0;
                return terrain;
            }
            if (terrain == 0xe && (u8)gGameContext[0x7f] != 0) {
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 2) goto special;
                if (*(s32*)(GetAreaManager() + 4) == 7 && *(s32*)(GetAreaManager() + 8) == 3) {
                    s32 cellX = *(s32*)(GetAreaManager() + 0x14);
                    u8* areaMgr = GetAreaManager();
                    u8* stageMap = GetAreaManager();
                    s32 cellId = ((TileStageMap*)stageMap)->cells[*(s32*)(areaMgr + 0x18)][cellX];
                    if (cellId == 0x10 && pos[1] > sStage7TerrainBoundaryY) goto special;
                }
            }
            goto normal;
        special:
            return 0x51;
        normal:
            return terrain;
        }
    };
    return Lookup::tileKindAt(pos, room);
}
