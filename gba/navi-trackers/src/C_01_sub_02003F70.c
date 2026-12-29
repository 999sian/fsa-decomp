/* identical to C_00_sub_02003F70 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[452],state,b[147];} PlayerState; extern PlayerState D_03002FF0[]; extern u8 D_03003950[];
extern void (*D_020261C8[])(u16);
extern u8 C_01_sub_02022AEC(u16);
void C_00_sub_02003FA8(void){u8 i=D_03003950[0x2287]; C_00_sub_02025F7C(i,D_020261C8[D_03002FF0[i].state]);}
void C_01_sub_02003F70(u16 i){if(C_01_sub_02022AEC(i)!=255)D_03002FF0[i].state++;}

void C_00_sub_02004434(u8 *p){u16 *t=(u16*)(p+124);u8 zero=0;if(++*t>3){*t=0;if(++p[454]>1){p[454]=zero;p[456]=zero;p[451]=zero;p[552]=zero;}}}
