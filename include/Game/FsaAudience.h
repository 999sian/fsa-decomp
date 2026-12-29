#ifndef GAME_FSAAUDIENCE_H
#define GAME_FSAAUDIENCE_H

#include "JSystem/JAudio/System/JASSoundParams.h"
#include "JSystem/JGeometry/Vec.h"
#include "types.h"

enum {
    FSA_AUDIBLE_FX_MIX_BIT = 1, // mFlags0 bit 1: distance-based FX mix
    FSA_AUDIBLE_VOLUME_BIT = 2, // mFlags0 bit 2: distance-based volume attenuation
    FSA_AUDIBLE_PAN_LOCKED = 1, // bits.flags bit 0: keep pan centered until pan-active is set
    FSA_AUDIBLE_PAN_ACTIVE = 2, // bits.flags bit 1: pan calculation has run / is unlocked
    FSA_AUDIBLE_MAX_CHANNELS = 4
};

// Per-listener spatialization data of an FSA audible sound source.
struct FsaAudibleChannel {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JGeometry::TVec3<f32> mRelPos;
    /* 0x20 */ f32 mDistance;
};

// FSA audible sound source passed to FsaAudience_MixChannelOut.
struct FsaAudible {
    virtual ~FsaAudible();
    virtual JASSoundParams* getOuterParams(s32 idx);

    /* 0x04 */ JGeometry::TVec3<f32> mPos;
    /* 0x10 */ u8 mFlags0;
    union {
        /* 0x11 */ u8 mFlags1;
        struct {
            u8 pan : 1;
            u8 dolby : 1;
            u8 flags : 6;
        } bits;
    };
    /* 0x12 */ u8 unk_0x12[0x18 - 0x12];
    /* 0x18 */ FsaAudibleChannel* mChannels[FSA_AUDIBLE_MAX_CHANNELS];
};

// Spatial audio settings and listener count of FsaAudience (tu_80457DFC.cpp / text_8003C8D8.c).
struct FsaAudienceParams {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 mMaxDistance;
    /* 0x08 */ f32 mMinDistance;
    /* 0x0C */ f32 mMinVolume;
    /* 0x10 */ f32 mDolbyNearZ;
    /* 0x14 */ f32 mDolbyFarZ;
    /* 0x18 */ f32 mMaxDolby;
    /* 0x1C */ f32 mCenterDolby;
    /* 0x20 */ f32 mMinDolby;
    /* 0x24 */ f32 mMinFxMix;
    /* 0x28 */ f32 mMaxFxMix;
    /* 0x2C */ f32 mPanScale;
    /* 0x30 */ f32 mSpeedOfSound;
    /* 0x34 */ f32 mMaxDopplerRatio;
    /* 0x38 */ u32 mMaxPriority;
    /* 0x3C */ f32 mDolbyNearSlope;
    /* 0x40 */ f32 mDolbyFarSlope;
    /* 0x44 */ f32 mVolumeSlope;
    /* 0x48 */ f32 mPrioritySlope;
    /* 0x4C */ f32 mFxMixSlope;
    /* 0x50 */ s32 mNumPlayers;

    static inline f32 clampUnit(f32 cur, f32 min, f32 max) {
        if (cur < min) {
            return min;
        }
        if (cur > max) {
            return max;
        }
        return cur;
    }

    inline f32 calcVolume(f32 dist) const {
        if (dist > mMaxDistance) {
            return mMinVolume;
        }
        if (dist < mMinDistance) {
            return 1.0f;
        }
        return clampUnit(1.0f + mVolumeSlope * (dist - mMinDistance), 0.0f, 1.0f);
    }
};

#endif
