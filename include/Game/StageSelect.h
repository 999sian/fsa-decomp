#ifndef GAME_STAGESELECT_H
#define GAME_STAGESELECT_H

#include "types.h"

struct Screen408;
struct PaneState;

struct StageSelectTitleState {
    u8 unk_000[0x10];
    Screen408* screen;
    u8 unk_014[0x228 - 0x14];
    PaneState* upTitlePanes[2];
    PaneState* downTitlePanes[2];
    u8 unk_238[0x340 - 0x238];
    s32 worldIndex;
    u8 unk_344[0x350 - 0x344];
    s32 state;
    u8 unk_354[0x426 - 0x354];
    s16 titleTransitionFrame;
    u8 unk_428[0x438 - 0x428];
    u8 worldTitle[0x64b - 0x438];
    u8 titleAlpha[2];
};

enum {
    STAGE_SELECT_WORLD_COUNT = 8,
    STAGE_SELECT_TEST_WORLD = 8,
    STAGE_SELECT_ECTS_WORLD,
    STAGE_SELECT_E3_WORLD,
    STAGE_SELECT_BOSS_WORLDS_1_TO_4,
    STAGE_SELECT_BOSS_WORLDS_5_TO_8,
    STAGE_SELECT_TITLE_TRANSITION_FRAMES = 8,
    STAGE_SELECT_TITLE_BOUNCE_HALF_FRAMES = 5,
    STAGE_SELECT_TITLE_BOUNCE_FRAMES = 10,
    STAGE_SELECT_STATE_AFTER_TITLE_TRANSITION = 11
};

static const u64 kStageSelectTitleFront = 0x54746c763131ULL;
static const u64 kStageSelectTitleFrontShadow = 0x54746c763132ULL;
static const u64 kStageSelectTitleBack = 0x54746c763133ULL;
static const u64 kStageSelectTitleBackShadow = 0x54746c763134ULL;

#endif
