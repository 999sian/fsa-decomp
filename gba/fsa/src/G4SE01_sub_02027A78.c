extern void G4SE01__call_via_r0(void (*fn)(void));
extern u8 D_030014F0[];
extern void (*const D_0202FCF4[])(void);
void G4SE01_sub_02027A78(u8 n) {
    if (n == D_030014F0[0x3c])
        G4SE01__call_via_r0(D_0202FCF4[n-1]);
}
