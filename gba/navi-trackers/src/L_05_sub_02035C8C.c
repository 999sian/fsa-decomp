/* identical to L_01_sub_02035BE8 (matched), with its names changed by decompdecomp */
extern struct {u16 slot[4][38];u8 gap[0x819-304],state,pad[2],id;} D_03003080;
extern struct {u8 pad[0x115a];u16 color;} D_03000C60;
#define G D_03003080
#define V G.slot[G.id]
void L_01_sub_02038C30(void);
void L_01_sub_02038B0C(void);
void L_01_sub_02038458(u16);
void L_01_sub_02037D4C(int);
u8 L_01_sub_02038A00(void);
void L_01_sub_0203573C(void);
void L_05_sub_0203AA58(void*,void*,u32);
void L_01_sub_02035DAC(void){L_01_sub_02038C30();}
void L_01_sub_02035C6C(void){G.state=7;L_01_sub_02038B0C();V[28]=5;L_01_sub_02038458(G.id);L_01_sub_02037D4C(2);if(L_01_sub_02038A00()){V[23]=2;V[33]=2;V[19]=0xffff;D_03000C60.color=0x6b5a;}}
void L_01_sub_02035C50(void){G.state=6;L_01_sub_0203573C();}
void L_05_sub_02035C8C(void){u16 dst=0,src=0;
while(src<0x2000){
 L_05_sub_0203AA58((u8*)0x06008000+src,(u8*)0x06010000+dst,128);
 L_05_sub_0203AA58((u8*)0x0600a000+src,(u8*)0x06014000+dst,128);
 dst+=1024;src+=512;
}G.state=5;}
