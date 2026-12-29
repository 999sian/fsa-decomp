/* identical to L_01_sub_0203ED24 (matched), with its names changed by decompdecomp */
struct Mod {u32 unk;u8 mode,delay,x,timer;s16 a,value;u16 phase;s16 result;};
void L_07_sub_0203EE8C(struct Mod*p){int z=0;p->timer=p->delay;p->a=z;p->phase=z;p->value=z;p->result=0;}
int L_01_sub_0203ED34(struct Mod*p){return p->result;}
void L_01_sub_0203ED38(void){}
int L_01_sub_0203ED3C(struct Mod*p){int v=0,t=p->phase>>7;switch(p->mode){case 0:if(t<64)v=t*4;else if(t<192)v=256-(t-64)*4;else v=t*4-1024;break;case 1:v=t<128?256:-256;break;}p->value=v;return v;}
