#ifndef GAME_HOUSE_H
#define GAME_HOUSE_H

#include "types.h"

enum {
    HOUSE_TILE_GRID_SIZE = 6,
    HOUSE_DESTINATION_MASK = 0x1f,
    HOUSE_DESTINATION_SHIFT = 7,
    HOUSE_DESTINATION_ROOM_BIAS = 7
};

struct HOUSLinks {
    u8 unk_000[0x25c];
    s32 outgoing[4];
    s32 incoming[4];
    s32 flames[4];
    s32 doors[4];
    s32 outgoingCount;
    s32 incomingCount;
    s32 flameCount;
    s32 doorCount;
};

#endif
