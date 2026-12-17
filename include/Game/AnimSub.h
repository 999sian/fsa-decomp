#ifndef GAME_ANIMSUB_H
#define GAME_ANIMSUB_H
#include "types.h"
extern "C" void fn_801D267C(void*);

enum OpgaSpawnState {
    OPGA_WAITING_FOR_TRIGGER,
    OPGA_WAITING_TO_SPAWN,
    OPGA_MONITORING_PLAYER
};
struct AnimSub {
    AnimSub() { fn_801D267C(this); }
    ~AnimSub();
    u8 pad[0x38];
};
#endif
