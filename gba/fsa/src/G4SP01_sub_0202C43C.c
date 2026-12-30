typedef struct {u8 a,b;u16 c,d;u8 e,f;} State;
void G4SP01_sub_0202C4C4(void);

void G4SP01_sub_0202C43C(u32 a){
 *(u32*)0x3000294=a;
 *(vu8*)0x4000084=0;
 *(vu8*)0x4000084=128;
 *(vu16*)0x4000080=0xff77;
 *(vu8*)0x4000082=14;
 *(vu16*)0x4000088=(*(vu16*)0x4000088&0x3fff)|0x4000;
 *(vu16*)0x4000060=8;
 *(vu16*)0x4000062=0xf000;
 G4SP01_sub_0202DA5C(); G4SP01_sub_0202C4C4(); G4SP01_sub_0202C5BC(); G4SP01_sub_0202D0D0(); G4SP01_sub_0202D73C();
}
