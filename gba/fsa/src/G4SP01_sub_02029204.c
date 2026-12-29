/* identical to G4SE01_sub_02029FA4 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int,int);
#define CROSSES(x) (((x)&0x400)!=(((x)+64)&0x400))
void G4SP01_sub_02029204(u32 base,u32 a,u32 b,u32 c,u32 d,u32 e,u32 f){
u32 pos;
G4SP01_sub_02028EF4(base,a);
if(CROSSES(base))pos=base+0x440;else pos=base+64;
G4SP01_sub_02028EF4(pos,b);
if(CROSSES(base))pos+=0x440;else pos+=64;
G4SP01_sub_02028EF4(pos,c);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SP01_sub_02028EF4(pos,d);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SP01_sub_02028EF4(pos,e);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SP01_sub_02028EF4(pos,f);
}
