/* identical to G4SE01_sub_02028E7C (matched), with its names changed by decompdecomp */
struct Packed { unsigned a:8,index:9,id:10,type:3,b:1,mode:2; } __attribute__((packed, aligned(4)));
extern u8 D_030014F0[], D_02018E00[], D_02021000[];
void G4SJ01_sub_02028250(struct Packed *,u8 *,int);
void G4SJ01_sub_02028B40(struct Packed *);
void G4SJ01_sub_02028E78(struct Packed *p){
 int t=p->type;
 if(t<=1){
  if((D_030014F0[50]==1 || (D_030014F0[72]&128)) && p->id>893)
   G4SJ01_sub_02028250(p,D_02018E00,1);
  else G4SJ01_sub_02028250(p,D_02018E00,0);
 }else if(t>2){
  G4SJ01_sub_02028B40(p);
  p->index=384;
 }else{
  if(p->id&512){
   p->mode=2;
   p->id &= 511;
  }
  G4SJ01_sub_02028250(p,D_02021000,0);
  if(p->id<=68)p->index=384;
 }
}
