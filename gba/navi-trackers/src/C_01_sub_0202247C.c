/* identical to C_00_sub_0202248C (matched), with its names changed by decompdecomp */
extern u8 D_03003950[], D_03002FF0[];
void C_00_sub_0202246C(void){u8 *p=D_03003950;if(!p[0x22e2])p[0x22e2]=1;}
void C_01_sub_0202247C(void){u8 *p=D_03003950;if(!p[0x22c0]){p[0x22c0]=1;*(u16*)(p+0x21ec)=0;*(u16*)(p+0x21ee)=0;p[0x2306]=0;}}
void C_00_sub_020223A8(void){}
void C_00_sub_02022540(void){u16 i;for(i=0;i<4;i++){u8 *p=D_03002FF0+600*i;p[0x208]=!p[0x1a0] && p[0x218];}}
