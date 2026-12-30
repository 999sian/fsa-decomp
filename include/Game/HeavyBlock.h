#ifndef GAME_HEAVY_BLOCK_H
#define GAME_HEAVY_BLOCK_H

#include "JSystem/JGeometry/Vec.h"
#include "Game/PlayerFollow.h"

enum HeavyBlockDirection {
    HEAVY_BLOCK_RIGHT,
    HEAVY_BLOCK_LEFT,
    HEAVY_BLOCK_POS_Y,
    HEAVY_BLOCK_NEG_Y
};

struct HeavyBlockCollision {
    u8 pad0[4];
    int mRoom;
    u8 pad8[4];
    JGeometry::TVec3f mPos;
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3f mVelocity;
    u8 pad48[0x60 - 0x48];
    f32 mRect[4];
    u8 pad70[0x198 - 0x70];
    int mHandle;
};

#endif
