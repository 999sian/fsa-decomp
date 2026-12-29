/* identical to G4SE01_sub_0202E4DC (matched), with its names changed by decompdecomp */
typedef struct {u32 a,b; void *handles[10]; u8 pad[18],active,rest[5];} Slot;
extern Slot D_03000C64[];
void G4SP01_sub_0202D73C(void){
 int i,j,k;
 for(i=0;i<20;i++){
  Slot *p=&D_03000C64[i];
  p->active=0;
  for(j=0,k=9;j<10;k--,j++) p->handles[k]=NULL;
 }
}
