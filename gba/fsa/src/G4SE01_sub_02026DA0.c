/* identical to G4SJ01_sub_02026D9C (matched), with its names changed by decompdecomp */
#define S D_030014F0
#define A D_030014B0
#define BG (S.bg=D_03004D10,S.b5=1)
#define ALT (S.alt=D_03001540)
extern u32 D_030014B0;
extern u32 D_03001214;
extern vu32 D_03003898;
extern vu32 D_03001424;
extern u8 D_030044A0;
extern u8 D_02030C80[];
extern u16 D_03004D10;
extern u16 D_03001540;
extern u8 D_03002F24;
extern struct StateDA0
{
  u8 pad[30];
  u16 bg;
  u16 alt;
  u8 gap[17];
  u8 mode;
  u8 pad2[7];
  u8 x;
  u8 pad3[11];
  u8 a : 7;
  u8 high : 1;
  u8 b0 : 3;
  u8 b3 : 1;
  u8 b4 : 1;
  u8 b5 : 1;
  u8 b6 : 2;
  u8 c0 : 1;
  u8 c1 : 1;
  u8 c2 : 2;
  u8 c4 : 4;
} D_030014F0;
void G4SE01_sub_02026DA0(void)
{
  if (A == (-1))
  {
    S.high = 0;
  }
  else
    if (A == 0xaaaaaaaa)
  {
    G4SE01_sub_020273B0();
  }
  else
    if (!D_030044A0)
  {
    G4SE01_sub_0202F06C(0x2000200, A, (D_03001214 / 2) & 0x1fffff);
    if (A == 0x5000001)
    {
      BG;
    }
    else
      if (A == 0x5000002)
    {
      ALT;
    }
    else
      if (A == 0x5000201)
    {
      G4SE01_copy44B0To1220();
    }
  }
  else
  {
    switch (A)
    {
      case 0x600c000:
        if (S.mode)
      {
        S.b3 = 0;
      }
        G4SE01_sub_020292D8();
        break;

      case 0x600e000:
        if (S.mode)
      {
        S.b3 = 0;
      }
        G4SE01_sub_02029344();
        D_03003898 = (D_03001424 = 0);
        break;

      case 0x5000001:
        G4SE01_copy4D10To1540();
        BG;
        break;

      case 0x5000002:
        ALT;
        break;

      case 0x5000201:
        G4SE01_copy44B0To1220();
        break;

      default:
        if (A == 0x6000000)
      {
        G4SE01_sub_0202B718();
        G4SE01_sub_0202F068(0x6000200, D_02030C80, 64);
        S.c2 = 0;
        S.x = 0;
        S.c1 = 1;
      }


    }

  }
  D_03002F24 = 2;
}
