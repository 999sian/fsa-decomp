#ifndef GAME_BOSSWART_H
#define GAME_BOSSWART_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// BossWart::mFlags. The meaning of the other bits isn't known yet.
enum BossWartFlag {
    BOSS_WART_AIRBORNE = 1, // set while the boss is still rising
    BOSS_WART_HOPPING = 4,
    BOSS_WART_HAS_ARMS = 8, // spawn parameter 1: also creates the two arm parts
    BOSS_WART_FLAG_10 = 0x10,
};

// BossWart::mState values known so far.
enum BossWartState {
    BOSS_WART_STATE_INTRO = 0, // waits for a player to come close, then rises into place
    BOSS_WART_STATE_FIGHT = 1, // the state the intro hands over to
    BOSS_WART_STATE_HOP = 7,
};

// BossWart_Hop's kind of hop.
enum BossWartHop {
    BOSS_WART_SMALL_HOP = 0,
    BOSS_WART_BIG_HOP = 1, // higher, and restarts the hop count
};

// BWRT: the boss that floats inside a cloud of 24 small WRTC parts.
enum {
    BOSS_WART_PART_COUNT = 24,
    BOSS_WART_ARM_COUNT = 2,
    BOSS_WART_INTRO_SOUND = 0x40026,
    WART_PART_INDEX_STEP = 1 << 16,
    WART_PART_KIND_SHIFT = 24,
};

struct BossWart {
    /* 0x000 */ u8 _pad000[4];
    /* 0x004 */ u32 mRoom;
    /* 0x008 */ u8 _pad008[4];
    /* 0x00C */ Vec mPosition;
    /* 0x018 */ u8 _pad018[0x3C - 0x18];
    /* 0x03C */ Vec mVelocity;
    /* 0x048 */ u8 _pad048[0x60 - 0x48];
    /* 0x060 */ f32 mHitBox[4]; // left, top, right, bottom
    /* 0x070 */ u8 _pad070[0x10];
    /* 0x080 */ f32 mBox80[4];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad094[4];
    /* 0x098 */ s32 field_098;
    /* 0x09C */ u8 _pad09C[0xBC - 0x9C];
    /* 0x0BC */ s32 field_0BC;
    /* 0x0C0 */ u8 _pad0C0[0x108 - 0xC0];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 _pad10C[0x196 - 0x10C];
    /* 0x196 */ u8 field_196;
    /* 0x197 */ u8 _pad197;
    /* 0x198 */ void* mRoomHandle;
    /* 0x19C */ u8 _pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState; // BossWartState
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u32 mFlags; // BossWartFlag
    /* 0x23C */ Vec mPosition23C;
    /* 0x248 */ Vec mPosition248;
    /* 0x254 */ u8 mStep; // sub-step of the current mState
    /* 0x255 */ u8 field_255;
    /* 0x256 */ u8 field_256;
    /* 0x257 */ u8 mHopCount; // small hops since the last big one
    /* 0x258 */ s32 field_258;
    /* 0x25C */ f32 mBaseY;     // height the boss bobs around
    /* 0x260 */ u16 mBobAngle;  // advances each frame; sin of it bobs the boss up and down
    /* 0x262 */ u16 mHeading;
    /* 0x264 */ s32 field_264;
    /* 0x268 */ s32 mFlashTimer;
    /* 0x26C */ f32 mScale;
    /* 0x270 */ f32 mEyeOpacity;
    /* 0x274 */ f32 mEyeTint;
    /* 0x278 */ u8 mEyeFrame;
    /* 0x279 */ u8 _pad279[3];
    /* 0x27C */ s32 field_27C; // 3 while the intro waits, 0 once it is under way
    /* 0x280 */ s32 mPreviousAnimation;
    /* 0x284 */ s16 mArmTimers[2]; // an arm swings around the boss while its timer runs
    /* 0x288 */ s32 mArmHandles[2]; // ActorPool handles of the two arm parts
    /* 0x290 */ u8 _pad290[0x2AC - 0x290];
    /* 0x2AC */ u8 mPartCount; // small parts still attached
    /* 0x2AD */ u8 field_2AD;
    /* 0x2AE */ u8 _pad2AE[4];
    /* 0x2B2 */ u16 mArmAngles[2]; // direction each arm is held out in while it swings
};

// WRTC: a part of the boss (small part or arm), as far as the boss uses it.
struct BossWartPart {
    /* 0x00 */ u8 _pad00[4];
    /* 0x04 */ u32 mRoom;
    /* 0x08 */ u8 _pad08[4];
    /* 0x0C */ Vec mPosition;
    /* 0x18 */ u8 _pad18[0x3C - 0x18];
    /* 0x3C */ Vec mVelocity;
    /* 0x48 */ u8 _pad048[0x60 - 0x48];
    /* 0x60 */ f32 mBox60[4]; // the actor's three hit boxes
    /* 0x70 */ f32 mBox70[4];
    /* 0x80 */ f32 mBox80[4];
    /* 0x90 */ u32 mSpawnParam; // bits 0-15 owner handle, 16-23 mIndex, 24-31 mKind
    /* 0x94 */ u16 mPlayerTag; // mPlayer + 1, or 0 when the part belongs to nobody
    /* 0x96 */ u8 _pad096[0xB0 - 0x96];
    /* 0xB0 */ u32 field_B0;
    /* 0xB4 */ u8 _pad0B4[0x108 - 0xB4];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 _pad10C[0x230 - 0x10C];
    /* 0x230 */ s32 mFrame;
    /* 0x234 */ s32 mPhase;
    /* 0x238 */ s32 mWaitTimer;
    /* 0x23C */ s32 mPlayer; // player whose colour the part shows, -1 for none
    /* 0x240 */ BossWart* mOwner;
    /* 0x244 */ u16 mBounceAngle;
    /* 0x246 */ u8 mWaitStage;
    /* 0x247 */ u8 mIndex; // slot in the formation
    /* 0x248 */ u8 mKind; // BossWartPartKind
    /* 0x249 */ u8 mDrawDepthOverride;
    /* 0x24A */ u8 _pad24A[2];
    /* 0x24C */ u16 mStartDelay; // frames to wait after the boss starts
    /* 0x24E */ u16 mBounceFrames;
    /* 0x250 */ u8 _pad250[0x278 - 0x250];
    /* 0x278 */ u8 mSpriteFrame;
    /* 0x279 */ u8 mAnimStep;
    /* 0x27A */ u8 mFrameTimer;
    /* 0x27B */ u8 _pad27B;
    /* 0x27C */ s32 mAnimation;
    /* 0x280 */ s32 mPreviousAnimation;
};

enum {
    WART_PART_ANIM_END = 0xFF,
    WART_PART_ANIM_FORWARD = 0,
    WART_PART_ANIM_REVERSE = 1,
    WART_PART_ANIM_TO_FRAME_6 = 2,
    WART_PART_ANIM_TO_FRAME_3 = 8,
};

enum BossWartPartKind {
    WART_PART_SMALL = 1,
    WART_PART_ARM = 2,
};

enum {
    WART_PART_FORMATION_SIZE = 48, // entries in gWartPartFormationOffsets
};

enum BossWartPartPhase {
    WART_PART_FORMATION = 1,
};

enum {
    WART_PART_BOUNCE_DELAY = 80,
    WART_PART_BOUNCE_SOUND = 0x50083,
};

#endif
