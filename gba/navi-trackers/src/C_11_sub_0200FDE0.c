extern void (*D_02026CC4[])(void);void C_11_sub_02025F68(void (*fn)(void));void C_11_sub_0200FDE0(u16 i){C_11_sub_02025F68(D_02026CC4[i]);}
void C_11_sub_0201001C(int offset,u8 *base,int x,int layer,int y,int page){u16 *p=(u16*)(base+offset);u16 *d;x=(x&15)*4;y=(y&15)*128;d=(u16*)((layer?0x600c000:0x600a000)+y+x+page);d[0]=p[0];d[1]=p[1];d+=32;d[0]=p[2];d[1]=p[3];}
extern NTPlayerRecord D_03002FF0[];
extern struct {u8 pad[0x1e0];struct {u16 unknown,state;u8 rest[160];} entries[16];u8 gap[0x2287-0x1e0-16*164];u8 id;} D_03003950;
extern u8 D_03000C60[];
extern void (*D_02026E8C[])(void);
void C_11_sub_02010584(void){u16 state=D_03002FF0[D_03003950.id].state;if(state<=6 && D_03003950.id==D_03000C60[0x1833]) C_11_sub_02025F68(D_02026E8C[state]);}
extern u8 D_02030408[];extern u16 D_02030500[][4];void C_11_sub_02010100(int i,int page,int off,u8 *base){u16 *d=(u16*)(base+page);u16 *p=D_02030500[*(u16*)(off+i*8+D_02030408)];d[0]=p[0];d[1]=p[1];d+=32;d[0]=p[2];d[1]=p[3];}
