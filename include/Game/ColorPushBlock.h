#ifndef GAME_COLOR_PUSH_BLOCK_H
#define GAME_COLOR_PUSH_BLOCK_H

#include "types.h"

enum ColorBlockDirection {
    COLOR_BLOCK_POS_X,
    COLOR_BLOCK_NEG_X,
    COLOR_BLOCK_POS_Y,
    COLOR_BLOCK_NEG_Y
};

/* Fields of ColorPushBlock::mSpawnParam. */
enum {
    COLOR_BLOCK_DIRECTION_MASK = 3,     /* the one direction it can be pushed in */
    COLOR_BLOCK_COLOR_SHIFT = 2,
    COLOR_BLOCK_COLOR_MASK = 7,
    COLOR_BLOCK_NOT_SAVED_SHIFT = 5,    /* the area doesn't remember that it was pushed */
    COLOR_BLOCK_STARTS_PUSHED_SHIFT = 8,
    COLOR_BLOCK_STARTS_PUSHED_MASK = 0xf
};

/* Who can push it: a player's number + 1. */
enum {
    COLOR_BLOCK_ANY_PLAYER = 0,
    COLOR_BLOCK_RANDOM = 5,             /* in the spawn parameter: a color no other block has */
    COLOR_BLOCK_ALL_COLORS = 0x1e       /* bits 1-4 */
};

/* 'BCK2': a block that moves one tile, once, when the player of its color pushes it. */
struct ColorPushBlock {
    /* 0x000 */ u8 unk_0x000[0xc];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ f32 mStartX;
    /* 0x028 */ f32 mStartY;
    /* 0x02C */ u8 unk_0x02c[0x3c - 0x2c];
    /* 0x03C */ f32 mVelX;
    /* 0x040 */ f32 mVelY;
    /* 0x044 */ f32 mVelZ;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 mRect[4];           /* left, top, right, bottom around the position */
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 mRect2[4];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 unk_0x094[0xb8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0b8;
    /* 0x0BC */ u8 unk_0x0bc[0x16c - 0xbc];
    /* 0x16C */ s32 mPlacementIndex;    /* its slot in the area's per-room records */
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mHandle;
    /* 0x19C */ u8 unk_0x19c[0x1a4 - 0x19c];
    /* 0x1A4 */ s32 unk_0x1a4;
    /* 0x1A8 */ u8 unk_0x1a8[0x230 - 0x1a8];
    /* 0x230 */ f32 mMoveStart[3];      /* where the current move started */
    /* 0x23C */ u8 unk_0x23c[0x240 - 0x23c];
    /* 0x240 */ s32 mColor;
    /* 0x244 */ s32 mPushed;            /* already moved: stays put */
    /* 0x248 */ u8 mNotSaved;
};

#endif
