#ifndef GAME_CUCCO_H
#define GAME_CUCCO_H

#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

enum CuccoHit { CUCCO_HIT_NONE, CUCCO_HIT_NORMAL, CUCCO_HIT_FLAME };

struct Cucco {
    u8 field_00[4];
    s32 room;
    u8 field_08[4];
    JGeometry::TVec3<f32> position;
    u8 field_18[0x24];
    JGeometry::TVec3<f32> velocity;
    u8 field_48[0x18];
    f32 left, top, right, bottom;
    u8 field_70[0x40];
    u32 hitMask;
    u8 field_B4[0x10];
    u8 field_C4;
    u8 field_C5[0xD3];
    s32 handle;
    u8 field_19C[0x94];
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
