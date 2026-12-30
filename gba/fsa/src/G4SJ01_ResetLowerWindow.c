extern u8 D_03005C34;
extern u8 D_03005BC0;
extern u8 D_03005C30;
extern u8 D_03005B90;
extern u8 D_03005B58;
extern int D_03005B60;
extern int D_03005B64;
extern u16 *gLowerWindowTopTiles;
extern u16 *gLowerWindowBottomTiles;
extern int D_03005B50;
extern int D_03005B5C;
extern int D_03005BC4;
extern int D_03005BF0;
extern u8 D_03005BC8;
extern int D_03005C20;
extern u16 gFixedNumberTilemap[];

/* Reset the lower window and clear its border and three pairs of interior rows. */
void G4SJ01_ResetLowerWindow(void)
{
    int index, pair;

    D_03005C34 = 0;
    D_03005BC0 = 0;
    D_03005C30 = 1;
    D_03005B90 = 0;
    D_03005B58 = 0;
    D_03005B60 = 0;
    D_03005B64 = 0;
    gLowerWindowTopTiles = (u16 *)DIGIT_VRAM(LOWER_WINDOW_TOP_TILE);
    gLowerWindowBottomTiles = (u16 *)DIGIT_VRAM(LOWER_WINDOW_BOTTOM_TILE);
    D_03005B50 = 2;
    D_03005B5C = 0;
    D_03005BC4 = 0;
    D_03005BF0 = 3;
    D_03005BC8 = 0;
    D_03005C20 = 0;

    gFixedNumberTilemap[LOWER_WINDOW_TOP] = 0;
    for (index = LOWER_WINDOW_TOP + 1; index <= LOWER_WINDOW_TOP + LOWER_WINDOW_RIGHT - 1; index++)
        gFixedNumberTilemap[index] = 0;
    gFixedNumberTilemap[LOWER_WINDOW_TOP + LOWER_WINDOW_RIGHT] = 0;

    for (index = LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE; index <= LOWER_WINDOW_BOTTOM - 1; index += LOWER_WINDOW_STRIDE)
        gFixedNumberTilemap[index] = 0;
    for (index = LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE + LOWER_WINDOW_RIGHT;
         index <= LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT - 1; index += LOWER_WINDOW_STRIDE)
        gFixedNumberTilemap[index] = 0;

    gFixedNumberTilemap[LOWER_WINDOW_BOTTOM] = 0;
    for (index = LOWER_WINDOW_BOTTOM + 1; index <= LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT - 1; index++)
        gFixedNumberTilemap[index] = 0;
    gFixedNumberTilemap[LOWER_WINDOW_BOTTOM + LOWER_WINDOW_RIGHT] = 0;

    for (pair = 0; pair < LOWER_WINDOW_ROW_PAIRS; pair++) {
        for (index = LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE + 1 + pair * (2 * LOWER_WINDOW_STRIDE);
             index <= LOWER_WINDOW_TOP + LOWER_WINDOW_STRIDE + LOWER_WINDOW_RIGHT - 1 + pair * (2 * LOWER_WINDOW_STRIDE);
             index++) {
            gFixedNumberTilemap[index] = 0;
            gFixedNumberTilemap[index + LOWER_WINDOW_STRIDE] = 0;
        }
    }
}
