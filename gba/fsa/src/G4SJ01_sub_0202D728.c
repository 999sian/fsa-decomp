extern u8 D_020304E8[];
extern u32 D_020306C0[];
extern u16 D_02030558[];
s16 G4SJ01_sub_0202D2BC(void);
void G4SJ01_sub_0202EC0C(u16,u8);
void G4SJ01_sub_0202D284(u16);
void G4SJ01_sub_0202D254(u16 i){
 if(G4SJ01_sub_0202D2BC()!=i){
  G4SJ01_sub_0202EC0C(4,D_020304E8[2*i]);
  G4SJ01_sub_0202D284(i);
 }
}
u32 G4SJ01_sub_0202D728(u8 *p,u8 a,u8 b){
 s16 i=a+48-b;
 if(i<0)i=0; else if(i>=120)i=120;
 if(!*p)return D_020306C0[i];
 else if(*p==4)return i;
 else return D_02030558[i];
}
