/* Copy one 4bpp tile, mapping palette index 15 to 14 and original 14 to 1. */
void G4SE01_CopyRecoloredTile(u16 *src, u16 *dst)
{
    int halfword, pixel;

    for (halfword = 0; halfword < TILE_4BPP_HALFWORDS; halfword++) {
        u16 mask = TILE_4BPP_PIXEL_MASK, index15 = 15, index14 = 14, index1 = 1;
        u16 pixels = *src++;

        for (pixel = 0; pixel < TILE_4BPP_PIXELS_PER_HALFWORD; pixel++) {
            if ((pixels & mask) == index15) {
                pixels &= ~mask;
                pixels |= index14;
            } else if ((pixels & mask) == index14) {
                pixels &= ~mask;
                pixels |= index1;
            }
            mask <<= TILE_4BPP_PIXEL_BITS;
            index15 <<= TILE_4BPP_PIXEL_BITS;
            index14 <<= TILE_4BPP_PIXEL_BITS;
            index1 <<= TILE_4BPP_PIXEL_BITS;
        }
        *dst++ = pixels;
    }
}
