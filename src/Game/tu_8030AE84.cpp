#include "types.h"
#include "sdk/stl/float.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

enum {
    GBA_ROOM_MIN = 8,
    GBA_SCREEN_WIDTH = 240,
    GBA_SCREEN_HEIGHT = 160,
    GBA_ROOM_SIZE = 512,
    GBA_BOUND_STEP = 8,
    GBA_BOUND_STEPS = GBA_ROOM_SIZE / GBA_BOUND_STEP
};

// Reciprocal square root from frsqrte with one Newton step; x must be > 0.
static inline f32 rsqrt_step(f32 x) {
    f32 r = (f32)__frsqrte(x);
    return (0.5f * r) * (3.0f - x * (r * r));
}

static inline f32 rsqrt_guard(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    return rsqrt_step(x);
}

static inline f32 sqrt_guard(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    return x * rsqrt_step(x);
}

extern "C" f32 sqrtf(f32 x);
extern "C" int ResolveLinkedPlayerIndex(int);
extern "C" int GetPlayerRoom(int);
extern "C" u8 fn_80234950(int id);
extern "C" u8 fn_80234ECC(int id);
extern "C" u8* GetAreaManager(void);
extern "C" f32* GetPlayerPosition(int);
extern "C" void fn_8030B97C(u8*);


extern "C" void fn_8030AE84(u8* p, f32* rect)
{
    rect[0] = *(int*)(p + 0x290);
    rect[1] = *(int*)(p + 0x294);
    rect[2] = *(int*)(p + 0x290) + 0xf0;
    rect[3] = *(int*)(p + 0x294) + 0xa0;
}

extern "C" s32 GbaView_IsRectVisible(u8* p, s32 id, f32* rect, u8 flag) {
    if (id < 8 || id != *(s32*)(p + 0x28c)) {
        return 0;
    }
    if (flag) {
        if ((s32)rect[2] < *(s32*)(p + 0x290)) {
            return 0;
        }
        if ((s32)rect[0] > *(s32*)(p + 0x290) + 0xf0) {
            return 0;
        }
        if ((s32)rect[3] < *(s32*)(p + 0x294)) {
            return 0;
        }
        if ((s32)rect[1] > *(s32*)(p + 0x294) + 0xa0) {
            return 0;
        }
    } else {
        s32 x = (s32)rect[0];
        if (x < *(s32*)(p + 0x290) || x > *(s32*)(p + 0x290) + 0xf0) {
            return 0;
        }
        x = (s32)rect[2];
        if (x < *(s32*)(p + 0x290) || x > *(s32*)(p + 0x290) + 0xf0) {
            return 0;
        }
        x = (s32)rect[1];
        if (x < *(s32*)(p + 0x294) || x > *(s32*)(p + 0x294) + 0xa0) {
            return 0;
        }
        x = (s32)rect[3];
        if (x < *(s32*)(p + 0x294) || x > *(s32*)(p + 0x294) + 0xa0) {
            return 0;
        }
    }
    return 1;
}

extern "C" int fn_8030B084(u8* p, int idx, f32* pos)
{
    if (idx < 8 || idx != *(int*)(p + 0x28c)) {
        return 0;
    }
    int x = (int)pos[0];
    if (x < *(int*)(p + 0x290) || x > *(int*)(p + 0x290) + 0xf0) {
        return 0;
    }
    int y = (int)pos[1];
    if (y < *(int*)(p + 0x294) || y > *(int*)(p + 0x294) + 0xa0) {
        return 0;
    }
    return 1;
}

extern "C" u8 Player_IsEnabled(void*);
extern "C" s32 fn_8030B110(u8* p, s32 id, f32* rect) {
    s32 x;
    s32 y;
    if (!Player_IsEnabled(*(void**)(p + 0x288)) || id != *(s32*)(p + 0x28c)) return 0;
    if (id < 8) return 1;
    x = (s32)rect[0];
    if (x < *(s32*)(p + 0x2a4) || x > *(s32*)(p + 0x2a0)) return 0;
    y = (s32)rect[1];
    if (y < *(s32*)(p + 0x2ac) || y > *(s32*)(p + 0x2a8)) return 0;
    return 1;
}

