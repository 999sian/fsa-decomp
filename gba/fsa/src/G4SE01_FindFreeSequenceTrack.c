typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SE01_releasePsgChannel(Node *);
Slot *G4SE01_FindFreeSequenceTrack(void){
 Slot *s=(Slot*)0x30002a4;
 Slot *last=s+23;
 for(;(int)s<=(int)last;s++) if(!s->active)return s;
 return NULL;
}
