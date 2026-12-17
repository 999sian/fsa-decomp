#ifndef GAME_BREAKABLE_DROP_H
#define GAME_BREAKABLE_DROP_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

struct BreakableDropActor {
    u8 unk_0x000[4];
    u32 room;
    u8 unk_0x008[4];
    JGeometry::TVec3<f32> position;
    u8 unk_0x018[0x11c - 0x18];
    u8 active;
    u8 unk_0x11d[0x230 - 0x11d];
    s32 dropKind;
    s32 dropMode;
    s32 variant;
};

enum {
    BREAKABLE_DROP_HEART = 1,
    BREAKABLE_DROP_MTBO = 2,
    BREAKABLE_DROP_TWO_HEARTS = 3,
    BREAKABLE_DROP_CHANCE_HEART = 4,
    BREAKABLE_SCATTER_DROPS = 1,
    BREAKABLE_VARIANT_STANDARD = 0,
    BREAKABLE_VARIANT_EFFECT = 2,
    BREAKABLE_VARIANT_TWO_HEARTS = 3,
    BREAKABLE_DROP_SCATTER_RADIUS = 6,
    BREAKABLE_DROP_SCATTER_RANGE = 13
};

#endif
