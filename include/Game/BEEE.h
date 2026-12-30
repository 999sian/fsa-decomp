#ifndef GAME_BEEE_H
#define GAME_BEEE_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

enum { BEEE_SPRITE_BASE = 0x1cc };

/* A swarm: segment 0 is the hive's centre, segments 1..6 are offsets from it. */
struct BEEE : public Actor {
    enum { SEGMENT_NUM = 7 };

    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 field_234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mAnimTimer;
    /* 0x240 */ s32 mAnimFrame;
    /* 0x244 */ s32 mTargetPlayer;
    /* 0x248 */ s32 mTargetBomb;
    /* 0x24C */ s32 mTouchedPlayer;
    /* 0x250 */ s32 mBounceCount;
    /* 0x254 */ s32 mFacing[SEGMENT_NUM];
    /* 0x270 */ s32 mType;
    /* 0x274 */ s32 mDefeatedBy;
    /* 0x278 */ f32 mSpeed[SEGMENT_NUM];
    /* 0x294 */ u16 mAngle[SEGMENT_NUM];
    /* 0x2A2 */ u16 mTargetAngle;
    /* 0x2A4 */ JGeometry::TVec3<f32> mSegPos[SEGMENT_NUM];
    /* 0x2F8 */ JGeometry::TVec3<f32> mSegVel[SEGMENT_NUM];
    /* 0x34C */ JGeometry::TVec3<f32> mSegTargetVel[SEGMENT_NUM];

    inline void scatter();
    inline void steer();
    inline s32 findNearestBomb();
};

#endif
