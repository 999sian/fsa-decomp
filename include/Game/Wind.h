#ifndef GAME_WIND_H
#define GAME_WIND_H

#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"

struct WIND_Sound;

enum WindState {
    WIND_OFF,
    WIND_ON,
    WIND_STRONG
};

enum { WIND_SOUND_ID = 0x50027 };

struct WindActor {
    u8 actor[0x230];
    s32 state;
    s32 direction;
    s32 switchMode;
    s32 frame;
    JPABaseEmitter* emitter;
    WIND_Sound* sound;
};

#endif
