extern void G4SJ01__call_via_r0(void (*fn)(void));
extern u8 gClientState[];
extern void (*const D_020300BC[])(void);
void G4SJ01_RunCallbackIfCurrentState(u8 n) {
    if (n == gClientState[0x3c])
        G4SJ01__call_via_r0(D_020300BC[n-1]);
}
