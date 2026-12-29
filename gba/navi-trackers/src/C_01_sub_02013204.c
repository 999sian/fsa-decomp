/* identical to C_00_sub_02013214 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[48];u32 data[64];u8 gap[0x71f];u8 pos;} Queue;
extern Queue D_03002D80;
void C_00_sub_02013354(void){}
void C_00_sub_02013334(u32 x){
Queue *q=&D_03002D80;
x|=0x100000;
q->data[q->pos]=x;
q->pos=(q->pos+2)&63;}
typedef struct {u8 pad[0x2128];u16 index;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1b4];s32 y;u8 gap0[48];s16 speed;u8 more[40];u16 flag, gap[4], value, gap2[5], count;u8 tail[23],bit;} Entry;

void C_00_sub_02010638(u16);
void C_00_sub_020105D8(u16);
void C_00_sub_020132D0(void){
u16 i=D_03003950.index;
Entry *p=(Entry*)((u8*)&D_03003950+i*164);
p->speed+=2;
if(p->speed>32)p->speed=32;
C_00_sub_02010638(i);
if(p->y>=-2048){p->y=-2048;p->count++;}}
void C_01_sub_02013204(void){
u16 i=D_03003950.index;
Entry *p=(Entry*)((u8*)&D_03003950+i*164);
p->bit=(p->value>>1)&1;
if(!p->value) C_00_sub_020105D8(i);}
