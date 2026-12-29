#ifndef GAME_SPFR_H
#define GAME_SPFR_H

#include "types.h"
#include "Game/Actor.h"

// Actor 'SPFR': cutscene fairy/event actor driven by demo 0xE.
enum {
    SPFR_ACTOR_BARI = 0x42415249 // 'BARI' (barrier actor)
};

struct SpfrActor : Actor {
    /* 0x230 */ u8 mRegisterBounds; // registers world bounds with Players_RegisterArea each frame
    /* 0x234 */ s32 mState;         // current cutscene state (0..26)
    /* 0x238 */ s32 mScript;        // script variant (0 or 1, from mSpawnParam & 1)
    /* 0x23C */ s32 mTalkingPlayer; // requesting player index, -1 = none
    /* 0x240 */ s32 field_240;
    /* 0x244 */ s32 mStateTimer;
    /* 0x248 */ s32 mSwitchId;      // room switch set in state 23
    /* 0x24C */ s32 mSpawnTimer;
};

#endif
