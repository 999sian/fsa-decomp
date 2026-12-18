#ifndef GAME_KEY0_H
#define GAME_KEY0_H

#include "types.h"

/* The fields of the KEY0 actor (a dropped or carried key) known so far. */
struct Key0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ; /* height above the ground */
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ f32 mVelX;
    /* 0x040 */ f32 mVelY;
    /* 0x044 */ f32 mVelZ;
    /* 0x048 */ u8 unk_0x048[0x238];
    /* 0x280 */ s32 mKeyType; /* low 5 bits of the spawn parameter */
    /* 0x284 */ u8 unk_0x284[0x4];
    /* 0x288 */ s32 mCollisionDelay; /* frames left during which nothing blocks the key */
};

enum { KEY0_COLLISION_DELAY_FRAMES = 300 };

#endif
