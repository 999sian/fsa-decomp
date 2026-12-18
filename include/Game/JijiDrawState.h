#ifndef GAME_JIJI_DRAW_STATE_H
#define GAME_JIJI_DRAW_STATE_H

#include "dolphin/mtx.h"

struct AnimEffectRec;

struct JijiDrawState {
    /* 0x000 */ u8 unk_000[4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_008[4];
    /* 0x00C */ Vec mPos;
    /* 0x018 */ u8 unk_018[0x198 - 0x18];
    /* 0x198 */ void* mRoomSpriteHandle;
    /* 0x19C */ u8 unk_19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_234[4];
    /* 0x238 */ s32 mFrame;
    /* 0x23C */ u8 unk_23C[0x248 - 0x23C];
    /* 0x248 */ s32 mFacing;
    /* 0x24C */ u8 unk_24C[0x258 - 0x24C];
    /* 0x258 */ s32 mVariant;
    /* 0x25C */ s32 mFirstSprite;
    /* 0x260 */ s32 mSpriteBank;
    /* 0x264 */ s32 mFrameLayout;
    /* 0x268 */ u8 unk_268[8];
    /* 0x270 */ u8 unk_270;
    /* 0x271 */ u8 unk_271[3];
    /* 0x274 */ AnimEffectRec* mAnimEffect;
};

#endif
