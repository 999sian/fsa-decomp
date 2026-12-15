#ifndef GAME_MEM_CARD_MENU_H
#define GAME_MEM_CARD_MENU_H

#include "types.h"

enum {
    MC_SLOT_PANE_COUNT = 8,
    MC_MESSAGE_YES = 0x11E,
    MC_MESSAGE_NO = 0x11F
};

struct SaveTextLayout {
    f32 x[2];
    f32 y[2];
    f32 width[2];
    f32 unk_70[2];
};

#endif
