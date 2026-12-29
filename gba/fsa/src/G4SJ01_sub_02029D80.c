/* identical to G4SE01_sub_02029D8C (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02029C88(int p,int t){
 ((u16*)0x203e000)[p]=((u16 (*)[4])0x203c000)[t][0];
 ((u16*)0x203e002)[p]=((u16 (*)[4])0x203c000)[t][1];
 ((u16*)0x203e040)[p]=((u16 (*)[4])0x203c000)[t][2];
 ((u16*)0x203e042)[p]=((u16 (*)[4])0x203c000)[t][3];
}
void G4SJ01_sub_02029CD8(int,int);
void G4SE01_sub_02029D34(int p,int a,int b,int layer){
 if(!layer){G4SJ01_sub_02029C88(p,a); G4SJ01_sub_02029C88(((p+2)&31 ? p+2 : p+994),b);}
 else {G4SJ01_sub_02029CD8(p,a); G4SJ01_sub_02029CD8(((p+2)&31 ? p+2 : p+994),b);}
}
void G4SJ01_sub_02029D80(int p,int a,int b,int layer){
 if(!layer){G4SJ01_sub_02029C88(p,a); G4SJ01_sub_02029C88(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
 else {G4SJ01_sub_02029CD8(p,a); G4SJ01_sub_02029CD8(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
}
void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=(p&31)?p-2:p-994;
 G4SJ01_sub_02029C88(q,a); G4SJ01_sub_02029C88(p,b);
 q=((p+2)&31 ? p+2 : p+994); G4SJ01_sub_02029C88(q,c);
 q=((q+2)&31 ? q+2 : q+994); G4SJ01_sub_02029C88(q,d);
}
