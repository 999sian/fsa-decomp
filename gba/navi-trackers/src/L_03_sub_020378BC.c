/* identical to L_01_sub_020378BC (matched), with its names changed by decompdecomp */
void L_03_sub_02039E5C(void);
extern u8 D_03002D80[],D_03002FF0[];
extern struct ObjState {u8 pad[0x7ec];u16 timer;u8 gap[45],flag,rest[79],busy;} D_03003080;
extern u16 D_03001C72[],D_03001772[],D_0203AE14[],D_0203AF14[],D_0203B114[];
void L_01_sub_0203AB94(const void *,void *,u32);
void L_01_sub_02037AC0(void);
void L_03_sub_020378BC(void){
 D_03002D80[0x255]=32;
 D_03002FF0[0x73]=1;
 D_03003080.timer=24;
 L_03_sub_02039E5C();
 D_03003080.flag=0;
 if(!D_03003080.busy)L_01_sub_02037AC0();
}
