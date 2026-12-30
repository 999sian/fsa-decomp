typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SE01_releasePsgChannel(Node *);
void G4SE01_sub_0202DF80(Slot *s);
void G4SE01_sub_0202DFB0(Slot *s){if(s){G4SE01_sub_0202DF80(s);s->active=0;}}
