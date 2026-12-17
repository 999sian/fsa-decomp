#ifndef GAME_SLR1_DRAW_H
#define GAME_SLR1_DRAW_H

#include "types.h"

struct Slr1DrawFields {
    s32 behaviorState;
    u8 animationFrame;
    u8 unk_0x235[0x248 - 0x235];
    s32 stateFrame;
    u8 unk_0x24c[0x274 - 0x24c];
    s32 spriteOffset;
    u8 unk_0x278[0x288 - 0x278];
    s32 variant;
    u8 unk_0x28c[0x294 - 0x28c];
    f32 rotationY;
    f32 uniformScale;
};

enum {
    SLR1_HIDDEN = 2,
    SLR1_FLASHING = 8,
    SLR1_SCALED = 9,
    SLR1_ROTATING = 14,
    SLR1_ENEMY_BOTH_SPRITE_BASE = 0x8f,
    SLR1_ENEMY_BOTH_VARIANT_SPRITE_BASE = 0xa8,
    SLR1_ENEMY_BOTH2_SPRITE_BASE = 0x1f4
};

#endif
