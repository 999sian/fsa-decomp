void G4SE01_sub_02029C94(int,int);
void G4SE01_sub_02029CE4(int,int);


void G4SE01_sub_02029DF0(int p,int a,int b,int c,int d){
 int q=!(p&31)?p-994:p-2;
 G4SE01_sub_02029C94(q,a); G4SE01_sub_02029C94(p,b);
 if (!((p+2)&31)) q=p+994; else q=p+2;
 G4SE01_sub_02029C94(q,c);
 if (!((q+2)&31)) q=q+994; else q=q+2;
 G4SE01_sub_02029C94(q,d);
}
