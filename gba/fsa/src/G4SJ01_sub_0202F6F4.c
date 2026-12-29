/* identical to G4SP01_sub_0202E5D4 (matched), with its names changed by decompdecomp */
/* Adapted from pret/agbcc da598c1, libc/string/bzero.c. See COPYING.NEWLIB. */
typedef unsigned long int size_t;
void G4SJ01_sub_0202F6F4(char *b, size_t length)
{
  while (length--)
    *b++ = 0;
}
