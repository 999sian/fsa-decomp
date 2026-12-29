/* identical to G4SE01_sub_0202E6BC (matched), with its names changed by decompdecomp */
typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot D_03000C64[];
extern u32 **D_03000294;
void G4SE01_sub_0202E634(int,void*,void*);
void G4SP01_sub_0202D91C(int,u16*,void*,int);
void G4SP01_sub_0202D988(int);
void *G4SP01_sub_0202D0FC(void);
void G4SP01_sub_0202D124(void*,Slot*,void*);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))
void G4SE01_sub_0202E5E0(int n,int i){
 u32 **p=D_03000294;
 void *a=ENTRY(p[2],i);
 void *b=ENTRY(p[5],i);
 G4SE01_sub_0202E634(n,a,b);
}
void G4SE01_sub_0202E608(int n,int i,int j){
 u32 **p=D_03000294;
 void *a=ENTRY(p[3],i);
 void *b=ENTRY(p[6],i);
 G4SP01_sub_0202D91C(n,a,b,j);
}
void G4SP01_sub_0202D770(Slot *p){
 p->flags &= ~1;
 p->a=150; p->b=0;
 p->x=128; p->y=128;
 p->c=0x8000; p->d=0;
 p->f=0; p->e=0; p->z=0;
}
void G4SP01_sub_0202D91C(int n,u16 *a,void *b,int j){
 Slot *p=&D_03000C64[n];
 if(p->active) G4SP01_sub_0202D988(n);
 p->table=a; p->data=b; p->state=1;
 G4SP01_sub_0202D770(p);
 p->handle=G4SP01_sub_0202D0FC();
 G4SP01_sub_0202D124(p->handle,p,ENTRY(p->table,j));
 p->active=1;
}
