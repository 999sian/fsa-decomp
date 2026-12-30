void G4SE01_sub_02029C94(int,int);
void G4SE01_sub_02029CE4(int,int);
void G4SE01_sub_02029D34(int p,int a,int b,int layer){
 if(!layer){G4SE01_sub_02029C94(p,a); G4SE01_sub_02029C94((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SE01_sub_02029CE4(p,a); G4SE01_sub_02029CE4((((p+2)&31)==0 ? p+994 : p+2),b);}
}
