#ifndef GAME_TUTL_H
#define GAME_TUTL_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// 'TUTL' (0x26C bytes): a two-part sprite actor that drifts along its velocity and
// is removed once it passes mEndX. Its body (from enemy_both2_sob.bin) animates
// through four frames; an optional top part (mTopKind < TUTL_TOP_NONE) is drawn
// above it with its own four-frame animation.
enum {
    TUTL_TOP_NONE = 8,          // mTopKind from here on: no top part
    TUTL_BODY_FIRST_IMAGE = 0xC0,
    TUTL_GBA_ROOM = 8,          // rooms from here on are on the players' Game Boy Advances
};

struct Tutl {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 pad048[0x90 - 0x48];
    /* 0x090 */ u32 mSpawnParam; // bits 0-1: mColor, bits 4-7: mTopKind, bits 8-9: mAltSound
    /* 0x094 */ u8 pad094[0x230 - 0x94];
    /* 0x230 */ s32 field_230;
    /* 0x234 */ s32 mBodyTimer;  // frames until the next body frame (9)
    /* 0x238 */ s32 mLifeTimer;  // starts at 300
    /* 0x23C */ s32 mBodyFrame;  // 0..3
    /* 0x240 */ s32 mTopTimer;
    /* 0x244 */ s32 mTopFrame;   // 0..3
    /* 0x248 */ s32 mColor;      // 0..3, selects the palette of the body
    /* 0x24C */ s32 mTopKind;    // 0..7, or TUTL_TOP_NONE and above
    /* 0x250 */ bool mAltSound;
    /* 0x254 */ f32 mEndX;
    /* 0x258 */ u8 pad258[0x26C - 0x258];
};

#endif
