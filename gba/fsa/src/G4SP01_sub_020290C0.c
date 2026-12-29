/* identical to G4SE01_sub_02029E60 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int,int);
void G4SP01_sub_020290C0(int x,int a,int b,int c,int d){
 int y;
 if((x&0x400)!=((x-64)&0x400))y=x-0x440;
 else y=x-64;
 G4SP01_sub_02028EF4(y,a);
 G4SP01_sub_02028EF4(x,b);
 if((x&0x400)!=((x+64)&0x400))y=x+0x440;
 else y=x+64;
 G4SP01_sub_02028EF4(y,c);
 if((y&0x400)!=((y+64)&0x400))y+=0x440;
 else y+=64;
 G4SP01_sub_02028EF4(y,d);
}
