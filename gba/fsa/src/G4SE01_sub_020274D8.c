extern u8 gClientState[];
extern u16 G4SE01_gScrollWaveTableA[];
void G4SE01_sub_020274D8(void)
{
    u8 *p;
    int mode = gClientState[0x46] & 0x70;
    p = gClientState;
    if (mode == 0x40)
        *(u16 *)(p+42) = 96;
    else if (mode == 0x50)
        *(u16 *)(p+42) = 3;
    else
        *(u16 *)(p+42) = 8;
    *(u16 *)(p+40) = 0;
    G4SE01_BuildScrollWaveTable(G4SE01_gScrollWaveTableA, 0, *(u16 *)(p+42));
    ((struct Flag { u8 bit:1; } *)(p+0x49))->bit = 0;
    p[0x46] |= 0x80;
}
