#ifndef GAME_ICICLE_H
#define GAME_ICICLE_H

#include "JSystem/JGeometry/Vec.h"
#include "types.h"

enum IcicleState {
    ICICLE_STATE_HANGING = 0,
    ICICLE_STATE_FALLING = 1,
    ICICLE_STATE_DESTROYED = 2, // hit before it landed
    ICICLE_STATE_SHATTERING = 3,
    ICICLE_STATE_GONE = 4, // hidden, waiting to regrow
    ICICLE_STATE_REGROWING = 5
};

struct IcicleActor {
    /* 0x000 */ u8 pad000[4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0xC];
    /* 0x024 */ JGeometry::TVec3<f32> mHomePos;
    /* 0x030 */ u8 pad030[0x54 - 0x30];
    /* 0x054 */ JGeometry::TVec3<f32> mScale;
    /* 0x060 */ u8 pad060[0xD8 - 0x60];
    /* 0x0D8 */ s32 mHitTimer;
    /* 0x0DC */ u8 pad0DC[0x100 - 0xDC];
    /* 0x100 */ void* mEmitters[2];
    /* 0x108 */ u8 pad108[0x11D - 0x108];
    /* 0x11D */ u8 mVisible;
    /* 0x11E */ u8 pad11E[0x230 - 0x11e];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mStateTimer;
    /* 0x238 */ s32 mRegrowTimer;
    /* 0x23C */ f32 mFallTime;
    /* 0x240 */ f32 mGrowth; // 0 = nothing, 1 = full size
    /* 0x244 */ u8 mAnmSeqCtrl[0x10];
    /* 0x254 */ s32 mAnimFrame; // the sequence's current sprite frame
    /* 0x258 */ u8 pad258[0x27C - 0x258];
    /* 0x27C */ void* mDestroyEmitter;
};

enum {
    ICICLE_SOUND_FALL = 0x3007C,
    ICICLE_SOUND_DESTROY = 0x30061,
    ICICLE_SOUND_SHATTER = 0x3007D,
    ICICLE_EFFECT_SHATTER_A = 0x28B,
    ICICLE_EFFECT_SHATTER_B = 0x28C,
    ICICLE_EFFECT_DESTROY_A = 0x28D,
    ICICLE_EFFECT_DESTROY_B = 0x28E
};

#endif
