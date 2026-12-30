void G4SP01_clearBgMapsAndBuffer(void){
 u16 *p=(u16*)0x600a000;

 extern u32 gFixedNumberTilemap[];
 u32 zero;
 for(;p<=(u16*)0x600ffff;p++)*p=0;
 zero=0;
 G4SP01_CpuFastSet(&zero,gFixedNumberTilemap,0x1000200);
}
