typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SP01_releasePsgChannel(Node *);
void G4SP01_sub_0202D1E0(Slot *s){
 if(s){
 u8 old=s->flag;
 Node *n,*next;
 s->flag=0;
 for(n=s->head;n;n=next){next=n->next; G4SP01_releasePsgChannel(n);}
 s->flag=old;
 }
}
