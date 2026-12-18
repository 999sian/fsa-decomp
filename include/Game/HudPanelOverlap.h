#ifndef GAME_HUD_PANEL_OVERLAP_H
#define GAME_HUD_PANEL_OVERLAP_H

#include "types.h"

struct HudPanelOverlap {
    enum {
        TOP_LEFT = 1,
        TOP_RIGHT = 2,
        BOTTOM_LEFT = 4,
        BOTTOM_RIGHT = 8
    };

    u8 unk_0x00[0xDC];
    u8 mOverlapMask;
};

#endif
