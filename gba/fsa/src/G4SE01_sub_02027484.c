extern u8 D_030014F0[];
extern const s16 D_0202FE44[];
void G4SE01_sub_02027484(u16 *out, u8 phase, u16 scale)
{
    int i;
    u16 base = (D_030014F0[0x47] & 0x40) ? *(u16 *)&D_030014F0[12] : *(u16 *)&D_030014F0[16];
    const s16 *table = D_0202FE44;
    for (i = 159; i >= 0; i--) {
        *out = base + ((table[phase] * scale) >> 8);
        phase += 2;
        out++;
    }
}
