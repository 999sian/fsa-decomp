extern struct A {u8 pad[0x95a];u16 value;} D_03000C60;
extern struct B {u8 pad[0x720];u32 tile;u8 gap[0x148],flag;} D_03003080;
extern const u16 D_0203AD34[];
extern const u8 D_0203ADC1[];
struct Slots {u8 pad[22],a[6],b[6],c[6],d[6],gap[4],ch[5];};
extern struct Slots D_03002D40;
#define P D_03002D40
void L_01_sub_02037E5C(unsigned short i){D_03000C60.value=D_0203AD34[i];D_03003080.flag=1;}
void L_01_sub_02037E78(void){}
int L_01_sub_02038398(u8 i){
 if((u16)(P.ch[i]-61)<=4){
 P.ch[i]+=5;
 D_03003080.tile=D_0203ADC1[P.ch[i]-0x2e];
 ((u16*)0x0600b0c6)[i]=D_03003080.tile|0xf100;
 return 1;}return 0;
}
