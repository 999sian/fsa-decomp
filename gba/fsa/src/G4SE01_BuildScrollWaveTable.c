extern u8 gClientState[];
extern const s16 gSineTableQ8[];
void G4SE01_BuildScrollWaveTable(u16 *out, u8 phase, u16 scale)
{
    int i;
    u16 base = (gClientState[0x47] & 0x40) ? *(u16 *)&gClientState[12] : *(u16 *)&gClientState[16];
    const s16 *table = gSineTableQ8;
    for (i = 159; i >= 0; i--) {
        *out = base + ((table[phase] * scale) >> 8);
        phase += 2;
        out++;
    }
}
