/* identical to G4SE01_sub_0202A124 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int,int);
void G4SP01_sub_02029384(int x,int a,int b,int c,int d,int e,int f){
 int y;
 if((x&1024)!=((x-64)&1024))y=x-1088;else y=x-64;
 G4SP01_sub_02028EF4(y,a);
 G4SP01_sub_02028EF4(x,b);
 if((x&1024)!=((x+64)&1024))y=x+1088;else y=x+64;
 G4SP01_sub_02028EF4(y,c);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SP01_sub_02028EF4(y,d);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SP01_sub_02028EF4(y,e);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SP01_sub_02028EF4(y,f);
}
