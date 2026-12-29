/* identical to L_01_sub_02037D24 (matched), with its names changed by decompdecomp */
extern u8 D_03004100[];
struct Loader {u8 pad[0x772];u16 seed;u8 a[0x7ee - 0x774];u16 delay;u8 c[0x27],tick,d[0x2d],state,e,flag;};
extern struct Loader D_03003080;
#define B D_03003080
void L_02_sub_02037DC8(void){B.seed+=(*(volatile u16*)0x04000006+B.tick)^B.tick;}
