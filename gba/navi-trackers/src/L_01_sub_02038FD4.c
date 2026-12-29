typedef struct {u8 pad[24]; int x,y; u8 gap[42];u16 keys;u8 gap2[38],dir,state,gap3[4],flag;} Loader;
extern Loader D_03002FF0;
#define g D_03002FF0
extern u8 D_0203D10E[];
extern void (*D_0203D114[])(void);
void L_01_sub_0203ABC0(void (*)(void));
void L_01_sub_02038FD4(void){
 int a=3,x=g.x,b,y;
 if(x<0){a=2;x=-x;}
 b=1;y=g.y;
 if(y<0){b=0;y=-y;}
 if(y==x)return; if(y<x)g.dir=D_0203D10E[a];else g.dir=D_0203D10E[b];
}
