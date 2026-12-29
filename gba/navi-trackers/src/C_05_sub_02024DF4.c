/* identical to C_02_sub_02024E04 (matched), with its names changed by decompdecomp */
extern void C_02_sub_02024F00(u16);
extern struct {u8 pad[580],flag,tail[19];} D_03002FF0[];
extern struct {u8 pad[2048];u16 flags;u8 gap[0x1031],index;} D_03000C60;
void C_05_sub_02024DF4(struct P {u16 a,b;u8 pad[62],c;} *p,u16 i){p->c=0;p->a=0;p->b=0;D_03002FF0[i].flag=0;if(i==D_03000C60.index&&(D_03000C60.flags&256))D_03000C60.flags^=256;}
