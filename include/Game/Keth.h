#ifndef GAME_KETH_H
#define GAME_KETH_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

// 'KETH': a Keese, a bat that flies at players who come near.
enum KethState {
    KETH_REST = 0,
    KETH_CHASE = 1,
    KETH_SWOOP = 2, // in side-view rooms: down towards a player below, then off to the side
    KETH_CIRCLE = 3,
};

enum KethKind {
    KETH_KIND_HIDDEN = 1, // not there until the map tile it's under changes
    KETH_KIND_SCATTERED = 2,
    KETH_KIND_HOVERING = 3,
    KETH_KIND_CIRCLING = 4,
};

enum {
    KETH_FIRST_IMAGE = 0x155, // in enemy_both2_sob.bin; the wings' frame is added to it
    KETH_BIG_GBA_IMAGE = 0x176,
    KETH_GBA_ROOM = 8, // rooms from here on are on the players' Game Boy Advances
};

struct Keth {
    /* 0x000 */ u8 pad000[0x4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ JGeometry::TVec3<f32> mPos;
    /* 0x018 */ u8 pad018[0x90 - 0x18];
    /* 0x090 */ u32 mSpawnParam; // bits 0-3: KethKind, bit 4: big, bit 8: hangs upside down
    /* 0x094 */ u8 pad094[0x150 - 0x94];
    /* 0x150 */ s32 field_150;
    /* 0x154 */ u8 pad154[0x198 - 0x154];
    /* 0x198 */ void* mGbaHandle;
    /* 0x19C */ u8 pad19C[0x230 - 0x19c];
    /* 0x230 */ s32 mState; // KethState
    /* 0x234 */ s32 mWingTimer;
    /* 0x238 */ s32 mWaitTimer;
    /* 0x23C */ s32 mSwoopTimer;
    /* 0x240 */ u8 pad240[0x258 - 0x240];
    /* 0x258 */ s32 mWingFrame; // 0 to 2
    /* 0x25C */ u16 mRoll;      // 0x8000: upside down
    /* 0x25E */ u8 mHangs;
    /* 0x260 */ s32 mBig;
    /* 0x264 */ s32 mKind; // KethKind
};

#endif
