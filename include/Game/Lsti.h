#ifndef GAME_LSTI_H
#define GAME_LSTI_H

#include "Game/Actor.h"

// 'LSTI' (lost item): a sub-weapon lying on the ground, ready to be picked up.
// Spawn parameter: bits 0-6 item, 7-11 origin, 12-16 unused, 17-21 owner, 22-26 level.
struct Lsti : Actor {
    /* 0x230 */ s32 mState;          // LstiState
    /* 0x234 */ s32 mOrigin;         // LstiOrigin
    /* 0x238 */ s32 mItem;           // 0-10; picks the sprite and the pickup message
    /* 0x23C */ s32 mItemLevel;      // 2: upgraded
    /* 0x240 */ s32 field_240;
    /* 0x244 */ s32 mOwner;          // player who dropped it, or -1
    /* 0x248 */ s32 mBlinkTimer;     // frames left of blinking after it appears
    /* 0x24C */ s32 mAlpha;
    /* 0x250 */ s32 mFadingOut;      // direction of the blink: 1 down, 0 up
    /* 0x254 */ s32 mLifetime;       // counts down when lbl_8053AAF8's byte 0x7F is 0
    /* 0x258 */ s32 mIgnoreWallTimer;
    /* 0x25C */ s32 mPickupPlayer;
    /* 0x260 */ s32 mPickupLeader;   // the player mPickupPlayer is linked to, or themselves
    /* 0x264 */ u32 mDropKey;        // entry in the room manager's list of dropped items:
    /* 0x268 */ f32 mDropX;          // the spawn parameter, the position and the place
    /* 0x26C */ f32 mDropY;
    /* 0x270 */ u32 mDropPlace;      // owner, screen x, screen y and mRoom, a byte each
};

enum LstiState {
    LSTI_WAIT,
    LSTI_PICKED_UP,
    LSTI_START_PROMPT,
    LSTI_PROMPT
};

enum LstiOrigin {
    LSTI_DROPPED,          // remembered by the room manager until it's picked up
    LSTI_PLACED,           // part of the room: doesn't move, its pickup is recorded for the room
    LSTI_DROPPED_ALT,      // turned into LSTI_DROPPED
    LSTI_POPPED_OUT        // jumps straight up
};

enum {
    LSTI_BLINK_FRAMES = 150,
    LSTI_LIFETIME = 180,
    LSTI_LONG_LIFETIME = 600
};

#endif
