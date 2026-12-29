#ifndef GAME_FOSL_H
#define GAME_FOSL_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

/* FOSL: one slime of a group. Its SLMN actor (mLeader) tells the whole group where to hop. */

enum FoslState {
    FOSL_STATE_APPEAR = 0,
    FOSL_STATE_APPEAR_HOP = 1,   /* hops on the spot */
    FOSL_STATE_APPEAR_LAND = 2,
    FOSL_STATE_THROWN = 3,       /* appears flying away from the nearest player */
    FOSL_STATE_THROWN_LAND = 4,
    FOSL_STATE_HOP_BACK = 5,     /* hops back by mReturnOffset */
    FOSL_STATE_WAIT = 6,         /* for the leader's orders */
    FOSL_STATE_HOP = 7,          /* hops mHopsLeft times in the ordered direction */
    FOSL_STATE_FLEE = 8,         /* hops away from the nearest player, then vanishes */
    FOSL_STATE_JUMP_TO = 9,      /* one long jump to mJumpTarget */
    FOSL_STATE_JUMP_LAND = 10,
    FOSL_STATE_VANISH = 11,
    FOSL_STATE_SHRINK = 12       /* shrinks to nothing, then it's removed together with the leader */
};

enum { FOSL_SPRITE_BASE = 0x2C9 };

enum FoslFlags {
    FOSL_FLAG_DRAW_TV_ONLY = 0x80,
    FOSL_FLAG_DISMISSED = 0x2000,    /* it must go: only FLEE, VANISH and SHRINK can follow */
    FOSL_FLAG_HOP_ORDERED = 0x4000,
    FOSL_FLAG_JUMP_ORDERED = 0x8000
};

enum FoslDirection {
    FOSL_DIR_RIGHT = 0,
    FOSL_DIR_LEFT = 1,
    FOSL_DIR_DOWN = 2,
    FOSL_DIR_UP = 3
};

struct Fosl {
    /* 0x000 */ u8 unk_0x000[4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_0x008[4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 unk_0x018[0x3C];
    /* 0x054 */ JGeometry::TVec3<f32> mDrawScale;   /* zero: not drawn */
    /* 0x060 */ JGeometry::TBox2<f32> mBox60;
    /* 0x070 */ JGeometry::TBox2<f32> mBox70;
    /* 0x080 */ u8 unk_0x080[0x18];
    /* 0x098 */ s32 mDirection;           /* FoslDirection */
    /* 0x09C */ u8 unk_0x09C[0x9C];
    /* 0x138 */ u32 field_138;
    /* 0x13C */ u8 unk_0x13C[0xF4];
    /* 0x230 */ u32 mFlags;               /* FoslFlags */
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 mState;               /* FoslState */
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x20];
    /* 0x270 */ union {
        u8 mAnimation[0x38];
        struct {
            u8 unk_0x270[0x10];
            s32 mSpriteOffset;
        } mAnimDraw;
    };      /* AnmSeqCtrl (tu_801D1C18.cpp) */
    /* 0x2A8 */ s32 mLeader;              /* handle of the SLMN actor */
    /* 0x2AC */ s32 mOrderedDirection;    /* FoslDirection */
    /* 0x2B0 */ u8 mOrderedHops;
    /* 0x2B1 */ u8 mHopsLeft;
    /* 0x2B4 */ f32 mHopVelX;             /* velocity while in the air */
    /* 0x2B8 */ f32 mHopVelY;
    /* 0x2BC */ f32 mHopVelZ;
    /* 0x2C0 */ f32 mReturnOffsetX;
    /* 0x2C4 */ f32 mReturnOffsetY;
    /* 0x2C8 */ f32 mJumpTargetX;
    /* 0x2CC */ f32 mJumpTargetY;
};

#endif
