void G4SJ01_CpuFastSet(const void *, void *, u32);
extern vu8 gBootByteC5;
extern u16 gAltBgPaletteBuffer[];
extern struct TransferDisplayState gClientState;

/* Load BG0 tiles, map and palettes, then select the boot channel's message colors. */
void G4SJ01_initBg0Graphics(void)
{
    int i;
    vu8 *channel;
    u32 tileMask;
    vu32 *dma;
    u16 *palette;
    struct TransferDisplayState *display;
    vu16 *entry;

    G4SJ01_LZ77UnCompVram(G4SJ01_BG0_TILES_LZ, (void *)GLYPH_VRAM_BASE);
    G4SJ01_LZ77UnCompVram(G4SJ01_BG0_MAP_LZ, (void *)BG0_INITIAL_MAP);

    dma = BG_DMA3_REGS;
    palette = G4SJ01_BG0_PALETTE;
    dma[0] = (u32)palette;
    dma[1] = BG_PALETTE_RAM;
    dma[2] = DMA3_COPY_WORDS | BG_PALETTE_WORDS;
    dma[2];
    G4SJ01_CpuFastSet(palette, gAltBgPaletteBuffer, BG_PALETTE_WORDS);
    display = &gClientState;
    display->bgColor0 = display->altColor0 = palette[0];

    entry = (vu16 *)BG0_MESSAGE_PALETTE_START;
    channel = &gBootByteC5;
    tileMask = BG_TILE_WITH_FLIPS_MASK;
    for (i = BG0_INITIAL_PALETTE_ENTRIES - 1; i >= 0; entry++, i--)
        *entry = ((*channel + BG0_MESSAGE_BASE_PALETTE) << 12) | (*entry & tileMask);

    BG0_CONTROL_REG = BG0_PRIORITY_1_SCREEN_18;
    BG0_HOFS_REG = 0;
    BG0_VOFS_REG = 0;
}