extern "C" int* fn_8030B1E8(u8* p, u8 arg1, u8 arg2, int arg3) {
    if (arg1 != *(u8*)(p + 0x2bc)) {
        if (arg2 == 0 || arg2 == 6) {
            *(u16*)(p + 0x2b8) = 0;
            *(s16*)(p + 0x2ba) = 0;
            *(u8*)(p + 0x2bc) = 0xff;
            *(u8*)(p + 0x284) = 0;
        } else {
            if (arg2 == 4) {
                *(u16*)(p + 0x2b8) = 0x60;
            } else if (arg2 == 5) {
                *(u16*)(p + 0x2b8) = 3;
            } else {
                *(u16*)(p + 0x2b8) = 8;
            }
            *(s16*)(p + 0x2ba) = 0;
            *(u8*)(p + 0x2bc) = arg1;
            *(u8*)(p + 0x284) = arg2;
        }
    } else if (arg2 != 6 && arg2 != *(u8*)(p + 0x284)) {
        if (arg2 == 4) {
            *(u16*)(p + 0x2b8) = 0x60;
        } else if (arg2 == 5) {
            *(u16*)(p + 0x2b8) = 3;
        } else {
            *(u16*)(p + 0x2b8) = 8;
        }
        *(s16*)(p + 0x2ba) = 0;
        *(u8*)(p + 0x2bc) = arg1;
        *(u8*)(p + 0x284) = arg2;
    }

    if (*(u16*)(p + 0x2b8) == 0) {
        return 0;
    }

    switch (*(u8*)(p + 0x284)) {
    case 2:
        *(s16*)(p + 0x2ba) += (0x160 - arg3) * 7 + 0xc0;
        break;
    case 3:
        *(s16*)(p + 0x2ba) += arg3 * 7 + 0xc0;
        break;
    case 5:
        *(s16*)(p + 0x2ba) += 0x120;
        break;
    default:
        *(s16*)(p + 0x2ba) += (*(u16*)(p + 0x2b8) << 4) + 0x100;
        break;
    }

    s16 angle = *(s16*)(p + 0x2ba);
    for (int i = 0; i < 160; i++) {
        *(int*)(p + i * 4 + 4) = (int)((f32)*(u16*)(p + 0x2b8) * JMath::sincosTable_.sinShort(angle));
        angle += 0x200;
    }

    if (*(u8*)(p + 0x284) == 0 || *(u8*)(p + 0x284) == 4) {
        *(u16*)(p + 0x2b8) -= 1;
    }

    return (int*)(p + 4);
}

