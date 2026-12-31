#ifndef GAME_WAVE_TILE_STATE_H
#define GAME_WAVE_TILE_STATE_H

#include "types.h"

enum {
    WAVE_BLOCK_SIDE = 4,
    WAVE_MAP_SIZE_PIXELS = 512
};

struct WaveTileState {
    u8 unk_0x00[0x20];
    s32 mTileIndex;
    u16 mTileId;
};

/* A tile that changes with each of two blows (fn_802A1D44). */
enum {
    WAVE_TILE_NOT_STRUCK = 0x90,
    WAVE_TILE_STRUCK_ONCE = 0x91,
    WAVE_TILE_STRUCK_TWICE = 0x92
};

enum {
    WAVE_TILE_SPECIAL_REPLACEMENT = 0x7A,
    WAVE_TILE_DEFAULT_REPLACEMENT = 0x7C,
    WAVE_TILE_ALTERNATE_REPLACEMENT = 0x83,
    WAVE_TILE_NO_PERSISTENT_FLAG = -1
};

#endif
