#ifndef GAME_DOOR_H
#define GAME_DOOR_H

#include "Game/esd/types.h"
#include "JSystem/JGeometry/Box.h"

struct DoorActor {
    u8 unk_00[0x04];
    s32 room;
    u8 unk_08[0x04];
    JGeometry::TVec3<f32> position;
    u8 unk_18[0x48];
    JGeometry::TBox2<f32> localBounds;
    u8 unk_70[0x20];
    u32 spawnParam;
    u8 unk_94[0x19C];
    s32 state;
    s32 type;
    s32 placement;
    s32 sizeVariant;
    s32 unk_240;
    s32 tileIndex;
    s32 unk_248;
    s32 unk_24C;
    s32 unk_250;
    u8 unk_254[4];
    JGeometry::TVec3<f32> spawnPosition;
    JGeometry::TVec2<f32> boundsOrigin;
    JGeometry::TBox2<f32> worldBounds;
};

#endif
