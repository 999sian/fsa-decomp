#ifndef GAME_TNDR_H
#define GAME_TNDR_H

#include "types.h"

struct TndrBehavior {
    u8 unk_0x000[4];
    s32 room;
    u8 unk_0x008[4];
    f32 x;
    f32 y;
    f32 height;
    u8 unk_0x018[0x230 - 0x18];
    u32 flags;
    u8 unk_0x234[0x248 - 0x234];
    s32 state;
    s32 stateFrame;
    s32 stateDuration;
    u8 unk_0x254[0x2a8 - 0x254];
    s32 targetPlayer;
    f32 approachDistance;
    s16 turnStep;
    s16 chargeAngle;
    u8 searchRangeInTiles;
};

enum TndrState {
    TNDR_WAIT,
    TNDR_RISE,
    TNDR_PURSUE,
    TNDR_PAUSE_BEFORE_CHARGE,
    TNDR_CHARGE,
    TNDR_RECOVER,
    TNDR_DESCEND
};

enum {
    TNDR_CHARGE_PAUSE_FRAMES = 15,
    TNDR_CHARGE_FRAMES = 50,
    TNDR_RECOVERY_FRAMES = 20
};

#endif
