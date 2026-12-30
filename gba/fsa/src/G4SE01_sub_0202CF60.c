s16 G4SE01_sub_0202CF3C(void);
void G4SE01_sub_0202E964(u16,s16);
extern u16 D_020300E0[];
void G4SE01_sub_0202CF60(void){
 s16 i=G4SE01_sub_0202CF3C();
 if(i>=0 && D_020300E0[i]&256) G4SE01_sub_0202E964(4,0);
}
