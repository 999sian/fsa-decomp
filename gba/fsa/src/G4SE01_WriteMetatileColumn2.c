/* Write two metatiles vertically, skipping the adjacent screen block at a row boundary. */
void G4SE01_WriteMetatileColumn2(int pos, int top, int bottom, int layer)
{
    if (!layer) {
        G4SE01_WriteLayer0Metatile(pos, top);
        G4SE01_WriteLayer0Metatile(
            (pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES)
                ? pos + METATILE_ROW_STEP_ACROSS_BLOCK : pos + METATILE_ROW_STEP,
            bottom);
    } else {
        G4SE01_WriteLayer1Metatile(pos, top);
        G4SE01_WriteLayer1Metatile(
            (pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES)
                ? pos + METATILE_ROW_STEP_ACROSS_BLOCK : pos + METATILE_ROW_STEP,
            bottom);
    }
}
