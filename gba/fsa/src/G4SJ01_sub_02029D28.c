void G4SJ01_sub_02029C88(int,int);
void G4SJ01_sub_02029CD8(int,int);
void G4SJ01_sub_02029D28(int p,int a,int b,int layer){
 if(!layer){G4SJ01_sub_02029C88(p,a); G4SJ01_sub_02029C88((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SJ01_sub_02029CD8(p,a); G4SJ01_sub_02029CD8((((p+2)&31)==0 ? p+994 : p+2),b);}
}
