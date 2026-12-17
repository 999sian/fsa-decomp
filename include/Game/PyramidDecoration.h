#ifndef GAME_PYRAMID_DECORATION_H
#define GAME_PYRAMID_DECORATION_H

#include "JSystem/JGeometry/Vec.h"

struct PyramidDecoration {
    u8 unk_0x000[4];
    s32 mRoom;
    u8 unk_0x008[4];
    JGeometry::TVec3f mPos;
    u8 unk_0x018[0x198 - 0x18];
    void* mSpriteHandle;
    u8 unk_0x19c[0x250 - 0x19c];
    s32 mFrameIndex;
    s32 mFrameSet;
    u8 unk_0x258[4];
    s32 mDrawState;
};

enum {
    PYRAMID_DECORATION_GC_ARCHIVE_NAME = 0x30,
    PYRAMID_DECORATION_SHARED_ARCHIVE_NAME = 0x44,
    PYRAMID_DECORATION_TEXTURE_NAME = 0x58
};

#endif
