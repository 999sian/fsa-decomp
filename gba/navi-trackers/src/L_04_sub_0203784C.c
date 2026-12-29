/* identical to L_01_sub_020377F4 (matched), with its names changed by decompdecomp */
extern u8 D_03003080[],D_03004100[];
#define B D_03003080
void L_04_sub_0203784C(void){if(B[0x81f]<3) B[0x81f]=3;}
void L_01_sub_02037AC0(void){B[0x845]=7;*(u16*)(B+0x7ee)=8;B[0x847]=0;}
void L_01_sub_02037D24(void){*(u16*)(B+0x772)+=B[0x817]^(*(volatile u16*)0x04000006+B[0x817]);}
void L_01_sub_0203AB94(void*,void*,u32);
void L_01_sub_02037D4C(u8 i){
u32 src=((u16*)0x0203ad1c)[i],dst=((u16*)0x0203ad24)[i],n=((u16*)0x0203ad2c)[i]>>1;
L_01_sub_0203AB94(D_03004100+src,(u8*)0x06000000+dst,n);
if(i>1)L_01_sub_0203AB94(D_03004100+src+64,(u8*)0x06000040+dst,n);
}
