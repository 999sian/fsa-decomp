/* identical to G4SE01_sub_02029EF4 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02029C88(int,int);
void G4SJ01_sub_02029EE8(int x,int a,int b,int c,int d,int e,int f){
 int y;
 G4SJ01_sub_02029C88(x,a);
 if(((x+2)&31)==0)y=x+994; else y=x+2;
 G4SJ01_sub_02029C88(y,b);
 if(((x+2)&31)==0)y+=994; else y+=2;
 G4SJ01_sub_02029C88(y,c);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SJ01_sub_02029C88(y,d);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SJ01_sub_02029C88(y,e);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SJ01_sub_02029C88(y,f);
}
