#ifndef GAME_LIGHT_RENDERER_H
#define GAME_LIGHT_RENDERER_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

class JUTTexture;

struct LightRenderer {
    void* mVtable;
    GXColor mOverlayColor;
    JUTTexture* mShadowTexture;
    u8 mAmbientAlpha;
    u8 mOverlayBlendMode;
    u8 mShadowAlpha;
    u8 unk_0xF;
};

enum { LIGHT_RING_SEGMENTS = 32 };

extern "C" void DrawAdditiveLight(LightRenderer* renderer, const f32* apex, f32 radius,
                                   const f32* center, GXColor color);

#endif
