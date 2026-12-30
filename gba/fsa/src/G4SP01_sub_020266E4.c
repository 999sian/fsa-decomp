extern u8 gClientState[];
extern const s16 D_0202F310[];
void G4SP01_sub_020266E4(u16 *out, u8 phase, u16 scale)
{
    int i;
    u16 base = (gClientState[0x47] & 0x40) ? *(u16 *)&gClientState[12] : *(u16 *)&gClientState[16];
    const s16 *table = D_0202F310;
    for (i = 159; i >= 0; i--) {
        *out = base + ((table[phase] * scale) >> 8);
        phase += 2;
        out++;
    }
}
