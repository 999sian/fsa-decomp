/* identical to L_01_sub_02036CE4 (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[20]; u32 status; u8 pad18[0x2d8-24]; u32 command;
    u8 pad2dc[8]; u16 ticks; u16 queue[64]; u8 pad366[4];
    u8 write, read; u8 pad36c[4]; u8 ready; u8 pad371[9]; u8 errors;
} LinkState;
extern volatile LinkState D_030024B0;
extern u8 D_0300282A;
extern u8 D_03002D80[], D_03002D8C[];
void L_06_sub_0203A5D8(void);
void L_01_sub_020368AC(u8 *);
u8 L_01_sub_02036BD8(void);
void L_01_sub_02036CA8(void){
    volatile LinkState *p=&D_030024B0;
    (p->ticks)++;
    if(p->ticks>324)L_06_sub_0203A5D8();
    if(p->errors>=30)L_06_sub_0203A5D8();
}
void L_06_sub_02036D3C(void){
    volatile LinkState *p=&D_030024B0;
    if(p->write!=p->read){
        u16 v=p->queue[p->read];
        p->read=(p->read+1)&63;
        if(v==15)L_06_sub_0203A5D8();
    }
}
void L_01_sub_02036C54(void){
    u8 *p=D_03002D80;
    p[0x254]=0;
    *(u32 *)(p+0x240)=0;
    while(!L_01_sub_02036BD8()){
        if(++*(u32 *)(p+0x240)>0x1fffe)L_06_sub_0203A5D8();
        if(D_0300282A>=30)L_06_sub_0203A5D8();
    }
}
u8 L_01_sub_02036BD8(void){
    volatile LinkState *p=&D_030024B0;
    
    if(!p->ready || p->status!=0xff000000)return 0;
    if(p->command==0xcfcfcf00)D_03002D80[0x24e]=1;
    else D_03002D80[0x24e]=0;
    L_01_sub_020368AC(D_03002D8C);
    D_030024B0.ready=0;
    return 1;
}
