typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SP01_sub_0202D1E0(Slot *s);
void G4SP01_StopSequenceTrack(Slot *s){if(s){G4SP01_sub_0202D1E0(s);s->active=0;}}
