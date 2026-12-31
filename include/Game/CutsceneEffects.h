#ifndef GAME_CUTSCENE_EFFECTS_H
#define GAME_CUTSCENE_EFFECTS_H

#include "types.h"

class JPABaseEmitter;
class JPAEmitterManager;

struct CutsceneParticleSystem {
    u8 pad00[0xc];
    JPAEmitterManager* manager;
};

struct CutsceneEffects {
    u8 pad00[0x350];
    JPABaseEmitter* emitters350[3];
    JPABaseEmitter* emitters35C[7];
    JPABaseEmitter* emitters378[3];
    JPABaseEmitter* emitters384[5];
    JPABaseEmitter* emitter398;
    JPABaseEmitter* emitters39C[6];
    JPABaseEmitter* emitters3B4[2];
    JPABaseEmitter* emitters3BC[6];
    JPABaseEmitter* emitters3D4[6];
    JPABaseEmitter* emitters3EC[5];
    JPABaseEmitter* emitters400[5];
};

#endif
