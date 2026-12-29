/* identical to G4SE01_serialIrq (matched), with its names changed by decompdecomp */
typedef struct {vu8 a:8,b:8,count:8; u8 pad[4],x,y;} IrqState;
#define J (*(IrqState*)0x3005a40)
void G4SJ01_serialIrq(void){
IrqState *p;u16 f=*(vu16*)0x4000140;
if(((f&4)&&!G4SE01_joySendComplete())||((f&2)&&!G4SE01_joyReceive(*(vu32*)0x4000150))){*(vu16*)0x4000158=0;J.a=0;J.b=0;}
if(f&1){G4SE01_joyReset();if(J.y<=2 && ++J.x>=30)G4SJ01_sub_0202F3F8();J.y=0;p=&J;}
else {u8 y=J.y;p=&J;if(y>1)p->x=0;else p->y=y+1;}
*(vu16*)0x4000140=f;*(vu8*)0x300589c=0;p->count=0;}
