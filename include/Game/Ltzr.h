#ifndef GAME_LTZR_H
#define GAME_LTZR_H

#include "Game/ItemBase.h"

/* ItemBase::m248 of the Zoras (ZORA, LTZR) */
enum ZnraState {
    ZNRA_STATE_HIDDEN = 0,
    ZNRA_STATE_SURFACING = 1, /* still under water, about to come up */
    ZNRA_STATE_RISING = 2,
    ZNRA_STATE_UP = 3,
    ZNRA_STATE_SHOOTING = 4, /* never reached by LTZR */
    ZNRA_STATE_DIVING = 5
};

enum {
    LTZR_PAD_SPRITE = 0x173,
    LTZR_ANIM_FRAME_OFFSET = 0x10 /* current frame of the Zora, in ItemBase::m270 */
};

/* A Zora under a floating pad. Players can stand on the pad, until the Zora comes up and lifts it. */
class Ltzr : public ItemBase {
public:
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();

    /* 0x2A8 */ void* mZoraEmitter;
    /* 0x2AC */ u8 mPlayerOnTop[4];
    /* 0x2B0 */ u8 mIsBobbing;
    /* 0x2B1 */ u8 mIsPadGrowing;   /* direction of the pad's pulse while the Zora surfaces */
    /* 0x2B2 */ u16 mBobAngle;
    /* 0x2B4 */ f32 mPadScale;
    /* 0x2B8 */ void* mPadEmitter;
};

#endif
