#pragma once

#include "types.h"
#include "dolphin/mtx.h"

enum DdgoVariant {
    DDGO_WITH_INTRO = 2
};

struct DdgoInitData {
    u8 pad0[0x60];
    f32 bounds[4];
    u8 pad70[0x10];
    f32 secondaryBounds[4];
    u32 spawnParams;
    u8 pad94[4];
    s32 direction;
    u8 pad9C[0x14];
    s32 flagsB0;
    u8 padB4[4];
    s32 field_B8;
    u8 padBC[0x108 - 0xBC];
    s32 field_108;
    u8 pad10C[0x230 - 0x10C];
    s32 action, variant;
    s32 frameTimer, actionTimer, flameTimer, timer244, timer248;
    s32 animationStep, moveCount, field_254, frame;
    s32 health, flameHandle, swallowedHandle;
    Vec moveVelocity, scale, targetScale;
    s32 firstFrame, animation, spawnArg;
    u8 animationDone;
    u8 pad299[3];
    s32 field_29C, field_2A0;
};
