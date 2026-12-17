#ifndef GAME_CARRYABLE_TILE_H
#define GAME_CARRYABLE_TILE_H

enum CarryableTileState {
    TILE_WAITING,
    TILE_RESETTING,
    TILE_LIFT_DELAY,
    TILE_LIFTED,
};

enum CarryableTileOffset {
    TILE_EMITTER = 0x230,
    TILE_STATE = 0x234,
    TILE_LIFT_TIMER = 0x23c,
    TILE_EMITTER_TIMER = 0x240,
    TILE_ROOM_MASK = 0x244,
    TILE_STAGE_NAME = 0x248,
};

#endif
