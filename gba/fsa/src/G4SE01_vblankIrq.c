struct SpriteTransfer {
    u8 *src, *dst;
};

struct VBlankState {
    u16 displayControl, mosaic, blendControl, brightness;
    u16 unused08[10], bg1ScrollX, unused1E[7];
    u8 alphaA, alphaB, unused2E[2], transferCountA, transferCountB, paletteMode;
    u8 unused33[7], phase, frameTimer, stateId, unused3D[9], effects, displayFlags;
    union {
        u8 raw;
        struct {
            u8 ready:1, rest:3, palettePending:1, more:3;
        } __attribute__((packed)) bits;
    } __attribute__((packed)) flags;
    struct {
        u8 bank:1, active:1, frame:2;
    } __attribute__((packed)) anim;
};

extern struct SpriteTransfer gSpriteTransfersA[], gSpriteTransfersB[];
extern struct VBlankState gClientState;

#define REG16(addr) (*(vu16 *)(addr))
#define REG32(addr) (*(vu32 *)(addr))
#define COPY_WORDS(src, dst, count) G4SE01_CpuFastSet((void *)(src), (void *)(dst), (count))

/* Commit the pending frame during VBlank and arm both backgrounds for per-line scrolling. */
void G4SE01_vblankIrq(void)
{
    int i;
    struct SpriteTransfer *entry;

    G4SE01_VBlankNoOp();
    REG32(0x040000B8) = 0;
    REG32(0x040000DC) = 0;
    G4SE01_TickJoyBusTimeout();

    if (gClientState.flags.raw & FRAME_READY) {
        if (!(gClientState.displayFlags & DISPLAY_USE_BUFFER_B)) {
            COPY_WORDS(0x03001F60, 0x07000000, 0x100);
            for (i = 0; i < gClientState.transferCountA; i++) {
                entry = &gSpriteTransfersA[2 * i];
                G4SE01_CpuFastSet(entry->src, entry->dst, 16);
                G4SE01_CpuFastSet(entry->src + 1024, entry->dst + 1024, 16);
            }
        }
        else {
            COPY_WORDS(0x030038A0, 0x07000000, 0x100);
            for (i = 0; i < gClientState.transferCountB; i++) {
                entry = &gSpriteTransfersB[2 * i];
                G4SE01_CpuFastSet(entry->src, entry->dst, 16);
                G4SE01_CpuFastSet(entry->src + 1024, entry->dst + 1024, 16);
            }
        }

        if (!(gClientState.displayFlags & DISPLAY_SKIP_BG_AND_PALETTE)) {
            if ((gClientState.displayFlags & DISPLAY_MODE_MASK) != 0x10) {
                if (gClientState.flags.raw & FRAME_COPY_MAPS) {
                    COPY_WORDS(0x02031000, 0x0600C000, 0x800);
                    COPY_WORDS(0x0203E000, 0x0600E000, 0x800);
                }
                G4SE01_ApplyBg2Bg3Scroll();
            }
            if (gClientState.flags.raw & FRAME_COPY_PALETTE) {
                if ((gClientState.displayFlags & DISPLAY_MODE_MASK) && gClientState.stateId == 4) {
                    COPY_WORDS(0x03004700, 0x05000000, 0x80);
                    COPY_WORDS(0x03002360, 0x05000200, 0x80);
                } else if (gClientState.paletteMode == 1 || (gClientState.flags.raw & 0xA0) != 0x20) {
                    COPY_WORDS(0x03001540, 0x05000000, 0x80);
                    COPY_WORDS(0x03001220, 0x05000200, 0x80);
                } else {
                    COPY_WORDS(0x03004D10, 0x05000000, 0x80);
                    COPY_WORDS(0x030044B0, 0x05000200, 0x80);
                }
                gClientState.flags.bits.palettePending = 0;
            }
        }
        gClientState.flags.bits.ready = 0;
    }

    if (gClientState.displayFlags & DISPLAY_MODE_MASK) {
        G4SE01_RunCallbackIfCurrentState(2);
        G4SE01_RunCallbackIfCurrentState(3);
    }
    COPY_WORDS(0x03003CA0, 0x06009000, 0x200);
    REG16(0x04000014) = gClientState.bg1ScrollX;
    REG16(0x04000000) = gClientState.displayControl;
    REG16(0x0400004C) = gClientState.mosaic;
    REG16(0x04000050) = gClientState.blendControl;
    REG16(0x04000052) = gClientState.alphaB << 8 | gClientState.alphaA;
    REG16(0x04000054) = gClientState.brightness;

    if (gClientState.effects & EFFECT_HBLANK_SCROLL) {
        {
            vu32 *dma = (vu32 *)0x040000B0;
            dma[0] = 0x02030D82 + 320 * gClientState.anim.bank;
            dma[1] = 0x0400001C;
            dma[2] = DMA_REPEAT_HBLANK_HALFWORD_DST_RELOAD;
            dma[2];
        }
        {
            vu32 *dma = (vu32 *)0x040000D4;
            dma[0] = 0x02030D82 + 320 * gClientState.anim.bank;
            dma[1] = 0x04000018;
            dma[2] = DMA_REPEAT_HBLANK_HALFWORD_DST_RELOAD;
            dma[2];
        }
    }

    gClientState.phase += 32;
    if (gClientState.anim.active && ++gClientState.frameTimer > 9) {
        gClientState.frameTimer = 0;
        gClientState.anim.frame++;
        G4SE01_CpuFastSet((u8 *)0x02030C80 + 64 * gClientState.anim.frame, (void *)0x06000200, 16);
    }
    REG16(0x04000202) = 1;
    REG16(0x04000202) = 2;
    G4SE01_UpdateSoundChannels();
    G4SE01_DispatchSoundCommand();
    G4SE01_UpdateSoundAfterCommand();
}
#undef COPY_WORDS
#undef REG32
#undef REG16
