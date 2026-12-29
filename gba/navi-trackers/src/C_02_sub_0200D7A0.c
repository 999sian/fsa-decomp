/* identical to C_00_sub_0200D7F4 (matched), with its names changed by decompdecomp */
typedef struct {u16 v[300];} Player;
extern Player D_03002FF0[];
extern struct {u8 pad[0x80e];u16 timer;u8 rest[0x1023],id;} D_03000C60;
extern void (*D_02026A7C[])(u16);
void C_02_sub_0200D8A0(u16);
extern u8 D_030021B2[],D_0202CD8C[],D_0202BA86[],D_0202CDAC[],D_0202CCAC[];
extern u16 D_030049D4[];
void C_00_sub_02025F4C(const void*,void*,u32);
void C_00_sub_02025F54(const void*,void*);
void C_00_sub_02025F50(const void*,void*);
void C_00_sub_0200CE20(void){
 C_00_sub_02025F4C(D_0202CD8C,D_030021B2,16);
 C_00_sub_02025F4C(D_0202BA86+D_030021B2[0x2e1]*32,D_030021B2+6,1);
 C_00_sub_02025F4C(D_030021B2-320,D_030021B2-1344,512);
 C_00_sub_02025F54(D_0202CDAC,D_030049D4);
 C_00_sub_02025F50(D_0202CCAC,(void*)0x6007800);
 D_030049D4[0x89d]=512;D_030049D4[0x89f]=0;D_030049D4[0x89e]=0;
}
void C_00_sub_0200D044(u16 i){D_03002FF0[i].v[113]--;if(i==D_03000C60.id)D_03000C60.timer=D_03002FF0[i].v[113];if(!D_03002FF0[i].v[113]){D_03002FF0[i].v[170]++;D_03002FF0[i].v[113]=0;}}
void C_02_sub_0200D7A0(u16 i){C_02_sub_0200D8A0(i);D_03002FF0[i].v[113]++;if(i==D_03000C60.id)D_03000C60.timer=D_03002FF0[i].v[113];if(D_03002FF0[i].v[113]>30){D_03002FF0[i].v[124]++;D_03002FF0[i].v[170]=0;D_03002FF0[i].v[113]=0;}}
