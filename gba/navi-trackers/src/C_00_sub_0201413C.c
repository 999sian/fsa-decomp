typedef struct {
 u8 pad[0x44]; s16 delta; u16 unk46, counter, pad4A[2], direction;
 u8 pad50[0x2C]; u16 timer, pad7E[5], state;
 u8 pad8A[0x17], flag, padA2[2];
} C00MotionA4;
extern C00MotionA4 D_03003AF0[];
extern void (*D_02026FF0[])(u16);
void C_00_sub_0201413C(u16 i){
 C00MotionA4 *p=&D_03003AF0[i];
 C_00_sub_02025F7C(i,D_02026FF0[p->state]);
}
