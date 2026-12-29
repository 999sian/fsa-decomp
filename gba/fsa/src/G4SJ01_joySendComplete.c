/* identical to G4SE01_joySendComplete (matched), with its names changed by decompdecomp */
typedef struct {u8 a:8,b:8,count:8,flag:8,c:8,pos:8;u8 pad[18];u8 data[64];} JoyState;
#define J (*p)
int G4SJ01_joySendComplete(void){
volatile JoyState *p=(volatile JoyState*)0x3005a40;unsigned i,pos;volatile u8 *buf;
int a=J.a;volatile JoyState *base=p;if(!a){
if(J.b==1) J.b=2;
else if(J.b==4){if(J.pos!=32) goto send;
if(J.data[3]) J.b=5;else goto ready;}
else if(J.b==6){ready:J.a=1;J.c=a;J.b=a;}
else return 0;
}else switch(J.c){
case 1:J.c=0;break;
case 2:if(J.pos<32)return 0;
if(J.pos==64){vu32 *q; i=0;q=(vu32*)J.data;do{*q=q[8];q++;i+=4;}while(i<32);base->c=0;}
else {send:*(vu32*)0x4000154=*(vu32*)((pos=J.pos,buf=J.data,buf+pos));J.pos+=4;}
break;default:return 0;}
return 1;}
