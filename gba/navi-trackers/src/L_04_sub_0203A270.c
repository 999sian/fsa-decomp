/* identical to L_03_sub_0203A524 (matched), with its names changed by decompdecomp */
extern struct World{u8 pad[0x812];u16 time;u8 gap[52],active[256];} D_03003080;extern u8 D_03002FF0[];
extern u32 D_0203D3E0[];
void L_03_sub_0203A50C(u16*p){L_03_sub_0203ACFC(p,D_0203D3E0[p[23]]);}
#define TIME D_03003080.time
int L_04_sub_0203A270(u8 n){if(n==11&&TIME<300)return 1;if(n&128)return 1;if((n==1||n==3)&&TIME<1800)return 1;if((n==2||n==5||n==6)&&TIME<3600)return 1;return 0;}
void L_03_sub_0203A4E0(u16*p){if(p[27])p[27]--;else{p[19]++;p[27]=8;if(p[19]>7){p[16]=0;p[17]=0;}}}
void L_03_sub_0203A40C(int*p){u16*q=(u16*)p;p[5]-=256;if(p[5]<-1024)p[5]=-1024;p[2]+=p[5];if((s16)(((p[2]+p[1])>>8)-*(u16*)(D_03002FF0+96))<-64){q[16]=0;q[17]=0;D_03003080.active[q[22]]=0;}}
