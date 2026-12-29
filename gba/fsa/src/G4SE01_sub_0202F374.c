/* Adapted from pret/agbcc da598c1, libc/string/bzero.c. See COPYING.NEWLIB. */
typedef unsigned long int size_t;
void G4SE01_sub_0202F374(char *b, size_t length)
{
  while (length--)
    *b++ = 0;
}
