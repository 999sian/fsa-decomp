extern u8 D_03003950[];
extern C00Actor D_03002FF0[];
extern void (*D_020262D8[])(void);
void C_00_sub_02025F78(void (*)(void));
void C_00_sub_020082F4(void){
 u8 i=D_03003950[0x2287];
 C_00_sub_02025F78(D_020262D8[D_03002FF0[i].unk1C3]);
 C_08_sub_0201ED90(i);C_08_sub_0201CFCC();C_08_sub_0201DEC0(i);C_00_sub_0201F634(i);
 C_00_sub_02023914();C_08_sub_0201C87C();C_00_sub_02024CF8();C_00_sub_0201F6F0(i);
}
void C_00_sub_02008054(int state,int arg,u8 *p);
void C_00_sub_02008088(int state,int arg,u8 *p){
 if(!state){p[444]=0;p[445]=0;p[466]=0;if(!*(int*)(p+36)&&!*(int*)(p+40))p[500]=0;*(u16*)(p+378)=0;}
 C_00_sub_02008054(state,arg,p);
}
void C_00_sub_02008054(int state,int arg,u8 *p){
 p[448]=state;
 C_00_sub_0200C520();C_00_sub_02008D04();C_05_sub_02007FE0();C_05_sub_02008DB0();C_00_sub_02008D34();C_00_sub_0200BC44();C_00_sub_02007D30();C_00_sub_02008D34();C_05_sub_02009748();
}
void C_00_sub_02007F90(int n,u8 *p){
 int v=0;
 if(p[495])v=3-n;
 p[464]=v+1;
 C_05_sub_0200B4D4((u16)(v*2));
 if(*(u16*)(p+158)&1)p[465]++;
}
