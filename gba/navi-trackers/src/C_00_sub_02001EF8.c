typedef struct {u8 pad[256];u16 x;u8 gap[6];u16 y;u8 rest[74];u16 state;u8 tail[258];} Player600;
extern Player600 D_03002FF0[];
extern struct {u8 pad[0x21e0];u16 timer;u8 gap[165];u8 index;u8 rest[99];u8 flag;} D_03003950;
extern struct {u8 pad[2048];u16 display;u8 gap[0x1833-2050];u8 index;} D_03000C60;
extern void (*D_020260D4[])(Player600 *);
void C_00_CpuSet(const void *,void *,u32);
void C_00_sub_02001FE0(void){Player600 *p=&D_03002FF0[D_03003950.index];u16 state=p->state;D_020260D4[state](p);if(D_03003950.flag && state)D_03003950.timer=48;}
void C_00_sub_02001EF8(Player600 *p){p->y-=8;if(p->y<=0xffcf){p->state++;if(D_03003950.index==D_03000C60.index && (D_03000C60.display&256))D_03000C60.display^=256;}}
void C_00_sub_02001E94(Player600 *p){p->state++;p->y=0;p->x=0;if(D_03003950.index==D_03000C60.index){u16 fill=16;C_00_CpuSet(&fill,(void*)0x6009000,0x1000400);}}
void C_00_sub_02001E30(Player600 *p){p->state++;if(D_03003950.index==D_03000C60.index){D_03000C60.display|=256;if(D_03000C60.display&512){D_03000C60.display^=512;D_03000C60.display^=1024;}}}
