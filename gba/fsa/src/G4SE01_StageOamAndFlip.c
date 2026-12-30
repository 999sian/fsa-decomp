extern struct OamBufferState gClientState;
extern struct OamMatrixEntry gOamBuffer[], gOamBufferA[], gOamBufferB[];

/* Copy the frame into the inactive OAM buffer and select it for VBlank. */
void G4SE01_StageOamAndFlip(void)
{
    if (gClientState.useBufferB)
        G4SE01_CpuFastSet(gOamBuffer, gOamBufferA, OAM_WORD_COUNT);
    else
        G4SE01_CpuFastSet(gOamBuffer, gOamBufferB, OAM_WORD_COUNT);
    gClientState.useBufferB ^= 1;
}
