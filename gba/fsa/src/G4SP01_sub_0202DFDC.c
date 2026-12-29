void G4SP01__call_via_r1(u16*,void (*)(u16*));
u16 *G4SP01_sub_0202DA9C(void);
extern void (*D_0202F60C[])(u16*);
void G4SP01_sub_0202DFDC(void){u16 *p=G4SP01_sub_0202DA9C();while(p){G4SP01__call_via_r1(p,D_0202F60C[*p>>8]);p=G4SP01_sub_0202DA9C();}}
