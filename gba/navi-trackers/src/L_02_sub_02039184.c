typedef struct {int px,py,z,ox,oy,oz; int x,y; u8 gap[42];u16 keys;u8 gap2[38],dir,state,gap3[4],flag;} Loader;
extern Loader D_03002FF0;
#define g D_03002FF0
extern u8 D_0203D1A3[];


void L_02_sub_02039184(void){
 int a=3,x=g.x,b,y;
 if(x<0){a=2;x=-x;}
 b=1;y=g.y;
 if(y<0){b=0;y=-y;}
 if(y==x)return; if(y<x)g.dir=D_0203D1A3[a];else g.dir=D_0203D1A3[b];
}

void L_02_sub_020390FC(void){g.ox=g.px;g.oy=g.py;}
void L_02_sub_0203930C(void){}
void L_02_sub_02038E40(void){if(g.px<0x1000)g.px=0x1000;if(g.px>=0xd000)g.px=0xd000;g.py=0x8800;}
