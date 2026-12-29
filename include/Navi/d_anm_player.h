#ifndef NAVI_D_ANM_PLAYER_H
#define NAVI_D_ANM_PLAYER_H

#include "types.h"

// J2DAnmBase, as far as the screens use it.
struct NaviAnmBase {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 attribute;
    /* 0x06 */ s16 frameMax;
    /* 0x08 */ f32 frame;

    s16 getFrameMax() const { return frameMax; }
    void setFrame(f32 newFrame) { frame = newFrame; }
};

// A looping animation of a screen and the frame it is at.
struct NaviAnmPlayer {
    /* 0x00 */ NaviAnmBase* anm;
    /* 0x04 */ s32 frame;

    // Goes on to the next frame, back to the start after the last one.
    void advance() {
        frame++;
        if (frame >= anm->getFrameMax()) {
            frame -= anm->getFrameMax();
        }
    }
    // Gives the frame to the animation.
    void apply() { anm->setFrame(frame); }
    void play() {
        advance();
        apply();
    }
};

#endif
