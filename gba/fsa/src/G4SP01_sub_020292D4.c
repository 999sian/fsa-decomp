/* identical to G4SE01_sub_0202A074 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int,int);
void G4SP01_sub_020292D4(int x,int a,int b,int c,int d,int e,int f){
 int y;
 if((x&31)==0)y=x-994; else y=x-2;
 G4SP01_sub_02028EF4(y,a);
 G4SP01_sub_02028EF4(x,b);
 if(((x+2)&31)==0)y=x+994; else y=x+2;
 G4SP01_sub_02028EF4(y,c);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SP01_sub_02028EF4(y,d);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SP01_sub_02028EF4(y,e);
 if(((y+2)&31)==0)y+=994; else y+=2;
 G4SP01_sub_02028EF4(y,f);
}
