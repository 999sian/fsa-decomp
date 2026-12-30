/* Adapted from pret/agbcc da598c1, libc/string/memcpy.c. See COPYING.NEWLIB. */
typedef unsigned long int size_t;
#define UNALIGNED(x, y) (((long)(x) & (MEMCPY_WORD_BYTES - 1)) | ((long)(y) & (MEMCPY_WORD_BYTES - 1)))

/* Copy aligned blocks four words at a time, then copy any remaining bytes. */
void *G4SE01_memcpy(void *destination, const void *source, size_t length)
{
    char *dst = destination;
    const char *src = source;
    long *dstWords;
    const long *srcWords;
    int remaining = length;

    if (remaining >= MEMCPY_BLOCK_BYTES && !UNALIGNED(src, dst)) {
        dstWords = (long *)dst;
        srcWords = (long *)src;

        while (remaining >= MEMCPY_BLOCK_BYTES) {
            *dstWords++ = *srcWords++;
            *dstWords++ = *srcWords++;
            *dstWords++ = *srcWords++;
            *dstWords++ = *srcWords++;
            remaining -= MEMCPY_BLOCK_BYTES;
        }

        while (remaining >= MEMCPY_WORD_BYTES) {
            *dstWords++ = *srcWords++;
            remaining -= MEMCPY_WORD_BYTES;
        }

        dst = (char *)dstWords;
        src = (char *)srcWords;
    }

    while (remaining--)
        *dst++ = *src++;

    return destination;
}
