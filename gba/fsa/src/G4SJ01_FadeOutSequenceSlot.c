typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot gSequenceSlots[];
int __divsi3(int,int);
void G4SJ01_FadeOutSequenceSlot(int i,int n){Slot *s=&gSequenceSlots[i];if(s->state){s->state=2;s->c=0;s->d=n;s->b=__divsi3(-s->a,n);}}
