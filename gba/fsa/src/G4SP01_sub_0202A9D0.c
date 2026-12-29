/* identical to G4SE01_sub_0202B770 (matched), with its names changed by decompdecomp */
void G4SP01_sub_0202E2C8(const void *, void *, u32);
extern u8 D_02039420[],D_03005BD0[],D_03005C00[],D_03005BC0;
extern u8 D_03005C34;
extern void *D_03005B54,*D_03005C38;
#define A D_03005BD0
#define B D_03005C00
#define STATE D_03005C34
#define PAIR(buf,x,y,z,w) { \
v=0;c=(buf[i]&240)>>4; \
if(c==11)v|=x<<4;else if(c==12)v|=y<<4;else v|=c<<4; \
c=buf[i]&15; \
if(c==11)v|=x;else if(c==z)v|=w;else v|=c; \
if(v)buf[i]=v; }
#define SINGLE(buf,x) { v=0; \
c=(buf[i]&240)>>4; \
if(c==15)v|=x<<4;else v|=c<<4; \
c=buf[i]&15; \
if(c==15)v|=x;else v|=c; \
if(v)buf[i]=v; }
void G4SP01_sub_0202A9D0(u8 *src){
int i,mode=0;
u8 c,v;
u8 *a,*b;
if((u32)src-0x2038000>0x3de0)src=D_02039420;
a=src;b=a+512;
for(i=0;i<32;i++){A[i]=a[i];B[i]=b[i];}
switch(STATE){
case 4:case 6:case 8:mode=STATE-1;
case 2:case 10:STATE=D_03005BC0;break;
case 3:case 5:case 7:mode=STATE;
case 1:case 9:STATE++;break;
case 11:case 12:case 13:case 14:mode=STATE;break;
}
switch(mode){
case 3:for(i=0;i<32;i++){PAIR(A,9,10,12,10) PAIR(B,9,10,10,6)}break;
case 5:for(i=0;i<32;i++){PAIR(A,7,8,12,8) PAIR(B,7,8,12,8)}break;
case 7:for(i=0;i<32;i++){PAIR(A,5,6,12,6) PAIR(B,5,6,12,6)}break;
case 11:for(i=0;i<32;i++){SINGLE(A,12) SINGLE(B,12)}break;
case 12:for(i=0;i<32;i++){SINGLE(A,13) SINGLE(B,13)}break;
case 13:for(i=0;i<32;i++){SINGLE(A,8) SINGLE(B,8)}break;
case 14:for(i=0;i<32;i++){SINGLE(A,2) SINGLE(B,2)}break;
}
G4SP01_sub_0202E2C8(A,D_03005B54,8);
G4SP01_sub_0202E2C8(B,D_03005C38,8);
}
