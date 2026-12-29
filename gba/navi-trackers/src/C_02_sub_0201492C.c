/* identical to C_00_sub_02014980 (matched), with its names changed by decompdecomp */
int C_02_sub_0201424C(void);
extern u16 D_03003950[];extern u8 D_03000C60[],D_03002FF0[];
extern u16 D_020271D4[];
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
void C_00_sub_0201471C(u16 *p){
int i;
C_00_EnqueueRepeatedValue(0x253,D_03000C60[0x1833],1);
p[68]=8;p[62]=192;
i=(D_03003950[0x1073]&3)*2;
p[34]=D_020271D4[i];p[35]=D_020271D4[i+1];
C_00_sub_02025F80(83,0,D_0203E008);}
void C_02_sub_0201492C(u16 *p){
u8 i=((u8*)p)[155];if(!p[62]){u8 *base=D_03002FF0;if(!(base+i*600)[0x1cf]){
p[19]=0;p[62]=16;p[69]=0;p[68]=3;
if((u8)((int(*)(u16*))C_02_sub_0201424C)(p))p[62]=128;}}}
void C_00_sub_0201514C(u16 *p,u16 n){
u8 i=((u8*)p)[155];
if(((u8*)D_03003950)[0x22c0]){
u8 *base=D_03002FF0;u8 *q=base+i*600;
q[0x1cf]=0;q[0x1c3]=23;n++;q[0x24b]=n;p[68]=1;}}
