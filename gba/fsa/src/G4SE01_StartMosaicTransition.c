extern struct MosaicState gClientState;

/* Start the mosaic transition, masking darkening inside WIN0 for state 3. */
void G4SE01_StartMosaicTransition(u8 stateId)
{
    struct MosaicState *state;

    switch (stateId) {
    case 0:
    case 1:
        break;
    case 2:
        gClientState.blendControl = 0xFC;
        gClientState.brightness = 0;
        break;
    case 3:
        gClientState.blendControl = 0xFC;
        gClientState.brightness = 8;
        *(vu16 *)0x04000048 = 0x1F;
        *(vu16 *)0x0400004A = 0x3F;
        *(vu16 *)0x04000040 = 240;
        *(vu16 *)0x04000044 = 160;
        gClientState.displayControl |= DISPLAY_WIN0;
        break;
    }
    state = &gClientState;
    state->frame = 0;
    state->stateId = stateId;
    state->mode = MOSAIC_GROW;
}
