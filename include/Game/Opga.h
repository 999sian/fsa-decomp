#ifndef GAME_OPGA_H
#define GAME_OPGA_H

#include "Game/AnimSub.h"
#include "dolphin/mtx.h"

enum OpgaSpawnState {
    OPGA_WAITING_FOR_TRIGGER,
    OPGA_WAITING_TO_SPAWN,
    OPGA_MONITORING_PLAYER
};

struct OpgaUpdateState {
    u8 pad00[4];
    s32 room;
    u8 pad08[4];
    Vec position;
    u8 pad18[0x48];
    f32 localBounds[4];
    u8 pad70[0x28];
    s32 animation;
    u8 pad9C[0xFC];
    s32 roomHandle;
    u8 pad19C[0x94];
    u8 checksPlayerBounds;
    u8 fastAnimation;
    u8 pad232[2];
    s32 spawnState;
    s32 spawnVariant;
    s32 playerIndex;
    u8 pad240[4];
    AnimSub primaryAnimation;
    AnimSub secondaryAnimation;
};

#endif
