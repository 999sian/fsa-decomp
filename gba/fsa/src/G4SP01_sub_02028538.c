/* identical to G4SJ01_sub_020292D4 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028538(void){
 u16 *tiles=(u16*)0x203c000;
 u16 *src;
 int j=0,i;
 i=0;
 src=(u16*)0x2007000;
 for(;i<1024;i++){
  u16 k=*src * 4;
  ((u16*)0x2031000)[j]=tiles[k+0];
  ((u16*)0x2031002)[j]=tiles[k+1];
  ((u16*)0x2031040)[j]=tiles[k+2];
  ((u16*)0x2031042)[j]=tiles[k+3];
  j+=2;
  if(!(j&31)) j+=32;
  src++;
 }
}
