extern u32 D_020300E4[];
extern s16 D_03000008[];
int G4SE01_sub_0202D1A8(u16 i){
 u32 j=(D_020300E4[i]&0xff0000)>>16;
 return D_03000008[j]==i;
}
