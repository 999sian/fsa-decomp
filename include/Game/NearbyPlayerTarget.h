#ifndef GAME_NEARBYPLAYERTARGET_H
#define GAME_NEARBYPLAYERTARGET_H

#include "types.h"

struct NearbyPlayerTarget {
    f32 distance;
    u16 bearing;
    u8 unk_0x06[2];
    s32 quadrant;
    s32 playerIndex;
};

#endif
