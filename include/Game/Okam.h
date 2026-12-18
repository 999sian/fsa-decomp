#ifndef GAME_OKAM_H
#define GAME_OKAM_H

#include "types.h"

enum OkamCollisionState {
    OKAM_HORIZONTAL_REST = 0,
    OKAM_HORIZONTAL_EXTENDED = 1,
    OKAM_HORIZONTAL_CONTACT_CHECK = 2,
    OKAM_VERTICAL_REST = 4,
    OKAM_VERTICAL_EXTENDED = 5,
    OKAM_VERTICAL_CONTACT_CHECK = 6
};

struct OkamCollisionStateFields {
    u8 pad000[0x258];
    s32 state;
    u8 pad25C[0x10];
    f32 offsetX;
    f32 offsetY;
};

#endif
