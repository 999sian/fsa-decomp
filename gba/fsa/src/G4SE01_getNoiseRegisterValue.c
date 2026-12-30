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
u8 G4SE01_getNoiseRegisterValue(u16 i){if(i>119)i=119; return D_02030240[i];}
