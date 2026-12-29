extern u8 D_03003950[],D_03000C60[];
extern NTPlayerRecord D_03002FF0[];
void C_00_sub_0200C160(void);
void C_00_sub_0200CDD0(u16 *p){
if((u16)(((u32*)p)[1]>>8)<0x3098){((u32*)p)[1]=0x309800;p[171]++;}
else{u16 *v=p+109;u16 zero=0;v[0]=64;v[1]=zero;p[155]=0;p[156]=0;}}
void C_00_sub_0200C400(void){
u8 i=D_03003950[0x2287];u8 *base=(u8*)D_03002FF0;u8 *p=base+i*600;p[0x1e9]=0;C_00_sub_0200C160();}
