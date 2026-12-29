/* identical to C_00_sub_0200D984 (matched), with its names changed by decompdecomp */
typedef struct {u32 pos[3]; u8 pad[236]; u16 state; u8 gap[90]; u16 mode; u8 gap2[62]; u16 delay; u8 gap3[154]; u8 flag,rest[39];} CoursePlayer;
extern CoursePlayer D_03002FF0[];
extern u8 D_03000C60[]; extern struct {u8 pad[0x21e0];u16 timer;} D_03003950;
extern void (*D_02026AB0[])(u16), (*D_02026A90[])(u16);
void C_00_sub_02008D04(void);
void C_00_sub_02008D34(void);
void C_00_sub_02007D30(void);
void C_00_sub_020089EC(void);
void C_02_sub_0200D8A0(u16);
void C_02_sub_0200D930(u16 i){

 C_02_sub_0200D8A0(i);

 if(D_03002FF0[i].delay) D_03002FF0[i].delay--;
 else {
  D_03002FF0[i].mode++;
  if(i==D_03000C60[0x1833]) D_03003950.timer=48;
 }
}
