extern u8 gSoundSlotSkipCleanup[],gSoundRepeatCounts[],gSound3RepeatTracking,gSound3RepeatTimer,gSound3RepeatCount;
extern u16 gSoundIdBySlot[];
void G4SP01_CpuSet(const volatile void*, void*, u32);
void G4SP01_sub_0202C1F0(void){int i;volatile u16 fill;
for(i=0;i<5;i++){gSoundSlotSkipCleanup[i]=0;gSoundRepeatCounts[i]=0;}
gSound3RepeatTracking=0;gSound3RepeatTimer=0;gSound3RepeatCount=0;
fill=0xffff;
G4SP01_CpuSet(&fill,gSoundIdBySlot,0x1000005);}
