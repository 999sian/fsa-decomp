/* identical to G4SE01_sub_0202D1DC (matched), with its names changed by decompdecomp */
typedef struct {u8 a,b;u16 c,d;u8 e,f;} State;
void G4SP01_sub_0202C4C4(void){
 State *s=(State*)0x3000028;
 s->a=0;s->b=0;s->c=0;s->d=0;s->e=0;s->f=48;
}
void G4SE01_sub_0202D24C(void){}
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
int G4SE01_sub_0202D1A8(u16 i){
 u32 j=(((u32*)0x20300e4)[i]&0xff0000)>>16;
 return ((s16*)0x3000008)[j]==i;
}
