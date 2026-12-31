#pragma once
#include "types.h"

// EZRY kinds (spawn parameter bits 4-7).
enum EzryKind {
    EZRY_KIND_WANDER = 0, /* wanders until a player catches it, vanishes when its time runs out */
    EZRY_KIND_RISE = 2,   /* rises to a player's height and disappears */
    EZRY_KIND_FADE = 3    /* counted at once, then fades out */
};

// EZRY actor fields (an Actor, 0x230 bytes, comes first).
struct EzryActor {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ u32 mRoom;
    /* 0x008 */ u8 pad8[4];
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 pad18[0x60 - 0x18];
    /* 0x060 */ f32 mHitBox[4];       /* x0, y0, x1, y1 */
    /* 0x070 */ u8 pad70[0x90 - 0x70];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad94[0xB0 - 0x94];
    /* 0x0B0 */ u32 mHitFlags;
    /* 0x0B4 */ u8 padB4[0x11F - 0xB4];
    /* 0x11F */ u8 field_11F;
    /* 0x120 */ u8 pad120[0x198 - 0x120];
    /* 0x198 */ void* mGbaHandle;
    /* 0x19C */ u8 pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mLifeTimer;       /* the four timers count down each frame */
    /* 0x238 */ s32 mAnimTimer;
    /* 0x23C */ s32 mWaitTimer;
    /* 0x240 */ s32 mWanderTimer;
    /* 0x244 */ s32 mWavePhase;       /* later the index of the player who caught it */
    /* 0x248 */ s32 mAngle;
    /* 0x24C */ s32 mPaused;
    /* 0x250 */ s32 mAnimFrame;
    /* 0x254 */ s32 mTargetHandle;    /* actor it flies to, -1: a player */
    /* 0x258 */ s32 mKind;            /* EzryKind */
    /* 0x25C */ s32 mTargetPlayer;    /* EZRY_KIND_RISE: player to rise to, -1 none */
    /* 0x260 */ s32 mSwitch;
    /* 0x264 */ s32 mCaughtRoom;
    /* 0x268 */ u8 mAppeared;
    /* 0x26C */ f32 mSpeed;
    /* 0x270 */ f32 mAlpha;
    /* 0x274 */ s16 mHeading;
    /* 0x278 */ f32 mTargetVelX;
    /* 0x27C */ f32 mTargetVelY;
    /* 0x280 */ f32 mTargetZ;
    /* 0x284 */ f32 mTargetPos[3];    /* last position of what it flies to */
    /* 0x290 */ void* mEmitters[2];
};

enum { EZRY_SPRITE_BASE = 0x5E, EZRY_RISE_SPRITE_BASE = 0x7D };
