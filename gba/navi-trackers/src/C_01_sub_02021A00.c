/* identical to C_00_sub_02021A10 (matched), with its names changed by decompdecomp */
extern volatile struct Link {u8 pad[576];u32 ticks;u8 gap[16],a,b,c[4],d,e[5],paused;} D_03002D80;
extern volatile struct State {u8 pad[740];u16 timer:16;u8 gap[143];u8 flag:8;u8 rest[4],errors;} D_030024B0;
extern volatile u8 D_0300282A;
void C_01_sub_02025D34(void);
void C_00_sub_02020BD4(void);
void C_00_sub_02020E7C(void);
u8 C_00_sub_0202191C(void);
void C_01_sub_02021A00(void){
 if(!D_03002D80.paused){
 D_030024B0.timer++;
 if(D_030024B0.timer>324)C_01_sub_02025D34();
 if(D_030024B0.errors>29)C_01_sub_02025D34();
 }
}
void C_00_sub_02021A60(void){
 if(D_03002D80.d==1&&!D_03002D80.b){
 D_030024B0.flag=0;
 C_00_sub_02020BD4();C_00_sub_02020E7C();
 }
}
void C_00_sub_020219B0(void){
 D_03002D80.a=0;
 D_03002D80.ticks=0;
 while(!C_00_sub_0202191C()){
 if(!D_03002D80.paused){
 if(++D_03002D80.ticks==0x1ffff)C_01_sub_02025D34();
 if(D_0300282A>29)C_01_sub_02025D34();
 }
 }
}
void C_00_sub_02021DD4(void){}
