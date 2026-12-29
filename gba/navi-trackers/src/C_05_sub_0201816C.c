/* identical to C_00_sub_020181D0 (matched), with its names changed by decompdecomp */
extern u16 C_05_sub_0201865C(u16,u16);
typedef struct {int x,y;u8 pad[12];u16 active,arg;u8 gap[12];u16 timer,unk,step,frame;u8 tail[16];} NTEffect60;
extern NTEffect60 D_03004530[];
extern struct {u8 pad[0xbe0];NTEffect60 list[32];u8 gap[0x1aa2-0xbe0-1920];u16 index;} D_03003950;
extern u8 D_02028284[],D_02028290[];
u16 C_05_sub_0201865C(u16,u16);
void C_00_sub_02018224(u16 i){NTEffect60 *p=&D_03004530[i];
 if(!p->timer){u16 n=p->step+1;if(n>6)p->active=0;else{p->step=n;if(D_02028284[n]<128)p->frame=D_02028284[n];p->timer=D_02028290[n];}}}
void C_05_sub_0201816C(u16 x,u16 y,u16 arg){
 if(!C_05_sub_0201865C(9,4)){NTEffect60 *p=&D_03003950.list[D_03003950.index];
 p->timer=4;p->x=(s16)x*256;p->y=(s16)y*256;p->arg=arg;}}
void C_00_sub_02018198(u16 i){NTEffect60 *p=&D_03004530[i];if(!p->timer){p->frame++;p->timer=6;if(p->frame>4){p->frame=4;p->active=0;}}}
void C_00_sub_02018144(u16 x,u16 y,u16 arg){
 if(!C_05_sub_0201865C(10,4)){NTEffect60 *p=&D_03003950.list[D_03003950.index];
 p->timer=4;p->x=(s16)x*256;p->y=(s16)y*256;p->arg=arg;}}
