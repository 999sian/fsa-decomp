/* Write two stacked metatiles, skipping the adjacent screen block when crossing a row boundary. */
void G4SJ01_WriteMetatileColumn2(int pos, int top, int bottom, int layer)
{
    if (!layer) {
        G4SJ01_WriteLayer0Metatile(pos, top);
        G4SJ01_WriteLayer0Metatile(
            (pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES)
                ? pos + METATILE_ROW_STEP_ACROSS_BLOCK : pos + METATILE_ROW_STEP,
            bottom);
    } else {
        G4SJ01_WriteLayer1Metatile(pos, top);
        G4SJ01_WriteLayer1Metatile(
            (pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES)
                ? pos + METATILE_ROW_STEP_ACROSS_BLOCK : pos + METATILE_ROW_STEP,
            bottom);
    }
}
