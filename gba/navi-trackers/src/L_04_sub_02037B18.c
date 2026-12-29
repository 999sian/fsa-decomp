/* identical to L_01_sub_02037AC0 (matched), with its names changed by decompdecomp */
extern u8 D_03004100[];
struct Loader {u8 pad[0x772];u16 seed;u8 a[0x7ee - 0x774];u16 delay;u8 c[0x27],tick,d[0x2d],state,e,flag;};
extern struct Loader D_03003080;
#define B D_03003080
void L_04_sub_02037B18(void){B.state=7;B.delay=8;B.flag=0;}
void L_01_sub_02037D24(void){B.seed+=B.tick^(*(volatile u16*)0x04000006+B.tick);}
void L_01_sub_0203AB94(void*,void*,u32);
extern const u16 D_0203AD1C[],D_0203AD24[],D_0203AD2C[];
void L_01_sub_02037D4C(u8 i){
L_01_sub_0203AB94(D_03004100+D_0203AD1C[i],(u8*)0x06000000+D_0203AD24[i],D_0203AD2C[i]>>1);
if(i>1)L_01_sub_0203AB94(D_03004100+64+D_0203AD1C[i],(u8*)0x06000040+D_0203AD24[i],D_0203AD2C[i]>>1);
}
