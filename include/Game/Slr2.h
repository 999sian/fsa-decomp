#ifndef GAME_SLR2_H
#define GAME_SLR2_H

#include "Game/Actor.h"

struct Slr2 : public Actor {
    enum { SPAWN_VARIANT_MASK = 0xff, MODE_SHIFT = 16, PARENT_HANDLE_SHIFT = 24 };
    /* 0x230 */ s32 mState;
    /* 0x234 */ u16 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23c */ s32 unk_0x23c;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24c */ s32 unk_0x24c;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25c */ s32 unk_0x25c;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26c */ s32 unk_0x26c;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27c */ s32 mSpawnSerial;
    /* 0x280 */ s32 mParentHandle;
    /* 0x284 */ s32 mHeldActorHandle;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28c */ s32 unk_0x28c;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ f32 mChargeSpeed;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29c */ f32 unk_0x29c;
    /* 0x2a0 */ f32 unk_0x2a0;
    /* 0x2a4 */ f32 mMoveSpeed;
    /* 0x2a8 */ u8 unk_0x2a8;
    /* 0x2aa */ u16 unk_0x2aa;
    /* 0x2ac */ Vec mMoveVelocity;
};

#endif
