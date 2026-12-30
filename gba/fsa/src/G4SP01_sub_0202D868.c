typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot gSequenceSlots[];
extern u32 **D_03000294;
void G4SP01_sub_0202D91C(int,u16*,void*,int);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))

void G4SP01_sub_0202D868(int n,int i,int j){
 u32 **p=D_03000294;
 void *a=ENTRY(p[3],i);
 void *b=ENTRY(p[6],i);
 G4SP01_sub_0202D91C(n,a,b,j);
}
