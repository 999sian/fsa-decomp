/* identical to G4SE01_initJoyBus (matched), with its names changed by decompdecomp */
typedef struct {vu8 a:8,b:8,count:8,flag:8,c:8,pos:8,d:8;u8 x,y;} JoyInitState;
#define J (*(JoyInitState*)0x3005a40)
void G4SJ01_sub_02025DB0(void){
u16 ime=*(vu16*)0x4000208;
*(vu16*)0x4000208=0;
if(!J.d)*(vu16*)0x4000134=0x8000;
*(vu16*)0x4000134=0xc000;
*(vu16*)0x4000158=0;
*(vu32*)0x4000150;
*(vu32*)0x4000154=0;
*(vu16*)0x4000140=0x47;
*(vu16*)0x4000202=128;
J.count=0;J.flag=0;J.a=0;J.b=0;J.d=0;J.x=0;J.y=0;
*(vu8*)0x3002f20=0;*(vu32*)0x3004d00=1;
*(vu16*)0x4000208=ime;}
