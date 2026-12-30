extern void G4SP01__call_via_r0(void (*fn)(void));
extern u8 gClientState[];
extern void (*const D_0202F1C0[])(void);
void G4SP01_RunCallbackIfCurrentState(u8 n) {
    if (n == gClientState[0x3c])
        G4SP01__call_via_r0(D_0202F1C0[n-1]);
}
