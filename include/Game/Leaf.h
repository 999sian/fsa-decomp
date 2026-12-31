#ifndef GAME_LEAF_H
#define GAME_LEAF_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// 'LEAF': sits on a 2x2 block of map tiles and throws out leaves (with a sound) when
// a player walks into it or the tiles change. One LEAF is spawned per tile; only the
// one on the block's top-left tile stays.
enum {
    LEAF_TILE_TOP_LEFT = 0x1E1,
    LEAF_TILE_TOP_RIGHT = 0x1E2,
    LEAF_TILE_BOTTOM_LEFT = 0x1F1,
    LEAF_TILE_MASK = 0x3FF,
};

// Leaf::mStyle, from the first letter of the stage type's name.
enum LeafStyle {
    LEAF_STYLE_DEFAULT = 0,
    LEAF_STYLE_R_S = 1,        // stage types 'r' and 's'
    LEAF_STYLE_L_X_P_T = 2,    // stage types 'l', 'x', 'p' and 't'
    LEAF_STYLE_U = 3,          // stage type 'u'
};

struct Leaf {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0x90 - 0x18];
    /* 0x090 */ u32 mSpawnParam;   // bits 0-9: the map tile it was placed on
    /* 0x094 */ u8 pad094[0x11C - 0x94];
    /* 0x11C */ u8 mActive;        // 0: remove the actor
    /* 0x11D */ u8 pad11D[0x230 - 0x11D];
    /* 0x230 */ u8 mBurst;         // 1: throw out leaves this frame
    /* 0x231 */ u8 pad231[3];
    /* 0x234 */ s32 mStyle;        // LeafStyle, indexes the effect table sLeafEffectIds
    /* 0x238 */ const char* mStageType;
    /* 0x23C */ s32 mSound;        // -1: none
    /* 0x240 */ u16 mTile;         // the tile at mTilePos; leaves fly when it changes
    /* 0x242 */ u8 pad242[2];
    /* 0x244 */ JGeometry::TVec3<f32> mTilePos;
    /* 0x250 */ u8 mTileChanged;
};

#endif
