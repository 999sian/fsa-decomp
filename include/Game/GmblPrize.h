#ifndef GAME_GMBL_PRIZE_H
#define GAME_GMBL_PRIZE_H

#include "Game/Actor.h"

struct GmblPrize : Actor {
    enum { Hidden, Revealing, Visible, Collected };
    enum { Jackpot = 4, JackpotSprite = 0x45A, JackpotGbaSprite = 0x11 };

    s32 mState;
    s32 mHandle;
    s32 mPrizeIndex;
    s32 unk_23C;
    s32 mTimer;
    s32 unk_244;
    Vec mDrawPos;
};

#endif
