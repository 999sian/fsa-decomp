void G4SP01_copyThreeHalfwords(const u16 *src, u16 *dst) {
    *dst++ = *src++;
    *dst++ = *src++;
    *dst = *src;
}
