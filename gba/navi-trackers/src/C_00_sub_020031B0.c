extern u8 D_03003950[];
extern C00Record D_03002FF0[];
extern void (*D_02026178[])(void);
void C_00_sub_02008D04(void);
void C_00_sub_02008D34(void);
void C_00_sub_02007D30(void);
void C_00_sub_020031BC(void){
    u8 *state=D_03003950;
    u8 i=state[0x2287];
    C00Record *base=D_03002FF0;
    u16 mode=*(u16 *)((u8 *)&base[i]+0xf8);
    C_00_CallViaR0(D_02026178[mode]);
    C_00_sub_02008D04();
    C_00_sub_02008D34();
    C_00_sub_02007D30();
}
void C_00_sub_020031B8(void){}
void C_00_sub_020031B4(void){}
void C_00_sub_020031B0(void){}
