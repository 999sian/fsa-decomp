void G4SE01_FillVramTilePairs(void);
void G4SE01_sub_0202BC58(const u32 *src, int x, int y, u8 lower)
{
  int i;
  int *new_var;
  int offset;
  u32 *dst;
  x += 28 * y;
  x += 44;
  offset = (((x & 240) << 1) + ((*(new_var = &x)) & 15)) << 5;
  dst = (u32 *) (0x06006000 + offset);
  if (lower)
  {
    dst = (u32 *) (0x06006200 + offset);
  }
  for (i = 7; i >= 0; i--)
  {
    *(dst++) = *(src++);
  }

}
