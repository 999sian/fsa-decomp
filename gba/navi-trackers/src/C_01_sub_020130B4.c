/* identical to C_00_sub_020130C4 (matched), with its names changed by decompdecomp */
extern int D_0203E008;
extern u8 D_03003950[];
void C_00_sub_02012F4C(u16 i){
 u8 *p=D_03003950+i*0xA4;
 *(u16 *)(p+0x1E8)=0; *(u16 *)(p+0x228)+=1; *(u16 *)(p+0x21C)=10;
 C_00_sub_02012E90(i); C_00_sub_020117B0(i); C_00_sub_02025F80(65,0,D_0203E008);
}
extern void *D_020285D8[];
extern u8 D_03003950[];
void C_00_sub_02013068(u16 i){
 u8 *p=D_03003950+i*0xA4;
 C_00_sub_02025F7C(i,D_020285D8[*(u16 *)(p+0x1E2)]);
 *(u16 *)(p+0x1E8)=0; *(u16 *)(p+0x228)+=1; *(u16 *)(p+0x21C)=50; C_00_sub_02011B68(i);
}
extern u8 D_03003AF0[];
void C_01_sub_020130B4(u16 i){
 u8 *p=D_03003AF0+i*0xA4;
 if((*(u16 *)(D_03003AF0+0x1f46)>>4)&1) *(u16 *)(p+0x76)=2; else *(u16 *)(p+0x76)=0;
 if(p[0x9F]==2) *(u16 *)(p+0x88)=3; else {C_00_sub_020117B0(i); C_00_sub_02011B68(i);}
}
extern u8 D_03003950[];
void C_00_sub_02012D58(u16 i){
 u8 *p=D_03003950+i*0xA4;
 if(*(u16 *)(p+0x21C)) C_00_sub_02011B68(i); else {p[0x241]=0; *(u16 *)(p+0x228)=1; C_00_sub_02011B68(i);}
}
