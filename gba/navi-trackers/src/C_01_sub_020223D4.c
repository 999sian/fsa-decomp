/* identical to C_00_sub_020223E4 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[], D_03002FF0[];
extern u16 D_03001872[];
void C_00_sub_02025F58(void);
void C_00_CpuSet(const void *,void *,u32);
void C_01_sub_020223D4(void) { D_03003950[0x22C5]=0; }
void C_00_sub_020223F8(void) {  }
void C_00_sub_020223FC(void) { D_03003950[0x22CA]=1;
    D_03002FF0[0x221] = D_03003950[0x2296];
    D_03002FF0[0x479] = D_03003950[0x2297];
    D_03002FF0[0x6D1] = D_03003950[0x2298];
    D_03002FF0[0x929] = D_03003950[0x2299]; }
void C_00_sub_020223AC(void) { u16 zero; C_00_sub_02025F58(); zero=0; C_00_CpuSet(&zero,D_03001872,0x01000200); C_00_CpuSet(D_03001872,(void *)0x05000000,0x100); }
