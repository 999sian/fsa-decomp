/* identical to G4SE01_joyReceive (matched), with its names changed by decompdecomp */
#define TX (*(vu32*)0x4000154)
extern u8 D_0202E650[];
typedef struct 
{
  volatile u8 mode : 8;
  volatile u8 state : 8;
  volatile u8 n : 8;
  volatile u8 flag : 8;
  volatile u8 cmd : 8;
  volatile u8 pos : 8;
  u8 pad[3];
  u8 len;
  u8 pad2[6];
  u32 last;
  u32 key;
  u8 data[32];
  u8 next[32];
  u32 *rx;
  u32 *other;
} Joy;
int G4SP01_joyReceive(u32 x)
{
  extern Joy D_03005A40;
  Joy *base=&D_03005A40, *p, **link;
  
  unsigned op;
  u32 *buf;
  op=base->mode;
  p=base;
  if (!op)
  {
    if (p->state == 2)
    {
      if (x != p->key)
      {
        return 0;
      }
      *((vu16 *) 0x4000158) = 48;
      p->last = x;
      p->state = 3;
    }
    else
      if (p->state == 3)
    {
      if (x != 4)
      {
        return 0;
      }
      TX = *((vu32 *) p->data);
      p->state = 4;
      (*(link=&p))->pos = x;
    }
    else
      if (p->state == 5)
    {
      TX = x;
      *((vu32 *) (&p->data[8])) = x;
      p->state = 6;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    switch (p->cmd)
    {
      case 0:
        p->pos = 0;
        if (x == 2)
      {
        p->cmd = 2;
        break;
      }
        if (x == 3)
      {
        return 0;
      }
        if ((!(*((vu8 *) 0x20000c4))) && (!p->data[3]))
      {
        return 0;
      }
        op = x >> 28;
        if ((op - 1) > 13)
      {
        return 0;
      }
        if (op <= 4)
      {
        break;
      }
        p->len = D_0202E650[(x<<6)>>30];
        

      case 5:

      case 7:

      case 11:
        p->cmd = 5;
        p->rx[p->pos] = x;
        p->pos++;
        if (p->pos==(op=p->len))
      {
        p->cmd = 1;
        TX = *((vu32 *) 0x3004d00);
        buf = p->rx;
        p->rx = p->other;
        p->other = buf;
        *((vu32 *) 0x3005aa4) = 1;
        *((vu8 *) 0x3002f20) = 1;
      }
        break;

      case 2:
      {
        u8 *dst; unsigned off;
        if (p->pos >= 32)
        {
          return 0;
        }
        *((vu32 *) (off=p->pos,dst=p->next,dst+off)) = x;
        dst = &p->next[12];
        p->pos += 4;
        if (p->pos == 32)
        {
          p->next[2] = p->data[2];
          *((vu32 *) dst) = *((vu32 *) (&p->data[12]));
          TX = *((vu32 *) p->next);
          p->pos += 4;
        }
        break;
      }

      default:
        return 0;

    }

  }
  return 1;
}
