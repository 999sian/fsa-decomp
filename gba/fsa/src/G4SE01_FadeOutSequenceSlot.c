typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot gSequenceSlots[];
int G4SE01_SignedDiv(int,int);
void G4SE01_FadeOutSequenceSlot(int i,int n){Slot *s=&gSequenceSlots[i];if(s->state){s->state=2;s->c=0;s->d=n;s->b=G4SE01_SignedDiv(-s->a,n);}}
