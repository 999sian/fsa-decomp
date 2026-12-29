extern u8 D_0202D203[],D_0202D133[],D_03003950[],D_03000C60[];
extern C00Player D_03002FF0[];
void C_00_sub_0200855C(s32 *p){
 u32 x=p[0]>>8,y=p[1]>>8;
 u32 index=(((y-8192)>>5)&240)+(x>>9);
 ((u8*)p)[572]=D_0202D203[D_0202D133[index]];
}
void C_00_sub_02008370(void){
 u8 i=D_03003950[0x2287];
 C00Player *base=D_03002FF0;
 ((u8*)(base+i))[0x246]=0;
 C_00_sub_020082F4(); C_00_sub_0201BFD0(); C_00_sub_02008D34(); C_00_sub_020089EC(); C_00_sub_020030C8();
 C_00_sub_020229D4(i); C_00_sub_02022750(i,D_03000C60[0x1835]);
 C_00_sub_0201CD54(i); C_00_sub_0201CE84(i); C_00_sub_0201FD6C(i); C_00_sub_0201FBA4(i);
}
void C_00_sub_0200836C(void){}
void C_00_sub_02008368(void){}
