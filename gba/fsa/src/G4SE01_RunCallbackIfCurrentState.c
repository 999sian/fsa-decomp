extern void G4SE01__call_via_r0(void (*fn)(void));
extern u8 gClientState[];
extern void (*const D_0202FCF4[])(void);
void G4SE01_RunCallbackIfCurrentState(u8 n) {
    if (n == gClientState[0x3c])
        G4SE01__call_via_r0(D_0202FCF4[n-1]);
}
