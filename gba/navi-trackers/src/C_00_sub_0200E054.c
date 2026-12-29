typedef struct {
 u32 x,y,pad[6],z; u8 a[88]; u16 value; u8 b[214];u16 phase;u8 c[50];u16 sx,sy;
 u8 d[58],f6,f7,f8,e[14],flag,f[36],active,g[50],mode,h[40];
} Player;
extern Player D_03002FF0[];
extern void (*D_02026AD8[])(u16),(*D_02026AC4[])(u16);
#define P D_03002FF0[i]
void C_00_sub_0200E054(u16 i){
 C_00_sub_02025F7C(i,D_02026AD8[P.phase]);
 C_00_sub_02025F7C(i,D_02026AC4[P.mode]);
}
void C_00_sub_0200DEA8(u16 i){P.f8=0;P.value=0;P.f6=0;}
void C_00_sub_0200E258(u16 i){
 P.x=P.sx<<8; P.y=P.sy<<8; P.z=0; P.flag=0; P.active=0; P.phase++;
}
void C_00_sub_0200E2AC(void){}
