extern u32 D_0203D400[];
extern const u8 D_0203D40C[],D_0203D3FC[];
extern struct World{u8 pad[0x772],index,gap[176],data[16];}D_03003080;
extern struct Actor{int x,y;u8 pad[107],state;}D_03002FF0;
void L_03_sub_0203A820(u16*p){L_03_sub_0203ACFC(p,D_0203D400[p[23]]);}
void L_03_sub_0203A838(void){u8 i,*d;int off;L_01_sub_02037D24();off=(D_03003080.index&7)*16;d=D_03003080.data;for(i=0;i<16;i++)*d++=D_0203D40C[off+i];}
void L_03_sub_0203A7CC(u16*p){if(D_03002FF0.x==0x20000){if(p[28])p[28]--;if(!p[28]){p[19]=(p[19]+1)&1;p[28]=D_0203D3FC[p[19]];}}if(D_03002FF0.state==5){p[23]=0;p[19]=0;}}
int L_03_sub_0203A6D8(u32*p){s16 x=(p[0]>>8)+16,y=(p[1]>>8)+18;u16 dx=(D_03002FF0.x>>8)-x+21,dy=(D_03002FF0.y>>8)-y+35;if(dx<26&&dy<24)return 1;return 0;}
