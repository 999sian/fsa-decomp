extern u32 G4SE01_sub_0202F23C(u32, u32);
struct Track598
{
  u8 pad[79];
  s8 bend;
  u8 range;
};
struct Slide598
{
  u32 delay;
  u32 count;
  u32 value;
  u32 target;
  u32 step;
};
struct Mod598
{
  u32 phase;
  u32 delay;
  u32 *params;
};
struct Voice598
{
  u8 type;
  struct Track598 *track;
  u32 unk;
  u32 freq;
  u32 pad[4];
  struct Mod598 mod;
  struct Slide598 slide;
};
extern u32 D_020302B8[];
extern s8 D_02030498[];
u32 G4SE01_sub_0202D598(struct Voice598 *p)
{
  u32 f = p->freq;
  struct Track598 *t = p->track;
  struct Slide598 *s = &p->slide;
  struct Mod598 *m;
  u32 a;
  struct Slide598 *new_var;
  s8 n;
  if ((&p->slide)->delay)
  {
    s->delay--;
  }
  else
    if (s->count)
  {
    s->value += s->step;
    new_var = &p->slide;
    if (!(--s->count))
    {
      new_var->value = s->target;
    }
  }
  f += s->value;
  if (t->bend)
  {
    if (t->bend > 0)
    {
      a = t->bend;
      a *= D_020302B8[t->range + 48];
      a += 0x400000;
      if (!p->type)
      {
        a >>= 7;
        f *= a;
        f >>= 15;
      }
      else
      {
        f = 2048 - f;
        f <<= 22;
        f = G4SE01_sub_0202F23C(f, a);
        f = 2048 - f;
      }
    }
    else
    {
      a = -t->bend;
      a *= D_020302B8[t->range + 48];
      a += 0x400000;
      if (!p->type)
      {
        f <<= 15;
        a >>= 7;
        f = G4SE01_sub_0202F23C(f, a);
      }
      else
      {
        f = 2048 - f;
        {
          a >>= 7;
          f *= a;
          f >>= 15;
        }
        if (f < 2048)
        {
          f = 2048 - f;
        }
        else
        {
          f = 0;
        }
      }
    }
  }
  m = &p->mod;
  a = m->params[2];
  if (a)
  {
    if (!m->delay)
    {
      n = D_02030498[m->phase >> 1];
      if (!p->type)
      {
        if (n >= 0)
        {
          f += ((n * f) * a) >> 19;
        }
        else
        {
          f <<= 12;
          f = G4SE01_sub_0202F23C(f, 65536 + (((-n) * a) >> 3));
          f <<= 4;
        }
      }
      else
      {
        
        u32 factor,base;u32 result;
        if (n >= 0)
        {
          factor = n;
          base = (2048 - f) << 19;
          factor *= a;
          factor += 524288;
          result = G4SE01_sub_0202F23C(base, factor);
        }
        else
        {
          base=2048;
          factor = -n;
          base -= f;
          factor *= a;
          factor += 524288;
          base *= factor;
          result = base >> 19;
        }
        f = 2048; f -= result;
      }
      m->phase += m->params[1];
      if ((m->phase >> 1) > 255)
      {
        m->phase -= 512;
      }
    }
    else
    {
      m->delay--;
    }
  }
  return f;
}
