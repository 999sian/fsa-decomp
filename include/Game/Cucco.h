#ifndef GAME_CUCCO_H
#define GAME_CUCCO_H

#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

enum CuccoHit { CUCCO_HIT_NONE, CUCCO_HIT_NORMAL, CUCCO_HIT_FLAME };

struct Cucco : Actor {
    s32 state;
    s32 timer;
    s32 turnTimer;
    s32 field_23C;
    s32 fleeTimer;
    u8 field_244[0x14];
    s32 turnPhase;
    u8 field_25C[0xC];
    s32 hitsUntilSwarm;
    u8 field_26C[0x18];
    s32 hitCooldown;
    u8 field_288[0x19];
    u8 variant;
    u8 longFlee;
    u8 fast;
    u8 field_2A4[0x14];
    JGeometry::TVec3<f32> fleeVelocity;
};

#endif
