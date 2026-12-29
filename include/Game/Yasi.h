#ifndef GAME_YASI_H
#define GAME_YASI_H

#include "JSystem/JGeometry/Vec.h"

typedef JGeometry::TVec3<f32> YasiVec;

// Object the players carry and throw, which breaks where it lands ('YASI').
struct YasiActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId; // 0-7: TV, 8-15: GBA screens
    /* 0x008 */ u32 mField08;
    /* 0x00C */ YasiVec mPos;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ YasiVec mVel;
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
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 mDrawAlpha;
};

enum YasiBreakConstant {
    YASI_FIRST_GBA_ROOM = 8,
    YASI_SMOKE_ACTOR_ID = 'KMRI',
};

// Map cells it doesn't shatter on (getMapCellType).
enum YasiCellType {
    YASI_CELL_DEEP_WATER = 0xd,
    YASI_CELL_PIT = 0xe, // filled with a liquid in some stages
    YASI_CELL_SHALLOW_WATER = 0x39,
};

// The A and B pit effects belong to the stages fn_802DE9A0 and fn_802DEB58 test for.
enum YasiBreakEffect {
    YASI_EFFECT_SHATTER_B = 0x7a,
    YASI_EFFECT_SHATTER_A = 0x8c,
    YASI_EFFECT_PIT_A_SPLASH = 0x2a9,
    YASI_EFFECT_PIT_A_RIPPLE = 0x2aa,
    YASI_EFFECT_WATER_SPLASH = 0x3d0,
    YASI_EFFECT_PIT_B_SPLASH = 0x45e,
    YASI_EFFECT_PIT_B_RIPPLE = 0x45f,
};

enum YasiBreakSound {
    YASI_SOUND_BREAK = 0x30003,
    YASI_SOUND_WATER_SPLASH = 0x30022,
    YASI_SOUND_PIT_B_SPLASH = 0x5003f,
    YASI_SOUND_PIT_A_SPLASH = 0x5005f,
};

#endif
