extern u16 gFixedNumberTilemap[];
extern u8 D_03005C30;
void G4SP01_FillVramTilePairs(void);

/* Clear the lower window border and refill its interior tiles in VRAM. */
void G4SP01_ClearLowerWindow(void)
{
    int tile;

    gFixedNumberTilemap[LOWER_WINDOW_TOP] = 0;
    for (tile = LOWER_WINDOW_TOP + 1; tile < LOWER_WINDOW_TOP + LOWER_WINDOW_RIGHT; tile++)
        gFixedNumberTilemap[tile] = 0;
    gFixedNumberTilemap[LOWER_WINDOW_TOP + LOWER_WINDOW_RIGHT] = 0;

    for (tile = LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE; tile < LOWER_WINDOW_BOTTOM; tile += LOWER_WINDOW_STRIDE)
        gFixedNumberTilemap[tile] = 0;
    for (tile = LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE + LOWER_WINDOW_RIGHT;
         tile < LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT; tile += LOWER_WINDOW_STRIDE)
        gFixedNumberTilemap[tile] = 0;

    gFixedNumberTilemap[LOWER_WINDOW_BOTTOM] = 0;
    for (tile = LOWER_WINDOW_BOTTOM + 1; tile < LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT; tile++)
        gFixedNumberTilemap[tile] = 0;
    gFixedNumberTilemap[LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT] = 0;

    G4SP01_FillVramTilePairs();
    if (D_03005C30 == 1)
        D_03005C30 = 0;
}
