void G4SP01_sub_02028EF4(int,int);
void G4SP01_sub_02028F44(int,int);
void G4SP01_sub_02028F94(int p,int a,int b,int layer){
 if(!layer){G4SP01_sub_02028EF4(p,a); G4SP01_sub_02028EF4((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SP01_sub_02028F44(p,a); G4SP01_sub_02028F44((((p+2)&31)==0 ? p+994 : p+2),b);}
}
