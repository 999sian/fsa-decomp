typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot gSequenceSlots[];
extern u32 **D_03000294;
void G4SP01_sub_0202D91C(int,u16*,void*,int);
void G4SP01_sub_0202D988(int);
void *G4SP01_sub_0202D0FC(void);
void G4SP01_sub_0202D124(void*,Slot*,void*);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))

void G4SP01_sub_0202D770(Slot *p);
void G4SP01_sub_0202D91C(int n,u16 *a,void *b,int j){
 Slot *p=&gSequenceSlots[n];
 if(p->active) G4SP01_sub_0202D988(n);
 p->table=a; p->data=b; p->state=1;
 G4SP01_sub_0202D770(p);
 p->handle=G4SP01_sub_0202D0FC();
 G4SP01_sub_0202D124(p->handle,p,ENTRY(p->table,j));
 p->active=1;
}
