void G4SP01_InitSoundDriver(void *);
void G4SP01_sub_0202C1F0(void);
void G4SP01_sub_0202C0D0(void);

extern u8 D_0202F5AC[];
extern u32 G4SP01_gPitchBendFactors[];
extern u16 D_0202F61C[];
s16 G4SP01_sub_0202C19C(void);
void G4SP01_sub_0202DAEC(u16,u8);
void G4SP01_sub_0202C164(u16);
void G4SP01_StartSlot4SequenceIfChanged(u16 i){
 if(G4SP01_sub_0202C19C()!=i){
  G4SP01_sub_0202DAEC(4,D_0202F5AC[2*i]);
  G4SP01_sub_0202C164(i);
 }
}
