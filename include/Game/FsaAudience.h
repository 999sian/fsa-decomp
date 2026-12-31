#ifndef GAME_FSAAUDIENCE_H
#define GAME_FSAAUDIENCE_H

#include "JSystem/JAudio/System/JASSoundParams.h"
#include "JSystem/JGeometry/Vec.h"
#include "types.h"

#include "Game/FsaAudienceParams.h"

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

#endif
