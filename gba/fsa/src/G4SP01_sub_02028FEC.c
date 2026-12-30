void G4SP01_sub_02028EF4(int p,int t);
void G4SP01_sub_02028F44(int,int);

void G4SP01_sub_02028FEC(int p,int a,int b,int layer){
 if(!layer){G4SP01_sub_02028EF4(p,a); G4SP01_sub_02028EF4(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
 else {G4SP01_sub_02028F44(p,a); G4SP01_sub_02028F44(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
}
