extern u8 D_0202CA6C[];extern u16 D_030049D4[];void C_02_sub_02025CD0(void*,void*);
void C_02_sub_0200CE20(void){u16 *p=D_030049D4;C_02_sub_02025CD0(D_0202CA6C,p);p[0x89d]=512;p[0x89f]=0;p[0x89e]=0;}
extern NTPlayerRecord D_03002FF0[];void C_02_sub_02025CF8(u16,void (*)(u16));extern void (*D_020267F8[])(u16);
void C_02_sub_0200D350(u16 i){void (**table)(u16)=D_020267F8;NTPlayerRecord *base=D_03002FF0;C_02_sub_02025CF8(i,table[base[i].mode]);}
extern NTPlayerRecord D_03002FF0[];void C_02_sub_02025CF8(u16,void (*)(u16));extern void (*D_0202680C[])(u16);
void C_02_sub_0200D768(u16 i){void (**table)(u16)=D_0202680C;NTPlayerRecord *base=D_03002FF0;C_02_sub_02025CF8(i,table[base[i].mode]);}
extern NTPlayerRecord D_03002FF0[];void C_02_sub_02025CF8(u16,void (*)(u16));extern void (*D_0202682C[])(u16);
extern u8 D_03003950[];void C_00_sub_02008D04(void),C_00_sub_02008D34(void),C_00_sub_02007D30(void),C_02_sub_020089EC(void);
void C_02_sub_0200DC4C(void){u8 i=D_03003950[0x2287];C_00_sub_02008D04();C_02_sub_02025CF8(i,D_0202682C[D_03002FF0[i].state]);C_00_sub_02008D34();C_00_sub_02007D30();C_02_sub_020089EC();}
