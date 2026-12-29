/* identical to C_00_sub_020183AC (matched), with its names changed by decompdecomp */
extern u16 C_01_sub_020186B0(u16,u16);
typedef struct {int x,y,z;u16 pad[4],active,id,a[6],timer,b[2],count,c[8];} Effect;
extern Effect D_03004530[];
extern struct {u8 pad[0xbe0];Effect pool[62];u8 gap[0x1aa2-0xbe0-62*60];u16 index;s16 x,mid,y;u8 rest[26];u16 type;} D_03003950;
extern u16 C_01_sub_020186B0(u16,u16);
#define CURRENT (&D_03003950.pool[D_03003950.index])
void C_00_sub_02018410(int x,int y,int z,int id){if(!C_01_sub_020186B0(16,4)){Effect *p=CURRENT;p->x=x;p->y=y;p->z=z;p->id=id;p->timer=8;}}
void C_01_sub_0201839C(u16 a,u16 b){D_03003950.type=a;if(!C_01_sub_020186B0(a,b)){Effect *p=CURRENT;p->timer=4;p->x=D_03003950.x*256;p->y=(s16)(D_03003950.y+8)*256;}}
