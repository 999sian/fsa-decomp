/* identical to C_00_sub_02018308 (matched), with its names changed by decompdecomp */
extern C00Effect D_03004530[];
extern u8 D_020282B2[],D_0202829C[],D_020282A8[];
typedef struct {s32 x,y;u8 rest[156];} ObjPos;
extern struct {u8 pad[0x1ac]; ObjPos objects[8]; u8 gap[0x1aa4-0x1ac-8*164];u16 x,unused,y;u8 tail[0x2287-0x1aaa];u8 id;} D_03003950;
extern NTPlayerRecord D_03002FF0[];
void C_01_sub_0201839C(u16,u16);
void C_00_sub_020182C4(u16 i){
 C00Effect *p=&D_03004530[i];
 if(!p->timer){
  u16 n=p->count+1;
  if(n>6) p->active=0;
  else{
   p->count=n;
   p->c[0]=D_020282B2[n];
   p->timer=6;
  }
 }
}
void C_01_sub_020182F8(u16 a,u16 b,u16 i){
 D_03003950.x=D_03003950.objects[i].x>>8;
 D_03003950.y=D_03003950.objects[i].y>>8;
 C_01_sub_0201839C(a,b);
}
void C_00_sub_02018274(u16 i){
 C00Effect *p=&D_03004530[i];
 if(!p->timer){
  u16 n=p->count+1;
  if(n>6) p->active=0;
  else{
   p->count=0;
   if(D_0202829C[n]<128) p->c[0]=D_0202829C[n];
   p->timer=D_020282A8[n];
  }
 }
}
void C_00_sub_02018354(u16 a,u16 b){
 u8 i=D_03003950.id;
 D_03003950.x=D_03002FF0[i].x>>8;
 D_03003950.y=D_03002FF0[i].y>>8;
 C_01_sub_0201839C(a,b);
}
