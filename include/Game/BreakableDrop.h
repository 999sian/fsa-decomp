#ifndef GAME_BREAKABLE_DROP_H
#define GAME_BREAKABLE_DROP_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

struct BreakableDropActor {
    u8 unk_0x000[4];
    u32 room;
    u8 unk_0x008[4];
    JGeometry::TVec3<f32> position;
    u8 unk_0x018[0x3c - 0x18];
    JGeometry::TVec3<f32> velocity;
    u8 unk_0x048[0xc4 - 0x48];
    u8 carried;
    u8 unk_0x0C5[3];
    s32 playerIndex;
    u8 unk_0x0CC[0x114 - 0xcc];
    s32 hitType;
    u8 unk_0x118[4];
    u8 active;
    u8 unk_0x11d[0x230 - 0x11d];
    s32 dropKind;
    s32 dropMode;
    s32 variant;
    s32 unk_0x23C;
    s32 effectTimer;
    u8 drawAlpha;
    u8 sideViewInitialized;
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
