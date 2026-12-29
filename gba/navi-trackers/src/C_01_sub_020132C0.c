/* identical to C_00_sub_020132D0 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[48];u32 data[64];u8 gap[0x11f];u8 pos;} Queue;
extern Queue D_03002D80;
void C_00_sub_02013354(void){}
void C_00_sub_02013334(u32 x){
u32 cmd=x|0x100000;
Queue *q=&D_03002D80;
q->data[q->pos]=cmd;
q->pos=(q->pos+2)&63;}
typedef struct {u8 pad[0x1b4];struct {s32 y;u8 rest[160];} players[4];u8 tail[0x2128-0x1b4-656];u16 index;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1b4];s32 y;u8 gap0[48];s16 speed;u8 more[40];u16 flag, gap[4], value, gap2[5], count;u8 tail[23],bit;} Entry;

void C_00_sub_02010638(u16);
void C_00_sub_020105D8(u16);
void C_01_sub_020132C0(void){
u16 i=D_03003950.index;
Entry *p=(Entry*)((u8*)&D_03003950+i*164);
p->speed+=2;
if(p->speed>=32)p->speed=32;
C_00_sub_02010638(i);
if(D_03003950.players[i].y>=-2048){D_03003950.players[i].y=-2048;p->count++;}}
