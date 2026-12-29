/* identical to L_01_BlendPalette (matched), with its names changed by decompdecomp */
int L_07_sub_0203524C(int a,int b,int t){
 int x,y,result;
 x=a&31; y=b&31;
 result=((t*(y-x))>>8)+x;
 x=(a&0x3e0)>>5; y=(b&0x3e0)>>5;
 result|=(((t*(y-x))>>8)+x)<<5;
 x=(a&0x7c00)>>10; y=(b&0x7c00)>>10;
 return result|((((t*(y-x))>>8)+x)<<10);
}
void L_07_sub_020352A0(const u16 *a,const u16 *b,u16 *out,int t,int count){
 const u16 *end=a+count;
 while(a<end) { *out++=L_07_sub_0203524C(*a,*b,t); b++; a++; }
}
