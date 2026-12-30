/* Write four metatiles across layer 0, with the second at the anchor position. */
void G4SE01_WriteLayer0MetatileRow4AtSecond(int anchor, int first, int second, int third, int fourth)
{
    int pos = !(anchor & BG_BLOCK_COLUMN_MASK)
        ? anchor - METATILE_COLUMN_STEP_ACROSS_BLOCK : anchor - METATILE_COLUMN_STEP;

    G4SE01_WriteLayer0Metatile(pos, first);
    G4SE01_WriteLayer0Metatile(anchor, second);

    if (!((anchor + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK))
        pos = anchor + METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos = anchor + METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, third);

    if (!((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK))
        pos = pos + METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos = pos + METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, fourth);
}
