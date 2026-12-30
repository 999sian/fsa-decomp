typedef struct Node { u8 pad[116]; struct Node *next; } Node;
typedef struct { u8 pad[8]; u32 active; Node *head; u8 gap[57],flag,end[10]; } Slot;
void G4SJ01_ReleaseTrackVoices(Slot *s);
void G4SJ01_StopSequenceTrack(Slot *s){if(s){G4SJ01_ReleaseTrackVoices(s);s->active=0;}}
