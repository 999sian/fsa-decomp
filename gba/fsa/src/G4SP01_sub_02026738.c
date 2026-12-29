/* identical to G4SE01_sub_020274D8 (matched), with its names changed by decompdecomp */
void G4SP01_sub_020266E4(u16 *, u8, u16);
extern u8 D_030014F0[];
extern u16 D_02030D80[];
void G4SP01_sub_02026738(void)
{
    u8 *p;
    int mode = D_030014F0[0x46] & 0x70;
    p = D_030014F0;
    if (mode == 0x40)
        *(u16 *)(p+42) = 96;
    else if (mode == 0x50)
        *(u16 *)(p+42) = 3;
    else
        *(u16 *)(p+42) = 8;
    *(u16 *)(p+40) = 0;
    G4SP01_sub_020266E4(D_02030D80, 0, *(u16 *)(p+42));
    ((struct Flag { u8 bit:1; } *)(p+0x49))->bit = 0;
    p[0x46] |= 0x80;
}
