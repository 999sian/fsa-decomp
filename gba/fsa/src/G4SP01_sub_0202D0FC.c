/* identical to G4SE01_sub_0202DE9C (matched), with its names changed by decompdecomp */
typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SE01_sub_0202DB8C(Node *);
Slot *G4SP01_sub_0202D0FC(void){
 Slot *s=(Slot*)0x30002a4;
 Slot *last=s+23;
 for(;(int)s<=(int)last;s++) if(!s->active)return s;
 return NULL;
}
void G4SE01_sub_0202DE70(void){
 Slot *s=(Slot*)0x30002a4;
 int i; u8 *p=(u8*)s+8;
 for(i=0;i<24;i++,p+=84){
 p[0]=0; p[1]=0; p[2]=0; p[3]=0; p[4]=0; p[5]=0; p[6]=0; p[7]=0;
 }
}
