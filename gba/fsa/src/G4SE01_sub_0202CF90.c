extern u8 D_03000014[],gSoundRepeatCounts[],gSound3RepeatTracking,gSound3RepeatTimer,gSound3RepeatCount;
extern u16 gSoundIdBySlot[];
void G4SE01_CpuSet(const volatile void*, void*, u32);
void G4SE01_sub_0202CF90(void){int i;volatile u16 fill;
for(i=0;i<5;i++){D_03000014[i]=0;gSoundRepeatCounts[i]=0;}
gSound3RepeatTracking=0;gSound3RepeatTimer=0;gSound3RepeatCount=0;
fill=0xffff;
G4SE01_CpuSet(&fill,gSoundIdBySlot,0x1000005);}
