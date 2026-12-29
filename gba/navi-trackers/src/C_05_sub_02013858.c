/* identical to C_00_sub_020138BC (matched), with its names changed by decompdecomp */
void C_02_sub_020105E4(u16);
typedef struct {u8 pad[20];int y;u8 gap[48];u16 speed;u8 gap2[4];u16 flag;u8 gap3[44];u16 timer;u8 gap4[10];u16 state;u8 tail[26];} Obj164;
extern struct {u8 pad[416];Obj164 obj[4];u8 rest[0x2128-416-656];u16 index;} D_03003950;
extern struct {Obj164 obj[4];u8 rest[0x1f46-656];u16 bits;} D_03003AF0;
void C_02_sub_0201063C(u16);
void C_02_sub_02010610(u16);
void C_00_sub_02013890(void){u16 i=D_03003950.index;D_03003950.obj[i].timer=300;D_03003950.obj[i].state++;}
void C_05_sub_02013858(void){u16 i=D_03003950.index;
 C_02_sub_0201063C(i);C_02_sub_02010610(i);C_02_sub_020105E4(i);
 D_03003950.obj[i].speed+=2;
 if(D_03003950.obj[i].speed>=8)D_03003950.obj[i].speed=8;
 if(D_03003950.obj[i].y>=0){D_03003950.obj[i].y=0;D_03003950.obj[i].state++;}}
void C_00_sub_02013A3C(void){u16 i=D_03003950.index;
 C_02_sub_0201063C(i);C_02_sub_02010610(i);C_02_sub_020105E4(i);
 D_03003950.obj[i].speed+=2;
 if((s16)D_03003950.obj[i].speed>=0)D_03003950.obj[i].state++;}
void C_00_sub_02013DAC(u16 i){D_03003AF0.obj[i].flag=1;if(!((D_03003AF0.bits>>2)&1))D_03003AF0.obj[i].flag=0;}
