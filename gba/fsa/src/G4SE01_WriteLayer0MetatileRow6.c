/* Write six layer 0 metatiles across a row, testing the anchor for both initial steps. */
void G4SE01_WriteLayer0MetatileRow6(int anchor, int first, int second, int third,
                                  int fourth, int fifth, int sixth)
{
    int pos;

    G4SE01_WriteLayer0Metatile(anchor, first);

    if (((anchor + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos = anchor + METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos = anchor + METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, second);

    if (((anchor + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, third);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, fourth);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, fifth);

    if (((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0)
        pos += METATILE_COLUMN_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_COLUMN_STEP;
    G4SE01_WriteLayer0Metatile(pos, sixth);
}
