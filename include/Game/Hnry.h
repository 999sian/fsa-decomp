#ifndef GAME_HNRY_H
#define GAME_HNRY_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

struct Hnry : Actor {
    enum State {
        STATE_SPAWN_EFFECT = 1,
        STATE_SPAWN_DELAY = 2,
        STATE_COLLECTED = 5,
        STATE_PICKUP_ANIMATION = 6
    };

    enum { VARIANT_CYCLING = 4, PICKUP_SPRITE_OFFSET = 8 };

    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ f32 mHeightOffset;
    /* 0x24C */ u8 unk_0x24c[0x10];
    /* 0x25C */ s32 mSpriteFrame;
    /* 0x260 */ u8 unk_0x260[0x0c];
    /* 0x26C */ s32 mCollectingPlayer;
    /* 0x270 */ s32 mVariant;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 mVariantCycle;
    /* 0x27C */ u8 unk_0x27c[5];
    /* 0x281 */ u8 mHideUntilSpawn;
    /* 0x282 */ u8 unk_0x282[2];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x2b];
    /* 0x2B0 */ JGeometry::TVec3f mDrawOffset;
};

#endif
