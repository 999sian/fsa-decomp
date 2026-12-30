void G4SP01_sub_02025FA0(void){
 u16 keys=*(vu16*)0x4000130 ^ 0x3ff;
 *(u16*)0x3002564=keys & ~*(u16*)0x3001740;
 *(u16*)0x3001740=keys;
}
