typedef struct {u8 pad[24]; int x,y; u8 gap[42];u16 keys;u8 gap2[38],dir,state,gap3[4],flag;} Loader;
extern Loader D_03002FF0;
#define g D_03002FF0
extern u8 D_0203D10E[];
extern void (*D_0203D114[])(void);
void L_01_sub_0203ABC0(void (*)(void));
void L_01_sub_02039170(void){
 L_01_sub_0203ABC0(D_0203D114[g.state]);
 L_01_sub_02038E88();
}
void L_01_sub_0203916C(void){}
void L_01_sub_02038FD4(void){
 int a=3,x=g.x,b,y;
 if(x<0){a=2;x=-x;}
 b=1;y=g.y;
 if(y<0){b=0;y=-y;}
 if(y!=x)g.dir=y<x?D_0203D10E[a]:D_0203D10E[b];
}
void L_01_sub_02038F8C(void){
 if(!(g.keys&0xf0)){g.flag=0;g.dir=0;}
 L_01_sub_02038F78();
 L_01_sub_02039A78();
 L_01_sub_02038EA8();
 L_01_sub_02038E88();
 L_01_sub_02039A18();
 L_01_sub_02038E88();
 L_01_sub_02038E2C();
}
