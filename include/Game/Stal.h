#ifndef GAME_STAL_H
#define GAME_STAL_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

/* Bits 0-3 of the spawn parameter; bit 4 makes it large. */
enum StalKind {
    STAL_KIND_NORMAL = 0,
    STAL_KIND_JUMPS = 1,          /* jumps when a player close by attacks */
    STAL_KIND_JUMPS_AND_DROPS = 2, /* the same, and leaves an 'OKTM' actor where it lands */
    STAL_KIND_JUST_SPAWNED = 3,   /* can't be hit for a moment, then NORMAL */
    STAL_KIND_FALLING = 4,        /* drops from the air, then NORMAL */
    STAL_KIND_SUMMONED = 5        /* a Wizzrobe's: falls in, and reassembles after it's beaten */
};

enum {
    STAL_PARAM_KIND_MASK = 0xf,
    STAL_PARAM_LARGE_SHIFT = 4,

    STAL_HITTABLE_FLAGS = 0x42205, /* mFlagsB0 while it can be hit */
    STAL_SUMMONED_HITS = 4,
    STAL_FALLING_HEALTH = 1000     /* mHealth of a SUMMONED one until it lands */
};

enum StalState {
    STAL_STATE_CHOOSE_DIRECTION = 0,
    STAL_STATE_WALK = 1,
    STAL_STATE_WAIT = 2,
    STAL_STATE_START_JUMP = 3,
    STAL_STATE_JUMP = 4,
    STAL_STATE_COLLAPSE = 5,
    STAL_STATE_REASSEMBLE = 6,
    STAL_STATE_START_CRUMBLE = 7,
    STAL_STATE_CRUMBLE = 8
};

/* 'STAL': a skeleton enemy. */
struct StalActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ u32 mRoom;
    /* 0x008 */ u8 unk_0x008[0xc - 0x8];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 unk_0x018[0x3c - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 mRect[4];     /* left, top, right, bottom around mPos */
    /* 0x070 */ f32 mRect1[4];
    /* 0x080 */ f32 mRect2[4];
    /* 0x090 */ u32 mKind;        /* StalKind; the whole spawn parameter until it's set up */
    /* 0x094 */ u16 mCrumbleSignal; /* set: a SUMMONED one falls apart */
    /* 0x096 */ u8 unk_0x096[0x98 - 0x96];
    /* 0x098 */ s32 mDirection;   /* 0 right, 1 left, 2 down, 3 up */
    /* 0x09C */ u8 unk_0x09c[0xb0 - 0x9c];
    /* 0x0B0 */ u32 mFlagsB0;
    /* 0x0B4 */ u8 unk_0x0b4[0x108 - 0xb4];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10c[0x190 - 0x10c];
    /* 0x190 */ s32 mSoundSet;
    /* 0x194 */ u8 unk_0x194[0x198 - 0x194];
    /* 0x198 */ s32 mHandle;
    /* 0x19C */ u8 unk_0x19c[0x230 - 0x19c];
    /* 0x230 */ u32 mState;       /* StalState */
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 mFrameTimer;
    /* 0x23C */ s32 mStateTimer;
    /* 0x240 */ s32 mSafeTimer;   /* frames in which it can't be hit and doesn't hurt */
    /* 0x244 */ s32 mReassembleTimer;
    /* 0x248 */ s32 mBonesTimer;  /* frames left as a pile of bones */
    /* 0x24C */ s32 mAnimStep;
    /* 0x250 */ s32 mLastDirection; /* in STAL_STATE_REASSEMBLE: its step */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 mSpriteFrame;
    /* 0x25C */ s32 mHitsLeft;    /* SUMMONED only, like mMaxHits */
    /* 0x260 */ s32 mMaxHits;
    /* 0x264 */ s32 mIsLarge;
    /* 0x268 */ s16 unk_0x268;
    /* 0x26A */ u8 unk_0x26a[0x26c - 0x26a];
    /* 0x26C */ f32 mTargetVel[3]; /* mVel approaches it */
    /* 0x278 */ f32 unk_0x278[3];
};

#endif
