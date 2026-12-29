#define CROSSES(x) (((x)&0x400)!=(((x)+64)&0x400))
void G4SE01_sub_02029FA4(u32 base,u32 a,u32 b,u32 c,u32 d,u32 e,u32 f){
u32 pos;
G4SE01_sub_02029C94(base,a);
if(CROSSES(base))pos=base+0x440;else pos=base+64;
G4SE01_sub_02029C94(pos,b);
if(CROSSES(base))pos+=0x440;else pos+=64;
G4SE01_sub_02029C94(pos,c);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SE01_sub_02029C94(pos,d);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SE01_sub_02029C94(pos,e);
if(CROSSES(pos))pos+=0x440;else pos+=64;
G4SE01_sub_02029C94(pos,f);
}
