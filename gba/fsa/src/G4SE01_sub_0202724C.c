extern struct S724 {u16 h,p[13],x; u8 pad[30],mode,pad2[9],flags,a,b;} D_030014F0;
extern u8 D_030046B0,D_03005820,D_03002560;
extern int G4SE01_sub_02027178(u16);
#define A D_030014F0.a
#define B D_030014F0.b
#define H D_030014F0.h
#define X D_030014F0.x
void G4SE01_sub_0202724C(void){
 u16 v=H;
 if(A&128)return;
 if(A&48)G4SE01_sub_02027A78(1);
 if(!D_030046B0 || !(B&4))v&=~0xc00;else v|=0x1c00;
 if((A&3)==3)v&=~4096;
 if(B&4)v|=256;else v&=~256;
 if(D_03005820){
 v|=4096;v&=~512;
 if(!D_03002560){X=0;v|=512;}
 }else if((B&2)||(A&3)==3||!(B&4)){X=0;v|=512;}
 else if(!(B&64)){X=256;v|=512;}
 else v&=~512;

 if(!(A&48)||(u8)(D_030014F0.mode-2)>1)v=G4SE01_sub_02027178(v),v&=~8192;
 H=v;
 if(D_030014F0.flags&128)G4SE01_sub_02027530();
}
