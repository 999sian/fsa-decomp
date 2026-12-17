#ifndef GAME_BOSSWART_H
#define GAME_BOSSWART_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// BossWart::mFlags. The meaning of the other bits isn't known yet.
enum BossWartFlag {
    BOSS_WART_HAS_ARMS = 8, // spawn parameter 1: also creates the two arm parts
};

// BWRT: the boss that floats inside a cloud of 24 small WRTC parts.
struct BossWart {
    /* 0x000 */ u8 _pad000[0xC];
    /* 0x00C */ Vec mPosition;
    /* 0x018 */ u8 _pad018[0x3C - 0x18];
    /* 0x03C */ Vec mVelocity;
    /* 0x048 */ u8 _pad048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u32 mFlags; // BossWartFlag
    /* 0x23C */ u8 _pad23C[0x284 - 0x23C];
    /* 0x284 */ s16 mArmTimers[2]; // an arm swings around the boss while its timer runs
    /* 0x288 */ s32 mArmHandles[2]; // ActorPool handles of the two arm parts
    /* 0x290 */ u8 _pad290[0x2AC - 0x290];
    /* 0x2AC */ u8 mPartCount; // small parts still attached
};

// WRTC: a part of the boss (small part or arm), as far as the boss uses it.
struct BossWartPart {
    /* 0x00 */ u8 _pad00[0xC];
    /* 0x0C */ Vec mPosition;
    /* 0x18 */ u8 _pad18[0x3C - 0x18];
    /* 0x3C */ Vec mVelocity;
};

#endif
