extern u8 D_03003950[], D_03002FF0[][600];
extern void (*D_020261C8[])(u16);
extern u8 C_00_sub_02022AFC(u16);
void C_00_sub_02003FA8(void){u8 i=D_03003950[0x2287]; C_00_sub_02025F7C(i,D_020261C8[D_03002FF0[i][452]]);}
void C_00_sub_02003F70(u16 i){if(C_00_sub_02022AFC(i)!=255)D_03002FF0[i][452]++;}
void C_00_sub_02003F6C(void){}
void C_00_sub_02004434(u8 *p){u16 *t=(u16*)(p+124);if(++*t>3){*t=0;if(++p[454]>1){p[454]=0;p[456]=0;p[451]=0;p[552]=0;}}}
