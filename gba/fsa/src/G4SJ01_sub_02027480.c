extern u8 D_030014F0[];
extern const s16 D_0203024C[];
void G4SJ01_sub_02027480(u16 *out, u8 phase, u16 scale)
{
    int i;
    u16 base = (D_030014F0[0x47] & 0x40) ? *(u16 *)&D_030014F0[12] : *(u16 *)&D_030014F0[16];
    const s16 *table = D_0203024C;
    for (i = 159; i >= 0; i--) {
        *out = base + ((table[phase] * scale) >> 8);
        phase += 2;
        out++;
    }
}
