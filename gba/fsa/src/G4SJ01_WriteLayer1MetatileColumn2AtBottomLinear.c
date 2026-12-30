/* Write two stacked layer 1 metatiles in the same screen block, anchored at the lower one. */
void G4SJ01_WriteLayer1MetatileColumn2AtBottomLinear(int bottomPos, int topMetatile, int bottomMetatile)
{
    u16 (*tiles)[METATILE_TILE_COUNT] = (u16 (*)[METATILE_TILE_COUNT])METATILE_TILES;

    LAYER1_TILEMAP[bottomPos - METATILE_ROW_STEP] = tiles[topMetatile][0];
    LAYER1_TILEMAP[bottomPos - METATILE_ROW_STEP + 1] = tiles[topMetatile][1];
    LAYER1_TILEMAP[bottomPos - BG_BLOCK_WIDTH] = tiles[topMetatile][2];
    LAYER1_TILEMAP[bottomPos - BG_BLOCK_WIDTH + 1] = tiles[topMetatile][3];

    LAYER1_TILEMAP[bottomPos] = tiles[bottomMetatile][0];
    LAYER1_TILEMAP[bottomPos + 1] = tiles[bottomMetatile][1];
    LAYER1_TILEMAP[bottomPos + BG_BLOCK_WIDTH] = tiles[bottomMetatile][2];
    LAYER1_TILEMAP[bottomPos + BG_BLOCK_WIDTH + 1] = tiles[bottomMetatile][3];
}
