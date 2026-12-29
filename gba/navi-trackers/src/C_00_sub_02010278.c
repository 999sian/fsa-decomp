extern u16 *D_0202F3F4[],*D_020308A0[];
extern u16 D_0202E12C[][4],D_0202ED2C[][4],D_02030210[][4],D_020305B8[][4];
extern const u8 D_02026E98[];
void C_00_sub_02010278(u32 map,u32 x,u32 y,u32 offset){
u16 **maps=D_0202F3F4;
u16 **layer=maps+map;
u32 col=(x>>1)&15;
u32 pos=((y>>1)&15)*16+col;
u32 a=(*layer)[pos];
u32 b=D_020308A0[map][pos];
u32 q=x&1;
u32 dx,dy;
u16 *s,*t,*dst;
if(y&1) q+=2;
s=D_0202ED2C[D_0202E12C[a][q]];
t=D_020305B8[D_02030210[b][q]];
dx=((x>>1)&7)*8;
dy=((y>>1)&7)*256;
dst=(u16*)(0x600a000+dx+dy+D_02026E98[q]+offset);
dst[0]=s[0]; dst[1]=s[1];
dst+=32;
dst[0]=s[2]; dst[1]=s[3];
dst=(u16*)(0x600c000+dx+dy+D_02026E98[q]+offset);
dst[0]=t[0]; dst[1]=t[1];
dst+=32;
dst[0]=t[2]; dst[1]=t[3];
}
