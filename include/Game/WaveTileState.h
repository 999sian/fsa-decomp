#ifndef GAME_WAVE_TILE_STATE_H
#define GAME_WAVE_TILE_STATE_H

#include "types.h"

struct WaveTileState {
    u8 unk_0x00[0x20];
    s32 mTileIndex;
    u16 mTileId;
};

enum {
    WAVE_TILE_SPECIAL_REPLACEMENT = 0x7A,
    WAVE_TILE_DEFAULT_REPLACEMENT = 0x7C,
    WAVE_TILE_ALTERNATE_REPLACEMENT = 0x83,
    WAVE_TILE_NO_PERSISTENT_FLAG = -1
};

#endif
