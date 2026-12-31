#ifndef GAME_SDSM_H
#define GAME_SDSM_H

#include "types.h"

class JPABaseEmitter;
class WaveController;

enum {
    SDSM_CLEAR_FRAMES = 100,
    SDSM_STORM_SOUND = 0x50079,
    SDSM_CLEAR_SOUND = 0x400B9
};

struct SdsmActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u8 _pad08[0x90 - 0x08];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x230 - 0x94];
    /* 0x230 */ WaveController* mWaveCtrl;
    /* 0x234 */ JPABaseEmitter* mEmitter;
    /* 0x238 */ u32 mField238;
    /* 0x23C */ u32 mVariantFlags;  // Unpacked from spawnParam & 0xF
    /* 0x240 */ s32 mEndCountdown;  // Counts down from 100 when cleared
    /* 0x244 */ f32 mEffectPos[3];  // Camera-locked world position
    /* 0x250 */ s32 mIsCleared;     // 1 once room flag (mgr+0xC9) triggers clear
    /* 0x254 */ u32 mSubVariant;    // Unpacked from (spawnParam >> 4) & 0xF
};
#endif
