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
    /* 0x248 */ s32 mEsryVariant;     // RUPY_ESRY_*
    /* 0x24C */ s32 mLifetime;        // frames left
    /* 0x250 */ s32 mFrameTimer;
    /* 0x254 */ s32 mFrame;           // 0-3, of the glint
    /* 0x258 */ s32 mHoverAngle;
    /* 0x25C */ s32 field_25C;
    /* 0x260 */ s32 mHasBounced;
    /* 0x264 */ s32 mCollector;       // player who picked it up, or -1
    /* 0x268 */ s32 mKind;            // 0-11; what it's worth is in sRupyValueByKind
    /* 0x26C */ s32 mTarget;          // actor handle for RUPY_FLY_TO_TARGET
    /* 0x270 */ s32 mBobAngle;
    /* 0x274 */ s32 mAppearTimer;
    /* 0x278 */ s32 mDelayTimer;
    /* 0x27C */ u8 field_27C;
    /* 0x27D */ u8 mStaysPlaced;      // comes to rest as RUPY_PLACED, not RUPY_REST
    /* 0x27E */ u8 mHitMap;           // rooms seen from the side: the map stopped it this frame
    /* 0x27F */ u8 mBouncesStraight;  // the first bounce goes straight up (RUPY_PARAM_BOUNCE_STRAIGHT)
    /* 0x280 */ u8 mHasLandingSound;  // still has to play RUPY_LANDING_SOUND
    /* 0x281 */ u8 field_281[0x3];
    /* 0x284 */ f32 mHitX;            // what Actor_ResolveTerrainCollision says about the hit; 0 on an axis without one
    /* 0x288 */ f32 mHitY;
    /* 0x28C */ f32 mHitZ;
    /* 0x290 */ u8 field_290[0x2A8 - 0x290];
};

enum {
    RUPY_LANDING_SOUND = 0x42,
    RUPY_BOUNCE_SOUND = 0x3000a,
    RUPY_PARAM_BOUNCE_STRAIGHT = 0x1000000, // spawn parameter: see mBouncesStraight
};

// Which way a hidden rupee flies out. Same order as the facing of the player whose
// dash shakes it loose, so it comes back towards them (0: the player faces right).
enum RupyDirection {
    RUPY_FLY_LEFT,
    RUPY_FLY_RIGHT,
    RUPY_FLY_UP,
    RUPY_FLY_DOWN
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
    // Hidden until shaken loose. The ranges of four say which way it flies (RupyDirection), the
    // SHAKEN ones take that from the player. SAVED ones turn on their switch, to come out only once.
    RUPY_SPAWN_DROP_SAVED_FIRST = 4,
    RUPY_SPAWN_DROP_SAVED_LAST = 7,
    RUPY_SPAWN_DROP_FIRST = 8,
    RUPY_SPAWN_HIDDEN_SAVED_FIRST = 0xC,
    RUPY_SPAWN_HIDDEN_SAVED_LAST = 0xF,
    RUPY_SPAWN_ESRY_A_FIRST = 0x11,
    RUPY_SPAWN_ESRY_B_FIRST = 0x15,
    RUPY_SPAWN_DROP_SAVED_SHAKEN = 0x1D,
    RUPY_SPAWN_DROP_SHAKEN = 0x1E,
    RUPY_SPAWN_HIDDEN_SAVED_SHAKEN = 0x1F,
    RUPY_SPAWN_ESRY_A_SHAKEN = 0x20,
    RUPY_SPAWN_ESRY_B_SHAKEN = 0x21,
    RUPY_SPAWN_GHOST = 0x23,          // drawn translucent; only some players can take it (fn_8022B7C4)

    // Values of mEsryVariant: the hidden actor is an 'ESRY' instead of a rupee.
    RUPY_ESRY_NONE = 0,
    RUPY_ESRY_A = 1,
    RUPY_ESRY_B = 2,

    RUPY_PARAM_LANDING_SOUND = 0x2000000,   // spawn parameter: play sound 0x42 on landing
    RUPY_PARAM_SWITCH_MASK = 0xF8000000,    // spawn parameter: the switch Actor::v13 returns
    ESRY_PARAM_FROM_RUPY = 0x10000,

    // Actor::mFlagsB0 once it can be picked up
    RUPY_ACTOR_FLAGS = 0x20000,
    RUPY_ACTOR_FLAGS_BIG = 0x2000A,

    // mLifetime of a rupee that just came out
    RUPY_SHAKEN_LIFETIME = 805,
    RUPY_SHAKEN_LIFETIME_ALT = 985,   // when gGameContext's byte 0x7E is 1

    RUPY_FIRST_BIG_KIND = 4,          // from here on (100 and up) picking it up shows a message

    // Can't be collected in its first five frames, while mLifetime is above this.
    RUPY_COLLECTIBLE_LIFETIME = 800,
    RUPY_COLLECTIBLE_LIFETIME_ALT = 980   // when gGameContext's byte 0x7E is 1
};

#endif
