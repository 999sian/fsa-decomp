extern struct {u8 pad[0x802];u16 bg;u8 gap[0x1833-0x804],id;} D_03000C60;
extern u8 D_0202B638[];
extern u32 D_0203E008;
extern C00Slot D_03003950[];
typedef struct {u8 pad[256];u16 offset,gap[3],dy;u8 rest[0x223-0x10a],flag,g[3],flag2,end[48];} Player;
extern Player D_03002FF0[];
void C_00_sub_02025F50(void*,void*);
void C_00_CpuSet(const volatile void*,void*,u32);
void C_00_sub_02025F80(int,int,u32);
void C_00_sub_020237D8(u16 i){
C00Slot *s,*base; Player *players; Player *p;
players=D_03002FF0; p=players+i;
p->flag=1; p->flag2=1;
if(i==D_03000C60.id){
volatile u16 zero;
C_00_sub_02025F50(D_0202B638,(void*)0x6009000);
zero=0;
C_00_CpuSet(&zero,(void*)0x6009800,0x1000400);
D_03000C60.bg=0xb200;
}
base=D_03003950; s=base+i; s->phase++;
p->offset=0;
p->dy=0xff00;
s->delta0A=256;
if(i==D_03000C60.id) C_00_sub_02025F80(7,0,D_0203E008);
}
