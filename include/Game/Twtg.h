#ifndef GAME_TWTG_H
#define GAME_TWTG_H

#include "JSystem/JGeometry/Vec.h"

struct TwtgPt {
    f32 x, y;
};

struct TwtgBox {
    TwtgPt min, max;
};

struct TwtgStateData {
    u8 unk_000[4];
    s32 room;
    u8 unk_008[4];
    JGeometry::TVec3f position;
    u8 unk_018[0x180];
    void* talkHandle;
    u8 unk_19C[0x94];
    s32 actorState;
    s32 messageOpen;
    s32 dialogueStep;
    u8 unk_23C[0x18];
    s32 talkingPlayer;
    TwtgBox talkBounds;
    s32 messageId;
    u8 unk_26C[4];
    s32 facing;
    s32 facingTimer;
};

// TwtgStateData::facing
enum TwtgFacing {
    TWTG_FACING_RIGHT = 0,
    TWTG_FACING_LEFT = 1,
    TWTG_FACING_DOWN = 2, // also when nobody is near
    TWTG_FACING_UP = 3
};

enum { TWTG_FACING_INTERVAL = 20 /* frames between two turns */ };

// The talk that ends by sending the players to stage 10, 2.
enum { TWTG_STAGE_CHANGE_MESSAGE = 0x480 };

enum TwtgRewardDialogue {
    TWTG_REWARD_GREETING = 0x4ce,
    TWTG_REWARD_PROMPT = 0x4cf,
    TWTG_REWARD_ELIGIBLE_PLAYER = 0x4d0,
    TWTG_REWARD_NO_ELIGIBLE_PLAYER = 0x4d1,
    TWTG_REWARD_CHECK_PLAYERS = 0x4d3,
    TWTG_REWARD_FIRST_PLAYER = 0x4d4,
    TWTG_REWARD_CONFIRM = 0x4d8,
    TWTG_REWARD_FAREWELL = 0x4d9
};

#endif
