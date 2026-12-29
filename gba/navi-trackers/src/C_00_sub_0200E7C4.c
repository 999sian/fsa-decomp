typedef struct {u8 pad[226];u16 timer;u8 gap[20];u16 state;u8 gap2[90];u16 mode;u8 gap3[110];u8 phase;u8 gap4[106];u8 substate;u8 tail[40];} NTPlayer;
extern NTPlayer D_03002FF0[];
extern u8 D_03003950[],D_03000C60[];
typedef void (*Handler)(u16);
extern Handler D_02026B0C[],D_02026B00[],D_02026AEC[];
void C_00_sub_0200E81C(void){u16 i=D_03003950[0x2287];C_00_sub_02008D04();C_00_sub_02025F7C(i,D_02026B0C[D_03002FF0[i].state]);C_00_sub_02008D34();C_00_sub_020089EC();}
void C_00_sub_0200E7C4(u16 i){C_00_sub_02025F7C(i,D_02026B00[D_03002FF0[i].mode]);C_00_sub_02025F7C(i,D_02026AEC[D_03002FF0[i].substate]);}
void C_00_sub_0200E5E8(u16 i){NTPlayer *p=&D_03002FF0[i];if(++p->timer>30){p->state=1;p->mode=0;}if(i==D_03000C60[0x1833])*(u16*)(D_03000C60+0x80e)=p->timer;}
void C_00_sub_0200E5E4(void){}
