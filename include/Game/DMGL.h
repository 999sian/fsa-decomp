#ifndef GAME_DMGL_H
#define GAME_DMGL_H

#include "types.h"

enum DMGLFadeState {
    DMGL_FADE_TO_WHITE = 1,
    DMGL_FADE_TO_PALE_BLUE = 2,
};

struct DMGLFadeFields {
    u8 unk_0x0[0x234];
    s32 fadeState;
    u8 unk_0x238[8];
    s32 fadeFrames;
#if defined(VERSION_G4SP01)
    s32 palTiming[5];
#endif
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 shadowIntensity;
};

struct DMGLLighting {
    u8 unk_0x0[4];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 unk_0x8[4];
    u8 shadowIntensity;
};

#endif
