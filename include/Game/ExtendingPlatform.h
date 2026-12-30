#pragma once

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

enum PlatformExtensionDirection {
    PLATFORM_POS_X,
    PLATFORM_NEG_X,
    PLATFORM_POS_Y,
    PLATFORM_NEG_Y
};

enum { PLATFORM_TOGGLE_SOUND = 0x30041 };

struct PlatformTexture {
    u16 field_00;
    u16 width;
    u16 height;
};

struct ExtendingPlatform : Actor {
    JGeometry::TVec2<f32> scale;
    f32 width;
    f32 height;
    PlatformTexture* texture;
    u8 extending;
};
