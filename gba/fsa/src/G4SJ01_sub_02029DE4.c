/* identical to G4SE01_sub_02029DF0 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02029C88(int,int);
void G4SE01_sub_02029CE4(int,int);


void G4SJ01_sub_02029DE4(int p,int a,int b,int c,int d){
 int q=!(p&31)?p-994:p-2;
 G4SJ01_sub_02029C88(q,a); G4SJ01_sub_02029C88(p,b);
 if (!((p+2)&31)) q=p+994; else q=p+2;
 G4SJ01_sub_02029C88(q,c);
 if (!((q+2)&31)) q=q+994; else q=q+2;
 G4SJ01_sub_02029C88(q,d);
}
