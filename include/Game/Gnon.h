#ifndef GAME_GNON_H
#define GAME_GNON_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

struct Gnon : Actor {
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234[10];
    /* 0x25C */ s32 unk_0x25c[10];
    /* 0x284 */ s32 mSpriteFrame;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 mAnimation;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 mHealthRemaining;
    /* 0x29C */ s32 unk_0x29c;
    /* 0x2A0 */ s32 unk_0x2a0;
    /* 0x2A4 */ u8 unk_0x2a4;
    /* 0x2A5 */ u8 unk_0x2a5;
    /* 0x2A6 */ u8 unk_0x2a6;
    u8 unk_0x2a7;
    /* 0x2A8 */ f32 unk_0x2a8;
    /* 0x2AC */ f32 unk_0x2ac;
    /* 0x2B0 */ f32 unk_0x2b0;
    /* 0x2B4 */ u16 unk_0x2b4;
    /* 0x2B6 */ s16 mMoveAngle;
    /* 0x2B8 */ JGeometry::TVec3f mTargetVelocity;
    u8 unk_0x2c4[0xc];
    /* 0x2D0 */ Vec unk_0x2d0;
    /* 0x2DC */ Vec unk_0x2dc;
    /* 0x2E8 */ Vec unk_0x2e8;
    /* 0x2F4 */ f32 unk_0x2f4;
    /* 0x2F8 */ s32 unk_0x2f8;
    /* 0x2FC */ s32 unk_0x2fc;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ u16 unk_0x304;
    u8 unk_0x306[2];
    /* 0x308 */ s32 unk_0x308[4];
    /* 0x318 */ s32 unk_0x318[4];
    /* 0x328 */ void* mEffectHandles[5];
};

#endif
