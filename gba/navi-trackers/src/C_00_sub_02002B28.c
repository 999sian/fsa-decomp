extern NTPlayerRecord D_03002FF0[];
extern u8 D_03003950[],D_03000C60[];
extern u16 D_0202A432[];
void C_00_sub_02002B28(u16 tile,u16 x,u16 y){
if(D_03003950[0x2287]==D_03000C60[0x1833]){
u16 off=x*2+y*128+0x3c4;
u16 i=tile*2;
*(u16*)(0x6009000+off)=D_0202A432[i];
*(u16*)(0x6009040+off)=D_0202A432[i+1];}}
void C_00_sub_02002AF0(void){u8 i=D_03003950[0x2287];if(D_03002FF0[i].state!=3)D_03002FF0[i].state=3;}
void C_00_sub_02002C58(void){}
void C_00_sub_02002C5C(void){}
