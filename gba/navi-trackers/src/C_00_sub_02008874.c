extern u8 D_03003950[], D_03002FF0[];
void C_00_CpuSet(const void *, void *, u32);
void C_00_sub_02008874(void){
    volatile u16 zero=0;
    u8 *state=D_03003950;
    C_00_CpuSet(&zero,D_03002FF0+600*state[0x2287],0x100012c);
}
