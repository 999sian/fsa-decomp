extern int D_03005B50,D_03005B60;
extern u8 *gLowerWindowTopTiles,*gLowerWindowBottomTiles;
extern u8 D_03005C34,D_03005BC0,D_0203BCA0[];
extern u8 D_03005B70[],D_03005C00[],D_03005BD0[],D_03005BA0[];
void G4SJ01_CpuFastSet(void*,void*,int);
#define A D_03005B70
#define B D_03005C00
#define X D_03005BD0
#define Y D_03005BA0
#define M D_03005C34
#define L gLowerWindowTopTiles
#define R gLowerWindowBottomTiles
#define CLEAR for(i=0;i<32;i++){A[i]=0;B[i]=0;}
#define ADV if(((u32)L&511)>479)L+=544;else L+=32;if(((u32)R&511)>479)R+=544;else R+=32;D_03005B60++;CLEAR
#define PAIR(buf,x,y,z,w) { \
v=0;t=(buf[i]&240)>>4; \
if(t==11)v|=x<<4;else if(t==12)v|=y<<4;else v|=t<<4; \
t=buf[i]&15; \
if(t==11)v|=x;else if(t==z)v|=w;else v|=t; \
if(v)buf[i]=v; }
#define SINGLE(buf,x) { v=0; \
t=(buf[i]&240)>>4; \
if(t==15)v|=x<<4;else v|=t<<4; \
t=buf[i]&15; \
if(t==15)v|=x;else v|=t; \
if(v)buf[i]=v; }
#define W(a) ((u32*)(a))[i]
void G4SJ01_sub_0202B764(u8 *src){
int i,mode=0,shift=D_03005B50;u8 v,t;
u8 *p,*q;
if((u32)src-0x2038000>0x3de0)src=D_0203BCA0;
p=src;q=p+512;
for(i=0;i<32;i++){X[i]=p[i];Y[i]=q[i];}
switch(M){
case 0:if(shift==7){ADV shift=0;}else shift++;break;
case 4:case 6:case 8:mode=M-1;
case 2:case 10:M=D_03005BC0;break;
case 3:case 5:case 7:mode=M;
case 1:case 9:M++;if(shift==6||shift==7){ADV shift-=6;}else shift+=2;break;
case 11:case 12:case 13:case 14:mode=M;break;}
switch(mode){
case 3:for(i=0;i<32;i++){PAIR(X,9,10,12,10) PAIR(Y,9,10,10,6)}break;
case 5:for(i=0;i<32;i++){PAIR(X,7,8,12,8) PAIR(Y,7,8,12,8)}break;
case 7:for(i=0;i<32;i++){PAIR(X,5,6,12,6) PAIR(Y,5,6,12,6)}break;
case 11:for(i=0;i<32;i++){SINGLE(X,12) SINGLE(Y,12)}break;
case 12:for(i=0;i<32;i++){SINGLE(X,13) SINGLE(Y,13)}break;
case 13:for(i=0;i<32;i++){SINGLE(X,8) SINGLE(Y,8)}break;
case 14:for(i=0;i<32;i++){SINGLE(X,2) SINGLE(Y,2)}break;
}
for(i=0;i<8;i++){W(A)|=W(X)<<(shift*4);W(B)|=W(Y)<<(shift*4);}
G4SJ01_CpuFastSet(A,L,8);G4SJ01_CpuFastSet(B,R,8);
if(shift>=1&&shift<=7){
u8 *p=L,*q=R;
for(i=0;i<8;i++){W(A)=W(X)>>((8-shift)*4);W(B)=W(Y)>>((8-shift)*4);}
if(((u16)(u32)p&511)>479)p+=544;else p+=32;if(((u16)(u32)q&511)>479)q+=544;else q+=32;
G4SJ01_CpuFastSet(A,p,8);G4SJ01_CpuFastSet(B,q,8);
if(D_03005B50==6||D_03005B50==7){L=p;R=q;CLEAR D_03005B60++;}
}else{CLEAR}
D_03005B50+=10;D_03005B50%=8;
}
