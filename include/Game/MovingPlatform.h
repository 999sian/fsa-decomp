#ifndef GAME_MOVING_PLATFORM_H
#define GAME_MOVING_PLATFORM_H

#include "JSystem/ResTIMG.h"
#include "JSystem/JGeometry/Vec.h"

enum {
    PLATFORM_TYPE_MASK = 0x7F,
    PLATFORM_HORIZONTAL = 6,
    PLATFORM_VERTICAL = 7,
    PLATFORM_ORBIT = 8,
    PLATFORM_SWITCH_SHIFT = 27,
    PLATFORM_ROTATION_STEP = 0x40
};

struct MovingPlatformView {
    u8 unk_00[4];
    s32 room;
    u8 unk_08[4];
    JGeometry::TVec3<f32> position;
    JGeometry::TVec3<f32> previousPosition;
    JGeometry::TVec3<f32> origin;
    u8 unk_30[0x60 - 0x30];
    f32 minX, minY, maxX, maxY;
    u8 unk_70[0x90 - 0x70];
    s32 spawnParam;
    u8 unk_94[4];
    s32 direction;
    u8 unk_9C[0x230 - 0x9C];
    u32 travelFrames;
    u32 pauseFrames;
    s16 rotation;
    ResTIMG* collisionImage;
};

#endif
