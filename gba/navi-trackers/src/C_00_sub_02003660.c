extern u8 D_03003950[], D_03002FF0[];
extern void (*D_020261A4[])(u8 *);
void C_00_sub_02003620(void){
    u8 *state=D_03003950;
    u8 *p=D_03002FF0+600*state[0x2287];
    ((void (*)(u8 *, void (*)(u8 *)))C_00_sub_02025F7C)(p,D_020261A4[p[0x1c4]]);
}
void C_00_sub_02003660(u8 *p){
    p[0x1c4]=0;
    p[0x231]=0;
    p[0x1c3]=0;
    p[0x1c8]=0;
    p[0x244]=0;
    p[0x23a]=0;
}
void C_00_sub_02003690(u8 *p){
    p[0x1c8]=0;
    if(++p[0x231]>=48){p[0x231]=0;p[0x1c4]++;}
}
void C_00_sub_0200397C(u8 *p){
    if(++p[0x231]>=16){p[0x231]=0;p[0x1c4]++;}
}
