#ifndef GAME_CF_ACTOR_H
#define GAME_CF_ACTOR_H

#include "Game/Actor.h"

enum {
    CF_MAX_SPAWNS = 256,
    CF_SPAWN_SLOTS = 3,
    CF_INTERVAL_UNIT = 30,
    CF_DEFAULT_INTERVAL = 10
};

struct CFActor : Actor {
    s32 state;
    s32 spawnTypes[CF_SPAWN_SLOTS];
    s32 spawnCount;
    s32 spawnLimit;
    s32 spawnTimer;
    s32 spawnInterval;
    s32 activationCondition;
    s32 spawnTypeIndex;
    Vec spawnPos;
    s32 markerFrame;
    s32 frameTimer;
    u8 markerVisible;
    u8 padding[3];
    f32 fadeAlpha;
    s32 spawnedHandles[CF_MAX_SPAWNS];
    s32 removedCount;
};

#endif
