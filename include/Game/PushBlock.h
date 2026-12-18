#ifndef GAME_PUSHBLOCK_H
#define GAME_PUSHBLOCK_H

#include "JSystem/JGeometry/Vec.h"
#include "Game/Actor.h"

struct PushBlock : public Actor {
    enum {
        OCCUPIED_TILE_ID = 0x159,
        MOVE_COOLDOWN = 8,
        GRID_STEP = 8
    };

    /* 0x230 */ JGeometry::TVec3f mMoveStart;
    /* 0x23C */ s32 mCooldown;
    /* 0x240 */ u16 mCoveredTileId;
};

#endif
