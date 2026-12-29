/* identical to L_01_sub_02038E88 (matched), with its names changed by decompdecomp */
typedef struct {int x,y,z,px,py,pz,vx,vy,t,dx,dy;u8 pad[16];u16 timer;u8 gap[52],dir,a,b,frame;} Motion;
extern Motion D_03002FF0;
#define g D_03002FF0
extern u8 D_0203D104[];
void L_01_sub_02038E2C(void){
 if(g.dir){
 if(++g.timer>=D_0203D104[g.frame]){
 g.timer=0;if(++g.frame>7)g.frame=0;
 }
 L_01_sub_02038D9C();
 }else g.frame=0;
}
void L_04_sub_02039008(void){
 g.dx=(g.x>>8)-(g.px>>8);
 g.dy=(g.y>>8)-(g.py>>8);
}
void L_01_sub_02038F78(void){
 g.px=g.x;g.py=g.y;g.pz=g.z;
}
typedef struct {u16 pad[16],active,type,rest[20];} Item;
extern Item D_03003080[];
extern void (*D_0203AE04[])(Item*);
void L_01_sub_02038CD0(void){
 Item *p=D_03003080,*end=p+24;
 for(;p<end;p++)if(p->active)L_01_sub_0203ABC4(p,D_0203AE04[p->type-1]);
 L_01_sub_02037F0C();
}
