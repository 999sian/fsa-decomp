#ifndef GAME_ARROWSWITCH_H
#define GAME_ARROWSWITCH_H

#include "Game/Actor.h"

struct ArrowSwitch : Actor {
    enum { Ready = 0, Latched = 2, FirstPersistentMode = 3, PersistentLatch = 4 };
    enum { AnyCount = 0, SkipTwo = 1, SkipTwoOrThree = 2, AllCounts = 3 };
    enum { OffTile = 0xAC, OnTile = 0x35 };

    void* mEmitter;
    int mState;
    int mTimer;
    int mMode;
    int mPlayerFilter;
    u8 mOn;
    u32 mRoomSwitch;
    u32 mDuration;
    int mArrowHandle;
};

#endif
