void G4SJ01_ClearBgMapMemory(void){
 u16 *p=(u16*)0x600a000;

 extern u32 gFixedNumberTilemap[];
 u32 zero;
 for(;p<=(u16*)0x600ffff;p++)*p=0;
 zero=0;
 G4SJ01_CpuFastSet(&zero,gFixedNumberTilemap,0x1000200);
}
