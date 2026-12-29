extern C00Effect D_03004530[];
extern u8 D_020282B2[],D_0202829C[],D_020282A8[];
void C_00_sub_02018274(u16 i){
 C00Effect *p=&D_03004530[i];
 if(!p->timer){
  u32 n=(u16)(p->b[1]+1);
  if(n>6) p->active=0;
  else{
   u32 frame;
   p->b[1]=0;
   frame=D_0202829C[n];
   if(frame<128) p->count=frame;
   p->timer=D_020282A8[n];
  }
 }
}
