#ifndef GAME_SSTN_H
#define GAME_SSTN_H

#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"

struct SSTNWork {
    enum State { WaitingForPlayer, Retreating, Pausing, Pursuing };
    enum { PauseFrames = 20 };

    void* mVtable;
    s32 mRoom;
    u8 unk_08[4];
    JGeometry::TVec3f mPos;
    u8 unk_18[0x24];
    JGeometry::TVec3f mVel;
    u8 unk_48[0x18];
    JGeometry::TBox2f mPlayerBox;
    u8 unk_70[0xA4];
    s32 mHitType;
    u8 unk_118[0x118];
    s32 mState;
    JGeometry::TVec3f mTargetVelocity;
    f32 mMaxSteeringStep;
    f32 mPursuitSpeed;
    s32 mPauseTimer;
    s32 mTargetPlayer;
};

#endif
