/* identical to C_00_sub_020021DC (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03000C60[];
extern u16 D_03002FF0[][300];
extern void (*D_020260FC[])(u16 *);
void C_00_sub_0200219C(void){
 u16 *p=D_03002FF0[D_03003950[0x2287]];
 u16 state=p[170];
 C_00_sub_02025F7C(p,D_020260FC[state]);
}
void C_01_sub_020021DC(void){
 u8 i=D_03003950[0x2287];
 u16 *p=D_03002FF0[i];
 u16 v;
 if(i==D_03000C60[0x1833])C_01_sub_02025D28((void*)0x02039000,(void*)0x06009000,1024);
 p[168]=0;p[166]=0;p[167]=0;p[170]=0;
 v=p[125];p[124]=v;
}
void C_00_sub_02002254(void){
 u16 *p=D_03002FF0[D_03003950[0x2287]];
 if((p[156]&128)||(p[156]&64))p[124]++;
}
void C_00_sub_020020C0(u16 *p){
 p[132]-=8;
 if(p[132]<=0xffcf){p[170]++;p[132]=0xffd0;}
}
