extern u16 gClientState[];
void G4SP01_sub_02026884(u8 mode)
{
    u16 *p;
    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        gClientState[2] = 252;
        gClientState[3] = 0;
        break;
    case 3:
        gClientState[2] = 252;
        gClientState[3] = 8;
        *(vu16 *)0x4000048 = 31;
        *(vu16 *)0x400004a = 63;
        *(vu16 *)0x4000040 = 240;
        *(vu16 *)0x4000044 = 160;
        gClientState[0] |= 0x2000;
        break;
    }
    p = gClientState;
    ((u8 *)p)[0x3d] = 0;
    ((u8 *)p)[0x3c] = mode;
    ((struct Flags {u8 low:4, field:2;} *)((u8 *)p+0x47))->field = 1;
}
