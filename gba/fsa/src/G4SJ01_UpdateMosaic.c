extern u8 gClientState[], gPlayerSprites[];

/* Ramp the BG and OBJ mosaic sizes together in two-frame steps. */
void G4SJ01_UpdateMosaic(void)
{
    u32 size;
    struct MosaicState *state = (struct MosaicState *)gClientState;

    if (state->mode == MOSAIC_GROW) {
        state->frame++;
        if (state->frame > MOSAIC_FRAME_COUNT - 1)
            state->mode = MOSAIC_HOLD;
        else {
            size = state->frame >> 1;
            state->mosaic = size | ((size << 12) | (size << 8) | (size << 4));
        }
    } else if (state->mode == MOSAIC_SHRINK) {
        --state->frame;
        size = state->frame >> 1;
        state->mosaic = size | ((size << 12) | (size << 8) | (size << 4));
        if (!state->frame)
            state->mode = MOSAIC_IDLE;
    } else {
        if (!gPlayerSprites[49] && gPlayerSprites[41] == 5) {
            state->frame = MOSAIC_FRAME_COUNT;
            state->mode = MOSAIC_SHRINK;
            state->flag3 = 1;
            state->palettePending = 1;
        }
    }
}
