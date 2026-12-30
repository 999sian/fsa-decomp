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
void G4SE01_sub_0202E5E0(int n,int i){
 u32 **p=D_03000294;
 void *a=ENTRY(p[2],i);
 void *b=ENTRY(p[5],i);
 G4SE01_sub_0202E634(n,a,b);
}
