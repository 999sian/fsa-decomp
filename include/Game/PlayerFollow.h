#ifndef GAME_PLAYER_FOLLOW_H
#define GAME_PLAYER_FOLLOW_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// The part of a player that has to do with going to a place in a formation: behind or beside the
// player it's linked to, or back to a place of its own.
struct PlayerFollow {
    /* 0x0000 */ u8 pad_0000[0x8];
    /* 0x0008 */ JGeometry::TVec3f mPos;
    /* 0x0014 */ u8 pad_0014[0x2C - 0x14];
    /* 0x002C */ JGeometry::TVec3f mPrevPos;
    /* 0x0038 */ JGeometry::TVec3f mReturnPos;     // where mReturning takes it
    /* 0x0044 */ u8 pad_0044[0x3B4 - 0x44];
    /* 0x03B4 */ s32 mRoom;
    /* 0x03B8 */ u8 pad_03B8[0x43E - 0x3B8];
    /* 0x043E */ u8 mFormationChanged;             // set when a formation is chosen
    /* 0x043F */ u8 pad_043F[0x1216 - 0x43F];
    /* 0x1216 */ u8 mReturning;                    // not linked, on its way to mReturnPos
    /* 0x1217 */ u8 pad_1217[0x1228 - 0x1217];
    /* 0x1228 */ s32 mCatchUpFrames;               // how long it has been trying to get there
    /* 0x122C */ u8 pad_122C[0x1238 - 0x122C];
    /* 0x1238 */ s32 mFollowTimer;                 // 180 when started (fn_80248DCC), runs while catching up
};

// Result of Player_GetFormation.
enum PlayerFormation {
    PLAYER_FORMATION_ROW = 0,
    PLAYER_FORMATION_COLUMN = 1,
    PLAYER_FORMATION_SQUARE = 2,
    PLAYER_FORMATION_CROSS = 3,
    PLAYER_FORMATION_SINGLE = 4,     // each stays where it is
    PLAYER_FORMATION_TRAIL = 5       // one behind the other, where the leader has been
};

enum {
    PLAYER_CATCH_UP_LIMIT = 180      // frames before it's simply put there
};

#endif
