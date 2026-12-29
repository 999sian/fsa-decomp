#ifndef GAME_PYRAMID_DECORATION_H
#define GAME_PYRAMID_DECORATION_H

#include "JSystem/JGeometry/Vec.h"

struct PyramidDecoration {
    u8 unk_0x000[4];
    s32 mRoom;
    u8 unk_0x008[4];
    JGeometry::TVec3f mPos;
    u8 unk_0x018[0x198 - 0x18];
    void* mSpriteHandle;
    u8 unk_0x19c[0x250 - 0x19c];
    s32 mFrameIndex;
    s32 mFrameSet;
    u8 unk_0x258[4];
    s32 mDrawState;
};

enum {
    PYRAMID_DECORATION_GC_ARCHIVE_NAME = 0x30,
    PYRAMID_DECORATION_SHARED_ARCHIVE_NAME = 0x44,
    PYRAMID_DECORATION_TEXTURE_NAME = 0x58
};

/* What the block looks like: bits 12-15 of its spawn parameter. The two CREATURE kinds are animated
 * and can be talked to. */
enum HeavyPushBlockKind {
    HEAVY_BLOCK_SMALL_CREATURE = 0,
    HEAVY_BLOCK_SMALL_1 = 1,
    HEAVY_BLOCK_LARGE_CREATURE = 2,
    HEAVY_BLOCK_LARGE_3 = 3,
    HEAVY_BLOCK_PYRAMID = 4,
    HEAVY_BLOCK_SMALL_5 = 5,
    HEAVY_BLOCK_LARGE_6 = 6
};

/* Fields of HeavyPushBlock::mSpawnParam. */
enum {
    HEAVY_BLOCK_MESSAGE_MASK = 0xfff,
    HEAVY_BLOCK_KIND_SHIFT = 12,
    HEAVY_BLOCK_KIND_MASK = 0xf,
    HEAVY_BLOCK_RETURNS_SHIFT = 16,   /* slides back to its anchor when released */
    HEAVY_BLOCK_NOT_SAVED_SHIFT = 17, /* the area doesn't remember that it was pushed */

    HEAVY_BLOCK_FIRST_MESSAGE = 0x12b
};

/* A heavy object that moves only when enough players push it together (the same actor as
 * PyramidDecoration, which has the fields its draw function uses). */
struct HeavyPushBlock {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ s32 room;
    /* 0x008 */ u8 pad8[0xc - 0x8];
    /* 0x00C */ JGeometry::TVec3f mPos;
    /* 0x018 */ u8 pad18[0x24 - 0x18];
    /* 0x024 */ JGeometry::TVec3f mAnchor;
    /* 0x030 */ u8 pad30[0x3c - 0x30];
    /* 0x03C */ JGeometry::TVec3f mVel;
    /* 0x048 */ u8 pad48[0x60 - 0x48];
    /* 0x060 */ f32 mRect[4]; /* left, top, right, bottom around mPos */
    /* 0x070 */ u8 pad70[0x80 - 0x70];
    /* 0x080 */ f32 mRect2[4];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad94[0xb8 - 0x94];
    /* 0x0B8 */ s32 m0b8;
    /* 0x0BC */ u8 padbc[0x16c - 0xbc];
    /* 0x16C */ union { s32 m16c; s32 mPlacementIndex; };  /* its slot in the area's per-room records */
    /* 0x170 */ u8 pad170[0x198 - 0x170];
    /* 0x198 */ s32 mHandle;
    /* 0x19C */ u8 pad19c[0x1a4 - 0x19c];
    /* 0x1A4 */ s32 m1a4;
    /* 0x1A8 */ u8 pad1a8[0x230 - 0x1a8];
    /* 0x230 */ union { s32 m230; s32 mEmitter; };
    /* 0x234 */ union { s32 m234; s32 mIsTalking; };
    /* 0x238 */ JGeometry::TVec3f mPrev;                   /* where the current move started */
    /* 0x244 */ union { s32 m244; s32 mRestTimer; };       /* frames until it can be pushed again, -1: never */
    /* 0x248 */ union { s32 m248; s32 mReturnDelay; };     /* frames before it slides back */
    /* 0x24C */ union { s32 m24c; s32 mFrameTimer; };
    /* 0x250 */ union { s32 m250; s32 mFrameIndex; };
    /* 0x254 */ union { s32 m254; s32 mFacing; };
    /* 0x258 */ union { s32 m258; s32 mTalkingPlayer; };   /* -1: none */
    /* 0x25C */ union { s32 m25c; s32 mKind; };            /* HeavyPushBlockKind */
    /* 0x260 */ union { s32 m260; s32 mRequiredPlayers; }; /* also how many tiles it can be pushed */
    /* 0x264 */ union { u8 m264; u8 mNotSaved; };
    /* 0x265 */ union { u8 m265; u8 mAlreadyPushed; };     /* pushed on an earlier visit: stays put */
    /* 0x266 */ u8 pad266[0x268 - 0x266];
    /* 0x268 */ union { s32 m268; s32 mMessageId; };
    /* 0x26C */ union { s32 m26c; s32 mFirstDirection; };  /* direction of the first push + 1, 0: not pushed */
    /* 0x270 */ union { u8 m270; u8 mKeepsDirection; };    /* only moves on in mFirstDirection */
    /* 0x271 */ union { u8 m271; u8 mPushInterrupted; };
    /* 0x272 */ union { u8 m272; u8 mIsMoving; };
};

#endif
