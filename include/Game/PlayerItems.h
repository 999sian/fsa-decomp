#ifndef GAME_PLAYERITEMS_H
#define GAME_PLAYERITEMS_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

enum {
    PLAYER_ITEM_BOMBS = 8,
    PLAYER_BOMB_SLOTS = 2,
    PLAYER_BOMB_UPGRADED = 8,
    PLAYER_BOMB_PLACE_SOUND = 0x20006
};

enum BeryUpgrade {
    BERY_NO_UPGRADE = 0xc,
    BERY_MSG_NO_UPGRADE = 0x267,
    BERY_UPGRADED_LEVEL = 2,
};

enum BeryUpgradeState {
    BERY_STATE_NO_UPGRADE = 2,
    BERY_STATE_CHILD_SPAWNED = 5,
};

struct PlayerArrowPosition {
    u8 pad[0xb00];
    s32 ids[3];
    u8 padB0C[0xb30 - 0xb0c];
    s32 bombs[PLAYER_BOMB_SLOTS];
    u8 padB38[0xb40 - 0xb38];
    s32 rooms[3];
    u8 padB4C[0x12c0 - 0xb4c];
    s32 effectHandle;
    u8 pad12C4[0x12fc - 0x12c4];
    JGeometry::TVec3<f32> pos;
};

#endif
