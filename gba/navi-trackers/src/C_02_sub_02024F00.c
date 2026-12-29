void C_02_sub_02025CFC();
typedef void (*Action)(C00Slot *,u16);
extern Action D_0202C9A8[];
extern void (*D_0203E008)(int,int);
extern u8 D_03000C60[]; extern C00Slot D_03003950[];
extern u16 D_0202C9B4[];
extern C00Player D_03002FF0[];
void C_02_sub_02024F00(u16 i){
 if(i==D_03000C60[0x1833]){
 C00Slot *base=D_03003950; u16 *p=(u16 *)(base+i);
 u16 frame=p[7]>>2;
 u16 *o=(u16 *)(D_03000C60+8*(*(u16 *)((u8*)D_03003950+0x20dc))++);
 o[0]=(u8)p[3]; o[1]=(p[2]&511)|0x4000; o[2]=D_0202C9B4[frame];
 }}
