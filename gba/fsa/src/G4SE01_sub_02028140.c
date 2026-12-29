extern u32 D_030058A0[];
void G4SE01_sub_02028140(void) {
    int i;
    u32 *p = D_030058A0;
    for (i = 0; i < 38; i++)
        p[i*2] = (p[i*2] & 0xfffe00ff) | 0x18000;
}
