#ifndef GAME_FORMATION_ORBIT_H
#define GAME_FORMATION_ORBIT_H

#include "Game/Actor.h"

struct FormationOrbitActor : Actor {
    enum { Captured = 0x49, EmitterCount = 13 };
    s32 state;
    u8 unk234[0x250 - 0x234];
    s32 playerPlusOne;
    u8 unk254[8];
    s32 targetHandle;
    u8 unk260[0x274 - 0x260];
    Vec motion;
    u8 unk280[0x304 - 0x280];
    void* emitters[EmitterCount];
};

struct OrbitArrow : Actor {
    u8 unk230[0x26C - 0x230];
    s32 state;
};

#endif
