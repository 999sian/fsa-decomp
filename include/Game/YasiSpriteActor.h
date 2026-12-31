#ifndef GAME_YASI_SPRITE_ACTOR_H
#define GAME_YASI_SPRITE_ACTOR_H

#include "Game/Actor.h"

struct YasiSpriteActor : Actor {
    enum { BaseFrame = 0x21, AlternateBaseFrame = 0x1BB, ShadowVariant = 1 };

    bool isHeld() const { return field_C4 != 0; }
    s32 holder() const { return field_C8; }

    /* 0x230 */ void* mEmitter;
    /* 0x234 */ s32 mVariant;
    /* 0x238 */ s32 mFrameOffset;
    /* 0x23C */ s32 mAnimationFrame;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 mFrameTimer;
    /* 0x254 */ u8 mAlpha;
};

#endif
