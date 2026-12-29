extern u8 D_03003950[], D_03002FF0[];
extern u16 D_03001872[];
void C_00_sub_02025F58(void);
void C_00_CpuSet(const void *,void *,u32);
void C_00_sub_020223AC(void) { vu16 zero; C_00_sub_02025F58(); zero=0; C_00_CpuSet((void *)&zero,D_03001872,0x01000200); C_00_CpuSet(D_03001872,(void *)0x05000000,0x100); }
