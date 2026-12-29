/* identical to G4SE01_sub_0202DF80 (matched), with its names changed by decompdecomp */
typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SP01_sub_0202CDEC(Node *);
void G4SP01_sub_0202D1E0(Slot *s){
 if(s){
 u8 old=s->flag;
 Node *n,*next;
 s->flag=0;
 for(n=s->head;n;n=next){next=n->next; G4SP01_sub_0202CDEC(n);}
 s->flag=old;
 }
}
void G4SE01_sub_0202DFB0(Slot *s){if(s){G4SP01_sub_0202D1E0(s);s->active=0;}}
Slot *G4SE01_sub_0202DE9C(void){
 Slot *s=(Slot*)0x30002a4;
 for(;s<=(Slot*)0x3000a30;s++) if(!s->active)return s;
 return NULL;
}
void G4SE01_sub_0202DE70(void){
 Slot *s=(Slot*)0x30002a4;
 int i,j;
 for(i=0;i<24;i++,s++)for(j=0;j<8;j++) ((u8*)&s->active)[j]=0;
}
