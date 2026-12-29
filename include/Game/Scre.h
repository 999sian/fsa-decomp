#ifndef GAME_SCRE_H
#define GAME_SCRE_H

#include "Game/Actor.h"

struct ScreActor : Actor {
    s32 framesLeft;
    s32 mode;
    s32 playerIndex;
    s32 amount;
};

#endif
