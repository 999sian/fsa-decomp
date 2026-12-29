void G4SE01_sub_0202A124(int x,int a,int b,int c,int d,int e,int f){
 int y;
 if((x&1024)!=((x-64)&1024))y=x-1088;else y=x-64;
 G4SE01_sub_02029C94(y,a);
 G4SE01_sub_02029C94(x,b);
 if((x&1024)!=((x+64)&1024))y=x+1088;else y=x+64;
 G4SE01_sub_02029C94(y,c);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SE01_sub_02029C94(y,d);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SE01_sub_02029C94(y,e);
 if((y&1024)!=((y+64)&1024))y=y+1088;else y=y+64;
 G4SE01_sub_02029C94(y,f);
}
