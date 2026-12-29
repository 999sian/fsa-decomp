void G4SE01_sub_02029C94(int,int);
void G4SE01_sub_02029CE4(int,int);
void G4SE01_sub_02029D34(int p,int a,int b,int layer){
 if(!layer){G4SE01_sub_02029C94(p,a); G4SE01_sub_02029C94((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SE01_sub_02029CE4(p,a); G4SE01_sub_02029CE4((((p+2)&31)==0 ? p+994 : p+2),b);}
}

void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=!(p&31)?p-994:p-2;
 G4SE01_sub_02029C94(q,a); G4SE01_sub_02029C94(p,b);
 q=(((p+2)&31)==0 ? p+994 : p+2); G4SE01_sub_02029C94(q,c);
 q=(((q+2)&31)==0 ? q+994 : q+2); G4SE01_sub_02029C94(q,d);
}
