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
    /* 0x048 */ u8 unk_0x048[0x7C];
    /* 0x0C4 */ u8 mUsePlayerLayer;
    /* 0x0C5 */ u8 unk_0x0C5[3];
    /* 0x0C8 */ s32 mPlayerIndex;
    /* 0x0CC */ u8 unk_0x0CC[0x174];
    /* 0x240 */ s32 mState;
    /* 0x244 */ u8 unk_0x244[0x38];
    /* 0x27C */ s32 mMode;
    /* 0x280 */ s32 mKeyType; /* low 5 bits of the spawn parameter */
    /* 0x284 */ u8 unk_0x284[0x4];
    /* 0x288 */ s32 mCollisionDelay; /* frames left during which nothing blocks the key */
    /* 0x28C */ u8 unk_0x28C[8];
    /* 0x294 */ s32 mBlinkTimer;
    /* 0x298 */ u8 unk_0x298[0x14];
    /* 0x2AC */ u8 mLayer;
    /* 0x2AD */ u8 mAlpha;
    /* 0x2AE */ u8 unk_0x2AE[6];
    /* 0x2B4 */ u8 mDrawEnabled;
};

enum {
    KEY0_SPRITE_BASE = 45,
    KEY0_LAYER_SPRITE_OFFSET = 10,
    KEY0_SPRITE_TYPE_LIMIT = 16,
    KEY0_BLINK_START = 10800,
    KEY0_BLINK_FAST = 10920,
    KEY0_BLINK_FASTER = 11040,
    KEY0_BLINK_FASTEST = 11220

};

enum { KEY0_COLLISION_DELAY_FRAMES = 300 };

#endif
