#ifndef GAME_FSOBPATH_H
#define GAME_FSOBPATH_H

#include "JSystem/JGeometry/Vec.h"
#include <dolphin/mtx.h>

enum {
    FSOB_MAX_POINTS = 32,
    FSOB_PATH_COMPLETE = 0x4000,
    FSOB_PATH_STEPS_PER_SEGMENT = 16,
};

struct FsobPath {
    u8 unk_0x0[0xC];
    Vec position;
    u8 unk_0x18[0x60 - 0x18];
    f32 bounds[4];
    u8 unk_0x70[0x230 - 0x70];
    u32 movementFlags;
    u8 unk_0x234[0x74];
    u32 flags;
    u8 unk_0x2AC;
    u8 pointCount;
    u8 unk_0x2AE[2];
    JGeometry::TVec2<f32> points[FSOB_MAX_POINTS];
    u8 segment;
    u8 unk_0x3B1[3];
    f32 step;
    s32 actorHandle;
    s16 startAngle;
};

#endif
