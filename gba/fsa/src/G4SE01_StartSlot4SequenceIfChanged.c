extern u8 D_03000002,D_020300E0[];
extern s16 D_03000000;
#define status D_03000002
#define value D_03000000

void G4SE01_StartSlot4SequenceIfChanged(u16 id){if((s16)G4SE01_sub_0202CF3C()!=id){G4SE01_sub_0202E88C(4,D_020300E0[id*2]);G4SE01_sub_0202CF04(id);}}
