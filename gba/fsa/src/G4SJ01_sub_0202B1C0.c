/* identical to G4SE01_sub_0202B1CC (matched), with its names changed by decompdecomp */
void G4SJ01_sub_0202F3E8(const void *, void *, u32);
#define g D_030014F0
#define PAL ((D_030046C0[44]+6)<<12)
struct State
{
  u16 pad[4];
  u16 x;
  u16 y;
  u16 space[12];
  u16 number;
  u16 pos;
  u8 rest[31];
  u8 mode : 2;
  u8 other : 6;
  u8 flags;
};
extern struct State D_030014F0;
extern u8 D_0203AC00[];
extern u8 D_0203AE00[];
extern u8 D_030046C0[];
extern u16 D_03003CA0[];
extern u32 G4SJ01_sub_0202F5BC(u32, u32);
extern u32 G4SJ01_sub_0202F634(u32, u32);
void G4SJ01_sub_0202B1C0(void)
{
  u8 *new_var, *bottom;

  if (g.number && (!(g.mode & 1)))
  {
    if (g.flags & 64)
    {
      if (g.number >= 10)
      {
        u32 num = g.number;
        u32 x;
        u32 y;
        u8 *a;
        u8 *b;
        x = ((u16) G4SJ01_sub_0202F5BC(num, 10)) * 32;
        a = ((u8 *) 0x203AC00) + x;
        y = ((u16) G4SJ01_sub_0202F634(num, 10)) * 32;
        b = ((u8 *) 0x203AC00) + y;
        G4SJ01_sub_0202F3E8(a, (void *) 0x60061c0, 8);
        G4SJ01_sub_0202F3E8(((u8 *) 0x203AE00) + x, (void *) 0x60063c0, 8);
        G4SJ01_sub_0202F3E8(b, (void *) 0x60061e0, 8);
        bottom = b + 512;
        G4SJ01_sub_0202F3E8(bottom, (void *) 0x60063e0, 8);
        G4SJ01_sub_0202B108();
        D_03003CA0[142] = 0x30e;
        D_03003CA0[174] = 0x31e;
        D_03003CA0[143] = 0x30f;
        D_03003CA0[175] = 0x31f;
      }
      else
      {
        u32 y;
        u8 *b;
        y = ((u16) G4SJ01_sub_0202F634(g.number, 10)) * 32;
        b = ((u8 *) 0x203AC00) + y;
        G4SJ01_sub_0202F3E8(b, (void *) 0x60061e0, 8);
        G4SJ01_sub_0202F3E8(((u8 *) 0x203AE00) + y, (void *) 0x60063e0, 8);
        G4SJ01_sub_0202B108();
        D_03003CA0[142] = 0;
        D_03003CA0[174] = 0;
        D_03003CA0[143] = 0x30f;
        D_03003CA0[175] = 0x31f;
      }
    }
    else
    {
      if (g.pos == 30)
      {
        g.pos = g.y >> 3;
        if (g.pos > 2)
        {
          g.pos -= 2;
        }
        g.pos = (g.pos * 32) + (g.x >> 3);
      }
      if (g.number >= 10)
      {
        u32 num = g.number;
        u32 x;
        u32 y;
        u8 *a;
        u8 *b;
        x = ((u16) G4SJ01_sub_0202F5BC(num, 10)) * 32;
        a = ((u8 *) 0x203AC00) + x;
        y = ((u16) G4SJ01_sub_0202F634(num, 10)) * 32;
        b = ((u8 *) 0x203AC00) + y;
        G4SJ01_sub_0202B150(a, (void *) 0x60061c0);
        G4SJ01_sub_0202B150(((u8 *) 0x203AE00) + x, (void *) 0x60063c0);
        G4SJ01_sub_0202B150(b, (void *) 0x60061e0);
        new_var = b + 512;
        G4SJ01_sub_0202B150(new_var, (void *) 0x60063e0);
        G4SJ01_sub_0202B0E0();
        ((u16 *) 0x600a800)[g.pos] = PAL | 0x30e;
        ((u16 *) 0x600a840)[g.pos] = PAL | 0x31e;
        ((u16 *) 0x600a802)[g.pos] = PAL | 0x30f;
        ((u16 *) 0x600a842)[g.pos] = PAL | 0x31f;
      }
      else
      {
        u32 y;
        u8 *b;
        y = ((u16) G4SJ01_sub_0202F634(g.number, 10)) * 32;
        b = ((u8 *) 0x203AC00) + y;
        G4SJ01_sub_0202B150(b, (void *) 0x60061e0);
        G4SJ01_sub_0202B150(((u8 *) 0x203AE00) + y, (void *) 0x60063e0);
        G4SJ01_sub_0202B0E0();
        ((u16 *) 0x600a800)[g.pos] = 0;
        ((u16 *) 0x600a840)[g.pos] = 0;
        
        ((u16 *) 0x600a802)[g.pos] = PAL | 0x30f;
        ((u16 *) 0x600a842)[g.pos] = PAL | 0x31f;
      }
    }
  }
  else
  {
    G4SJ01_sub_0202B0E0();
    G4SJ01_sub_0202B108();
  }
}
