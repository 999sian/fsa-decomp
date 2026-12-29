#ifndef GAME_LOTS_H
#define GAME_LOTS_H

#include "Game/Actor.h"

// 'LOTS' (0x264 bytes): moving lotus lily-pad platform that carries players, bobs
// when stepped on/off, and optionally spins into view when gated by a switch.
enum LotsState {
    LOTS_STATE_IDLE = 0,
    LOTS_STATE_MOVING = 1,
    LOTS_STATE_SWITCH_WAIT = 2,
};

enum LotsSize {
    LOTS_SIZE_SMALL = 0,
    LOTS_SIZE_MEDIUM = 1,
    LOTS_SIZE_LARGE = 2,
};

enum {
    LOTS_SPRITE_BASE = 0x172, // enemy_gc_sob.bin frames 0x172..0x174
};

struct Lots : Actor {
    /* 0x230 */ s32 mState;          // LotsState
    /* 0x234 */ Vec mBobOffset;      // vertical bob offset in y
    /* 0x240 */ f32 mAppearProgress; // 0.0f (hidden) .. 1.0f (full size)
    /* 0x244 */ s32 mSizeType;       // LotsSize (spawnParam & 0xF)
    /* 0x248 */ s32 mMoveSpeed;      // (spawnParam >> 4) & 0xF
    /* 0x24C */ s32 mWaitTimer;      // frames paused before next move
    /* 0x250 */ s32 mInitDir;        // (spawnParam >> 8) & 0xF
    /* 0x254 */ s32 mMoveDir;        // 0=+X, 1=-X, 2=+Y, 3=-Y
    /* 0x258 */ s32 mMoveDistance;   // tiles to travel ((spawnParam >> 12) & 0xFF)
    /* 0x25C */ u16 mBobAngle;       // sine phase for step-on/off bobbing
    /* 0x25E */ u8 mPlayerOnPad[4];  // per-player standing state
    /* 0x262 */ u8 mBobbing;         // non-zero while bobbing
    /* 0x263 */ u8 pad_263;
};

#endif
