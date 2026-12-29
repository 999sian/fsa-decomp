/* identical to L_01_sub_0203E354 (matched), with its names changed by decompdecomp */
u8 *L_07_sub_0203E318(void){return (u8*)0x3000040;}
u8 *L_01_sub_0203E1E4(u8 **);
u8 *L_01_sub_0203E35C(int i){
 u8 *p=(u8*)0x203f48c+i*2;
 if(i<0 || (int)p>=0x203f536)p=(u8*)0x203e014;
 return L_01_sub_0203E1E4(&p);
}
u8 L_01_sub_0203E16C(u8**);
u8 *L_01_sub_0203E1D8(u8**);
void L_01_sub_0203E4FC(u8*,int,u8*,int,int);
void L_01_sub_0203E2EC(u8 *base,int id,int arg){
 u8 *p=L_01_sub_0203E35C(id);
 int v=L_01_sub_0203E16C(&p),mask=v>>4,n=v&15,i;
 for(i=0;i<4;i++)if((mask>>i)&1){
 u8 *q=L_01_sub_0203E1D8(&p);
 L_01_sub_0203E4FC(base+i*124,n,q,arg,id);}
}
void L_01_sub_0203E540(u8*);
void L_01_sub_0203E2B4(u8 *base,int id){
 int i;
 for(i=0;i<4;i++){u8 *p=base+i*124;
 if(p[119] && *(u16*)(p+114)==id)L_01_sub_0203E540(p);}
}