#pragma opt_propagation off
extern "C" int fn_8030B570(u8* p, int* outX, int* outY) {
    int id = ResolveLinkedPlayerIndex(*(int*)(p + 0x288));
    int x;
    int y;

    if (fn_80234950(id)) {
        id = *(int*)(p + 0x2b4);
    }
    if (*(int*)(p + 0x28c) != GetPlayerRoom(id)) {
        id = *(int*)(p + 0x2b0);
    }
    if (*(int*)(p + 0x28c) != GetPlayerRoom(id)) {
        id = *(int*)(p + 0x288);
    }
    if (GetPlayerRoom(id) >= 8) {
        f32* pos = GetPlayerPosition(id);
        x = (int)pos[0];
        pos = GetPlayerPosition(id);
        y = (int)pos[1];
        if (fn_80234ECC(id)) {
            pos = GetPlayerPosition(id);
            y -= (int)pos[2];
        }
    } else {
        u8* a = GetAreaManager();
        u8* b = GetAreaManager();
        f32* pos = GetPlayerPosition(id);
        f32 d = pos[0] - *(f32*)(a + 0xcc);
        x = (int)(*(f32*)(b + 0xdc) + d);
        a = GetAreaManager();
        b = GetAreaManager();
        pos = GetPlayerPosition(id);
        d = pos[1] - *(f32*)(a + 0xd0);
        y = (int)(*(f32*)(b + 0xe0) + d);
    }

    y -= 0x50;
    x -= 0x78;
    if (x + 0xf0 >= *(int*)(p + 0x2a0)) {
        x = *(int*)(p + 0x2a0) - 0xf0;
    } else if (x <= *(int*)(p + 0x2a4)) {
        x = *(int*)(p + 0x2a4);
    }
    if (y + 0xa0 >= *(int*)(p + 0x2a8)) {
        y = *(int*)(p + 0x2a8) - 0xa0;
    } else if (y <= *(int*)(p + 0x2ac)) {
        y = *(int*)(p + 0x2ac);
    }

    x += *(int*)(p + 0x298);
    y += *(int*)(p + 0x29c);
    if (x < 0) {
        x = 0;
    } else if (x > 0x110) {
        x = 0x110;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 0x160) {
        y = 0x160;
    }

    *outX = x;
    *outY = y;
    return id;
}
#pragma opt_propagation reset
extern "C" void fn_8030B774(u8* p) {
    int x;
    int y;
    f32 dx;
    f32 dy;
    f32 d2;

    if (Player_IsEnabled(*(void**)(p + 0x288))) {
        if (*(int*)(p + 0x28c) != GetPlayerRoom(*(int*)(p + 0x288))) {
            *(int*)(p + 0x28c) = GetPlayerRoom(*(int*)(p + 0x288));
            fn_8030B97C(p);
        }
        *(int*)(p + 0x2b4) = fn_8030B570(p, &x, &y);
        if (*(int*)(p + 0x2b4) != *(int*)(p + 0x2b0)) {
            JGeometry::TVec2<f32> delta;
            delta.x = (f32)(x - *(int*)(p + 0x290));
            delta.y = (f32)(y - *(int*)(p + 0x294));
            dx = delta.x;
            dy = delta.y;
            d2 = delta.squared();
            if (sqrt_guard(d2) > 16.0f) {
                delta.normalize();
                dx = delta.x;
                dy = delta.y;
                *(int*)(p + 0x290) = (int)(16.0f * dx + (f32)*(int*)(p + 0x290));
                *(int*)(p + 0x294) = (int)(16.0f * dy + (f32)*(int*)(p + 0x294));
            } else {
                *(int*)(p + 0x290) = x;
                *(int*)(p + 0x294) = y;
                *(int*)(p + 0x2b0) = *(int*)(p + 0x2b4);
            }
        } else {
            *(int*)(p + 0x290) = x;
            *(int*)(p + 0x294) = y;
        }
    }
}

