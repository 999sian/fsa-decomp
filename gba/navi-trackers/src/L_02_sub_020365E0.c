/* identical to L_01_sub_0203653C (matched), with its names changed by decompdecomp */
int L_01_sub_02036054(int a,int b,int t){
 int x,y,result;
 x=a&31; y=b&31;
 result=x+(((y-x)*t)>>8);
 x=(a&0x3e0)>>5; y=(b&0x3e0)>>5;
 result|=(x+(((y-x)*t)>>8))<<5;
 x=(a&0x7c00)>>10; y=(b&0x7c00)>>10;
 return result|((x+(((y-x)*t)>>8))<<10);
}
void L_01_BlendPalette(const u16 *a,const u16 *b,u16 *out,int t,int count){
 const u16 *end=a+count;
 while(a<end) *out++=L_01_sub_02036054(*a++,*b++,t);
}
extern struct {u8 pad[0x130]; u32 queue[64]; u8 gap[33]; u8 tail;} D_03002D80;
void L_02_sub_020365E0(u16 value){
 D_03002D80.queue[D_03002D80.tail]=value;
 D_03002D80.tail=(D_03002D80.tail+1)&63;
}
void L_01_sub_02036570(u16 value,u8 count){
 u8 i;
 for(i=0;i<count;i++){
  D_03002D80.queue[D_03002D80.tail]=value;
  D_03002D80.tail=(D_03002D80.tail+1)&63;
 }
}
