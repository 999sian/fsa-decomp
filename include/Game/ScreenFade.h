#ifndef GAME_SCREEN_FADE_H
#define GAME_SCREEN_FADE_H

#include "types.h"
#include "JSystem/J2D/J2DPicture.h"

enum ScreenFadeMode {
    SCREEN_FADE_IN = 0,     /* from covered to clear */
    SCREEN_FADE_OUT = 1,    /* from clear to covered */
    SCREEN_FADE_OUT_IN = 2  /* out in the first half, back in during the second */
};

enum ScreenFadeStyle {
    SCREEN_FADE_BLACK = 0,
    SCREEN_FADE_WHITE = 1,
    SCREEN_FADE_PARTICLES = 2 /* four particle effects instead of the picture; their length is fixed */
};

enum {
    SCREEN_FADE_PARTICLES_IN = 0x3ec,  /* first of the four effects that uncover the screen */
    SCREEN_FADE_PARTICLES_OUT = 0x3f0, /* first of the four effects that cover it */
    SCREEN_FADE_PARTICLE_FRAMES = 0x23
};

// Full-screen fade, drawn with mPicture (ScreenFade_Draw) and stepped by ScreenFade_Update.
class ScreenFade {
public:
    ScreenFade()
        : mActive(0), mPaused(0), mHasHold(0), mDuration(0), m_0c(0), mHoldFrames(0), mAlpha(0.0f), mAlphaStep(0.0f),
          mMode(0), m_20(0), mStyle(0), m_28(0), mPicture(0) {}
    ~ScreenFade() {
        if (mPicture != 0) {
            delete mPicture;
        }
        mPicture = 0;
    }

    static ScreenFade* getInstance();

    void reset() {
        mActive = 0;
        mPaused = 0;
        mHasHold = 0;
        mFrame = 0;
        mDuration = 0;
        m_0c = 0;
        mAlpha = 0.0f;
        mAlphaStep = 0.0f;
        mMode = 0;
        m_20 = 0;
        mStyle = 0;
        m_28 = 0;
        mHoldFrames = 0;
    }

    /* 0x00 */ u8 mActive;
    /* 0x01 */ u8 mPaused;
    /* 0x02 */ u8 mHasHold;
    /* 0x04 */ s32 mFrame;
    /* 0x08 */ s32 mDuration;
    /* 0x0c */ s32 m_0c;
    /* 0x10 */ s32 mHoldFrames; /* how long the screen stays covered */
    /* 0x14 */ f32 mAlpha;
    /* 0x18 */ f32 mAlphaStep;
    /* 0x1c */ s32 mMode;       /* ScreenFadeMode */
    /* 0x20 */ s32 m_20;
    /* 0x24 */ s32 mStyle;      /* ScreenFadeStyle */
    /* 0x28 */ s32 m_28;
    /* 0x2c */ J2DPicture* mPicture;
};

#endif
