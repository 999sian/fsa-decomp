extern u8 D_0202F70C[];
u8 G4SP01_sub_0202C65C(u16 i){if(i>119)i=119;return D_0202F70C[i];}
s16 G4SP01_sub_0202C19C(void);
void G4SP01_sub_0202DBC4(u16,s16);
extern u16 D_0202F5AC[];
void G4SP01_sub_0202C1C0(void){s16 i=G4SP01_sub_0202C19C();if(i>=0 && D_0202F5AC[i]&256)G4SP01_sub_0202DBC4(4,0);}
u16 *G4SP01_sub_0202DA9C(void);
extern void (*D_0202F60C[])(u16*);
void G4SP01_sub_0202DFDC(void){u16 *p;while((p=G4SP01_sub_0202DA9C()))D_0202F60C[*p>>8](p);}
void G4SP01_sub_0202E3C8(void){}
