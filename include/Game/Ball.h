#ifndef GAME_BALL_H
#define GAME_BALL_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// 'BALL': a ball that rolls straight in one direction (up, down, left, right) until it
// hits a wall or 600 frames pass. Small or big, from enemy_both_sob.bin, with a shadow
// from kage_sob.bin.
enum {
    BALL_SMALL_FIRST_IMAGE = 0x25, // + mRollFrame
    BALL_BIG_FIRST_IMAGE = 0x27,   // + mRollFrame
    BALL_SHADOW_IMAGE_SMALL = 0,
    BALL_SHADOW_IMAGE_BIG = 3,
    BALL_GBA_ROOM = 8,             // rooms from here on are on the players' Game Boy Advances
};

struct Ball {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 pad048[0x90 - 0x48];
    /* 0x090 */ u32 mSpawnParam;   // bits 0-3: big if not 0, bits 4-7: mDirection
    /* 0x094 */ u8 pad094[0x198 - 0x94];
    /* 0x198 */ u32 mGbaHandle;
    /* 0x19C */ u8 pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 field_230;
    /* 0x234 */ s32 mRollTimer;    // counts down by the speed; the roll frame changes at 15 and 0
    /* 0x238 */ s32 mRollFrame;    // 0 or 1
    /* 0x23C */ s32 mBig;
    /* 0x240 */ s32 mDirection;    // 0: up, 1: down, 2: left, 3: right
    /* 0x244 */ s32 mAge;          // frames; removed after 600
};

#endif
