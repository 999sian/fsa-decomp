#ifndef GAME_STAGE_SELECT_TITLE_H
#define GAME_STAGE_SELECT_TITLE_H

#include "dolphin/types.h"
#include "Game/PaneState.h"

struct Screen408;

struct StageSelectTitleContext {
    u8 unk_0x000[0x10];
    Screen408* titleScreen;
    u8 unk_0x014[0x228 - 0x14];
    PaneState* upperTitlePanes[2];
    PaneState* lowerTitlePanes[2];
    u8 unk_0x238[0x340 - 0x238];
    s32 worldIndex;
    u8 unk_0x344[0x350 - 0x344];
    s32 menuState;
    u8 unk_0x354[0x426 - 0x354];
    s16 titleTransitionFrame;
    u8 unk_0x428[0x438 - 0x428];
    u8 titleText[0x642 - 0x438];
    u8 unk_0x642[9];
    u8 titleAlpha;
    u8 titleShadowAlpha;
};

enum {
    STAGE_SELECT_BUILT_IN_WORLD_COUNT = 8,
    STAGE_SELECT_TEST_1 = 8,
    STAGE_SELECT_ECTS = 9,
    STAGE_SELECT_E3 = 10,
    STAGE_SELECT_BOSS_1_TO_4 = 11,
    STAGE_SELECT_BOSS_5_TO_8 = 12,
    STAGE_SELECT_TITLE_TRANSITION_FRAMES = 8,
    STAGE_SELECT_TITLE_SLIDE_PEAK_FRAME = 5,
    STAGE_SELECT_TITLE_SLIDE_END_FRAME = 10,
    STAGE_SELECT_TITLE_SETTLED_STATE = 11
};

static const u64 kStageSelectTitleTag = 0x54746c763131ULL;       // Ttlv11
static const u64 kStageSelectTitleShadowTag = 0x54746c763132ULL; // Ttlv12
static const u64 kStageSelectNextTitleTag = 0x54746c763133ULL;   // Ttlv13
static const u64 kStageSelectNextTitleShadowTag = 0x54746c763134ULL; // Ttlv14

#endif
