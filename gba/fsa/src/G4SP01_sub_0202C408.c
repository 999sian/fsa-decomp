extern u32 D_0202F5B0[];
extern s16 gSoundIdBySlot[];
int G4SP01_sub_0202C408(u16 i){
 u32 j=(D_0202F5B0[i]&0xff0000)>>16;
 return gSoundIdBySlot[j]==i;
}
