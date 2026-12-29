/* identical to G4SE01_sub_0202B718 (matched), with its names changed by decompdecomp */
void G4SP01_sub_0202E2C8(const void *, void *, u32);
void G4SP01_sub_0202A978(void){
 u32 dst=0x06006980;
 int i; u32 end=480;
 for(i=83;i>=0;i--){
  G4SP01_sub_0202E2C8((void*)0x02039420,(void*)dst,8);
  G4SP01_sub_0202E2C8((void*)0x02039620,(void*)(dst+512),8);
  if(((u16)dst&511)==end)dst+=544;
  else dst+=32;
 }
}
