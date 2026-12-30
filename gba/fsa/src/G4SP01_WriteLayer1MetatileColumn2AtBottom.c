/* Write two layer 1 metatiles vertically, crossing screen blocks above the bottom position if needed. */
void G4SP01_WriteLayer1MetatileColumn2AtBottom(int bottomPos, int topMetatile, int bottomMetatile)
{
    u16 *tiles = METATILE_TILES;
    int tile = topMetatile * METATILE_TILE_COUNT;
    u16 topPos;

    if ((bottomPos & BG_BLOCK_ENTRIES) != ((bottomPos - METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        topPos = bottomPos - METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        topPos = bottomPos - METATILE_ROW_STEP;

    LAYER1_TILEMAP[topPos] = tiles[tile + 0];
    (LAYER1_TILEMAP + 1)[topPos] = tiles[tile + 1];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH)[topPos] = tiles[tile + 2];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH + 1)[topPos] = tiles[tile + 3];

    tile = bottomMetatile * METATILE_TILE_COUNT;
    LAYER1_TILEMAP[bottomPos] = tiles[tile + 0];
    (LAYER1_TILEMAP + 1)[bottomPos] = tiles[tile + 1];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH)[bottomPos] = tiles[tile + 2];
    (LAYER1_TILEMAP + BG_BLOCK_WIDTH + 1)[bottomPos] = tiles[tile + 3];
}
