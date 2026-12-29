/* identical to G4SE01_sub_02026F3C (matched), with its names changed by decompdecomp */
extern int D_03005C3C,D_03005C48,D_03005C54;
extern u8 D_03005C40,D_03005C50;
extern u8 *D_03005C44,*D_03005C4C;
#define pos D_03005C3C
#define size D_03005C54
#define mask D_03005C40
#define bits D_03005C50
#define src D_03005C4C
#define dst D_03005C44
#define off D_03005C48
extern u8 *D_03005A40[],*D_03002F28,*D_030014B0;
extern u32 D_030046C0[], D_03001214;
extern u8 D_030044A0,D_030014F0[],D_03004D10[],D_03001540[],D_030044B0[],D_03001220[];
#define COPY(d) G4SP01_sub_0202E2CC(dst+old,(d)+old,((pos-old)/2)&0x1fffff)
#define BUF ((u8*)0x2000200)
void G4SP01_sub_0202619C(void){
 int old;
 G4SP01_sub_0202E2CC(D_03005A40[24]+8,D_03002F28,((D_030046C0[8]/4)&0x1fffff)|0x4000000);
 D_03002F28+=D_030046C0[8]/4*4;
 D_03001214+=D_030046C0[8];
 if(!D_030044A0)return;
 if(D_030044A0==1){
 D_030044A0++;
 size=BUF[4]<<24|BUF[5]<<16|BUF[6]<<8|BUF[7];
 pos=0;
 src=BUF;
 dst=(u8*)0x2007000;
 off=16;
 bits=src[16];
 mask=0;
 }
 old=pos;
 G4SP01_sub_0202BF24(D_03001214);
 if(pos!=old){
 old&=~1;
 if(D_030014B0==(u8*)0x5000001){COPY(D_03004D10);}
 else if(D_030014B0==(u8*)0x5000002){if(D_030014F0[71]&128)COPY(D_03001540);}
 else if(D_030014B0==(u8*)0x5000201){COPY(D_030044B0);}
 else if(D_030014B0==(u8*)0x5000202){COPY(D_03001220);}
 else if(D_030014B0!=(u8*)0x600c000&&D_030014B0!=(u8*)0x600e000){COPY(D_030014B0);}
 }
}
