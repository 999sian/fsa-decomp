/* identical to C_00_sub_02024A3C (matched), with its names changed by decompdecomp */
extern C00Slot D_03003950[];
extern struct Player {u8 pad[352];u16 value;u8 end[246];} D_03002FF0[];
extern u8 D_03000C60[];
extern void (*D_0202AF84[])(u16),(*D_0202AFF4[])(u16);
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
void C_00_sub_020243C0(u16);
void C_00_sub_02023BF0(u16);
void C_00_sub_02024908(u16);
#define S D_03003950[i]
void C_00_sub_02024604(u16 i){
 u16 phase=S.phase;
 C_00_sub_020243C0(i);
 C_00_sub_02025F7C(i,D_0202AF84[phase]);
 if(phase<=1) C_00_sub_02023BF0(i);
}
void C_00_sub_020245B4(u16 i){
 if(S.timer0E) S.timer0E--;
 else {S.phase++; if(i==D_03000C60[0x1833]) C_00_sub_02025F80(27,0,D_0203E008);}
}
void C_02_sub_020249E8(u16 i){
 if(S.timer0E) S.timer0E--;
 else {S.phase=0; S.state=1; D_03002FF0[i].value=0;}
}
void C_00_sub_02024C84(u16 i){
 C_00_sub_02025F7C(i,D_0202AFF4[S.phase]);
 C_00_sub_02024908(i);
 C_00_sub_02023BF0(i);
}
