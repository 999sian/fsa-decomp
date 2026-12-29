/* identical to C_00_sub_02020A58 (matched), with its names changed by decompdecomp */
extern struct Queue {u8 pad[0x30];u32 a[64],b[64];u8 gap[31];u8 write,unk,other;} D_03002D80;
#define Q D_03002D80
extern struct Id {u8 pad[0x1833],id;} D_03000C60;
void C_00_sub_02020A24(u16 a,u16 b){u32 word=0xa0000|(b<<8)|a;Q.a[Q.write]=word;Q.write=(Q.write+2)&63;}
void C_01_sub_02020A48(u16 a,u16 b,u16 c,u16 d){
 Q.a[Q.write]=a|(b<<16);
 Q.a[Q.write+1]=c|(d<<16);
 Q.write=(Q.write+2)&63;
 Q.a[Q.write]=a|(b<<16);
 Q.a[Q.write+1]=c|(d<<16);
 Q.write=(Q.write+2)&63;
}
void C_00_sub_02020AB8(u16 a,u16 b){if(b==D_03000C60.id){Q.b[Q.other]=a;Q.other=(Q.other+1)&63;}}
