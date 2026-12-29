typedef struct {u8 pad[72];u16 z;} Obj;
extern void C_00_sub_02025F80(int,int,void*);
typedef struct {u8 pad[453];u8 value;u8 tail[146];} Rec;
extern u8 D_0202D322[],D_03000C60[];
extern Rec D_03002FF0[];extern u16 D_02027288[],D_02027290[];
extern void (*D_0203E008)(int,int);
extern u16 C_00_sub_02016328(u8*,int);
void C_00_sub_02016830(u8 *p){
u16 i=C_00_sub_02016328(p,D_0202D322[1]);u8 j;
if(i){i--;p[161]=0;*(u16*)(p+136)=3;
if(D_0202D322[2]==255)j=D_03002FF0[i].value;else j=D_0202D322[2];
{u16 x=D_02027288[j];*(u16*)(p+68)=x;}{u16 y=D_02027290[j];*(u16*)(p+70)=y;}((Obj*)p)->z=0xffe0;*(int*)(p+20)=-4096;
if(i==D_03000C60[0x1833])C_00_sub_02025F80(10,0,D_0203E008);
}}
