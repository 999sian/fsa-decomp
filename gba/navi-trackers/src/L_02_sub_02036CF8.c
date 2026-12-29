/* identical to L_01_sub_02036C54 (matched), with its names changed by decompdecomp */
typedef struct { u8 pad[0x240]; u32 count; u8 pad244[16]; u8 flag; } WaitState;
extern WaitState D_03002D80;
extern vu8 D_030024B0[];
void L_02_sub_0203AC34(void);
u8 L_02_sub_02036C7C(void);
void L_02_sub_02036CF8(void){
    WaitState *p=&D_03002D80;
    
    p->flag=0;
    p->count=0;
    
    while(!L_02_sub_02036C7C()){
        if(++p->count>0x1fffe)L_02_sub_0203AC34();
        if(D_030024B0[0x37a]>=30)L_02_sub_0203AC34();
    }
}
