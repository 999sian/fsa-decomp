#ifndef GAME_SNPC_H
#define GAME_SNPC_H

#include "Game/Actor.h"

enum SnpcTalkState {
    SNPC_IDLE = 0,
    SNPC_TALKING = 1
};

// Which way the NPC looks. Some behaviors use mFacing for a state of their own.
enum SnpcFacing {
    SNPC_FACE_RIGHT = 0,
    SNPC_FACE_LEFT = 1,
    SNPC_FACE_DOWN = 2,
    SNPC_FACE_UP = 3
};

enum {
    SNPC_TURN_INTERVAL = 20 // frames between two looks for the nearest player
};

// 'SNPC': a character that stands in place and talks (src/Game/tu_80317EB8.cpp).
struct Snpc : public Actor {
    /* 0x230 */ s32 mTalkState;     // SnpcTalkState
    /* 0x234 */ s32 mTalkingPlayer; // -1: none
    /* 0x238 */ u32 mBehavior;      // index of its update function in lbl_804AAED4
    /* 0x23C */ u32 mDrawType;      // which sprite sheet fn_80319870 draws from
    /* 0x240 */ u32 mCondition;     // 1: hidden while v11() holds, 2: hidden while it doesn't, 0: none
    /* 0x244 */ s32 mMessageId;
    /* 0x248 */ f32 mTalkBox[4]; // min x, min y, max x, max y, from its position
    /* 0x258 */ s32 mPartner;    // handle of an SNPC it works together with, -1: none
    /* 0x25C */ u32 mAnimFrame;  // added to mBaseFrame
    /* 0x260 */ s32 mAnimTimer;
    /* 0x264 */ s32 mFacing; // SnpcFacing
    /* 0x268 */ s32 mTurnTimer;
    /* 0x26C */ s32 mBaseFrame;
    /* 0x270 */ u8 mVisible;
};

#endif
