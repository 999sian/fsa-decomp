
extern u32 D_03007FFC;
extern u8 D_03001210;
extern u32 D_03001F50;
extern u32 D_03005710;
extern u8 D_03002560;
extern u8 D_03005820;
extern u32 D_03003898;
extern u32 D_03001424;
extern u8 D_030046B0;
extern u8 D_03002F24;
#define B(a) (*(u8*)(a))
#define W(a) (*(u32*)(a))
#define H(a) (*(volatile u16*)(a))
#define DMA(s,d,c) do {volatile u32 *dma=(volatile u32*)0x040000D4;dma[0]=(u32)(s);dma[1]=(d);dma[2]=(c);dma[2];}while(0)
void G4SP01_sub_0202E2D4(int);
void G4SP01_sub_0202E2CC(void*,void*,int);
void G4SP01_sub_020254FC(void);
void G4SP01_sub_020257FC(void){
u32 a,b,z;
extern union State {u16 h[38];u8 b[76];struct {u8 pad[70];u8 a:4,b:3,c:1;u8 d:2,e:2,f:2,g:1,h:1;u8 j:1,k:1,l:1,m:1,n:1,o:1,q:2;u8 r:1,s:1,v:2,w:1,x:1,y:1,z:1;u8 last:1;} flags;} D_030014F0;
#define F D_030014F0.flags
#define p D_030014F0.b
int i;
extern volatile struct __attribute__((packed,aligned(2))) {u16 v:16;} D_030025A0[];
#define t D_030025A0
G4SP01_sub_0202E2D4(192);
H(0x04000204)=0x4014;
a=0;G4SP01_sub_0202E2CC(&a,(void*)0x03000000,0x05001F00);
b=0;G4SP01_sub_0202E2CC(&b,(void*)0x02033000,0x05000400);
DMA(0x0202F1CC,0x030014C0,0x84000009);
DMA(0x020248FC,0x03002F30,0x84000050);
D_03007FFC=0x03002F30;
D_03001210=B(0x020000C5);
G4SP01_sub_0202C064();
z=0;DMA(&z,0x06010000,0x85002000);
z=0;DMA(&z,0x06000000,0x85004000);
G4SP01_sub_020272D8();
G4SP01_sub_020254FC();
B(0x030014E4)=0;
G4SP01_initBg0Graphics();
H(0x0400000A)=0xd400;
H(0x04000014)=D_030014F0.h[14]=0;H(0x04000016)=0;
H(0x0400000C)=0xd842;
H(0x04000018)=0;H(0x0400001A)=0;
H(0x0400000E)=0xdc43;
H(0x0400001C)=0;H(0x0400001E)=0;
D_030014F0.h[2]=0;p[44]=16;p[45]=16;
D_030014F0.h[3]=0;D_030014F0.h[1]=0;
H(0x04000000)=D_030014F0.h[0]=0x1200;
F.h=1;F.s=0;
D_03001F50=0;D_03005710=0;
for(i=0;i<10;i++){((u32*)0x03003870)[i]=0;((u32*)0x03002570)[i]=0;}
t[0].v=65535;
for(i=1;i<128;i++){t[i].v=65534;}
D_03002560=0;D_03005820=0;
F.l=0;F.k=1;F.d=0;
p[50]=255;p[51]=255;
F.m=0;F.n=0;F.o=0;
p[52]=15;p[53]=0;p[54]=0;p[55]=0;
D_030014F0.h[17]=0;
F.w=0;F.x=0;
D_03003898=0;D_03001424=0;
D_030046B0=0;D_03002F24=1;
D_030014F0.h[19]=30;
F.f=0;F.b=0;F.y=0;F.last=0;
H(0x04000200)=5;
if(B(0x080000B2)==150 && W(0x080000AC)==W(0x0202F194))H(0x04000200)|=0x2000;
H(0x04000004)=8;H(0x04000208)=1;
G4SP01_sub_02024E34();
}
