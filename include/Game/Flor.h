#pragma once
#include "types.h"

struct FlorBounds {
    f32 left, top, right, bottom;
};

enum {
    FLOR_STATE_HIT = 4,
    FLOR_HIT_SOUND = 0x5007D
};

struct FlorState {
    s32 current;
    s32 frames;
    s32 delay;
    f32 unk_254;
    f32 unk_258;
};

struct FlorTarget {
    f32 colorBlend;
    s32 player;
    s32 unk_2bc;
    s32 linkedPlayer;
};
