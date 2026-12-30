void G4SJ01_sub_02029C88(int p,int t);
void G4SJ01_sub_02029CD8(int,int);

void G4SJ01_sub_02029D80(int p,int a,int b,int layer){
 if(!layer){G4SJ01_sub_02029C88(p,a); G4SJ01_sub_02029C88(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
 else {G4SJ01_sub_02029CD8(p,a); G4SJ01_sub_02029CD8(((p&1024)!=((p+64)&1024)?p+1088:p+64),b);}
}
