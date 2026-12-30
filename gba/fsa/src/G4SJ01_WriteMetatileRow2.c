/* Write two adjacent metatiles, crossing into the next screen block if needed. */
void G4SJ01_WriteMetatileRow2(int pos, int left, int right, int layer)
{
    if (!layer) {
        G4SJ01_WriteLayer0Metatile(pos, left);
        G4SJ01_WriteLayer0Metatile(
            ((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0
                ? pos + METATILE_COLUMN_STEP_ACROSS_BLOCK
                : pos + METATILE_COLUMN_STEP, right);
    } else {
        G4SJ01_WriteLayer1Metatile(pos, left);
        G4SJ01_WriteLayer1Metatile(
            ((pos + METATILE_COLUMN_STEP) & BG_BLOCK_COLUMN_MASK) == 0
                ? pos + METATILE_COLUMN_STEP_ACROSS_BLOCK
                : pos + METATILE_COLUMN_STEP, right);
    }
}
