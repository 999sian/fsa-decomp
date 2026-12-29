extern C00Effect D_03004530[];
extern u8 D_020282B2[],D_0202829C[],D_020282A8[];
void C_00_sub_020182C4(u16 i){
 C00Effect *p=&D_03004530[i];
 if(!p->timer){
  u16 n=p->b[1];
  n++;
  if(n>6) p->active=0;
  else{
   p->b[1]=n;
   p->count=D_020282B2[n];
   p->timer=6;
  }
 }
}
void C_00_sub_02018274(u16 i){
 C00Effect *p=&D_03004530[i];
 if(!p->timer){
  u16 n=p->b[1]+1;
  if(n>6) p->active=0;
  else{
   p->b[1]=0;
   if(D_0202829C[n]<128) p->count=D_0202829C[n];
   p->timer=D_020282A8[n];
  }
 }
}
