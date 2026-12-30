extern vu8 gBg0MessageVariant;
void G4SP01_LZ77UnCompVram(const void *src, void *dst);
void G4SP01_DrawBg0Icon(int offset);
void G4SP01_CopyBg0TilemapRows(int offset, const u16 *top, const u16 *bottom, int width);

/* Draw the selected BG0 message and icon, then recolor them and the row above. */
void G4SP01_DrawBg0Message(void)
{
    int remaining;
    u16 *entry = BG0_MESSAGE_MAP;
    vu8 *variant = &gBg0MessageVariant;
    vu8 *paletteIndex;
    u32 tileMask;
    u32 blank = 0;

    for (remaining = BG0_MESSAGE_ENTRIES - 1; remaining >= 0; entry++, remaining--)
        *entry = blank;

    switch (*variant)
    {
    case 1:
        G4SP01_LZ77UnCompVram((void *)0x0202ed70, BG0_MESSAGE_TILES);
        G4SP01_DrawBg0Icon(0x348);
        G4SP01_CopyBg0TilemapRows(0x30e, (u16 *)0x0202f002, (u16 *)0x0202f01c, 13);
        G4SP01_CopyBg0TilemapRows(0x38e, (u16 *)0x0202f036, (u16 *)0x0202f05c, 19);
        break;
    case 2:
        G4SP01_LZ77UnCompVram((void *)0x0202edc0, BG0_MESSAGE_TILES);
        G4SP01_DrawBg0Icon(0x302);
        G4SP01_CopyBg0TilemapRows(0x308, (u16 *)0x0202f082, (u16 *)0x0202f0b4, 25);
        break;
    case 3:
        G4SP01_LZ77UnCompVram((void *)0x0202ee24, BG0_MESSAGE_TILES);
        G4SP01_DrawBg0Icon(0x30c);
        G4SP01_CopyBg0TilemapRows(0x312, (u16 *)0x0202f0e6, (u16 *)0x0202f106, 16);
        break;
    case 4:
        G4SP01_LZ77UnCompVram((void *)0x0202ee24, BG0_MESSAGE_TILES);
        G4SP01_DrawBg0Icon(0x300);
        G4SP01_CopyBg0TilemapRows(0x306, (u16 *)0x0202f126, (u16 *)0x0202f15c, 27);
        break;
    case 0:
    default:
        G4SP01_LZ77UnCompVram((void *)0x0202ee24, BG0_MESSAGE_TILES);
        G4SP01_DrawBg0Icon(0x304);
        G4SP01_CopyBg0TilemapRows(0x30a, (u16 *)0x0202efa6, (u16 *)0x0202efd4, 23);
        break;
    }

    entry = BG0_MESSAGE_PALETTE_START;
    paletteIndex = (vu8 *)0x03001210;
    tileMask = BG_TILE_WITH_FLIPS_MASK;
    for (remaining = BG0_MESSAGE_PALETTE_ENTRIES - 1; remaining >= 0; entry++, remaining--)
        *entry = ((*paletteIndex + BG0_MESSAGE_BASE_PALETTE) << 12) | (*entry & tileMask);
}
