/* identical to C_00_sub_0202094C (matched), with its names changed by decompdecomp */
extern u8 D_03000C60[],D_03002FF0[];
struct Queue {u8 pad[48];u32 words[64];u8 gap[287];u8 pos;};
extern struct Queue D_03002D80;
#define SEND(x) D_03002D80.words[D_03002D80.pos]=(x); D_03002D80.pos=(D_03002D80.pos+2)&63
void C_00_sub_02020938(void){}
void C_01_sub_0202093C(u32 id,u32 a,u32 b){
 if(id==D_03000C60[0x1833]){u32 cmd=0xd0000; cmd|=a<<8; cmd|=b; SEND(cmd);}
}
void C_00_sub_02020900(u16 i){
 u32 cmd=0x20000; cmd|=D_03002FF0[i*600+0x219]; SEND(cmd);
}
void C_00_sub_02020A00(u32 a,u32 mask,u8 *p){*p=a&mask;}
