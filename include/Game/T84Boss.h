#pragma once

#include "types.h"

enum T84State {
    T84_WALK = 11,
    T84_TURN,
    T84_ATTACK_START,
    T84_ATTACK
};

enum { T84_FACE_POSITIVE_X = 0x2000 };

struct T84Boss {
    u8 actor[0x230];
    u32 flags;
    u8 unk_234[0x14];
    s32 state;
};
