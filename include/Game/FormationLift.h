#ifndef GAME_FORMATION_LIFT_H
#define GAME_FORMATION_LIFT_H

#include "types.h"
#include "JSystem/JGeometry/Box.h"

struct FormationLift {
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ JGeometry::TBox2f bounds;
    /* 0x070 */ u8 pad70[0x90 - 0x70];
    /* 0x090 */ u32 spawnParam;
    /* 0x094 */ u8 pad94[0x108 - 0x94];
    /* 0x108 */ s32 drawPriority;
    /* 0x10c */ u8 pad10c[0x230 - 0x10c];
    /* 0x230 */ s16 tiltAngle;
    /* 0x232 */ u8 pad232[2];
    /* 0x234 */ void* texture;
    /* 0x238 */ s16 angularVel;
    /* 0x23a */ s16 angularAccel;
    /* 0x23c */ s16 wobbleAngle;
    /* 0x23e */ s16 wobbleStep;
    /* 0x240 */ f32 torque;
    /* 0x244 */ u8 isFlipped;
    /* 0x245 */ u8 trackFlag;
    /* 0x246 */ u8 playerStandSide[4];
    /* 0x24a */ u8 playerPressSide[4];
    /* 0x24e */ u8 ignoreDeadzone;
    /* 0x24f */ u8 pad24f;
    /* 0x250 */ s32 tipDelayTimer;
    /* 0x254 */ s32 tileCooldown;
    /* 0x258 */ s32 panelTileState;
    /* 0x25c */ s32 trackedSlots[8]; // 0..3: carried 'YASI' actors; 4 (+0x26c): hitWobbleTimer
};

#endif
