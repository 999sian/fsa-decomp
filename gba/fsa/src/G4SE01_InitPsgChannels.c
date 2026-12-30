typedef struct {u8 id,a,pad[2],b,c,d,e,rest[112];} Channel;
extern u8 D_02030240[];
extern u32 G4SE01_sPitchRatios[];
extern u16 G4SE01_sPsgFrequencyValues[];
extern Channel gPsgChannels[];
extern u32 gLoadedPsgWave;
extern u8 gSoundSlotSkipCleanup[];
extern u8 gSoundRepeatCounts[];
extern u8 gSound3RepeatTracking;
extern u8 gSound3RepeatTimer;
extern u8 gSound3RepeatCount;
extern u16 gSoundIdBySlot[];
void G4SE01_InitPsgChannels(void){
 Channel *base; u8 *p;
 int i;
 gLoadedPsgWave=0;
 base=gPsgChannels;
 for(i=0;i<4;i++){base[i].a=0;base[i].b=0;base[i].c=0;base[i].d=0;base[i].e=0;}
 base[0].id=1;base[1].id=2;base[2].id=3;base[3].id=4;
}
