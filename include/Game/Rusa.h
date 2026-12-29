#ifndef GAME_RUSA_H
#define GAME_RUSA_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

struct RusaMovement {
    enum { MoveEnabled = 0x8000, RetargetDelay = 45, MaxRailTurn = 0x200 };

    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ JGeometry::TVec3f mPos;
    /* 0x018 */ u8 pad18[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3f mVelocity;
    /* 0x048 */ u8 pad48[0x230 - 0x48];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 pad234[0x248 - 0x234];
    /* 0x248 */ s32 field_248;
    /* 0x24C */ u8 pad24C[0x2BC - 0x24C];
    /* 0x2BC */ u8 mFollowRail;
    /* 0x2BD */ u8 pad2BD[3];
    /* 0x2C0 */ char mRailData[0x38C - 0x2C0];
    /* 0x38C */ s32 mLinkedActorHandle;
    /* 0x390 */ u8 pad390[0x3AC - 0x390];
    /* 0x3AC */ s32 mTargetPlayer;
    /* 0x3B0 */ u8 mRetargetTimer;
};

#endif
