extern u8 D_020304E8[];
extern u32 G4SJ01_gSemitoneRatios[];
extern u16 D_02030558[];
s16 G4SJ01_sub_0202D2BC(void);
void G4SJ01_sub_0202EC0C(u16,u8);
void G4SJ01_sub_0202D284(u16);
void G4SJ01_StartSlot4SequenceIfChanged(u16 i){
 if(G4SJ01_sub_0202D2BC()!=i){
  G4SJ01_sub_0202EC0C(4,D_020304E8[2*i]);
  G4SJ01_sub_0202D284(i);
 }
}
