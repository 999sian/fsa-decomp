extern u32 D_02030200[];
extern u32 D_02030220[];

/* Draw eight rows of a glyph, preserving adjacent pixels when it spans two tiles. */
void G4SJ01_DrawGlyphHalf(u32 *rows, int column, int line, u8 bottomHalf)
{
    int tile = (column * 10) / GLYPH_TILE_SIZE + line * GLYPH_ROW_STRIDE + GLYPH_FIRST_TILE;
    int leftOffset = ((tile & 0xF0) * 2 + (tile & 0xF)) * GLYPH_TILE_BYTES;
    u32 *left = (u32 *)(GLYPH_VRAM_BASE + leftOffset);
    int nextTile = ++tile;
    int rightOffset = ((nextTile & 0xF0) * 2 + (nextTile & 0xF)) * GLYPH_TILE_BYTES;
    u32 *right = (u32 *)(GLYPH_VRAM_BASE + rightOffset);
    int split;
    int row;

    if (bottomHalf)
    {
        left += GLYPH_BOTTOM_WORD_OFFSET;
        right += GLYPH_BOTTOM_WORD_OFFSET;
    }

    split = (column * 9) % GLYPH_TILE_SIZE;
    for (row = 0; row < GLYPH_TILE_SIZE; row++)
    {
        if (split)
        {
            *left = (*left & D_02030200[split]) | (*rows << ((GLYPH_TILE_SIZE - split) * 4));
            left++;
            *right = (*right & D_02030220[GLYPH_TILE_SIZE - split]) | (*rows++ >> (split * 4));
            right++;
        }
        else
        {
            *left++ = *rows++;
        }
    }
}