extern "C" u16 getMapTileId(void* pos, int room);
// Scan outward from the player for GBA camera bounds, leaving room for the full screen.
extern "C" void fn_8030B97C(u8* camera) {
    int room = GetPlayerRoom(*(int*)(camera + 0x288));
    u32 startX;
    u32 startY;
    u16 tileType;

    if (room < GBA_ROOM_MIN) {
        room = GBA_ROOM_MIN;
    }

    JGeometry::TVec3<f32> probe(*(Vec*)GetPlayerPosition(*(int*)(camera + 0x288)));
    startX = (u32)probe.x & ~(GBA_BOUND_STEP - 1);
    startY = (u32)probe.y & ~(GBA_BOUND_STEP - 1);
    probe.set((f32)startX, (f32)startY, 0.0f);

    for (int step = 0; step < GBA_BOUND_STEPS; step++) {
        if (probe.x >= (f32)GBA_ROOM_SIZE) {
            probe.x = (f32)GBA_ROOM_SIZE;
            break;
        }
        tileType = getMapTileId(&probe, room);
        if (tileType >= 8 && tileType < 0x10 && (tileType & 1)) {
            break;
        }
        probe.x += (f32)GBA_BOUND_STEP;
    }
    *(int*)(camera + 0x2a0) = (int)probe.x;
    if (*(int*)(camera + 0x2a0) < GBA_SCREEN_WIDTH) {
        *(int*)(camera + 0x2a0) = GBA_SCREEN_WIDTH;
    }

    probe.x = (f32)startX;
    for (int step = 0; step < GBA_BOUND_STEPS; step++) {
        if (probe.x < (f32)GBA_BOUND_STEP) {
            probe.x = 0.0f;
            break;
        }
        tileType = getMapTileId(&probe, room);
        if (tileType >= 8 && tileType < 0x10 && (tileType & 1)) {
            probe.x += (f32)GBA_BOUND_STEP;
            break;
        }
        probe.x -= (f32)GBA_BOUND_STEP;
    }
    *(int*)(camera + 0x2a4) = (int)probe.x;
    if (*(int*)(camera + 0x2a4) < 0) {
        *(int*)(camera + 0x2a4) = 0;
    }
    if (*(int*)(camera + 0x2a0) - *(int*)(camera + 0x2a4) < GBA_SCREEN_WIDTH) {
        *(int*)(camera + 0x2a4) = *(int*)(camera + 0x2a0) - GBA_SCREEN_WIDTH;
    }

    probe.set((f32)startX, (f32)startY, 0.0f);
    for (int step = 0; step < GBA_BOUND_STEPS; step++) {
        if (probe.y >= (f32)GBA_ROOM_SIZE) {
            probe.y = (f32)GBA_ROOM_SIZE;
            break;
        }
        tileType = getMapTileId(&probe, room);
        if (tileType >= 8 && tileType < 0x10 && (tileType & 1)) {
            break;
        }
        probe.y += (f32)GBA_BOUND_STEP;
    }
    *(int*)(camera + 0x2a8) = (int)probe.y;
    if (*(int*)(camera + 0x2a8) < GBA_SCREEN_HEIGHT) {
        *(int*)(camera + 0x2a8) = GBA_SCREEN_HEIGHT;
    }

    probe.y = (f32)startY;
    for (int step = 0; step < GBA_BOUND_STEPS; step++) {
        if (probe.y < (f32)GBA_BOUND_STEP) {
            probe.y = 0.0f;
            break;
        }
        tileType = getMapTileId(&probe, room);
        if (tileType >= 8 && tileType < 0x10 && (tileType & 1)) {
            probe.y += (f32)GBA_BOUND_STEP;
            break;
        }
        probe.y -= (f32)GBA_BOUND_STEP;
    }
    *(int*)(camera + 0x2ac) = (int)probe.y;
    if (*(int*)(camera + 0x2ac) < 0) {
        *(int*)(camera + 0x2ac) = 0;
    }
    if (*(int*)(camera + 0x2a8) - *(int*)(camera + 0x2ac) < GBA_SCREEN_HEIGHT) {
        *(int*)(camera + 0x2ac) = *(int*)(camera + 0x2a8) - GBA_SCREEN_HEIGHT;
    }
}

extern "C" int GetPlayerRoom(int);
extern "C" void fn_8030B97C(u8*);
extern "C" int fn_8030B570(u8*, int*, int*);
extern "C" void fn_8030BD3C(u8* p, int id)
{
    *(int*)(p + 0x288) = id;
    if (*(int*)(p + 0x2b0) < 0) {
        *(int*)(p + 0x2b0) = *(int*)(p + 0x288);
    }
    *(int*)(p + 0x28c) = GetPlayerRoom(id);
    fn_8030B97C(p);
    *(int*)(p + 0x2b4) = fn_8030B570(p, (int*)(p + 0x290), (int*)(p + 0x294));
    *(int*)(p + 0x298) = 0;
    *(int*)(p + 0x29c) = 0;
}

extern u8 lbl_804AA8D8[];
extern "C" u8* fn_8030BDB0(u8* p, s16 del)
{
    if (p != 0) {
        *(u8**)p = lbl_804AA8D8;
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void fn_8030BDF8(u8* p)
{
    *(u8**)p = lbl_804AA8D8;
    *(int*)(p + 0x28c) = 0;
    *(int*)(p + 0x2b4) = -1;
    *(int*)(p + 0x2b0) = -1;
    *(int*)(p + 0x288) = -1;
    *(s16*)(p + 0x2b8) = 0;
    *(s16*)(p + 0x2ba) = 0;
    *(u8*)(p + 0x2bc) = 0xff;
    *(u8*)(p + 0x284) = 0;
}


