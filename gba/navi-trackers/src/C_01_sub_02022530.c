/* identical to C_00_sub_02022540 (matched), with its names changed by decompdecomp */
extern u8 D_03002FF0[];
void C_01_sub_02022530(void){u16 i;for(i=0;i<4;i++){int active=0;u8 *p=D_03002FF0+600*i;if(!p[0x1a0]) active=p[0x218]!=0;p[0x208]=active;}}
