#ifndef GAME_FIRE_H
#define GAME_FIRE_H

#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

class FireActorInterface : public Actor {
public:
    virtual void v19(JGeometry::TVec3<f32> pos, s32 flag);
    virtual void v20();
};

struct FireSpreadState : FireActorInterface {
    u8 pad230[0x24];
    s32 spreadCooldown;
    u8 pad258[0x0C];
    s32 fireType;
    u8 pad268[0x14];
    s32 tileType;
    u8 pad280[8];
    u16 tileId;
    u8 pad28A[6];
    u8 blocksSpread;
    u8 spreadEffectPending;
};

#endif
