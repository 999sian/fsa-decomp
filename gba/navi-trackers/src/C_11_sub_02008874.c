/* identical to C_00_sub_02008874 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[], D_03002FF0[];
void C_11_sub_02025F3C(const void *, void *, u32);
void C_11_sub_02008874(void){
    volatile u16 zero=0;
    u8 *state=D_03003950;
    C_11_sub_02025F3C(&zero,D_03002FF0+600*state[0x2287],0x100012c);
}
