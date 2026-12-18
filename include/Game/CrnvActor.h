#ifndef GAME_CRNV_ACTOR_H
#define GAME_CRNV_ACTOR_H
#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JGeometry/Vec.h"

// Actor 'CRNV': a glowing figure in one of six colours. Players can talk to it until it rises into the sky.
struct CrnvActor {
    /* 0x000 */ u8 unk_000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 unk_018[0x60 - 0x18];
    /* 0x060 */ JGeometry::TBox2<f32> mHitBox;   // relative to mPos
    /* 0x070 */ u8 unk_070[0x198 - 0x70];
    /* 0x198 */ s32 mHandle;                     // in the actor pool
    /* 0x19C */ u8 unk_19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;                      // CrnvState
    /* 0x234 */ s32 mKind;                       // picks colour, sprite and message
    /* 0x238 */ s32 mTalkingPlayer;              // -1: nobody
    /* 0x23C */ f32 mRiseSpeed;
    /* 0x240 */ u8 mAnimation[0x278 - 0x240];    // AnmSeqCtrl
    /* 0x278 */ void* effects[2];                // particle emitters
};

enum CrnvState {
    CRNV_STATE_WAITING = 0,
    CRNV_STATE_TALKING = 1,
    CRNV_STATE_RISING = 2,
    CRNV_STATE_GONE = 3    // effects released, actor detached
};

#endif
