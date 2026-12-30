void G4SJ01_BuildScrollWaveTable(u16 *, u8, u16);
extern u8 gClientState[];
extern u16 D_02030D80[];

/* Start the wave in bank A at phase zero with the amplitude selected by the scroll mode. */
void G4SJ01_InitScrollWave(void)
{
    struct ScrollWaveState *wave;
    int mode = gClientState[0x46] & SCROLL_MODE_MASK;

    wave = (struct ScrollWaveState *)gClientState;
    if (mode == SCROLL_MODE_DECAY)
        wave->amplitude = 96;
    else if (mode == SCROLL_MODE_FIXED_STEP)
        wave->amplitude = 3;
    else
        wave->amplitude = 8;
    wave->phaseQ8 = 0;
    G4SJ01_BuildScrollWaveTable(D_02030D80, 0, wave->amplitude);
    wave->bank = 0;
    ((u8 *)wave)[0x46] |= SCROLL_WAVE_ACTIVE;
}
