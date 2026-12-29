extern void C_02_sub_02024F00(u16);
extern struct {u8 pad[580],flag,tail[19];} D_03002FF0[];
extern struct {u8 pad[2048];u16 flags;u8 gap[0x1031],index;} D_03000C60;
void C_02_sub_02024F78(u16*p,u16 i){if(++p[7]>10)p[1]++;{C_02_sub_02024F00(i);}}
