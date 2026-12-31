#ifndef GAME_SBTN_H
#define GAME_SBTN_H

#include "types.h"

struct Vec2 {
    f32 x, y;
};
struct Box {
    void add(const Vec2& p) {
        x0 += p.x;
        y0 += p.y;
        x1 += p.x;
        y1 += p.y;
    }
    f32 x0, y0, x1, y1;
};

struct SbtnActor {
    enum State { Idle, Reacting };
    enum { ReactionFrames = 7, ContactSound = 0x50080, RemoveEffect = 0x503 };

    void* vtable;
    u32 room;
    u8 pad08[4];
    struct { f32 x, y, z; } pos;
    u8 pad18[0x70 - 0x18];
    Box bounds;
    u8 pad80[0x10];
    u32 spawnParam;
    u8 pad94[8];
    s32 field_9C;
    u8 padA0[0x114 - 0xA0];
    s32 hitDamage;
    u8 pad118[4];
    u8 active;
    u8 pad11D[0x198 - 0x11D];
    u32 areaId;
    u8 pad19C[0x230 - 0x19C];
    s32 state;
    u8 pad234[8];
    s32 frame;
};

#endif
