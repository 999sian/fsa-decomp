#ifndef GAME_AREA_EFFECTS_H
#define GAME_AREA_EFFECTS_H

#include "types.h"

// The area's background models, full-screen overlays and particles (tu_8016A2B4.cpp), returned by fn_8016A3AC.
// An actor in tu_802B3674.cpp switches them on and fades them. Only the fields below are known well enough to name.
struct AreaEffects {
    /* 0x000 */ u8 unk_0x0[0xF4];
    /* 0x0F4 */ void* mScrollTexture; // JUTTexture, drawn over the screen by several of the effects
    /* 0x0F8 */ u8 unk_0xF8[0x110 - 0xF8];
    /* 0x110 */ void* mPrimaryOverlay;
    /* 0x114 */ void* mPrimaryDrift;
    /* 0x118 */ void* mAlternateOverlay;
    /* 0x11C */ void* mAlternateDrift;
    /* 0x120 */ void* mParallaxOverlay;
    /* 0x124 */ u8 unk_0x124[0x1C0 - 0x124];
    /* 0x1C0 */ s32 mFrameCount;      // goes up every frame; scrolls the overlays
    /* 0x1C4 */ u8 unk_0x1C4[0x1CC - 0x1C4];
    /* 0x1CC */ u8 mPrimaryOverlayEnabled;
    /* 0x1CD */ u8 mAlternateOverlayEnabled;
    /* 0x1CE */ u8 mParallaxOverlayEnabled;
    /* 0x1CF */ u8 unk_0x1CF[0x1EC - 0x1CF];
    /* 0x1EC */ u8 mOverlayAlpha;     // 0: the overlay isn't drawn
};

#endif
