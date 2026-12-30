extern int gLzOutputPos, gLzInputPos, gLzOutputSize;
extern u8 gLzFlagMask, gLzFlags;
extern u8 *gLzOutput, *gLzInput, *gTransferWritePtr, *gTransferTarget;
extern u8 *gJoyBusSession[];
extern u32 gPlayerSprites[], gTransferByteCount;
extern u8 gTransferMode, gBgPaletteBuffer[], gAltBgPaletteBuffer[];
extern u8 gObjPaletteBuffer[], gAltObjPaletteBuffer[];
extern struct TransferDisplayState gClientState;

#define COPY_DECODED(dest) G4SJ01_CpuSet(gLzOutput + start, (dest) + start, ((gLzOutputPos - start) / 2) & CPU_SET_COUNT_MASK)

/* Append the packet payload and copy newly decoded halfwords, leaving maps for transfer completion. */
void G4SJ01_AppendJoyBusTransferChunk(void)
{
    int start;

    G4SJ01_CpuSet(gJoyBusSession[24] + 8, gTransferWritePtr,
                  ((gPlayerSprites[8] / 4) & CPU_SET_COUNT_MASK) | CPU_SET_WORDS);
    gTransferWritePtr += gPlayerSprites[8] / 4 * 4;
    gTransferByteCount += gPlayerSprites[8];
    if (!gTransferMode)
        return;

    if (gTransferMode == 1) {
        gTransferMode++;
        gLzOutputSize = JOY_UPLOAD_BUFFER[4] << 24 | JOY_UPLOAD_BUFFER[5] << 16 |
                        JOY_UPLOAD_BUFFER[6] << 8 | JOY_UPLOAD_BUFFER[7];
        gLzOutputPos = 0;
        gLzInput = JOY_UPLOAD_BUFFER;
        gLzOutput = JOY_DECODE_BUFFER;
        gLzInputPos = 16;
        gLzFlags = gLzInput[16];
        gLzFlagMask = 0;
    }

    start = gLzOutputPos;
    G4SJ01_decodeLzUntilInputLimit(gTransferByteCount);
    if (gLzOutputPos != start) {
        start &= ~1;
        if (gTransferTarget == (u8 *)TRANSFER_BG_PALETTE) {
            COPY_DECODED(gBgPaletteBuffer);
        } else if (gTransferTarget == (u8 *)TRANSFER_ALT_PALETTE) {
            if (gClientState.skipBgAndPalette)
                COPY_DECODED(gAltBgPaletteBuffer);
        } else if (gTransferTarget == (u8 *)TRANSFER_OBJ_PALETTE) {
            COPY_DECODED(gObjPaletteBuffer);
        } else if (gTransferTarget == (u8 *)TRANSFER_ALT_OBJ_PALETTE) {
            COPY_DECODED(gAltObjPaletteBuffer);
        } else if (gTransferTarget != (u8 *)TRANSFER_MAP_C000 &&
                   gTransferTarget != (u8 *)TRANSFER_MAP_E000) {
            COPY_DECODED(gTransferTarget);
        }
    }
}
#undef COPY_DECODED
