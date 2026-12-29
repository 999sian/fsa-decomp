extern u8 D_0202D203[],D_0202D133[],D_03003950[],D_03000C60[];
extern C00Player D_03002FF0[];
void C_00_sub_0200855C(s32 *p){
 u32 x=p[0]>>8,y=p[1]>>8;
 u32 index=(((y-8192)>>5)&240)+(x>>9);
 u8 tile=D_0202D203[D_0202D133[index]];
 ((u8*)p)[572]=tile;
}
