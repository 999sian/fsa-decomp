// Write four metatiles down layer 0 with the second at the anchor.
void G4SE01_WriteLayer0MetatileColumn4AtSecond(int anchor, int first, int second, int third, int fourth)
{
    int pos;

    if ((anchor & BG_BLOCK_ENTRIES) != ((anchor - METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = anchor - METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = anchor - METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, first);
    G4SE01_WriteLayer0Metatile(anchor, second);

    if ((anchor & BG_BLOCK_ENTRIES) != ((anchor + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = anchor + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = anchor + METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, third);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, fourth);
}
