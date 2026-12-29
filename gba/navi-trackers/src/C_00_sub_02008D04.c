extern u8 D_03003950[], D_03002FF0[];
void C_00_CpuSet(const void *, void *, u32);
void C_00_sub_02008874(void){
    u16 zero=0;
    u8 *state=D_03003950;
    C_00_CpuSet(&zero,D_03002FF0+600*state[0x2287],0x100012c);
}
void C_00_sub_02008D04(void){
    u8 *state=D_03003950;
    u32 *p=(u32 *)(D_03002FF0+600*state[0x2287]);
    p[3]=p[0];
    p[4]=p[1];
    p[5]=p[2];
}
void C_00_sub_02008364(void){}
void C_00_sub_02008360(void){}
