#ifndef GAME_MOVING_PLATFORM_H
#define GAME_MOVING_PLATFORM_H

#include "JSystem/ResTIMG.h"
#include "JSystem/JGeometry/Vec.h"

struct MovingPlatformView {
    u8 unk_00[4];
    s32 room;
    u8 unk_08[4];
    JGeometry::TVec3<f32> position;
    u8 unk_18[0x60 - 0x18];
    f32 minX, minY, maxX, maxY;
    u8 unk_70[0x238 - 0x70];
    s16 rotation;
    ResTIMG* collisionImage;
};

#endif
