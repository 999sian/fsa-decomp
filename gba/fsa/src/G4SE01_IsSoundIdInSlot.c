extern u32 D_020300E4[];
extern s16 gSoundIdBySlot[];
int G4SE01_IsSoundIdInSlot(u16 i){
 u32 j=(D_020300E4[i]&0xff0000)>>16;
 return gSoundIdBySlot[j]==i;
}
