void G4SJ01_FillVramTilePairs(void){
 u32 dst=0x06006980;
 int i; u32 end=480;
 for(i=83;i>=0;i--){
  G4SJ01_CpuFastSet((void*)0x0203BCA0,(void*)dst,8);
  G4SJ01_CpuFastSet((void*)0x0203BEA0,(void*)(dst+512),8);
  if(((u16)dst&511)==end)dst+=544;
  else dst+=32;
 }
}
