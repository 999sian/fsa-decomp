void G4SP01_BuildScrollWaveTable(u16 *out, u8 phase, u16 scale);
extern u8 gClientState[];
extern u16 D_02030D80[];

/* Start the scroll wave at phase zero in bank A with the mode's initial amplitude. */
void G4SP01_InitScrollWave(void)
{
    u8 *wave;
    int mode = gClientState[0x46] & SCROLL_MODE_MASK;

    wave = gClientState;
    if (mode == SCROLL_MODE_DECAY)
        *(u16 *)(wave + 0x2A) = 96;
    else if (mode == SCROLL_MODE_FIXED_STEP)
        *(u16 *)(wave + 0x2A) = 3;
    else
        *(u16 *)(wave + 0x2A) = 8;
    *(u16 *)(wave + 0x28) = 0;
    G4SP01_BuildScrollWaveTable(D_02030D80, 0, *(u16 *)(wave + 0x2A));
    ((struct ScrollWaveState *)wave)->bank = 0;
    wave[0x46] |= SCROLL_WAVE_ACTIVE;
}
