#ifndef GAME_ETC_H
#define GAME_ETC_H

#include "Game/Actor.h"

struct EtcSpriteActor : Actor {
    enum { FrameMask = 7, FirstFlipFrame = 5 };
    u8 unk_230[0x34];
    s32 mSpriteOffset;
    s32 mFrame;
    s32 mAnimation;
};

#endif
