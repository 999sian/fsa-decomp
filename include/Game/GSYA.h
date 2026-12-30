#ifndef GAME_GSYA_H
#define GAME_GSYA_H

#include "Game/Actor.h"

struct GSYA : Actor {
    enum { Playing = 4, FirstResult = 5, LastResult = 7 };
    enum { BaseSprite = 0x311, PlayerMarker = 0x314, FramesPerSecond = 60 };

    s32 state;
    u8 tick, direction, finished;
    s8 nextPlayer;
    u8 swapTimer, flag;
    u8 pad23a[2];
    s32 frame, player, time, timer, previousTime;
    s32 scores[4];
    s32 timeFactor;
    s32 order[4];
    s32 rank[4];
    s32 chosen, audio;
    s32 savedMode[4], savedFlag[4];
};

struct GSYATimeDisplay {
    u8 unk_00[0x28];
    u8 hundredths[4];
    u8 seconds[4];
    u8 playerFlags;
};

#endif
