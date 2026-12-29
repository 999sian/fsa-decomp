/* identical to G4SE01_sub_0202B0EC (matched), with its names changed by decompdecomp */
extern u16 D_03003CA0[],D_030014F0[];
void G4SJ01_sub_0202B0E0(void){
 D_03003CA0[142]=0; D_03003CA0[174]=0;
 D_03003CA0[143]=0; D_03003CA0[175]=0;
}
void G4SE01_sub_0202B114(void){
 if(D_030014F0[19]!=30){
  ((u16*)0x0600A800)[D_030014F0[19]]=0;
  ((u16*)0x0600A840)[D_030014F0[19]]=0;
  ((u16*)0x0600A802)[D_030014F0[19]]=0;
  ((u16*)0x0600A842)[D_030014F0[19]]=0;
  D_030014F0[19]=30;
 }
}
void G4SE01_sub_0202B718(void){
 u8 *dst=(u8*)0x06006980;
 int i;
 for(i=83;i>=0;i--){
  G4SE01_sub_0202F068((void*)0x02039420,dst,8);
  G4SE01_sub_0202F068((void*)0x02039620,dst+512,8);
  if(((u32)dst&511)==480)dst+=544;
  else dst+=32;
 }
}
void G4SE01_sub_0202BC58(const u32 *src,int x,int y,u8 lower){
 int i=x+28*y+44;
 int offset=(((i&240)<<1)+(i&15))<<5;
 u32 *dst=(u32*)(0x06006000+offset);
 if(lower)dst=(u32*)(0x06006200+offset);
 for(i=7;i>=0;i--) *dst++=*src++;
}
