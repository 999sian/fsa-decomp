void G4SE01_sub_02029E60(int x,int a,int b,int c,int d){
 int y;
 if((x&0x400)!=((x-64)&0x400))y=x-0x440;
 else y=x-64;
 G4SE01_sub_02029C94(y,a);
 G4SE01_sub_02029C94(x,b);
 if((x&0x400)!=((x+64)&0x400))y=x+0x440;
 else y=x+64;
 G4SE01_sub_02029C94(y,c);
 if((y&0x400)!=((y+64)&0x400))y+=0x440;
 else y+=64;
 G4SE01_sub_02029C94(y,d);
}
