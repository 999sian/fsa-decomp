/* identical to L_01_sub_02036C54 (matched), with its names changed by decompdecomp */
typedef struct { u8 pad[0x240]; u32 count; u8 pad244[16]; u8 flag; } WaitState;
extern WaitState D_03002D80;
extern vu8 D_030024B0[];
void L_03_sub_0203ACD8(void);
u8 L_01_sub_02036BD8(void);
void L_03_sub_02036C54(void){
    WaitState *p=&D_03002D80;
    
    p->flag=0;
    p->count=0;
    
    while(!L_01_sub_02036BD8()){
        if(++p->count>0x1fffe)L_03_sub_0203ACD8();
        if(D_030024B0[0x37a]>=30)L_03_sub_0203ACD8();
    }
}
