typedef struct {u8 pad[20];u16 mode;u8 gap[14];u16 timer1,timer2;u8 tail[20];} Slot;
extern struct {Slot slots[16];u8 pad[0x1518-960];u16 index;u8 gap[0x172],paused;} D_03004530;
extern void (*D_0202839C[])(u16);
void C_00_sub_02018D84(void){
 u16 i=15;
 Slot *base=D_03004530.slots;
 Slot *p=base+i;
 if(!D_03004530.paused){
 do {
 u16 mode=p->mode;
 if(mode){
 if(p->timer1)p->timer1--;
 if(p->timer2)p->timer2--;
 D_03004530.index=i;
 C_00_sub_02025F7C(i,D_0202839C[mode]);
 }
 i--; p--;
 }while(p>=base);
 }
}
