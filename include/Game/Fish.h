#pragma once

#include "Game/Actor.h"

enum {
    FISH_MAX_SPAWN_TILES = 713,
    FISH_TERRAIN_0D = 0x0D,
    FISH_TERRAIN_3A = 0x3A,
    FISH_TILE_SIZE = 16,
    FISH_ROW_STRIDE = 32
};

struct FishActor : Actor {
    s32 field_230;
    s32 field_234[3];
    s32 field_240[3];
    s32 field_24C;
    s16 angle;
    u16 phase;
    Vec field_254;
    f32 field_260;
    f32 field_264;
    u16 field_268;
    s32 field_26C;
    s32 field_270;
};
