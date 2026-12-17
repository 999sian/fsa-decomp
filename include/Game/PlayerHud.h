#ifndef GAME_PLAYER_HUD_H
#define GAME_PLAYER_HUD_H

#include "types.h"

class J2DScreen;
class J2DOrthoGraph;

enum {
    HUD_PLAYER_COUNT = 4,
    HUD_GBA_ROOM_START = 8,
    HUD_TIMER_DISPLAY_LIMIT = 300
};

struct PlayerHud {
    u8 unk_0x00[4];
    J2DScreen* mMainScreen;
    J2DScreen* mStatusScreens[HUD_PLAYER_COUNT];
    u8 unk_0x18[0x14];
    J2DScreen* mCountdownScreens[HUD_PLAYER_COUNT];
    u8 unk_0x3C[0x10];
    J2DOrthoGraph* mPlayerGraph;
    u8 unk_0x50[0x148];
    s32 mCountStepTimers[HUD_PLAYER_COUNT];
    u8 unk_0x1A8[0x30];
    s32 mStatusCounts[HUD_PLAYER_COUNT];
    s32 mPreviousStatusCounts[HUD_PLAYER_COUNT];
    s32 mStatusCountDetails[HUD_PLAYER_COUNT];
    u8 unk_0x208[0x12];
    s16 mStatusTimers[HUD_PLAYER_COUNT];
    u8 unk_0x222[0x12];
    s16 unk_0x234[HUD_PLAYER_COUNT];
    u8 unk_0x23C[0x55];
    u8 mDrawPlayerOverlays;
};

#endif
