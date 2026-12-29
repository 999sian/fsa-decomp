#ifndef GAME_BORD_H
#define GAME_BORD_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// Carryable/throwable wooden sign/board actor ('BORD').
struct BordActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3<f32> mVel;
    /* 0x048 */ u8 _pad48[0x60 - 0x48];
    /* 0x060 */ f32 mBounds60[4];
    /* 0x070 */ u8 _pad70[0x80 - 0x70];
    /* 0x080 */ f32 mBounds80[4];
    /* 0x090 */ u8 _pad90[0xC4 - 0x90];
    /* 0x0C4 */ u8 mIsCarried;
    /* 0x0C5 */ u8 _padC5[3];
    /* 0x0C8 */ s32 mCarrierPlayer;
    /* 0x0CC */ u8 _padCC[0x114 - 0xCC];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u32 mField118;
    /* 0x11C */ u8 mActiveFlag;
    /* 0x11D */ u8 _pad11D[0x230 - 0x11D];
    /* 0x230 */ s32 mBlockCooldownState;
    /* 0x234 */ u8 mDrawAlpha;
};

enum BordBreakConstant {
    BORD_FIRST_GBA_ROOM = 8,
    BORD_SMOKE_ACTOR_ID = 0x4b4d5249, // 'KMRI'
};

enum BordCellType {
    BORD_CELL_DEEP_WATER = 0xd,
    BORD_CELL_PIT = 0xe,
    BORD_CELL_SHALLOW_WATER = 0x39,
};

enum BordBreakEffect {
    BORD_EFFECT_SHATTER_A = 0x91,
    BORD_EFFECT_SHATTER_B = 0x92,
    BORD_EFFECT_LAVA_SPLASH = 0x2a9,
    BORD_EFFECT_LAVA_RIPPLE = 0x2aa,
    BORD_EFFECT_WATER_SPLASH = 0x3d0,
    BORD_EFFECT_PIT_SPLASH = 0x45e,
    BORD_EFFECT_PIT_RIPPLE = 0x45f,
};

enum BordBreakSound {
    BORD_SOUND_BREAK = 0x30018,
    BORD_SOUND_WATER_SPLASH = 0x30022,
    BORD_SOUND_PIT_SPLASH = 0x5003f,
    BORD_SOUND_LAVA_SPLASH = 0x5005f,
};

#endif
