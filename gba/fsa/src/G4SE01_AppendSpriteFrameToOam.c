#define S gClientState
#define W gObjWidths[o->shape][o->size]
#define H gObjHeights[o->shape][o->size]
#define ANGLE S.angle
struct Packed
{
  u32 y : 8;
  u32 x : 9;
  u32 index : 10;
  u32 color : 3;
  u32 large : 1;
  u32 rot : 2;
} __attribute__((packed, aligned(4)));
struct Oam
{
  u32 y : 8;
  u32 mode : 2;
  u32 type : 2;
  u32 mosaic : 1;
  u32 bpp : 1;
  u32 shape : 2;
  u32 x : 9;
  u32 param : 3;
  u32 h : 1;
  u32 v : 1;
  u32 size : 2;
  u32 tile : 10;
  u32 prio : 2;
  u32 pal : 4;
  u32 pad : 16;
};
extern struct Oam gOamBuffer[];
extern struct State
{
  u8 pad[46];
  s8 count;
  u8 unk;
  u8 a;
  u8 b;
  u8 skip[8], angle, gap;
  u8 state;
  u8 more[10];
  u8 flags;
} gClientState;
extern u16 D_02010000[];
extern u16 D_02010002[];
extern u16 D_02010004[];

extern s16 gObjWidths[3][4];
extern s16 gObjHeights[3][4];
extern s16 gSineTableQ8[];
extern struct Slot
{
  u32 data[4];
} gSpriteTransfersA[];
extern struct Slot gSpriteTransfersB[];
void G4SE01_sub_020285C8(u32 *, struct Oam *, u8);
void G4SE01_AppendSpriteFrameToOam(struct Packed *p)
{
  u16 *base = D_02010000;
  u32 i = p->index;
  u16 *src;
  u16 *end;
  int wrapped;
  if (i > base[0])
  {
    i = base[0] - 1;
  }
  src = base + (((u16 *) 0x02010002)[i] >> 1);
  end = base + (((u16 *) 0x02010004)[i] >> 1);
  for (; src < end; src += 3)
  {
    struct Oam *o;
    int x;
    int y;
    u8 m;
    if (S.count < 0)
    {
      return;
    }
    o = &gOamBuffer[(u8) S.count];
    G4SE01_copyThreeHalfwords(src, (u16 *) o);
    x = (s8) o->x;
    y = (s8) o->y;
    m = 0;
    if (p->rot)
    {
      int tmp, rx, ry;
      o->mode = 3;
      x += W / 2;
      y = y + H / 2;
      if ((o->h == 1) && (x >= 0))
      {
        x--;
      }
      if ((o->v == 1) && (y >= 0))
      {
        y--;
      }
      tmp = (gSineTableQ8[ANGLE + 64] * x) - (gSineTableQ8[ANGLE] * y);
      y = ((gSineTableQ8[ANGLE] * x) + (gSineTableQ8[ANGLE + 64] * y)) >> 8;
      x = tmp >> 8; rx=x;
      ry = y;
      if (p->large)
      {
        x = (rx * 3) / 2;
        y = (ry * 3) / 2;
        m += 4;
      }
      else
      {
        x = (rx * 3) / 4;
        y = (ry * 3) / 4;
      }
      x -= W;
      y -= H;
      m += 24;
      o->pal = 7;
    }
    else
      if (p->large)
    {
      o->mode = 3;
      x *= 2;
      y = y * 2;
      if ((o->h == 1) && (x >= 0))
      {
        x--;
      }
      if ((o->v == 1) && (y >= 0))
      {
        y--;
      }
      m += 16;
    }

    if (m)
    {
      m += (o->v << 1) | o->h;
      o->param = m;
      o->h = m >> 3;
      o->v = m >> 4;
    }
    { u32 bits=p->x<<23; int mask=511;
    x+=bits>>23;
    wrapped=x&mask; }
    y += p->y;
    o->x = wrapped;
    o->y = y;
    if (o->prio > 1u)
    {
      if (S.flags & 64)
      {
        if (S.a < 16)
        {
          int n = S.a;
          G4SE01_sub_020285C8(gSpriteTransfersA[n].data, o, n);
          S.a++;
        }
      }
      else
        if (S.b < 16)
      {
        int n = S.b;
        G4SE01_sub_020285C8(gSpriteTransfersB[n].data, o, n);
        S.b++;
      }
    }
    if ((p->color & 4) && ((((u8 *) o)[5] & 0xf0) == 0x70))
    {
      o->pal = p->color | 12;
    }
    o->prio = 3;
    if ((S.flags & 48) && (S.state == 1))
    {
      o->mosaic = 1;
    }
    S.count++;
  }

}
