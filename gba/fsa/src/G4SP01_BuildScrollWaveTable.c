extern struct ScrollWaveState gClientState;
extern const s16 D_0202F310[];

/* Add a scaled wave to the BG2 or BG3 horizontal scroll offset for each scanline. */
void G4SP01_BuildScrollWaveTable(u16 *scrollX, u8 phase, u16 amplitude)
{
    int line;
    u16 baseX = (gClientState.displayFlags & SCROLL_WAVE_BG2)
        ? gClientState.bg2ScrollX : gClientState.bg3ScrollX;
    const s16 *wave = D_0202F310;

    for (line = SCROLL_WAVE_LINES - 1; line >= 0; line--) {
        *scrollX = baseX + ((wave[phase] * amplitude) >> 8);
        phase += 2;
        scrollX++;
    }
}
