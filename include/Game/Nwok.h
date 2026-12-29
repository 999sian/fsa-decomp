#ifndef GAME_NWOK_H
#define GAME_NWOK_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

/* 'NWOK': the chicken pen of the chicken-gathering minigame. */
struct NwokActor : Actor {
    /* 0x230 */ s32 mState;
    /* 0x234 */ void* mResName;
    /* 0x238 */ s32 mFrame;
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ s32 mPlayer;
    /* 0x244 */ s32 mKind;
    /* 0x248 */ s32 field_248;
    /* 0x24C */ s32 mGoal;
    /* 0x250 */ s32 field_250;
    /* 0x254 */ s32 field_254;
    /* 0x258 */ s32 field_258;
    /* 0x25C */ s32 mLevel;
    /* 0x260 */ s32 mPushDir[4];      /* per player: way they were thrown (0 +x, 1 -x, 2 +y, 3 -y) */
    /* 0x270 */ s32 field_270;
    /* 0x274 */ s32 mScores[4];
    /* 0x284 */ u8 field_284[4];
    /* 0x288 */ u8 mWasCarried[4];    /* per player: was being carried last frame */
    /* 0x28C */ u8 field_28C[4];
    /* 0x290 */ JGeometry::TVec3f mCarryPos[4]; /* per player: last position while carried */
    /* 0x2C0 */ s32 mMessage;

    /* mLevel is the next "chickens remaining" notice to give; field_28C[0..2] are set once
       each one has been shown. */
    enum { LAST_NOTICE = 2, MSG_CHICKENS_REMAINING = 0x42a };
};

/* 'NIWA': a chicken, as far as the pen looks at it. */
struct NiwaActor : Actor {
    /* 0x230 */ u8 unk_230[0x2C];
    /* 0x25C */ s32 mPlayer;           /* the player it counts for */
    /* 0x260 */ u8 unk_260[0x48];
    /* 0x2A8 */ u8 mInPen;
};

#endif
