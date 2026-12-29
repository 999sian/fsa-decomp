#ifndef GAME_GBA_SPRITE_H
#define GAME_GBA_SPRITE_H

#include "Game/esd/types.h"

enum {
    GBA_SMALL_SPRITE_COUNT = 16,
    GBA_SPRITE_DEFAULT_PALETTE = 2,
    GBA_SPRITE_SHARED_PALETTE = 3,
    GBA_SPRITE_PLAYER_PALETTE_BASE = 4
};

struct GbaSpriteEntry {
    s32 priority;
    s32 handle;
    s32 room;
    s32 target;
    f32 position[3];
    s32 frame;
    u8 palette;
    u8 flipX;
    u8 flipY;
    u8 unk_0x23;
    u8 active;
    u8 unk_0x25;
    u8 pad[2];
};

#endif
#ifndef GAME_GBA_SPRITE_H
#define GAME_GBA_SPRITE_H

#include "Game/esd/types.h"

enum {
    GBA_SMALL_SPRITE_COUNT = 16,
    GBA_SPRITE_DEFAULT_PALETTE = 2,
    GBA_SPRITE_SHARED_PALETTE = 3,
    GBA_SPRITE_PLAYER_PALETTE_BASE = 4
};

struct GbaSpriteEntry {
    s32 priority;
    s32 handle;
    s32 room;
    s32 target;
    f32 position[3];
    s32 frame;
    u8 palette;
    u8 flipX;
    u8 flipY;
    u8 unk_0x23;
    u8 active;
    u8 unk_0x25;
    u8 pad[2];
};

#endif
