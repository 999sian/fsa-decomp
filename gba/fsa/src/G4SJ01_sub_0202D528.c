extern u32 D_020304EC[];
extern s16 gSoundIdBySlot[];
int G4SJ01_sub_0202D528(u16 i){
 u32 j=(D_020304EC[i]&0xff0000)>>16;
 return gSoundIdBySlot[j]==i;
}
