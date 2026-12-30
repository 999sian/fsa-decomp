extern struct OamMatrixEntry gOamBuffer[OAM_ENTRY_COUNT];
extern const struct OamMatrixEntry D_020300EC;
extern s16 D_0203024C[];
extern union ClientInitState gClientState;
extern int __divsi3(int, int) __attribute__((const));

#define AFFINE(slot, component) gOamBuffer[(slot) * 4 + (component)].coefficient

/* Hide all sprites, build scaled and mirrored transforms, and reset the frame counters. */
void G4SJ01_ResetOamAndInitAffineMatrices(void)
{
    struct OamMatrixEntry *entry = gOamBuffer;
    int sine, cosine;

    while (entry < gOamBuffer + OAM_ENTRY_COUNT) {
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
        *entry++ = D_020300EC;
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

    sine = D_0203024C[gClientState.display.phase];
    cosine = D_0203024C[gClientState.display.phase + SINE_QUARTER_TURN];

    AFFINE(24, 0) = __divsi3(cosine * 4, 3);
    AFFINE(24, 1) = __divsi3(sine * 4, 3);
    AFFINE(24, 2) = __divsi3(-sine * 4, 3);
    AFFINE(24, 3) = __divsi3(cosine * 4, 3);
    AFFINE(25, 0) = __divsi3(-cosine * 4, 3);
    AFFINE(25, 1) = __divsi3(-sine * 4, 3);
    AFFINE(25, 2) = __divsi3(-sine * 4, 3);
    AFFINE(25, 3) = __divsi3(cosine * 4, 3);
    AFFINE(26, 0) = __divsi3(cosine * 4, 3);
    AFFINE(26, 1) = __divsi3(sine * 4, 3);
    AFFINE(26, 2) = __divsi3(sine * 4, 3);
    AFFINE(26, 3) = __divsi3(-cosine * 4, 3);
    AFFINE(27, 0) = __divsi3(-cosine * 4, 3);
    AFFINE(27, 1) = __divsi3(-sine * 4, 3);
    AFFINE(27, 2) = __divsi3(sine * 4, 3);
    AFFINE(27, 3) = __divsi3(-cosine * 4, 3);

    AFFINE(28, 0) = __divsi3(cosine * 2, 3);
    AFFINE(28, 1) = __divsi3(sine * 2, 3);
    AFFINE(28, 2) = __divsi3(-sine * 2, 3);
    AFFINE(28, 3) = __divsi3(cosine * 2, 3);
    AFFINE(29, 0) = __divsi3(-cosine * 2, 3);
    AFFINE(29, 1) = __divsi3(-sine * 2, 3);
    AFFINE(29, 2) = __divsi3(-sine * 2, 3);
    AFFINE(29, 3) = __divsi3(cosine * 2, 3);
    AFFINE(30, 0) = __divsi3(cosine * 2, 3);
    AFFINE(30, 1) = __divsi3(sine * 2, 3);
    AFFINE(30, 2) = __divsi3(sine * 2, 3);
    AFFINE(30, 3) = __divsi3(-cosine * 2, 3);
    AFFINE(31, 0) = __divsi3(-cosine * 2, 3);
    AFFINE(31, 1) = __divsi3(-sine * 2, 3);
    AFFINE(31, 2) = __divsi3(sine * 2, 3);
    AFFINE(31, 3) = __divsi3(-cosine * 2, 3);

    gClientState.bytes[46] = 0;
    gClientState.bytes[47] = 0;
    if (gClientState.display.displayFlags & OAM_BUFFER_B)
        gClientState.display.transferCountA = 0;
    else
        gClientState.display.transferCountB = 0;
}
#undef AFFINE
