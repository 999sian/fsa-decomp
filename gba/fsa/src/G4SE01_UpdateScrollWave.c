extern struct ScrollWaveState gClientState;
extern u16 G4SE01_gScrollWaveTableA[], G4SE01_gScrollWaveTableB[];

// Advance the wave phase and fill the next scanline scroll buffer.
void G4SE01_UpdateScrollWave(void)
{
    int amplitude;
    u16 *table;

    if ((gClientState.effects & SCROLL_MODE_MASK) == SCROLL_MODE_DECAY ||
        !(gClientState.effects & SCROLL_MODE_MASK))
        gClientState.amplitude--;

    amplitude = gClientState.amplitude;
    if (!amplitude) {
        gClientState.effects &= (u8)~SCROLL_WAVE_ACTIVE;
        return;
    }

    table = gClientState.bank ? G4SE01_gScrollWaveTableA : G4SE01_gScrollWaveTableB;
    if ((gClientState.effects & SCROLL_MODE_MASK) == SCROLL_MODE_REVERSE_Y)
        gClientState.phaseQ8 += 192 + 7 * (352 - ((gClientState.displayFlags & SCROLL_WAVE_BG2) ?
                                                gClientState.bg2ScrollY : gClientState.bg3ScrollY));
    else if ((gClientState.effects & SCROLL_MODE_MASK) == SCROLL_MODE_FORWARD_Y)
        gClientState.phaseQ8 += 192 + 7 * ((gClientState.displayFlags & SCROLL_WAVE_BG2) ?
                                         gClientState.bg2ScrollY : gClientState.bg3ScrollY);
    else if ((gClientState.effects & SCROLL_MODE_MASK) == SCROLL_MODE_FIXED_STEP)
        gClientState.phaseQ8 += 288;
    else
        gClientState.phaseQ8 += 256 + 16 * amplitude;

    G4SE01_BuildScrollWaveTable(table, gClientState.phaseQ8 >> 8, gClientState.amplitude);
    gClientState.bank ^= 1;
}
