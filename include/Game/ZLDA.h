#ifndef GAME_ZLDA_H
#define GAME_ZLDA_H

#include "types.h"

struct ZldaSpriteState {
    u8 _000[0x2F8];
    u8 flashing;
    u8 _2F9[0x13];
    s32 flashTimer;
    u8 _310[0x10];
    s32 variant;
    u8 _324[0x28];
    s32 frame;
};

enum {
    ZLDA_SPRITE_BASE = 0x218,
    ZLDA_ALT_SPRITE_BASE = 0x9B,
    ZLDA_DRAW_FLAGS = 0x407
};

#endif
