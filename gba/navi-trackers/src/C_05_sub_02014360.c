/* identical to C_00_sub_020143C4 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03000C60[],D_020271C9[],D_02027179[][16];
void C_00_sub_02020B04(u32,u32,u32);
#define G D_03003950
#define H(i) (*(u16 *)(G+(i)))
void C_05_sub_02014360(u16 *p){
 int n=p[12]; if(n){n-=4;if(n<0)n=0;p[12]=n;}
}
void C_00_sub_02014380(u16 *p){
 if(H(0x21ea)){p[64]=H(0x21ea);H(0x21ea)=0;}
 if(p[68]<=5 && p[64]){p[68]=10;p[19]=1;}
}
void C_00_sub_0201432C(u16 *p){
 if(G[0x22f9] && p[68]<=5){
 if(G[0x22f5]){G[0x22f9]=0;return;}
 p[68]=11;p[57]=G[0x22f9];G[0x22f9]=0;p[61]=0;}
}
int C_00_sub_020142A0(void){
 if(!G[0x22f6]&&!G[0x22f0]){
 u32 n=H(0x20e6)&15;
 if(D_02027179[D_020271C9[G[0x22f7]]][n]){
 G[0x22b9]=1;C_00_sub_02020B04(0x257,D_03000C60[0x1833],1);return 1;}}
 return 0;
}
