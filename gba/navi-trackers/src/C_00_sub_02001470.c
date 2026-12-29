extern struct {u8 pad[0x20dc];u16 flags;u8 gap[0xfe];u16 timer;u8 gap2[0xa9];u8 id,gap3[9],state,gap4[0x51],flag;} D_03003950;
extern u8 D_03000C60[];
extern void (*D_020260A0[])(void);
void C_00_sub_02025F78(void (*)(void));
void C_00_sub_02000570(void);
void C_00_sub_020008D0(void);
void C_00_sub_0200FB08(void);
void C_00_sub_02001330(void);
void C_00_CpuSet(const void*,void*,u32);
void C_00_sub_02001144(void){
 C_00_sub_02000570();
 D_03003950.flags=0;
 if(D_03000C60[0x1834]) D_03003950.flags=128;
 C_00_sub_020008D0();
 C_00_sub_02025F78(D_020260A0[D_03003950.state]);
}
void C_00_sub_02000FBC(void){
 D_03003950.flag=1;
 C_00_sub_0200FB08();
 D_03003950.timer=0;
}
void C_00_sub_02001470(NTPlayerRecord *p){
 p->mode++;
 if(D_03003950.id==D_03000C60[0x1833]) C_00_sub_02001330();
}
void C_00_sub_020014AC(NTPlayerRecord *p){
 p->mode++;
 if(D_03003950.id==D_03000C60[0x1833]){
  u16 tile=16;
  C_00_CpuSet(&tile,(void*)0x06009000,0x1000400);
 }
}
