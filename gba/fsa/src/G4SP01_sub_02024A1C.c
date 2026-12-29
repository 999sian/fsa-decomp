/* identical to G4SE01_sub_02025A1C (matched), with its names changed by decompdecomp */
u32 G4SP01_sub_02024A1C(u32 x)
{
  u32 v = 0;
  u32 i;
  u32 m;
  for (i = 2; i; i--)
  {
    for (m = 128; m; m >>= 1)
    {
      v <<= 1;
      if (x & m)
      {
        if (v & 256)
        {
          v ^= 204;
        }
        else
        {
          v++;
        }
      }
      else
        if (v & 256)
      {
        v ^= 205;
      }
    }

    x >>= 8;
  }

  for (i = 0; i < 8; i++)
  {
    v <<= 1;
    if (v & 256)
    {
      v ^= 205;
    }
  }

  i = v;
  return i & 255;
}

