/* identical to L_01_sub_02036B88 (matched), with its names changed by decompdecomp */
extern u8 D_03000C60[],D_03003080[];
extern const u16 D_0203AD34[];
extern const u8 D_0203ADC1[];
struct Slots {u8 pad[22],a[6],b[6],c[6],d[6],gap[4],ch[5];};
extern struct Slots D_03002D40;
#define P D_03002D40
void L_01_sub_02037E5C(u16 i){*(u16*)(D_03000C60+0x95a)=D_0203AD34[i];D_03003080[0x86c]=1;}
void L_01_sub_02037E78(void){}
int L_01_sub_02038398(u8 i){
 if((u16)(P.ch[i]-0x3d)>4)return 0;
 P.ch[i]+=5;
 *(u32*)(D_03003080+0x720)=D_0203ADC1[P.ch[i]-0x2e];
 ((u16*)0x0600b0c6)[i]=*(u32*)(D_03003080+0x720)|0xf100;
 return 1;
}
void L_04_sub_02036BE0(void){u8 i;for(i=0;i<5;i++){P.a[i]|=255;P.b[i]|=255;P.c[i]|=255;P.d[i]|=255;}}
