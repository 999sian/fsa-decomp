/* identical to C_00_sub_02018458 (matched), with its names changed by decompdecomp */
typedef struct {int x,y,z;u16 pad[4],active,id,a[6],timer,b[2],count,c[8];} Effect;
extern Effect D_03004530[];
extern u8 D_03003950[];
extern u16 C_00_sub_020186C0(u16,u16);
#define CURRENT ((Effect*)(D_03003950+0xbe0)+*(u16*)(D_03003950+0x1aa2))
void C_00_sub_02018840(u16 i){Effect *p=D_03004530+i;if(!p->timer)p->active=0;}
void C_02_sub_02018404(u16 i){Effect *p=D_03004530+i;if(!p->timer){if(++p->count>2)p->active=0;else p->timer=8;}}
void C_00_sub_02018410(int x,int y,int z,u16 id){if(!C_00_sub_020186C0(16,4)){Effect *p=CURRENT;p->x=x;p->y=y;p->z=z;p->id=id;p->timer=8;}}
void C_00_sub_020183AC(u16 a,u16 b){*(u16*)(D_03003950+0x1ac4)=a;if(!C_00_sub_020186C0(a,b)){Effect *p=CURRENT;p->timer=4;p->x=*(s16*)(D_03003950+0x1aa4)*256;p->y=(s16)(*(u16*)(D_03003950+0x1aa8)+8)*256;}}
