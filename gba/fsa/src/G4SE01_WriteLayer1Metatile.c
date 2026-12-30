typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot gSequenceSlots[];
int G4SE01_SignedDiv(int,int);

void G4SE01_StopSequenceTrack(void*);

void G4SE01_WriteLayer1Metatile(int p,int t){
 ((u16*)0x2031000)[p]=((u16 (*)[4])0x203c000)[t][0];
 ((u16*)0x2031002)[p]=((u16 (*)[4])0x203c000)[t][1];
 ((u16*)0x2031040)[p]=((u16 (*)[4])0x203c000)[t][2];
 ((u16*)0x2031042)[p]=((u16 (*)[4])0x203c000)[t][3];
}
