/* identical to G4SE01_sub_02029D34 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02029C88(int,int);
void G4SJ01_sub_02029CD8(int,int);
void G4SJ01_sub_02029D28(int p,int a,int b,int layer){
 if(!layer){G4SJ01_sub_02029C88(p,a); G4SJ01_sub_02029C88((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SJ01_sub_02029CD8(p,a); G4SJ01_sub_02029CD8((((p+2)&31)==0 ? p+994 : p+2),b);}
}

void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=!(p&31)?p-994:p-2;
 G4SJ01_sub_02029C88(q,a); G4SJ01_sub_02029C88(p,b);
 q=(((p+2)&31)==0 ? p+994 : p+2); G4SJ01_sub_02029C88(q,c);
 q=(((q+2)&31)==0 ? q+994 : q+2); G4SJ01_sub_02029C88(q,d);
}
