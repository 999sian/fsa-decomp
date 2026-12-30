// Write six metatiles down layer 0, with the second at the anchor.
void G4SP01_WriteLayer0MetatileColumn6(int anchor, int first, int second, int third,
                                      int fourth, int fifth, int sixth)
{
    int pos;

    if ((anchor & BG_BLOCK_ENTRIES) != ((anchor - METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = anchor - METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = anchor - METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, first);
    G4SP01_WriteLayer0Metatile(anchor, second);

    if ((anchor & BG_BLOCK_ENTRIES) != ((anchor + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = anchor + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = anchor + METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, third);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = pos + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = pos + METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, fourth);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = pos + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = pos + METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, fifth);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = pos + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = pos + METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, sixth);
}
