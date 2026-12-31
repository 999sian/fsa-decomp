#ifndef GAME_RAIL_RING_H
#define GAME_RAIL_RING_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

enum {
    RAIL_USE_CURRENT_NODE = 0xff,
    RAIL_LOOP_MODE_MASK = 3,
    RAIL_LOOP_WRAP = 1,
};

typedef JGeometry::TVec3<f32> RailVec;

struct RailNode {
    u8 pad0[4];
    s32 mId;
    u8 pad8[4];
    RailVec mPos;
    u8 pad18[0x90 - 0x18];
    u32 mFlags;
};

struct RailRing {
    u8 m0;
    u8 mDir;
    u8 mSize;
    u8 mCur;
    RailNode* mNodes[1];
};

#endif
