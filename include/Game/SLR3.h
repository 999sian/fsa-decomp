#ifndef GAME_SLR3_H
#define GAME_SLR3_H

#include "types.h"
#include "dolphin/mtx.h"

enum {
    SLR3_COMPANION_VARIANT = 5,
    SLR3_VARIANT_4 = 4,
    SLR3_SEGMENT_COUNT = 10,
    SLR3_BODY_FRAME_BASE = 0x7F,
    SLR3_TIP_FRAME = 0x82,
    SLR3_SEGMENT_FRAME = 0x83,
};

struct SLR3DrawState {
    /* 0x000 */ u8 unk_000[0xC];
    /* 0x00C */ Vec mPos;
    /* 0x018 */ u8 unk_018[0x90 - 0x18];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u16 mVariant;
    /* 0x096 */ u8 unk_096[0x244 - 0x96];
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 unk_248[0x258 - 0x248];
    /* 0x258 */ s32 mBodyFrame;
    /* 0x25C */ u8 unk_25C[0x274 - 0x25C];
    /* 0x274 */ u8 mPalette;
    /* 0x275 */ u8 unk_275[3];
    /* 0x278 */ f32 mTipAngle;
    /* 0x27C */ f32 mTipScale;
    /* 0x280 */ u8 unk_280[0x29C - 0x280];
    /* 0x29C */ Vec mSegmentPositions[SLR3_SEGMENT_COUNT];
    /* 0x314 */ Vec mTipPos;
};

#endif
