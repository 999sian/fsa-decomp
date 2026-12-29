void G4SJ01_sub_020264BC(void){
 u16 *p=(u16*)0x600a000;
 
 extern u32 D_03003CA0[];
 u32 zero;
 for(;p<=(u16*)0x600ffff;p++)*p=0;
 zero=0;
 G4SJ01_sub_0202F3E8(&zero,D_03003CA0,0x1000200);
}
