#ifndef GAME_PRTC_H
#define GAME_PRTC_H

#include "types.h"

struct PrtcActor {
    u8 actor[0x230];
    void* notifyTarget;
    void* emitters[3];
    s32 state;
    f32 offsetX, offsetY;
    u8 field_24C[4];
    s32 effectType;
    s32 spawnArg;
};

enum PrtcState { PRTC_WAIT, PRTC_ACTIVE };

#endif
