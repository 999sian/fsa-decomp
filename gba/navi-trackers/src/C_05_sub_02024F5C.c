/* identical to C_02_sub_02024F6C (matched), with its names changed by decompdecomp */
extern void C_02_sub_02024F00(u16);
extern struct {u8 pad[580],flag,tail[19];} D_03002FF0[];
extern struct {u8 pad[2048];u16 flags;u8 gap[0x1031],index;} D_03000C60;
void C_05_sub_02024F5C(u16*p){int z=0;p[0]=1;p[1]=z;p[7]=z;}
void C_02_sub_02024F78(u16*p,u16 i){if(++p[7]>10){p[1]++;C_02_sub_02024F00(i);}}
void C_02_sub_02024E04(u16*p,u16 i){((u8*)p)[66]=0;p[0]=0;p[1]=0;D_03002FF0[i].flag=0;if(i==D_03000C60.index&&(D_03000C60.flags&256))D_03000C60.flags^=256;}
void C_02_sub_02024DE4(u16*p){if(++p[7]>=96){p[7]=0;p[0]=3;}}
