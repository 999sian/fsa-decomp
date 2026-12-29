#pragma once
#include "types.h"

enum { ENPC_MAIDEN_COUNT = 6 };

struct ENPCScene {
    u8 unk_0x00[0x240];
    f32 centerY;
    u8 unk_0x244[0x10];
    f32 halfHeight;
    f32 centerYStep;
    f32 halfHeightStep;
    s32 timer;
    u8 unk_0x264[0x14];
    s32 handles[1 + ENPC_MAIDEN_COUNT]; // Zelda followed by the six maidens
};

struct ENPCParticipant {
    u8 unk_0x00[0x230];
    s32 state;
    s32 unk_0x234;
    s32 command;
    u8 unk_0x23C[8];
    s32 unk_0x244;
    s32 unk_0x248;
    s32 unk_0x24C;
};
