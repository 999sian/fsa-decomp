extern struct VBlankClientState gClientState;
extern vu8 D_03002560;

// Update the blend coefficients and hide BG2 during the darkening transition.
u16 G4SP01_UpdateBlendAndBg2Visibility(u16 displayControl)
{
    if (gClientState.displayFlags & DISPLAY_DARKEN_MASK) {
        if ((gClientState.displayFlags & DISPLAY_BG2_BLEND_MASK) || gClientState.brightness > 10)
            displayControl &= ~DISPLAY_BG2;
        gClientState.blendControl = BLEND_DARKEN_BG2_BG3_BACKDROP;
        if (gClientState.brightness < DISPLAY_FADE_STEPS)
            gClientState.brightness++;
    } else if (D_03002560) {
        if (gClientState.displayFlags & DISPLAY_BG2_BLEND_MASK)
            displayControl &= ~DISPLAY_BG2;
        gClientState.blendControl = BLEND_DARKEN_BG2_BG3_BACKDROP;
        gClientState.brightness = 4;
    } else if ((gClientState.displayFlags & DISPLAY_BG2_BLEND_MASK) == DISPLAY_BG2_ALPHA_8_15) {
        gClientState.blendControl = BLEND_BG2_OVER_BG3_OBJ_BACKDROP;
        gClientState.alphaA = 8;
        gClientState.alphaB = 15;
        gClientState.brightness = 0;
    } else if ((gClientState.displayFlags & DISPLAY_BG2_BLEND_MASK) == DISPLAY_BG2_ALPHA_0_14) {
        gClientState.blendControl = BLEND_BG2_OVER_BG3_OBJ_BACKDROP;
        gClientState.alphaA = 0;
        gClientState.alphaB = 14;
        gClientState.brightness = 0;
    } else if (gClientState.brightness) {
        gClientState.brightness--;
    } else {
        gClientState.blendControl = BLEND_ALPHA_NO_FIRST_TARGET;
        gClientState.alphaA = 9;
        gClientState.alphaB = 7;
    }
    return displayControl;
}
