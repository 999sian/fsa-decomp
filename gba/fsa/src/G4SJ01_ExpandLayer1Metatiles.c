/* Expand each decoded metatile into a 2x2 square, skipping the lower tile row at each row boundary. */
void G4SJ01_ExpandLayer1Metatiles(void)
{
    u16 *tiles = METATILE_TILES;
    u16 *metatiles;
    int dst = 0, index;

    index = 0;
    metatiles = (u16 *)JOY_DECODE_BUFFER;
    for (; index < 1024; index++) {
        u16 base = *metatiles * METATILE_TILE_COUNT;

        LAYER1_TILEMAP[dst] = tiles[base + 0];
        (LAYER1_TILEMAP + 1)[dst] = tiles[base + 1];
        (LAYER1_TILEMAP + BG_BLOCK_WIDTH)[dst] = tiles[base + 2];
        (LAYER1_TILEMAP + BG_BLOCK_WIDTH + 1)[dst] = tiles[base + 3];
        dst += METATILE_COLUMN_STEP;
        if (!(dst & BG_BLOCK_COLUMN_MASK))
            dst += BG_BLOCK_WIDTH;
        metatiles++;
    }
}
