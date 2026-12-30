extern struct OamMatrixEntry gOamBuffer[OAM_ENTRY_COUNT];
extern const struct OamMatrixEntry G4SE01_gOffscreenOamEntry;
extern s16 gSineTableQ8[];
extern union ClientInitState gClientState;
extern int G4SE01_SignedDiv(int, int) __attribute__((const));

#define AFFINE(slot, component) gOamBuffer[(slot) * 4 + (component)].coefficient

/* Hide all sprites, build scaled and mirrored transforms, and reset the frame counters. */
void G4SE01_ResetOamAndInitAffineMatrices(void)
{
    struct OamMatrixEntry *entry = gOamBuffer;
    int sine, cosine;

    while (entry < gOamBuffer + OAM_ENTRY_COUNT) {
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
        *entry++ = G4SE01_gOffscreenOamEntry;
    }

    AFFINE(16, 0) = 128;
    AFFINE(16, 3) = 128;
    AFFINE(17, 0) = -128;
    AFFINE(17, 3) = 128;
    AFFINE(18, 0) = 128;
    AFFINE(18, 3) = -128;
    AFFINE(19, 0) = -128;
    AFFINE(19, 3) = -128;

    AFFINE(20, 0) = 256;
    AFFINE(20, 3) = 512;
    AFFINE(21, 0) = -256;
    AFFINE(21, 3) = 512;
    AFFINE(22, 0) = 256;
    AFFINE(22, 3) = -512;
    AFFINE(23, 0) = -256;
    AFFINE(23, 3) = -512;

    sine = gSineTableQ8[gClientState.display.phase];
    cosine = gSineTableQ8[gClientState.display.phase + SINE_QUARTER_TURN];

    AFFINE(24, 0) = G4SE01_SignedDiv(cosine * 4, 3);
    AFFINE(24, 1) = G4SE01_SignedDiv(sine * 4, 3);
    AFFINE(24, 2) = G4SE01_SignedDiv(-sine * 4, 3);
    AFFINE(24, 3) = G4SE01_SignedDiv(cosine * 4, 3);
    AFFINE(25, 0) = G4SE01_SignedDiv(-cosine * 4, 3);
    AFFINE(25, 1) = G4SE01_SignedDiv(-sine * 4, 3);
    AFFINE(25, 2) = G4SE01_SignedDiv(-sine * 4, 3);
    AFFINE(25, 3) = G4SE01_SignedDiv(cosine * 4, 3);
    AFFINE(26, 0) = G4SE01_SignedDiv(cosine * 4, 3);
    AFFINE(26, 1) = G4SE01_SignedDiv(sine * 4, 3);
    AFFINE(26, 2) = G4SE01_SignedDiv(sine * 4, 3);
    AFFINE(26, 3) = G4SE01_SignedDiv(-cosine * 4, 3);
    AFFINE(27, 0) = G4SE01_SignedDiv(-cosine * 4, 3);
    AFFINE(27, 1) = G4SE01_SignedDiv(-sine * 4, 3);
    AFFINE(27, 2) = G4SE01_SignedDiv(sine * 4, 3);
    AFFINE(27, 3) = G4SE01_SignedDiv(-cosine * 4, 3);

    AFFINE(28, 0) = G4SE01_SignedDiv(cosine * 2, 3);
    AFFINE(28, 1) = G4SE01_SignedDiv(sine * 2, 3);
    AFFINE(28, 2) = G4SE01_SignedDiv(-sine * 2, 3);
    AFFINE(28, 3) = G4SE01_SignedDiv(cosine * 2, 3);
    AFFINE(29, 0) = G4SE01_SignedDiv(-cosine * 2, 3);
    AFFINE(29, 1) = G4SE01_SignedDiv(-sine * 2, 3);
    AFFINE(29, 2) = G4SE01_SignedDiv(-sine * 2, 3);
    AFFINE(29, 3) = G4SE01_SignedDiv(cosine * 2, 3);
    AFFINE(30, 0) = G4SE01_SignedDiv(cosine * 2, 3);
    AFFINE(30, 1) = G4SE01_SignedDiv(sine * 2, 3);
    AFFINE(30, 2) = G4SE01_SignedDiv(sine * 2, 3);
    AFFINE(30, 3) = G4SE01_SignedDiv(-cosine * 2, 3);
    AFFINE(31, 0) = G4SE01_SignedDiv(-cosine * 2, 3);
    AFFINE(31, 1) = G4SE01_SignedDiv(-sine * 2, 3);
    AFFINE(31, 2) = G4SE01_SignedDiv(sine * 2, 3);
    AFFINE(31, 3) = G4SE01_SignedDiv(-cosine * 2, 3);

    gClientState.bytes[46] = 0;
    gClientState.bytes[47] = 0;
    if (gClientState.display.displayFlags & OAM_BUFFER_B)
        gClientState.display.transferCountA = 0;
    else
        gClientState.display.transferCountB = 0;
}
#undef AFFINE
