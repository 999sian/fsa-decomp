/* identical to C_00_sub_020219B0 (matched), with its names changed by decompdecomp */
extern struct Link {u8 pad[576];u32 ticks;u8 gap[16],a,b,c[4],d,e[5],paused;} D_03002D80;
extern volatile struct State {u8 pad[740];u16 timer:16;u8 gap[143];u8 flag:8;u8 rest[4],errors;} D_030024B0;
extern u8 D_0300282A;
void C_01_sub_02025D34(void);
void C_00_sub_02020BD4(void);
void C_00_sub_02020E7C(void);
u8 C_01_sub_0202190C(void);
void C_01_sub_020219A0(void){
 D_03002D80.a=0;
 D_03002D80.ticks=0;
 while(!C_01_sub_0202190C()){
 if(!D_03002D80.paused){
 if(++D_03002D80.ticks==0x1ffff)C_01_sub_02025D34();
 if(D_030024B0.errors>29)C_01_sub_02025D34();
 }
 }
}
