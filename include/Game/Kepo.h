#ifndef GAME_KEPO_H
#define GAME_KEPO_H

#include "types.h"

// KEPO: the owl that flies in, lands, gives the players a message and may leave again.

// What Kepo_Init picked for this visit (KepoActor::mMode).
enum KepoMode {
    KEPO_MODE_FLY_IN = 0,    // flies in when a player comes near, then talks at once
    KEPO_MODE_ON_CALL = 1,   // already heard: only flies in when a player asks for it on its spot
    KEPO_MODE_PERCHED = 2,   // stands there from the start, talks when asked
    KEPO_MODE_PERCHED_NEAR = 3 // stands there, talks when a player comes near
};

// KepoActor::mState, changed by Kepo_SetState.
enum KepoState {
    KEPO_STATE_INTRO_START = 0,
    KEPO_STATE_INTRO_MESSAGE = 1,
    KEPO_STATE_WAIT_NEAR = 2,  // for a player within mRange
    KEPO_STATE_WAIT_CALL = 3,  // for a button press on its spot
    KEPO_STATE_FLY_IN = 4,
    KEPO_STATE_LAND = 5,
    KEPO_STATE_IDLE = 6,
    KEPO_STATE_TALK = 7,
    KEPO_STATE_GREET = 8,      // starts the message by itself
    KEPO_STATE_GREET_TALK = 9,
    KEPO_STATE_LEAVE = 10,
    KEPO_STATE_TAKE_OFF = 11,
    KEPO_STATE_FLY_AWAY = 12
};

// KepoActor::mFlags, above the ItemBaseFlag bits.
enum KepoFlag {
    KEPO_FLAG_LEFT_HALF = 0x2000,    // its spot is in the left half of the area
    KEPO_FLAG_LEAVES = 0x4000,       // flies away after its message
    KEPO_FLAG_AFTER_TALK = 0x8000,   // calls fn_8043A608 once when the message ends
    KEPO_FLAG_INTRO = 0x10000        // the game's opening message (stage 0, area 0)
};

// Animations of sKepoAnimSequences, for AnmSeqCtrl_SetSeq.
enum { KEPO_ANIM_COUNT = 4 };

enum {
    KEPO_FIRST_MESSAGE = 299,
    KEPO_HEALTH = 1000
};

// Spawn parameter.
#define KEPO_PARAM_MESSAGE(param) ((param) & 0xffff)
#define KEPO_PARAM_PERCHED(param) (((param) >> 19) & 1)
#define KEPO_PARAM_RANGE(param) (((param) >> 20) & 0x1f)
#define KEPO_PARAM_SWITCH(param) (((param) >> 25) & 0x1f)
#define KEPO_PARAM_AFTER_TALK(param) (((param) >> 30) & 1)
#define KEPO_PARAM_INTRO(param) ((param) >> 31)

struct KepoActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mRoom;            // 0-7: TV, 8-15: GBA
    /* 0x008 */ u8 pad_008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 pad_018[0x60 - 0x18];
    /* 0x060 */ f32 mBoxes[12];       // three of minX, minY, maxX, maxY
    /* 0x090 */ u32 mSpawnParam;      // KEPO_PARAM_*
    /* 0x094 */ u8 pad_094[0x4];
    /* 0x098 */ s32 field_98;
    /* 0x09C */ u8 pad_09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 mFlagsB0;
    /* 0x0B4 */ u8 pad_0B4[0x108 - 0xB4];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 pad_10C[0x194 - 0x10C];
    /* 0x194 */ u8 field_194;
    /* 0x195 */ u8 pad_195[0x230 - 0x195];
    /* 0x230 */ u32 mFlags;           // ItemBaseFlag, KepoFlag
    /* 0x234 */ u8 pad_234[0x244 - 0x234];
    /* 0x244 */ s32 mMaxHealth;
    /* 0x248 */ s32 mState;           // KepoState
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 field_250;
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mTargetSpeed;
    /* 0x25C */ u8 pad_25C[0x270 - 0x25C];
    /* 0x270 */ u8 mAnim[0x38];       // AnmSeqCtrl
    /* 0x2A8 */ s32 mMessageId;
    /* 0x2AC */ f32 mRange;           // in 16-unit tiles
    /* 0x2B0 */ s32 mHeardSwitch;     // room switch set after the message, 0: none
    /* 0x2B4 */ s32 mMode;            // KepoMode
    /* 0x2B8 */ s32 mPlayer;          // the player it talks to, -1: none
    /* 0x2BC */ f32 mExitX;
    /* 0x2C0 */ f32 mExitY;
    /* 0x2C4 */ void* mEmitter;
    /* 0x2C8 */ u8 mSwing[0x10];      // SwingRecord, tu_8021A570.cpp
    /* 0x2D8 */ f32 mIntroFade;       // 0-255, rises once the intro message has begun
};

#endif
