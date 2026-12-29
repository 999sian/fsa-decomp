/* identical to C_00_sub_02020A24 (matched), with its names changed by decompdecomp */
extern struct Queue {u8 pad[0x30];u32 a[64],b[64];u8 gap[31];u8 write,unk,other;} D_03002D80;
#define Q D_03002D80
extern struct Id {u8 pad[0x1833],id;} D_03000C60;
void C_01_sub_02020A14(u16 a,u16 b){u32 word=0xa0000;word|=b<<8;word|=a;Q.a[Q.write]=word;Q.write=(Q.write+2)&63;}
