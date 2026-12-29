/* identical to G4SE01_sub_0202CFF8 (matched), with its names changed by decompdecomp */
extern u8 D_03000021,D_03000022,D_03000023,D_03000014[],D_0300001C[];
extern u16 D_03000008[];
int G4SP01_sub_0202DA20(int);
void G4SP01_sub_0202C258(void){
 int i;
 if(D_03000021==1){
  if(++D_03000022>70){D_03000021=0;D_03000022=0;D_03000023=0;}
 }else D_03000022=0;
 for(i=0;i<5;i++){
  if(D_03000014[i])D_03000014[i]=0;
  else if(!G4SP01_sub_0202DA20(i)){D_03000008[i]=0xffff;D_0300001C[i]=0;}
 }
}
