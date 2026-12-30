typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SJ01_sub_0202E300(Slot *s);
void G4SJ01_sub_0202E330(Slot *s){if(s){G4SJ01_sub_0202E300(s);s->active=0;}}
