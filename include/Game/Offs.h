#ifndef GAME_OFFS_H
#define GAME_OFFS_H

#include "Game/esd/types.h"

struct OffsActor {
    u8 actor[0x230];
    enum State { Ready, WaitForRelease, Disabled };
    enum Mode { ClearOnActivation, RestoreOnRelease, Toggle, Invert, ClearWhileActive };

    s32 state;
    s32 mode;
    s32 switchId;
    u8 switchValue;
};

#endif
