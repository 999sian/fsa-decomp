
extern u32 D_0202F5B0[];
extern s16 D_03000008[];
int G4SP01_sub_0202C408(u16 i){
 u32 j=(D_0202F5B0[i]&0xff0000)>>16;
 return D_03000008[j]==i;
}
