#ifndef GAME_DMGF_H
#define GAME_DMGF_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// What the cutscene actor 'DMGF' is doing. fn_801162E0 goes from one to the next at set times of the
// cutscene; DMGF_SetState does what each one starts with.
enum DMGFState {
    DMGF_STATE_0 = 0,
    DMGF_STATE_1 = 1,
    DMGF_STATE_2 = 2,
    DMGF_SINK = 3,       // moves down the screen while it pulls the players in
    DMGF_PULL = 4,       // pulls the players in
    DMGF_STATE_5 = 5,
    DMGF_FADE_IN = 6,    // becomes opaque while it floats
    DMGF_FLOAT = 7,
    DMGF_FADE_OUT = 8,
    DMGF_NEXT_STAGE = 9, // has asked for the next stage
    DMGF_TALK = 10,      // holds the cutscene until its message is read
    DMGF_STATE_11 = 11,
};

enum {
    DMGF_MAX_ALPHA = 0xfe,
    DMGF_ALPHA_STEP = 5,
    DMGF_FLOAT_ANGLE_STEP = 0x1f4, // 0x10000 is a full turn
    DMGF_CAMERA_FOCUS_KIND = 4,
    DMGF_SOUND_TALK = 0x4006b,
    DMGF_SOUND_EFFECT_RING = 0x40051,
};

struct DMGFActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 unk_0x18[0xC];
    /* 0x024 */ JGeometry::TVec3<f32> mStartPos;
    /* 0x030 */ u8 unk_0x30[0xC];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 unk_0x48[0x11D - 0x48];
    /* 0x11D */ u8 field_11D;                      // Actor::field_11D
    /* 0x11E */ u8 unk_0x11E[0x198 - 0x11E];
    /* 0x198 */ s32 mHandle;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;                        // DMGFState
    /* 0x234 */ u8 mAlpha;
    /* 0x235 */ u8 unk_0x235[0x3];
    /* 0x238 */ u8 mAnim[0x38];
    /* 0x270 */ u8 mPulledPlayerAnim[0x38];        // the frame players show while they're pulled in
    /* 0x2A8 */ u8 mEffectRing[0x58];              // EffectRing: seven emitters that circle mEffectRingPos
    /* 0x300 */ f32 mEffectRingTargetAlpha;        // EffectRing::targetAlpha
    /* 0x304 */ u8 mEffectRingStopping;            // EffectRing::stopping
    /* 0x305 */ u8 unk_0x305[0x3];
    /* 0x308 */ JGeometry::TVec3<f32> mEffectRingPos;
    /* 0x314 */ void* mEmitter1;                   // effect 0x228
    /* 0x318 */ void* mEmitter2;                   // effect 0x229
};

// The camera's fields for a cutscene actor that wants to be looked at (lbl_8053AB10 + 0x24).
struct DMGFCameraFocus {
    /* 0x000 */ u8 unk_0x0[0x7F4];
    /* 0x7F4 */ u8 mRequested;
    /* 0x7F5 */ u8 mLocked;                        // requests are ignored
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 mKind;
    /* 0x7FC */ f32 mX;
    /* 0x800 */ f32 mY;
    /* 0x804 */ f32 mZ;
};

#endif
