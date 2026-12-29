extern u8 D_03000C60[],D_020271C9[],D_02027179[];
void C_00_EnqueueRepeatedValue(u32,u32,u32);
extern union State {u8 b[9000];u16 h[4500];} D_03003950;
#define G D_03003950.b
#define H(i) D_03003950.h[(i)/2]

int C_00_sub_020142A0(void){
 if(!G[0x22f6]&&!G[0x22f0]){
 u32 n=H(0x20e6)&15;
 u32 row=D_020271C9[G[0x22f7]]; row*=16; if(D_02027179[row+n]){
 G[0x22b9]=1;C_00_EnqueueRepeatedValue(0x257,D_03000C60[0x1833],1);return 1;}}
 return 0;
}
