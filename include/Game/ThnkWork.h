#ifndef GAME_THNK_WORK_H
#define GAME_THNK_WORK_H

#include "JSystem/JGeometry/Box.h"

struct ThnkWork {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 field_008[4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 field_018[0x24];
    /* 0x03C */ f32 mVelX;
    /* 0x040 */ f32 mVelY;
    /* 0x044 */ f32 mVelZ;
    /* 0x048 */ u8 field_048[0x18];
    /* 0x060 */ JGeometry::TBox2f mBox60;
    /* 0x070 */ JGeometry::TBox2f mBox70;
    /* 0x080 */ u8 field_080[0x10];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 field_094[4];
    /* 0x098 */ s32 mFacing;
    /* 0x09C */ u8 field_09C[0x14];
    /* 0x0B0 */ s32 mActorFlags;
    /* 0x0B4 */ u8 field_0B4[0x68];
    /* 0x11C */ u8 mActive;
    /* 0x11D */ u8 field_11D[0x77];
    /* 0x194 */ u8 field_194;
    /* 0x195 */ u8 field_195[0x9B];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 field_234[0x14];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateFrame;
    /* 0x250 */ s32 mStateDuration;
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mTargetSpeed;
    /* 0x25C */ u8 field_25C[0x14];
    /* 0x270 */ u8 mAnimation[0x38];
    /* 0x2A8 */ s32 mPlayer;
    /* 0x2AC */ s32 mTargetIds[3];
    /* 0x2B8 */ u8 field_2B8[4];
    /* 0x2BC */ s32 mRupeeId;
    /* 0x2C0 */ s32 mRupeeValue;
    /* 0x2C4 */ f32 mGoal[2];
    /* 0x2CC */ u16 field_2CC;
    /* 0x2CE */ u16 field_2CE;
};

struct ThnkFieldBounds {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

enum {
    THNK_FLAG_HIT = 0x10000,
    THNK_FLAG_INVULNERABLE = 0x80000,
    THNK_FLAG_TARGET_READY = 0x100000,
    THNK_HIT_SOUND = 0x4003d,
    THNK_DROP_RUPEE_SOUND = 0x5001a,
    THNK_HIT_COUNTER_MOD = 5,
    THNK_WAIT = 0,
    THNK_APPROACH = 1,
    THNK_DESCEND = 2,
    THNK_ASCEND = 4,
    THNK_HAS_SECOND_TARGET = 0x8000,
    THNK_TARGET_PLAYER = 0x20000
};

#endif
