/* Write four layer 0 metatiles vertically with the second at the supplied position. */
void G4SP01_WriteLayer0MetatileColumn4AtSecond(int secondPos, int first, int second, int third, int fourth)
{
    int pos;

    if ((secondPos & BG_BLOCK_ENTRIES) != ((secondPos - METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = secondPos - METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = secondPos - METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, first);
    G4SP01_WriteLayer0Metatile(secondPos, second);

    if ((secondPos & BG_BLOCK_ENTRIES) != ((secondPos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = secondPos + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = secondPos + METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, third);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SP01_WriteLayer0Metatile(pos, fourth);
}
