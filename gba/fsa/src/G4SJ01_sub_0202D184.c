void G4SJ01_sub_0202D55C(void *);
void G4SJ01_sub_0202D310(void);
void G4SJ01_sub_0202D1F0(void);
void G4SJ01_sub_0202D184(void){
 G4SJ01_sub_0202D55C((void*)0x020304CC);
 G4SJ01_sub_0202D310();
 G4SJ01_sub_0202D1F0();
}
s16 G4SJ01_sub_0202D2BC(void);
void G4SJ01_sub_0202EC0C(u16,u8);
void G4SJ01_sub_0202D284(u16);
void G4SJ01_sub_0202D254(u16 i){
 if(G4SJ01_sub_0202D2BC()!=i){
  G4SJ01_sub_0202EC0C(4,((u8*)0x020304E8)[2*i]);
  G4SJ01_sub_0202D284(i);
 }
}
void G4SJ01_sub_0202D5CC(void){}
u32 G4SJ01_sub_0202D728(u8 *p,u8 a,u8 b){
 s16 i=a+48-b;
 if(i<0)i=0; else if(i>=120)i=120;
 if(!*p)return ((u32*)0x020306C0)[i];
 else if(*p==4)return i;
 else return ((u16*)0x02030558)[i];
}
