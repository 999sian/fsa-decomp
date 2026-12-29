typedef struct {u16 v[300];} Player;
extern Player D_03002FF0[];
extern struct {u8 pad[0x80e];u16 timer;u8 rest[0x1023],id;} D_03000C60;
extern void (*D_02026A7C[])(u16);
void C_00_sub_0200D8F4(u16);
extern u8 D_030021B2[],D_0202CD8C[],D_0202BA86[],D_0202CDAC[],D_0202CCAC[];
extern u16 D_030049D4[];
void C_00_sub_02025F4C(const void*,void*,u32);
void C_00_sub_02025F54(const void*,void*);
void C_00_sub_02025F50(const void*,void*);
void C_00_sub_0200CE20(void){
 u8 *p=D_030021B2;
 u16 *q=D_030049D4;
 C_00_sub_02025F4C(D_0202CD8C,p,16);
 C_00_sub_02025F4C(D_0202BA86+p[0x2e1]*32,p+6,1);
 C_00_sub_02025F4C(p-320,p-1344,512);
 C_00_sub_02025F54(D_0202CDAC,q);
 C_00_sub_02025F50(D_0202CCAC,(void*)0x6007800);
 q[0x89d]=512;q[0x89f]=0;q[0x89e]=0;
}
void C_00_sub_0200D044(u16 i){Player *p=&D_03002FF0[i];p->v[113]--;if(i==D_03000C60.id)D_03000C60.timer=p->v[113];if(!p->v[113]){p->v[170]++;p->v[113]=0;}}
void C_00_sub_0200D3A4(u16 i){C_00_sub_02025F7C(i,D_02026A7C[D_03002FF0[i].v[170]]);}
void C_00_sub_0200D7F4(u16 i){Player *p=&D_03002FF0[i];C_00_sub_0200D8F4(i);p->v[113]++;if(i==D_03000C60.id)D_03000C60.timer=p->v[113];if(p->v[113]>30){p->v[124]++;p->v[170]=0;p->v[113]=0;}}
