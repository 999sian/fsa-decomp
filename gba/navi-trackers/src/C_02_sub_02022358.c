/* identical to C_00_sub_020223AC (matched), with its names changed by decompdecomp */
extern u8 D_03003950[], D_03002FF0[];
extern u16 D_03001872[];
void C_02_sub_02025CD4(void);
void C_02_sub_02025CC8(const void *,void *,u32);
void C_02_sub_02022358(void) { vu16 zero; C_02_sub_02025CD4(); zero=0; C_02_sub_02025CC8((void *)&zero,D_03001872,0x01000200); C_02_sub_02025CC8(D_03001872,(void *)0x05000000,0x100); }
