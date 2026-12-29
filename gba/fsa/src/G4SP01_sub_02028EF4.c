/* identical to G4SE01_sub_02029C94 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028EF4(int p,int t){
 ((u16*)0x203e000)[p]=((u16 (*)[4])0x203c000)[t][0];
 ((u16*)0x203e002)[p]=((u16 (*)[4])0x203c000)[t][1];
 ((u16*)0x203e040)[p]=((u16 (*)[4])0x203c000)[t][2];
 ((u16*)0x203e042)[p]=((u16 (*)[4])0x203c000)[t][3];
}
void G4SE01_sub_02029CE4(int,int);
void G4SE01_sub_02029D34(int p,int a,int b,int layer){
 if(!layer){G4SP01_sub_02028EF4(p,a); G4SP01_sub_02028EF4(((p+2)&31 ? p+2 : p+994),b);}
 else {G4SE01_sub_02029CE4(p,a); G4SE01_sub_02029CE4(((p+2)&31 ? p+2 : p+994),b);}
}
void G4SE01_sub_02029D8C(int p,int a,int b,int layer){
 if(!layer){G4SP01_sub_02028EF4(p,a); G4SP01_sub_02028EF4(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
 else {G4SE01_sub_02029CE4(p,a); G4SE01_sub_02029CE4(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
}
void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=(p&31)?p-2:p-994;
 G4SP01_sub_02028EF4(q,a); G4SP01_sub_02028EF4(p,b);
 q=((p+2)&31 ? p+2 : p+994); G4SP01_sub_02028EF4(q,c);
 q=((q+2)&31 ? q+2 : q+994); G4SP01_sub_02028EF4(q,d);
}
