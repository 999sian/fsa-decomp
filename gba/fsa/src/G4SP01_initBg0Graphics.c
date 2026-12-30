void G4SP01_LZ77UnCompVram(const void *src, void *dst);
void G4SP01_CpuFastSet(const void *src, void *dst, u32 control);
extern vu16 REG_BG0CNT;
extern vu32 REG_DMA3SAD;
extern vu8 gBootByteC5;
extern u16 gAltBgPaletteBuffer[];
extern struct VBlankClientState gClientState;

/* Load the BG0 graphics and message, then apply the player's palette bank. */
void G4SP01_initBg0Graphics(void)
{
    int remaining;
    vu8 *player;
    u32 tileMask;
    vu32 *dma;
    u16 *palette, *stateColors;
    vu16 *entry;

    G4SP01_LZ77UnCompVram((void *)0x0202E65C, (void *)GLYPH_VRAM_BASE);
    G4SP01_LZ77UnCompVram((void *)0x0202EE80, (void *)BG0_INITIAL_MAP);
    G4SP01_DrawBg0Message();

    dma = &REG_DMA3SAD;
    palette = (u16 *)0x0202EB70;
    dma[0] = (u32)palette;
    dma[1] = BG_PALETTE_RAM;
    dma[2] = DMA3_COPY_WORDS | BG_PALETTE_WORDS;
    dma[2];
    G4SP01_CpuFastSet(palette, gAltBgPaletteBuffer, BG_PALETTE_WORDS);
    stateColors = (u16 *)&gClientState;
    stateColors[15] = stateColors[16] = palette[0];

    entry = (vu16 *)BG0_MESSAGE_PALETTE_START;
    player = &gBootByteC5;
    tileMask = BG_TILE_WITH_FLIPS_MASK;
    for (remaining = BG0_INITIAL_PALETTE_ENTRIES - 1; remaining >= 0; entry++, remaining--)
        *entry = ((*player + BG0_MESSAGE_BASE_PALETTE) << 12) | (*entry & tileMask);

    REG_BG0CNT = BG0_PRIORITY_1_SCREEN_18;
    *(vu16 *)0x04000010 = 0;
    *(vu16 *)0x04000012 = 0;
}
