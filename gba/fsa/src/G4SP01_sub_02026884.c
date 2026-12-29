/* identical to G4SE01_sub_02027624 (matched), with its names changed by decompdecomp */
extern u16 D_030014F0[];
void G4SP01_sub_02026884(u8 mode)
{
    u16 *p;
    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        D_030014F0[2] = 252;
        D_030014F0[3] = 0;
        break;
    case 3:
        D_030014F0[2] = 252;
        D_030014F0[3] = 8;
        *(vu16 *)0x4000048 = 31;
        *(vu16 *)0x400004a = 63;
        *(vu16 *)0x4000040 = 240;
        *(vu16 *)0x4000044 = 160;
        D_030014F0[0] |= 0x2000;
        break;
    }
    p = D_030014F0;
    ((u8 *)p)[0x3d] = 0;
    ((u8 *)p)[0x3c] = mode;
    ((struct Flags {u8 low:4, field:2;} *)((u8 *)p+0x47))->field = 1;
}
