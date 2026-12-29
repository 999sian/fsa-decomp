/* identical to G4SE01_sub_02029D34 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int,int);
void G4SP01_sub_02028F44(int,int);
void G4SP01_sub_02028F94(int p,int a,int b,int layer){
 if(!layer){G4SP01_sub_02028EF4(p,a); G4SP01_sub_02028EF4((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SP01_sub_02028F44(p,a); G4SP01_sub_02028F44((((p+2)&31)==0 ? p+994 : p+2),b);}
}

void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=!(p&31)?p-994:p-2;
 G4SP01_sub_02028EF4(q,a); G4SP01_sub_02028EF4(p,b);
 q=(((p+2)&31)==0 ? p+994 : p+2); G4SP01_sub_02028EF4(q,c);
 q=(((q+2)&31)==0 ? q+994 : q+2); G4SP01_sub_02028EF4(q,d);
}
