/* identical to C_00_sub_020223AC (matched), with its names changed by decompdecomp */
extern u8 D_03003950[], D_03002FF0[];
extern u16 D_03001872[];
void C_02_sub_02025CC4(void);
void C_05_sub_02025CB8(const void *,void *,u32);
void C_05_sub_02022348(void) { vu16 zero; C_02_sub_02025CC4(); zero=0; C_05_sub_02025CB8((void *)&zero,D_03001872,0x01000200); C_05_sub_02025CB8(D_03001872,(void *)0x05000000,0x100); }
