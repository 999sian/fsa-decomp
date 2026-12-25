#ifndef GAME_TNDR_H
#define GAME_TNDR_H

#include "types.h"

struct TndrBehavior {
    u8 unk_0x000[4];
    s32 room;
    u8 unk_0x008[4];
    f32 x;
    f32 y;
    f32 height;
    u8 unk_0x018[0x24 - 0x18];
    f32 homeX;                 // where it was placed; circled when it has no target
    f32 homeY;
    u8 unk_0x02C[0x230 - 0x2c];
    u32 flags;                 // TNDR_FLAG_*
    u8 unk_0x234[0x248 - 0x234];
    s32 state;
    s32 stateFrame;
    s32 stateDuration;
    u8 unk_0x254[0x2a8 - 0x254];
    s32 targetPlayer;
    f32 approachDistance;
    s16 turnStep;
    s16 chargeAngle;
    u8 searchRangeInTiles;
    u8 unk_0x2b5[3];
    f32 orbitX;                // the point it flies to, circling orbitCenter
    f32 orbitY;
    f32 orbitCenterX;          // eases toward the target player (or home)
    f32 orbitCenterY;
    f32 recoilVelX;            // velocity kept from the charge, fading out while recovering
    f32 recoilVelY;
};

enum {
    TNDR_FLAG_ORBIT_CLOCKWISE = 0x2000,
    TNDR_FLAG_INTANGIBLE = 0x4000  // spawn parameter bit 31: drawn see-through, no hit boxes
};

enum TndrState {
    TNDR_WAIT,
    TNDR_RISE,
    TNDR_PURSUE,
    TNDR_PAUSE_BEFORE_CHARGE,
    TNDR_CHARGE,
    TNDR_RECOVER,
    TNDR_DESCEND
};

enum {
    TNDR_CHARGE_PAUSE_FRAMES = 15,
    TNDR_CHARGE_FRAMES = 50,
    TNDR_RECOVERY_FRAMES = 20
};

#endif
