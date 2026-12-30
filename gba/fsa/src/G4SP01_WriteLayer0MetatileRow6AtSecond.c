/* Write six layer 0 metatiles from left to right with the second at anchor. */
void G4SP01_WriteLayer0MetatileRow6AtSecond(int anchor, int first, int second, int third,
                                         int fourth, int fifth, int sixth)
{
    int pos;

    if ((anchor & BG_BLOCK_COLUMN_MASK) == 0)
        pos = anchor - METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos = anchor - METATILE_COLUMN_STEP;
    G4SP01_WriteLayer0Metatile(pos, first);
    G4SP01_WriteLayer0Metatile(anchor, second);

    if (((anchor + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos = anchor + METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos = anchor + METATILE_COLUMN_STEP;
    G4SP01_WriteLayer0Metatile(pos, third);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SP01_WriteLayer0Metatile(pos, fourth);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SP01_WriteLayer0Metatile(pos, fifth);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SP01_WriteLayer0Metatile(pos, sixth);
}
