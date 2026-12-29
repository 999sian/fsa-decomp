extern u8 D_03003950[], D_03002FF0[];
extern void (*D_02026198[])(void);
void C_00_sub_02003210(void){
    u8 *state = D_03003950;
    u8 *entry = D_03002FF0 + state[0x2287]*600;
    D_02026198[entry[0x1c4]]();
}
void C_00_sub_0200320C(void){}
void C_00_sub_02003208(void){}
void C_00_sub_02003204(void){}
