#ifndef GAME_MAGIC_JAR_H
#define GAME_MAGIC_JAR_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

// 'MTBO': a jar that refills the magic meter of the player who picks it up.
enum MagicJarState {
    MAGIC_JAR_RISE = 0,
    MAGIC_JAR_FALL = 1,
    MAGIC_JAR_REST = 2,
};

enum MagicJarSize {
    MAGIC_JAR_LARGE = 0, // any other value is a small one
};

enum {
    MAGIC_METER_MAX = 0x180,
    MAGIC_JAR_LARGE_REFILL = 0xc0,
    MAGIC_JAR_SMALL_REFILL = 0x30,
    MAGIC_JAR_SOUND_METER_FULL = 0x12, // the meter was full already
};

struct MagicJar {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom; // 0-7 on the TV, 8 and up on a GBA
    /* 0x008 */ u8 pad008[0xc - 0x8];
    /* 0x00C */ JGeometry::TVec3<f32> mPos; // z is the height above the ground
    /* 0x018 */ u8 pad018[0x3c - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVelocity;
    /* 0x048 */ u8 pad048[0x80 - 0x48];
    /* 0x080 */ JGeometry::TBox2<f32> mPickupBox; // relative to mPos
    /* 0x090 */ u32 mSize;                        // MagicJarSize
    /* 0x094 */ u8 pad094[0x11c - 0x94];
    /* 0x11C */ u8 mActive;
    /* 0x11D */ u8 pad11D[0x230 - 0x11d];
    /* 0x230 */ s32 mState;    // MagicJarState
    /* 0x234 */ s32 mLifetime; // frames until it disappears
    /* 0x238 */ s32 mBouncesLeft;
};

#endif
