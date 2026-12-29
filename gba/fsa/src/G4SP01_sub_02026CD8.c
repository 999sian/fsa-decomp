extern void G4SP01__call_via_r0(void (*fn)(void));
extern u8 D_030014F0[];
extern void (*const D_0202F1C0[])(void);
void G4SP01_sub_02026CD8(u8 n) {
    if (n == D_030014F0[0x3c])
        G4SP01__call_via_r0(D_0202F1C0[n-1]);
}
