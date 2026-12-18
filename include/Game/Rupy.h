#ifndef GAME_RUPY_H
#define GAME_RUPY_H

#include "Game/Actor.h"

// 'RUPY': a rupee (the English game calls them Force Gems) to be picked up. Spawn parameter: bits 0-7 kind, 8-15 delay before it
// appears, 16-23 spawn type (Actor::field_94), 24-26 flags.
struct Rupy : Actor {
    /* 0x230 */ s32 mState;           // RupyState
    /* 0x234 */ s32 mDelayedState;    // state after RUPY_DELAY
    /* 0x238 */ f32 mDrawScale;
    /* 0x23C */ f32 mDrawAngle;
    /* 0x240 */ u16 mFlyAngle;        // RUPY_FLY_TO_TARGET
    /* 0x242 */ u16 mFlyAngleOffset;
    /* 0x244 */ u16 field_244;
    /* 0x248 */ s32 field_248;
    /* 0x24C */ s32 mLifetime;        // frames left
    /* 0x250 */ s32 mFrameTimer;
    /* 0x254 */ s32 mFrame;           // 0-3, of the glint
    /* 0x258 */ s32 mHoverAngle;
    /* 0x25C */ s32 field_25C;
    /* 0x260 */ s32 mHasBounced;
    /* 0x264 */ s32 mCollector;       // player who picked it up, or -1
    /* 0x268 */ s32 mKind;            // 0-11; what it's worth is in lbl_804719D8
    /* 0x26C */ s32 mTarget;          // actor handle for RUPY_FLY_TO_TARGET
    /* 0x270 */ s32 mBobAngle;
    /* 0x274 */ s32 mAppearTimer;
    /* 0x278 */ s32 mDelayTimer;
    /* 0x27C */ u8 field_27C[0x2A8 - 0x27C];
};

enum RupyState {
    RUPY_FALL,
    RUPY_REST,
    RUPY_THROWN,           // spawn type 2; collectible at any height
    RUPY_COLLECTED,
    RUPY_HELD_UP,          // above the collector
    RUPY_FALLEN_OFF,       // into water or a pit
    RUPY_SINK,
    RUPY_HIDDEN_DROP,      // until a player's impact nearby; a new actor then takes its place
    RUPY_HIDDEN,           // the same, but this actor itself comes out (or an 'ESRY')
    RUPY_PLACED,           // stays until it's collected
    RUPY_WAIT_TO_APPEAR,
    RUPY_DISABLED,
    RUPY_WAIT_TO_DROP,
    RUPY_FLY_TO_TARGET,
    RUPY_DROP,
    RUPY_APPEAR,
    RUPY_APPEARING,
    RUPY_DELAY
};

enum {
    RUPY_SPAWN_COLLECTED = 1,
    RUPY_SPAWN_THROWN = 2,
    RUPY_SPAWN_GHOST = 0x23,          // drawn translucent; only some players can take it (fn_8022B7C4)

    RUPY_FIRST_BIG_KIND = 4,          // from here on (100 and up) picking it up shows a message

    // Can't be collected in its first five frames, while mLifetime is above this.
    RUPY_COLLECTIBLE_LIFETIME = 800,
    RUPY_COLLECTIBLE_LIFETIME_ALT = 980   // when lbl_8053AAF8's byte 0x7E is 1
};

#endif
