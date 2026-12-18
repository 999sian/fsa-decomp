#ifndef GAME_BZBR_H
#define GAME_BZBR_H

#include "Game/Actor.h"

struct BzbrActor {
    enum { RECOVERING = 3, SPINNING_AWAY = 4 };
    enum { SPRITE_BASE_FRAME = 0x10, HANDHELD_ROOM_START = 8, SPRITE_RESOURCE_TYPE = 'SOB ' };

    /* 0x000 */ Actor mActor;
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 field_234[0x10];
    /* 0x244 */ s32 mAnimationFrame;
    /* 0x248 */ u8 field_248[8];
    /* 0x250 */ f32 mSpinScale;
    /* 0x254 */ f32 mSpinAngle;
    /* 0x258 */ f32 mScaleX;
    /* 0x25C */ f32 mScaleY;
};

#endif
