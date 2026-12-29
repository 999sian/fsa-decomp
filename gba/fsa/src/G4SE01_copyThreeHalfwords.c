void G4SE01_copyThreeHalfwords(const u16 *src, u16 *dst) {
    *dst++ = *src++;
    *dst++ = *src++;
    *dst = *src;
}
