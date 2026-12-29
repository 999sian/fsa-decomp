struct Obj {u32 a;u16 c; s16 matrix;};
extern struct Obj D_03004900[128];extern const struct Obj D_020300EC;
extern s16 D_0203024C[];
extern u8 D_030014F0[];
extern int __divsi3(int,int) __attribute__((const));
#define M(i) D_03004900[i].matrix
void G4SJ01_sub_02027DDC(void){
struct Obj *p=D_03004900;
int s,c;
while(p<D_03004900+128){
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
*p++=D_020300EC;
}
M(64)=128;M(67)=128;M(68)=-128;M(71)=128;M(72)=128;M(75)=-128;M(76)=-128;M(79)=-128;M(80)=256;M(83)=512;M(84)=-256;M(87)=512;M(88)=256;M(91)=-512;M(92)=-256;M(95)=-512;
s=D_0203024C[D_030014F0[58]];
c=D_0203024C[D_030014F0[58]+64];
M(96)=__divsi3(c*4,3);
M(97)=__divsi3(s*4,3);
M(98)=__divsi3(-s*4,3);
M(99)=__divsi3(c*4,3);
M(100)=__divsi3(-c*4,3);
M(101)=__divsi3(-s*4,3);
M(102)=__divsi3(-s*4,3);
M(103)=__divsi3(c*4,3);
M(104)=__divsi3(c*4,3);
M(105)=__divsi3(s*4,3);
M(106)=__divsi3(s*4,3);
M(107)=__divsi3(-c*4,3);
M(108)=__divsi3(-c*4,3);
M(109)=__divsi3(-s*4,3);
M(110)=__divsi3(s*4,3);
M(111)=__divsi3(-c*4,3);
M(112)=__divsi3(c*2,3);
M(113)=__divsi3(s*2,3);
M(114)=__divsi3(-s*2,3);
M(115)=__divsi3(c*2,3);
M(116)=__divsi3(-c*2,3);
M(117)=__divsi3(-s*2,3);
M(118)=__divsi3(-s*2,3);
M(119)=__divsi3(c*2,3);
M(120)=__divsi3(c*2,3);
M(121)=__divsi3(s*2,3);
M(122)=__divsi3(s*2,3);
M(123)=__divsi3(-c*2,3);
M(124)=__divsi3(-c*2,3);
M(125)=__divsi3(-s*2,3);
M(126)=__divsi3(s*2,3);
M(127)=__divsi3(-c*2,3);
D_030014F0[46]=0;D_030014F0[47]=0;
if(D_030014F0[71]&64)D_030014F0[48]=0;
else D_030014F0[49]=0;
}
