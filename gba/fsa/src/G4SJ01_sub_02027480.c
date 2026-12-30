extern u8 gClientState[];
extern const s16 D_0203024C[];
void G4SJ01_sub_02027480(u16 *out, u8 phase, u16 scale)
{
    int i;
    u16 base = (gClientState[0x47] & 0x40) ? *(u16 *)&gClientState[12] : *(u16 *)&gClientState[16];
    const s16 *table = D_0203024C;
    for (i = 159; i >= 0; i--) {
        *out = base + ((table[phase] * scale) >> 8);
        phase += 2;
        out++;
    }
}
