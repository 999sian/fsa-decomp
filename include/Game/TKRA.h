#ifndef GAME_TKRA_H
#define GAME_TKRA_H

struct TKRARewardFields {
    enum {
        ROOM = 0x4,
        REWARD_ID = 0x234,
        OPEN_MODE = 0x238,
        TILE_ID = 0x23c,
        OPENING_PLAYER = 0x240,
        LINK_TARGET_PLAYER = 0x248,
        TILE_POSITION_X = 0x25c,
        TILE_POSITION_Y = 0x260,
        TILE_CHEST = 0,
        GROUP_REWARD_MIN = 0x30,
    };
};

#endif
