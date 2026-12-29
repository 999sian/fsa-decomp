/* identical to C_00_sub_0201FF2C (matched), with its names changed by decompdecomp */
extern struct Queue {u8 pad[0x30];u32 a[64],b[64];u8 gap[31];volatile u8 write,unk,other;} D_03002D80;
#define Q D_03002D80
extern struct Id {u8 pad[0x1833],id;} D_03000C60;
void C_00_sub_02020A24(u16 a,u16 b){u32 word=0xa0000|(b<<8)|a;Q.a[Q.write]=word;Q.write=(Q.write+2)&63;}
void C_00_sub_02020A58(u16 a,u16 b,u16 c,u16 d){
 Q.a[Q.write]=a|(b<<16);
 Q.a[Q.write+1]=c|(d<<16);
 Q.write=(Q.write+2)&63;
 Q.a[Q.write]=a|(b<<16);
 Q.a[Q.write+1]=c|(d<<16);
 Q.write=(Q.write+2)&63;
}
void C_00_sub_02020AB8(u16 a,u16 b){if(b==D_03000C60.id){Q.b[Q.other]=a;Q.other=(Q.other+1)&63;}}
extern struct Flash {u8 pad[0x21e0];u16 count;u8 gap[0x109],active;} D_03003950;
#define F D_03003950
void C_02_sub_0201FED8(void){
 if(F.active){u32 n=F.count+1;
 if(n>47){F.active=0;n=0;}
 if((n&15)==7)C_02_sub_0201FD9C(0);
 else if((n&15)==15)C_02_sub_0201FD9C(1);
 else if(!n)C_02_sub_0201FD9C(2);
 F.count=n;}
}
