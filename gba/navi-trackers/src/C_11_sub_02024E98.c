/* identical to C_00_sub_02024EA8 (matched), with its names changed by decompdecomp */
extern struct {u16 state,phase,pad[2],offset;u8 rest[56],flag,end[9];} D_03003950[];
extern struct {u8 pad[256];u16 offset;u8 rest[322],flag,end[19];} D_03002FF0[];
extern struct {u8 pad[2048];u16 flags;u8 rest[0x1031],id;} D_03000C60;
extern void (*D_0202CC6C[])(u16);
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
#define S D_03003950[i]
#define P D_03002FF0[i]
#define G D_03000C60
void C_00_sub_02024F3C(u16 i){C_00_sub_02025F7C(i,D_0202CC6C[S.phase]);}
void C_00_sub_02024EF8(u16 i){S.phase++;if(i==G.id)C_00_sub_02025F80(27,0,D_0203E008);}
void C_11_sub_02024E98(u16 i){P.offset+=48;S.offset-=48;if(P.offset>=256){S.phase++;P.offset=256;S.offset=0xff00;}}
void C_00_sub_02024E38(u16 i){S.flag=0;S.state=0;S.phase=0;P.flag=0;if(i==G.id && (G.flags&256))G.flags^=256;}
