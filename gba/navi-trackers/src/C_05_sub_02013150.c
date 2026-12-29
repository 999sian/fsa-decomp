/* identical to C_00_sub_020131B4 (matched), with its names changed by decompdecomp */
void C_02_sub_02012A2C(u16,u16);
extern u8 D_03003950[], D_021A6F48[];
void C_05_sub_02013150(u16 i){ C_02_sub_02012A2C(i,2); }
void C_00_sub_020131C4(u16 i){
    u8 *p = D_03003950 + i*0xA4;
    p[0x23D] = D_03003950[0xB8 + (*(u16 *)(p+0x1E2)-1)*2];
    *(u16 *)(p+0x210) = D_021A6F48[p[0x23D]>>4];
}
void C_00_sub_020131FC(void){}
void C_00_sub_02013210(void){}
