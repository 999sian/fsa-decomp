/* identical to G4SE01_sub_0202C614 (matched), with its names changed by decompdecomp */
extern u8 D_03005C34;
extern u8 D_03005BC0;
extern u8 D_03005C30;
extern u8 D_03005B90;
extern u8 D_03005B58;
extern int D_03005B60;
extern int D_03005B64;
extern u16 * D_03005B54;
extern u16 * D_03005C38;
extern int D_03005B50;
extern int D_03005B5C;
extern int D_03005BC4;
extern int D_03005BF0;
extern u8 D_03005BC8;
extern int D_03005C20;
extern u16 D_03003CA0[];
void G4SP01_sub_0202B874(void){
 int i,j;
 D_03005C34=0;
 D_03005BC0=0;
 D_03005C30=1;
 D_03005B90=0;
 D_03005B58=0;
 D_03005B60=0;
 D_03005B64=0;
 D_03005B54=(u16*)0x6006980;
 D_03005C38=(u16*)0x6006B80;
 D_03005B50=2;
 D_03005B5C=0;
 D_03005BC4=0;
 D_03005BF0=3;
 D_03005BC8=0;
 D_03005C20=0;
#define T D_03003CA0
 T[384]=0;
 for(i=385;i<=412;i++) T[i]=0;
 T[413]=0;
 for(i=416;i<=607;i+=32) T[i]=0;
 for(i=445;i<=636;i+=32) T[i]=0;
 T[608]=0;
 for(i=609;i<=636;i++) T[i]=0;
 T[637]=0;
 for(j=0;j<3;j++){
 for(i=417+j*64;i<=444+j*64;i++){
 T[i]=0;
 T[i+32]=0;
 }
 }
}
