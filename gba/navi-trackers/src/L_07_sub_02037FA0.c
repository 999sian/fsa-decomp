extern struct P {int x,y,z,a,b,c,v,w,h,dx,dy;u8 pad[12];u16 flags;u8 gap[34],dir,g[5],state;} D_03002EF0;
#define p D_03002EF0
extern const u8 D_0203CD5A[];
void L_07_sub_02037F48(void){p.a=p.x;p.b=p.y;}
void L_07_sub_02037E64(void){p.dx=(p.x>>8)-(p.a>>8);p.dy=(p.y>>8)-(p.b>>8);}
void L_07_sub_02037F58(void){u8 d=(p.flags>>4)&15;if(!d)p.state=0;p.dir=d;L_07_sub_02037DD0();L_07_sub_02037F48();L_07_sub_02038A58();L_07_sub_02037E84();L_07_sub_02037E64();L_07_sub_020389FC();L_07_sub_02037E64();L_07_sub_02037E0C();}
void L_07_sub_02037FA0(void){int x,y,a,b;a=3;x=p.v;if(x<0){a=2;x=-x;}b=1;y=p.w;if(y<0){b=0;y=-y;}if(y==x)return;if(y<x)p.dir=D_0203CD5A[a];else p.dir=D_0203CD5A[b];}
