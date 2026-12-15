#ifndef GAME_CARROT_H
#define GAME_CARROT_H

#include "Game/Actor.h"

struct Carrot : Actor {
    enum State { Available, WaitingForTile, Shrinking = 3, Collected };
    enum { ActorID = 'NNJN', SmokeID = 'KMRI', RespawnDelay = 25, DisplayTime = 60 };

    s32 state;
    Vec shrinkTarget;
    Vec respawnPos;
    s32 lifetime;
    s32 player;
    s32 launchMode;
    s32 direction;
    s32 respawnTimer;
    s32 displayTimer;
    u16 initialTile;
    f32 angle;
    f32 scale;
    u8 keepAttached;
    u8 expires;
};

#endif
