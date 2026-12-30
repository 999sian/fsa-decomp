// Write six metatiles down layer 0, testing the top position for both initial steps.
void G4SE01_WriteLayer0MetatileColumn6FromTop(u32 top, u32 first, u32 second, u32 third,
                                             u32 fourth, u32 fifth, u32 sixth)
{
    u32 pos;

    G4SE01_WriteLayer0Metatile(top, first);

    if ((top & BG_BLOCK_ENTRIES) != ((top + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos = top + METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos = top + METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, second);

    if ((top & BG_BLOCK_ENTRIES) != ((top + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, third);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, fourth);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, fifth);

    if ((pos & BG_BLOCK_ENTRIES) != ((pos + METATILE_ROW_STEP) & BG_BLOCK_ENTRIES))
        pos += METATILE_ROW_STEP_ACROSS_BLOCK;
    else
        pos += METATILE_ROW_STEP;
    G4SE01_WriteLayer0Metatile(pos, sixth);
}
