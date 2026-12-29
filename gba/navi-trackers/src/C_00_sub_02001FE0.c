typedef struct {u8 pad[256];u16 x;u8 gap[6];u16 y;u8 rest[74];u16 state;u8 tail[258];} Player600;
extern Player600 D_03002FF0[];
extern struct {u8 pad[0x21e0];u16 timer;u8 gap[165];u8 index;u8 rest[99];u8 flag;} D_03003950;
extern struct {u8 pad[2048];u16 display;u8 gap[0x1833-2050];u8 index;} D_03000C60;
extern void (*D_020260D4[])(Player600 *);
void C_00_CpuSet(const void *,void *,u32);
void C_00_sub_02001FE0(void){Player600 *p=&D_03002FF0[D_03003950.index];u16 state=p->state;((void (*)(Player600 *,void (*)(Player600 *)))C_00_sub_02025F7C)(p,D_020260D4[state]);if(D_03003950.flag && state)D_03003950.timer=48;}
