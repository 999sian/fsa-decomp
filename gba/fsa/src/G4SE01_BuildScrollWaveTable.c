extern struct ScrollWaveState gClientState;
extern const s16 gSineTableQ8[];

/* Fill one horizontal scroll value per scanline for BG2 or BG3. */
void G4SE01_BuildScrollWaveTable(u16 *scrollX, u8 phase, u16 amplitude)
{
    int line;
    u16 baseX = (gClientState.displayFlags & SCROLL_WAVE_BG2)
        ? gClientState.bg2ScrollX : gClientState.bg3ScrollX;
    const s16 *sine = gSineTableQ8;

    for (line = 159; line >= 0; line--) {
        *scrollX = baseX + ((sine[phase] * amplitude) >> 8);
        phase += 2;
        scrollX++;
    }
}
