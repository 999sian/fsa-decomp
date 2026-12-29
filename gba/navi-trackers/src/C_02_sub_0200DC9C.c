/* identical to C_00_sub_0200DCF0 (matched), with its names changed by decompdecomp */
typedef struct {u32 pos[3]; u8 pad[236]; u16 state; u8 gap[90]; u16 mode; u8 gap2[62]; u16 delay; u8 gap3[154]; u8 flag,rest[39];} CoursePlayer;
extern CoursePlayer D_03002FF0[];
extern u8 D_03000C60[],D_03003950[];
extern void (*D_02026AB0[])(u16), (*D_02026A90[])(u16);
void C_00_sub_02008D04(void);
void C_00_sub_02008D34(void);
void C_00_sub_02007D30(void);
void C_00_sub_020089EC(void);
void C_00_sub_0200D8F4(u16);
void C_00_sub_0200DCA0(void){
 u8 i=D_03003950[0x2287];
 C_00_sub_02008D04();
 C_00_sub_02025F7C(i,D_02026AB0[D_03002FF0[i].state]);
 C_00_sub_02008D34();
 C_00_sub_02007D30();
 C_00_sub_020089EC();
}
void C_02_sub_0200DC9C(u16 i){
 D_03002FF0[i].flag=0;
 D_03002FF0[i].pos[2]=0;
}
void C_00_sub_0200D984(u16 i){
 CoursePlayer *p=&D_03002FF0[i];
 C_00_sub_0200D8F4(i);
 if(p->delay) p->delay--;
 else {
  p->mode++;
  if(i==D_03000C60[0x1833]) *(u16*)&D_03003950[0x21e0]=48;
 }
}
void C_00_sub_0200D7BC(u16 i){
 C_00_sub_02025F7C(i,D_02026A90[D_03002FF0[i].mode]);
}
