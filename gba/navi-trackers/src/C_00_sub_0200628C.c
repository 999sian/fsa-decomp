/* identical to C_00_sub_02005538 (matched), with its names changed by decompdecomp */
extern C00Player D_03002FF0[];
extern u8 D_03003950[];
void C_00_sub_02008D04(void);
void C_00_sub_0201BFD0(void);
void C_00_sub_02009104(void);
void C_00_sub_02008D34(void);
void C_00_sub_02008D34(void);
void C_05_sub_02004AF0(u8);
void C_00_sub_0200628C(void){
 D_03002FF0[D_03003950[0x2287]].pad102[0xBE]=0;
 C_00_sub_02008D04(); C_00_sub_02008D34();
}
u16 C_00_sub_020059AC(int i){
 u16 d=0;
 int x=*(int *)(D_03002FF0[i].pad00+24);
 int y=*(int *)(D_03002FF0[i].pad00+28);
 u16 sx=1,sy=1;
 if(x<0){sx=0;x=-x;}
 if(y<0){sy=0;y=-y;}
 if(x) d=2;
 if(y>=x) d=0;
 if(d) d+=sx; else d=sy;
 return d;
}
