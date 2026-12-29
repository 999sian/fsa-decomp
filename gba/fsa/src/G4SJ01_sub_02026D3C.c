/* identical to G4SE01_updateKeys (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02026D3C(void){
 u16 keys=*(vu16*)0x4000130 ^ 0x3ff;
 *(u16*)0x3002564=keys & ~*(u16*)0x3001740;
 *(u16*)0x3001740=keys;
}
