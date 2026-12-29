/* identical to C_00_sub_0201514C (matched), with its names changed by decompdecomp */
extern struct {u16 pad[0x1073],index;u8 gap[472],flag;} D_03003950;extern u8 D_03000C60[],D_03002FF0[];
extern u16 D_020271D4[];
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
void C_00_sub_0201471C(u16 *p){
int i;
C_00_EnqueueRepeatedValue(0x253,D_03000C60[0x1833],1);
p[68]=8;p[62]=192;
i=(D_03003950.index&3)*2;
{u16 x=D_020271D4[i];p[34]=x;}p[35]=D_020271D4[i+1];
C_00_sub_02025F80(83,0,D_0203E008);}
void C_02_sub_020150F8(u16 *p,u16 n){
u8 i=((u8*)p)[155];
if(D_03003950.flag){
u8 *base=D_03002FF0;u8 *q=base+i*600;
q[0x1cf]=0;q[0x1c3]=23;n++;q[0x24b]=n;p[68]=1;}}
