extern struct TransferDisplayState gClientState;
extern u32 gTransferTarget, gTransferByteCount;
extern vu32 D_03003898, D_03001424;
extern u8 gTransferMode, gJoyBusReplyStatus;
extern u8 D_02030C80[];
extern u16 gBgPaletteBuffer, gAltBgPaletteBuffer;

/* Apply the completed upload to its display target before acknowledging it over JoyBus. */
void G4SP01_FinishJoyBusTransfer(void)
{
    if (gTransferTarget == TRANSFER_SHOW_BG) {
        gClientState.skipBgAndPalette = 0;
    } else if (gTransferTarget == TRANSFER_RESET_DISPLAY) {
        G4SP01_ResetDisplayAndOam();
    } else if (!gTransferMode) {
        G4SP01_CpuSet(0x02000200, gTransferTarget, (gTransferByteCount / 2) & 0x1fffff);
        if (gTransferTarget == TRANSFER_BG_PALETTE) {
            gClientState.bgColor0 = gBgPaletteBuffer;
            gClientState.flag48_5 = 1;
        } else if (gTransferTarget == TRANSFER_ALT_PALETTE) {
            gClientState.altColor0 = gAltBgPaletteBuffer;
        } else if (gTransferTarget == TRANSFER_OBJ_PALETTE) {
            G4SP01_copy44B0To1220();
        }
    } else {
        switch (gTransferTarget) {
        case TRANSFER_MAP_C000:
            if (gClientState.mode)
                gClientState.copyMaps = 0;
            G4SP01_ExpandMetatilesTo31000();
            break;
        case TRANSFER_MAP_E000:
            if (gClientState.mode)
                gClientState.copyMaps = 0;
            G4SP01_ExpandMetatilesTo3E000();
            D_03003898 = (D_03001424 = 0);
            break;
        case TRANSFER_BG_PALETTE:
            G4SP01_copy4D10To1540();
            gClientState.bgColor0 = gBgPaletteBuffer;
            gClientState.flag48_5 = 1;
            break;
        case TRANSFER_ALT_PALETTE:
            gClientState.altColor0 = gAltBgPaletteBuffer;
            break;
        case TRANSFER_OBJ_PALETTE:
            G4SP01_copy44B0To1220();
            break;
        default:
            if (gTransferTarget == TRANSFER_BG_TILES) {
                G4SP01_FillVramTilePairs();
                G4SP01_CpuFastSet(0x06000200, D_02030C80, 64);
                gClientState.frame = 0;
                gClientState.frameTimer = 0;
                gClientState.active = 1;
            }
        }
    }
    gJoyBusReplyStatus = JOY_TRANSFER_DONE;
}
