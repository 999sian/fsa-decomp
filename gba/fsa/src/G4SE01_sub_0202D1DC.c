typedef struct {u8 a,b;u16 c,d;u8 e,f;} State;
void G4SE01_sub_0202D264(void);

void G4SE01_sub_0202D1DC(u32 a){
 *(u32*)0x3000294=a;
 *(vu8*)0x4000084=0;
 *(vu8*)0x4000084=128;
 *(vu16*)0x4000080=0xff77;
 *(vu8*)0x4000082=14;
 *(vu16*)0x4000088=(*(vu16*)0x4000088&0x3fff)|0x4000;
 *(vu16*)0x4000060=8;
 *(vu16*)0x4000062=0xf000;
 G4SE01_sub_0202E7FC(); G4SE01_sub_0202D264(); G4SE01_sub_0202D35C(); G4SE01_sub_0202DE70(); G4SE01_sub_0202E4DC();
}
