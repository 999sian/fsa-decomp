typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot gSequenceSlots[];
extern u32 **D_03000294;
void G4SE01_sub_0202E634(int,void*,void*);
void G4SE01_sub_0202E6BC(int,u16*,void*,int);
void G4SE01_sub_0202E728(int);
void *G4SE01_sub_0202DE9C(void);
void G4SE01_sub_0202DEC4(void*,Slot*,void*);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))

void G4SE01_sub_0202E510(Slot *p);
void G4SE01_sub_0202E6BC(int n,u16 *a,void *b,int j){
 Slot *p=&gSequenceSlots[n];
 if(p->active) G4SE01_sub_0202E728(n);
 p->table=a; p->data=b; p->state=1;
 G4SE01_sub_0202E510(p);
 p->handle=G4SE01_sub_0202DE9C();
 G4SE01_sub_0202DEC4(p->handle,p,ENTRY(p->table,j));
 p->active=1;
}
