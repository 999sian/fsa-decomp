typedef struct {u32 a,b; void *handles[10]; u8 pad[18],active,rest[5];} Slot;
extern Slot gSequenceSlots[];
void G4SE01_InitSequenceSlots(void){
 int i,j,k;
 for(i=0;i<20;i++){
  Slot *p=&gSequenceSlots[i];
  p->active=0;
  for(j=0,k=9;j<10;k--,j++) p->handles[k]=NULL;
 }
}
