typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags,pad2[3],x,y,active,state,z;
} Slot;
extern Slot gSequenceSlots[];
extern u32 **gInstrumentBanks;
void G4SE01_StartSequenceSlot(int,void*,void*);
void G4SE01_StartSingleSequenceTrack(int,u16*,void*,int);
void G4SE01_StopSequenceSlot(int);
void *G4SE01_FindFreeSequenceTrack(void);
void G4SE01_InitSequenceTrack(void*,Slot*,void*);
#define ENTRY(t,i) ((void*)((u8*)(t)+(t)[i]))

void G4SE01_StartSequenceTrackByIndex(int n,int i,int j){
 u32 **p=gInstrumentBanks;
 void *a=ENTRY(p[3],i);
 void *b=ENTRY(p[6],i);
 G4SE01_StartSingleSequenceTrack(n,a,b,j);
}
