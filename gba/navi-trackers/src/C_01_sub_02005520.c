/* identical to C_00_sub_02005520 (matched), with its names changed by decompdecomp */
extern u8 D_03002FF0[], D_03003950[];
void C_00_sub_02008D04(void);
void C_01_sub_0201BFC0(void);
void C_00_sub_02009104(void);
void C_00_sub_02008D34(void);
void C_00_sub_02007D30(void);
void C_05_sub_02004AF0(u8);
void C_01_sub_02005520(void){
 C_00_sub_02008D04(); C_01_sub_0201BFC0(); C_00_sub_02009104(); C_00_sub_02008D34();
}
void C_00_sub_02005538(void){
 (D_03002FF0 + D_03003950[0x2287]*600)[0x1C0]=0;
 C_00_sub_02008D04(); C_00_sub_02007D30();
}
u16 C_00_sub_020059AC(int i){
 u16 d=0;
 int x=*(int *)(D_03002FF0+24+i*600);
 int y=*(int *)(D_03002FF0+28+i*600);
 u16 sy=1,sx=1;
 if(x<0){sx=0;x=-x;}
 if(y<0){sy=0;y=-y;}
 if(x) d=2;
 if(y>=x) d=0;
 if(d) d+=sx; else d=sy;
 return d;
}
void C_00_sub_02004C68(void){
 u8 i=D_03003950[0x2287];
 C_00_sub_02009104(); C_00_sub_02008D34(); C_05_sub_02004AF0(i); C_00_sub_02007D30();
}
