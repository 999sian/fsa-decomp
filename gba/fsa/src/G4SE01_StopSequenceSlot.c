typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot gSequenceSlots[];
int G4SE01_SignedDiv(int,int);

void G4SE01_StopSequenceTrack(void*);
void G4SE01_StopSequenceSlot(int i){Slot *s=&gSequenceSlots[i];int j;if(s->state){for(j=0;j<10;j++){G4SE01_StopSequenceTrack(s->items[j]);s->items[j]=0;}s->state=0;}}
