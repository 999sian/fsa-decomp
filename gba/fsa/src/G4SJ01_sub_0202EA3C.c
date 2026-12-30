typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot gSequenceSlots[];
extern u32 **D_03000294;
void G4SJ01_sub_0202EA3C(int,u16*,void*,int);
void G4SJ01_sub_0202EAA8(int);
void *G4SJ01_sub_0202E21C(void);
void G4SJ01_sub_0202E244(void*,Slot*,void*);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))

void G4SJ01_sub_0202E890(Slot *p);
void G4SJ01_sub_0202EA3C(int n,u16 *a,void *b,int j){
 Slot *p=&gSequenceSlots[n];
 if(p->active) G4SJ01_sub_0202EAA8(n);
 p->table=a; p->data=b; p->state=1;
 G4SJ01_sub_0202E890(p);
 p->handle=G4SJ01_sub_0202E21C();
 G4SJ01_sub_0202E244(p->handle,p,ENTRY(p->table,j));
 p->active=1;
}
