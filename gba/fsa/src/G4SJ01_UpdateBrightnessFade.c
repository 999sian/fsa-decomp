extern u8 gPlayerSprites[];
extern struct DisplayResetState gClientState;
extern u16 G4SJ01_UpdateBlendAndBg2Visibility(u16);

/* Step the brightness fade and restore blending when the countdown ends. */
void G4SJ01_UpdateBrightnessFade(void)
{
    struct DisplayResetState *state = &gClientState;

    if (state->displayFlags & DISPLAY_BG2_BLEND_MASK)
        state->displayControl &= ~DISPLAY_BG2;

    if ((state->displayFlags & DISPLAY_MODE_MASK) == DISPLAY_FADE_RAMP_UP) {
        if (state->brightness < DISPLAY_FADE_STEPS)
            state->brightness++;
        if (++state->count >= DISPLAY_FADE_STEPS)
            state->displayFlags |= DISPLAY_FADE_HOLD;
    } else if ((state->displayFlags & DISPLAY_MODE_MASK) == DISPLAY_FADE_RAMP_DOWN) {
        if (state->brightness)
            state->brightness--;
        if (!--state->count) {
            state->displayFlags &= ~DISPLAY_MODE_MASK;
            state->brightness = 0;
            state->displayControl = G4SJ01_UpdateBlendAndBg2Visibility(state->displayControl);
        }
    } else if (!gPlayerSprites[49] && gPlayerSprites[41] == 5) {
        state->count = DISPLAY_FADE_STEPS;
        state->displayFlags = (state->displayFlags & ~DISPLAY_MODE_MASK) | DISPLAY_FADE_RAMP_DOWN;
        state->transferFlags |= FRAME_COPY_MAPS;
        state->transferFlags |= FRAME_COPY_PALETTE;
    }
}
