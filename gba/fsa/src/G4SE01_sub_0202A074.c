void G4SE01_sub_0202A074(int x,int a,int b,int c,int d,int e,int f){
 int y;
 if((x&31)==0)y=x-994; else y=x-2;
 G4SE01_sub_02029C94(y,a);
 G4SE01_sub_02029C94(x,b);
 if(((x+2)&31)==0)y=x+994; else y=x+2;
 G4SE01_sub_02029C94(y,c);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SE01_sub_02029C94(y,d);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SE01_sub_02029C94(y,e);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SE01_sub_02029C94(y,f);
}
