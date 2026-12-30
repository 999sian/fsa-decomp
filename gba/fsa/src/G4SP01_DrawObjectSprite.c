struct Packed { unsigned a:8,index:9,id:10,type:3,b:1,mode:2; } __attribute__((packed, aligned(4)));
extern u8 gClientState[], D_02018C00[], D_02020800[];
void G4SP01_sub_020274B4(struct Packed *,u8 *,int);
void G4SP01_AppendSpriteFrameToOam(struct Packed *);
void G4SP01_DrawObjectSprite(struct Packed *p){
 int t=p->type;
 if(t<=1){
  if((gClientState[50]==1 || (gClientState[72]&128)) && p->id>893)
   G4SP01_sub_020274B4(p,D_02018C00,1);
  else G4SP01_sub_020274B4(p,D_02018C00,0);
 }else if(t>2){
  G4SP01_AppendSpriteFrameToOam(p);
  p->index=384;
 }else{
  if(p->id&512){
   p->mode=2;
   p->id &= 511;
  }
  G4SP01_sub_020274B4(p,D_02020800,0);
  if(p->id<=68)p->index=384;
 }
}
