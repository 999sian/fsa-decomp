void G4SJ01_InitOamBuffers(void);
extern struct DisplayResetState gClientState;
extern u8 D_030046B0;

/* Restore BG1 and sprite display defaults, then initialize both OAM buffers. */
void G4SJ01_ResetDisplayAndOam(void)
{
    struct DisplayResetState *state = &gClientState;

    state->displayControl = DISPLAY_BG1 | DISPLAY_OBJ;
    state->blendControl = 0;
    state->alphaA = 16;
    state->alphaB = 16;
    state->brightness = 0;
    *(u8 *)&state->displayFlags |= 0x80;
    D_030046B0 = 0;
    state->transferFlags &= ~0x20;
    state->mode = 0xFF;
    state->paletteMode = -1;
    state->transferFlags &= ~4;
    state->transferFlags |= 2;
    state->displayFlags &= ~3;
    state->icon = 15;
    state->meterValue = 0;
    state->unk36 = 0;
    state->meterCapacity = 0;
    state->counter = 0;
    state->animationFlags &= ~0x10;
    state->animationFlags &= ~0x20;
    state->transferFlags &= ~8;
    state->displayFlags &= ~0x30;
    state->effects &= ~0x70;
    state->animationFlags &= ~0x40;
    state->flags4A &= ~1;
    G4SJ01_InitOamBuffers();
}
