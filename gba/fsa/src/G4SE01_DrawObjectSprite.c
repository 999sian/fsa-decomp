struct Packed { unsigned a:8,index:9,id:10,type:3,b:1,mode:2; } __attribute__((packed, aligned(4)));
extern u8 gClientState[], D_02018E00[], D_02021000[];
void G4SE01_AppendObjectSpriteParts(struct Packed *,u8 *,int);
void G4SE01_AppendSpriteFrameToOam(struct Packed *);
void G4SE01_DrawObjectSprite(struct Packed *p){
 int t=p->type;
 if(t<=1){
  if((gClientState[50]==1 || (gClientState[72]&128)) && p->id>893)
   G4SE01_AppendObjectSpriteParts(p,D_02018E00,1);
  else G4SE01_AppendObjectSpriteParts(p,D_02018E00,0);
 }else if(t>2){
  G4SE01_AppendSpriteFrameToOam(p);
  p->index=384;
 }else{
  if(p->id&512){
   p->mode=2;
   p->id &= 511;
  }
  G4SE01_AppendObjectSpriteParts(p,D_02021000,0);
  if(p->id<=68)p->index=384;
 }
}
