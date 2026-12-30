void G4SE01_sub_02029C94(int p,int t);
void G4SE01_sub_02029CE4(int,int);

void G4SE01_sub_02029D8C(int p,int a,int b,int layer){
 if(!layer){G4SE01_sub_02029C94(p,a); G4SE01_sub_02029C94(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
 else {G4SE01_sub_02029CE4(p,a); G4SE01_sub_02029CE4(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
}
