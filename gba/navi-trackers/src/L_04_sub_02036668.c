/* identical to L_01_sub_02036610 (matched), with its names changed by decompdecomp */
extern struct {u8 pad[0x766];u16 pending;u8 gap[177],state,gap2[6],flags,ready;} D_03003080;
extern struct {u8 pad[48];u32 a[64];u16 b[64][2];u8 gap[31],write,unk,end,read;} D_03002D80;
void L_01_sub_0203AB94(void*,void*,u32);
void L_01_sub_0203AB98(void*,void*);
void L_01_sub_0203AB9C(void*,void*);
void L_01_sub_02035B34(void){
u16 zero;
L_01_sub_0203AB9C((void*)0x0203C330,(void*)0x0202C000);
zero=0;
L_01_sub_0203AB94(&zero,(void*)0x0600B000,0x01000400);
L_01_sub_0203AB94((void*)0x0202CD00,(void*)0x0600B500,256);
L_01_sub_0203AB94((void*)0x0202C000,(void*)0x0600B800,1024);
L_01_sub_0203AB94((void*)0x0202D000,(void*)0x0600C000,1024);
L_01_sub_0203AB94((void*)0x0202D800,(void*)0x0600C800,1024);
L_01_sub_0203AB9C((void*)0x0203C094,(void*)0x03004100);
L_01_sub_0203AB98((void*)0x0203B378,(void*)0x06008000);
L_01_sub_0203AB98((void*)0x0203CBBC,(void*)0x0600A000);
L_01_sub_0203573C();}
void L_01_sub_02035AF4(void){
L_01_sub_02038CD0();if((D_03003080.flags&1)&&D_03003080.ready){D_03003080.state=3;L_01_sub_020356DC();}}
u16 L_01_sub_020365B0(void){
u16 v;if(D_03003080.pending){v=D_03003080.pending;D_03003080.pending=0;return v;}
if(D_03002D80.read!=D_03002D80.end){u8 i=D_03002D80.read;v=D_03002D80.b[i][0];D_03002D80.read=(i+1)&63;return v;}return 0;}
void L_04_sub_02036668(u16 a,u16 b,u16 c,u16 d){
D_03002D80.a[D_03002D80.write]=a|((u32)b<<16);
D_03002D80.a[D_03002D80.write+1]=c|((u32)d<<16);
D_03002D80.write=(D_03002D80.write+2)&31;}
