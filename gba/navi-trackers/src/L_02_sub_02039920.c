/* identical to L_01_sub_02039C78 (matched), with its names changed by decompdecomp */
typedef struct {s32 x,y; u8 pad[54]; u16 a,px,py,b; u8 gap[44]; u8 keys,unk,c,d,e,f;} LoaderState;
extern LoaderState D_03002FF0;
extern u8 D_0203D1DC[];
typedef struct {s32 x,y; u8 pad[24]; u16 state,active,h24,h26,h28,h2a,h2c,h2e,h30,h32,h34,h36; u8 rest[20];} LoaderObj;
extern LoaderObj D_03003080[];
extern u32 D_0203E008;
void L_02_sub_02039788(void);
void L_01_sub_02039A38(u16);
void L_01_sub_02039CAC(u16,u16,int);
void L_01_sub_02039D40(u16,u16);
void L_01_sub_0203A888(void);
void L_01_sub_0203ABC8(int,int,u32);
void L_02_sub_02039920(void){
 LoaderState *p=&D_03002FF0;
 p->px=p->x>>8;
 p->py=p->y>>8;
 p->b=p->d;
 p->a=p->c;
 L_02_sub_02039788();
}
void L_01_sub_02039E40(void){
 u8 i;
 for(i=0;i<24;i++){
  if(D_03003080[i].active==1){
   D_03003080[i].h2a=0;
   D_03003080[i].h2c=0;
   L_01_sub_02039CAC(D_03003080[i].x>>12,D_03003080[i].y>>12,1);
  }
 }
 L_01_sub_0203A888();
 L_01_sub_0203ABC8(63,0,D_0203E008);
}
void L_01_sub_02039A78(void){
 u16 i;
 u8 keys;
 D_03002FF0.e=0;
 D_03002FF0.f=0;
 keys=D_03002FF0.keys;
 if((keys&12)&&(keys&3)){
  for(i=0;i<4;i++) if(keys==D_0203D1DC[i]){
   L_01_sub_02039A38(i);
   break;
  }
 }
}
void L_01_sub_02039E98(void){
 u8 i;
 for(i=0;i<24;i++){
  if(D_03003080[i].active==1){
   D_03003080[i].h2e=1;
   D_03003080[i].h26=0;
   D_03003080[i].h36=8;
   L_01_sub_02039D40(D_03003080[i].x>>12,D_03003080[i].y>>12);
  }else{
   D_03003080[i].state=0;
   D_03003080[i].active=0;
  }
 }
 L_01_sub_0203ABC8(63,0,D_0203E008);
}
