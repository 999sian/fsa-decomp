/* identical to C_00_sub_02021B30 (matched), with its names changed by decompdecomp */
extern struct {u8 pad[0x22e8],value,flags,gap[10],flag;} D_03003950;
extern struct {u8 pad[0x1833],index;} D_03000C60;
extern struct {u8 pad[0x247],value,tail[16];} D_03002FF0[];
#define G D_03003950
void C_02_sub_02021ADC(void){G.flags|=2;}
void C_00_sub_02021B48(void){G.flag=1;}
void C_00_sub_02021B5C(void){}
void C_00_sub_02021B60(void){G.flags|=1;G.value=D_03002FF0[D_03000C60.index].value;}
