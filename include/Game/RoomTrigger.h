#ifndef GAME_ROOMTRIGGER_H
#define GAME_ROOMTRIGGER_H

#include "Game/Actor.h"

struct Rect4 {
    f32 x0, y0, x1, y1;
};

struct RoomTrigger : Actor {
    enum {
        CHECK_CONDITION,
        FINISHED
    };

    enum {
        TRIGGER_ONCE,
        TRACK_CONDITION
    };

    enum {
        PLAY_MUSIC_IF_CHANGED,
        MUSIC_STARTED,
        PLAY_MUSIC_ON_ACTIVATION
    };

    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mCondition;
    /* 0x238 */ s32 mRepeatMode;
    /* 0x23C */ Rect4 mBounds;
    /* 0x24C */ u32 mInitialMusic;
    /* 0x250 */ u8 mHasInitialMusic;
    /* 0x254 */ s32 mMusicMode;
    /* 0x258 */ s32 mHalfWidthTiles;
    /* 0x25C */ s32 mHalfHeightTiles;
};

#endif
