/* identical to C_00_sub_0201432C (matched), with its names changed by decompdecomp */
extern u8 D_03000C60[],D_020271C9[],D_02027179[];
void C_00_EnqueueRepeatedValue(u32,u32,u32);
extern union State {u8 b[9000];u16 h[4500];} D_03003950;
#define G D_03003950.b
#define H(i) D_03003950.h[(i)/2]

struct Obj {u16 pad[19],flag,a[37],value,b[3],timer,c[2],pending,d[3],state;};
void C_00_sub_02014380(struct Obj *p){
 if(H(0x21ea)){p->pending=H(0x21ea);H(0x21ea)=0;}
 if(p->state<=5 && p->pending){p->state=10;p->flag=1;}
}
void C_01_sub_0201431C(struct Obj *p){
 if(G[0x22f9] && p->state<=5){
 if(G[0x22f5]){G[0x22f9]=0;return;}
 p->state=11;p->value=G[0x22f9];G[0x22f9]=0;p->timer=0;}
}
int C_00_sub_020142A0(void){
 if(!G[0x22f6]&&!G[0x22f0]){
 u32 n=H(0x20e6)&15;
 u32 row=D_020271C9[G[0x22f7]]; if(D_02027179[row*16+n]){
 G[0x22b9]=1;C_00_EnqueueRepeatedValue(0x257,D_03000C60[0x1833],1);return 1;}}
 return 0;
}
