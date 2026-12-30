/* Write a vertical pair on layer 1, crossing screen blocks when the top lies above the current block. */
void G4SE01_WriteLayer1MetatileColumn2AtBottom(int bottomPos, int topMetatile, int bottomMetatile)
{
    u16 *tiles = METATILE_TILES;
    int offset = topMetatile * METATILE_TILE_COUNT;
    u16 topPos;

    if ((bottomPos & BG_BLOCK_ENTRIES) != ((bottomPos - METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        topPos = bottomPos - METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        topPos = bottomPos - METATILE_ROW_STEP;

    LAYER1_TILEMAP[topPos] = tiles[offset + 0];
    (LAYER1_TILEMAP + 1)[topPos] = tiles[offset + 1];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH)[topPos] = tiles[offset + 2];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH + 1)[topPos] = tiles[offset + 3];

    offset = bottomMetatile * METATILE_TILE_COUNT;
    LAYER1_TILEMAP[bottomPos] = tiles[offset + 0];
    (LAYER1_TILEMAP + 1)[bottomPos] = tiles[offset + 1];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH)[bottomPos] = tiles[offset + 2];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH + 1)[bottomPos] = tiles[offset + 3];
}
