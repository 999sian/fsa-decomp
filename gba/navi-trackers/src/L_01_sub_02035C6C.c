extern struct {struct {u16 a[19],x,b[3],y,c[4],z,d[4],w,e[4];} slot[4];u8 gap[0x819-304],state,pad[2],id;} D_03003080;
extern struct {u8 pad[0x115a];u16 color;} D_03000C60;
#define G D_03003080
#define V G.slot[G.id]
void L_01_sub_02038C30(void);
void L_01_sub_02038B0C(void);
void L_01_sub_02038458(u16);
void L_01_sub_02037D4C(int);
u8 L_01_sub_02038A00(void);
void L_01_sub_0203573C(void);
void L_01_sub_0203AB90(void*,void*,u32);
void L_01_sub_02035C6C(void){G.state=7;L_01_sub_02038B0C();V.z=5;L_01_sub_02038458(G.id);L_01_sub_02037D4C(2);if(L_01_sub_02038A00()){V.y=2;V.w=2;V.x=0xffff;D_03000C60.color=0x6b5a;}}
