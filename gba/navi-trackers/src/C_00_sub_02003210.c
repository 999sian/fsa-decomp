extern u8 D_03003950[], D_03002FF0[];
extern void (*D_02026198[])(void);
void C_00_sub_02003210(void){
    void (**table)(void)=D_02026198;
    u8 *base=D_03002FF0;
    u8 *state=D_03003950;
    u8 *entry=base+600*state[0x2287];
    C_00_CallViaR0(table[entry[0x1c4]]);
}
