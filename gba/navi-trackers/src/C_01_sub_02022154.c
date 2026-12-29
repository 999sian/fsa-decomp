/* identical to C_00_sub_02022164 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03002FF0[];
void C_00_sub_0200FAC0(int,u16);
void C_01_sub_02022154(void){
 u8 *p=D_03003950;
 u16 n=p[0x228d];
 if(n>1)n-=2;
 C_00_sub_0200FAC0(11,n);
 p[0x228d]=0;p[0x22c1]=0;p[0x22b4]=0;
}
void C_00_sub_02022128(void){
 u16 i;
 for(i=0;i<4;i++){
 u8 *f=&D_03002FF0[i*600+0x220];
 if(!(*f&2))*f|=1;
 }}
void C_00_sub_020221CC(void){}
void C_00_sub_020221D0(void){}
