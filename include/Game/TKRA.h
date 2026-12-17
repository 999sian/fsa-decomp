#ifndef GAME_TKRA_H
#define GAME_TKRA_H

// 'TKRA': a treasure chest, or a reward handed straight to a player.
// Spawn parameter: bits 0-7 reward, 8-11 open mode, 12-15 recipient.
struct TkraChest {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 room;
    /* 0x008 */ u8 pad008[0xC - 0x8];
    /* 0x00C */ f32 x;
    /* 0x010 */ f32 y;
    /* 0x014 */ u8 pad014[0x60 - 0x14];
    /* 0x060 */ f32 left;              // the box a player is looked for in, relative to x, y
    /* 0x064 */ f32 top;
    /* 0x068 */ f32 right;
    /* 0x06C */ f32 bottom;
    /* 0x070 */ u8 pad070[0x11C - 0x70];
    /* 0x11C */ u8 active;
    /* 0x11D */ u8 pad11D[0x198 - 0x11D];
    /* 0x198 */ s32 handle;
    /* 0x19C */ u8 pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 state;             // TkraState
    /* 0x234 */ u32 reward;            // IMUP item
    /* 0x238 */ s32 openMode;
    /* 0x23C */ u32 tile;              // position in the room map
    /* 0x240 */ s32 openingPlayer;     // or -1
    /* 0x244 */ s32 recipient;         // player given in the spawn parameter, or -1
    /* 0x248 */ s32 openingLeader;     // the player openingPlayer is linked to, or themselves
    /* 0x24C */ s32 messages[4];       // handles of the IMUP actors, by player
};

enum TkraState {
    TKRA_WAIT_FOR_CHEST,   // until the room map has a chest tile here
    TKRA_CLOSED,
    TKRA_GIVE_AT_ONCE,     // to the recipient, without a chest
    TKRA_OPEN_WHEN_READY,  // opens for the recipient as soon as it can
    TKRA_DONE              // open mode 1: stays around
};

enum {
    TKRA_CHEST_TILE = 0x30,
    TKRA_IMUP_AT_ONCE = 0x80000000   // IMUP spawn parameter's top bit
};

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
