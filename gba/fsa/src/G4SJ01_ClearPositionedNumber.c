extern u16 gFixedNumberTilemap[],gClientState[];

void G4SJ01_ClearPositionedNumber(void){
 if(gClientState[19]!=30){
  ((u16*)0x0600A800)[gClientState[19]]=0;
  ((u16*)0x0600A840)[gClientState[19]]=0;
  ((u16*)0x0600A802)[gClientState[19]]=0;
  ((u16*)0x0600A842)[gClientState[19]]=0;
  gClientState[19]=30;
 }
}
