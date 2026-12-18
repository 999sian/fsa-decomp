#ifndef GAME_TERRAIN_SPRITE_ACTOR_H
#define GAME_TERRAIN_SPRITE_ACTOR_H

#include "types.h"

class Actor;

enum {
    TERRAIN_SPRITE_IDLE = 0,
    TERRAIN_SPRITE_BREAK_DELAY = 1,
    TERRAIN_SPRITE_SHRINK = 2,
    TERRAIN_SPRITE_SHRINK_WITH_EFFECT = 3,
    TERRAIN_SPRITE_ANIMATED = 1,
    TERRAIN_SPRITE_DEFAULT_FRAME = 0x89,
    TERRAIN_SPRITE_ANIMATED_FIRST_FRAME = 0x471,
    TERRAIN_SPRITE_SMALL_VARIANT_A = 4,
    TERRAIN_SPRITE_SMALL_VARIANT_B = 5
};

struct TerrainSpriteActor {
    u8 unk_0x00[0x230];
    s32 mState;
    f32 unk_0x234;
    f32 mShrinkScale;
    f32 mYaw;
    f32 mBaseScale;
    u32 unk_0x244;
    s32 mSpriteVariant;
    s32 mFrameTimer;
    s32 mFrameOffset;
    s32 unk_0x254;
    s32 mSpawnVariant;
    s32 mBreakTimer;
    s32 mBreakFlag;
    u32 unk_0x264;
    Actor* mAttachedEffect;
};

#endif
