typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot gSequenceSlots[];

void G4SJ01_sub_0202E330(void*);
void G4SJ01_sub_0202EAA8(int i){Slot *s=&gSequenceSlots[i];int j;if(s->state){for(j=0;j<10;j++){G4SJ01_sub_0202E330(s->items[j]);s->items[j]=0;}s->state=0;}}
