#ifndef GAME_SHUTTER_H
#define GAME_SHUTTER_H

#include "Game/Actor.h"

struct ShutterActor {
    enum State {
        WAIT_FOR_READY,
        WAIT_FOR_EVENT,
        SHOW_CLOSED_INTERMEDIATE,
        SHOW_CLOSED,
        BEGIN_OPENING,
        FINISH_OPENING,
    };

    enum {
        HANDHELD_ROOM_START = 8,
        TRANSITION_FRAMES = 2,
        CLOSED_UPPER_TILE = 0x38,
        CLOSED_LOWER_TILE = 0x39,
        SCREEN_RESOURCE_TYPE = 'SCH ',
        CLOSED_SCREEN_OFFSET = 0,
        INTERMEDIATE_SCREEN_OFFSET = 0xC0,
        OPEN_SCREEN_OFFSET = 0x180,
        SCREEN_DESTINATION_OFFSET = 0x40,
        SCREEN_FRAME_BYTES = 0xC0,
        OPEN_SEQUENCE = 3,
        OPEN_SOUND = 0x30015,
        CLOSE_SOUND = 0x30016,
    };

    /* 0x000 */ Actor mActor;
    /* 0x230 */ State mState;
    /* 0x234 */ int mEventBit;
    /* 0x238 */ int field_238;
    /* 0x23C */ int mDeactivateOnly;
    /* 0x240 */ int mTransitionTimer;
    /* 0x244 */ u16 mOriginalTile;
};

#endif
