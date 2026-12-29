/* identical to C_00_sub_0201426C (matched), with its names changed by decompdecomp */
typedef struct {
 u8 pad[0x44]; s16 delta; u16 unk46, counter, pad4A[2], direction;
 u8 pad50[0x2C]; u16 timer, pad7E[5], state;
 u8 pad8A[0x17], flag, padA2[2];
} C00MotionA4;
extern C00MotionA4 D_03003AF0[];
extern void (*D_02026FF0[])(u16);
void C_00_sub_0201413C(u16 i){
 C_00_sub_02025F7C(i,D_02026FF0[D_03003AF0[i].state]);
}
void C_00_sub_02014168(void){}
void C_00_sub_02014064(u16 i){
 C00MotionA4 *p=&D_03003AF0[i];
 if(!p->timer){
  p->flag=0;
  p->state++;
  p->counter=0;
  p->timer=48;
 }
}
void C_01_sub_0201425C(u16 i){
 C00MotionA4 *p=&D_03003AF0[i];
 if(p->delta>0) p->direction=1;
 else if(p->delta<0) p->direction=0;
}
