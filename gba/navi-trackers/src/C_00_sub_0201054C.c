extern NTPlayerRecord D_03002FF0[];
extern struct {u8 pad[0x1a84];u16 saved;u8 gap[0x2287-0x1a86];u8 id;} D_03003950;
extern u8 D_03000C60[];
extern void (*D_02026E9C[])(void);
void C_00_sub_02010584(void){
 u16 state=D_03002FF0[D_03003950.id].state;
 if(state<=6 && D_03003950.id==D_03000C60[0x1833])
  C_00_CallViaR0(D_02026E9C[state]);
}
void C_00_sub_02010570(void){}
void C_00_sub_02010550(void){
 D_03003950.saved=D_03002FF0[D_03003950.id].state;
}
void C_00_sub_0201054C(void){}
