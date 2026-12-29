/* identical to C_00_sub_0200C950 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03000C60[];
extern NTPlayerRecord D_03002FF0[];
extern void (*D_0203E008)(int,int);
void C_01_sub_02025D5C(int,int,void (*)(int,int));
void C_01_sub_0200C950(u16 *p){
p[109]=0;p[110]=0;p[155]=0;p[156]=0;
if(D_03003950[0x22d1]){p[171]++;if(D_03003950[0x2287]==D_03000C60[0x1833])C_01_sub_02025D5C(62,0,D_0203E008);}}
void C_00_sub_0200C690(void){}
void C_00_sub_0200CDD0(u16 *p){
if((u16)(((u32*)p)[1]>>8)<0x3098){((u32*)p)[1]=0x309800;p[171]++;}
else{p[109]=64;p[110]=0;p[155]=0;p[156]=0;}}
void C_00_sub_0200C400(void){
u8 i=D_03003950[0x2287];((u8*)&D_03002FF0[i])[0x1e9]=0;C_00_sub_0200C160();}
