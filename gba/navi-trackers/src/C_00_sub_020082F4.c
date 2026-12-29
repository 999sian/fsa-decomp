extern u8 D_03003950[];
extern C00Actor D_03002FF0[];
extern void (*D_020262D8[])(void);
void C_00_CallViaR0(void (*)(void));
void C_00_sub_020082F4(void){
 u8 i=D_03003950[0x2287];
 C_00_CallViaR0(D_020262D8[D_03002FF0[i].unk1C3]);
 C_08_sub_0201ED90(i);C_08_sub_0201CFCC();C_08_sub_0201DEC0(i);C_00_sub_0201F634(i);
 C_00_sub_02023914();C_08_sub_0201C87C();C_00_sub_02024CF8();C_00_sub_0201F6F0(i);
}
