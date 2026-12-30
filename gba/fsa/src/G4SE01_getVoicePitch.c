typedef struct {u8 id,a,pad[2],b,c,d,e,rest[112];} Channel;
extern u8 D_02030240[];
extern u32 G4SE01_sPitchRatios[];
extern u16 D_02030150[];
extern Channel gPsgChannels[];
extern u32 gLoadedPsgWave;
extern u8 D_03000014[];
extern u8 gSoundRepeatCounts[];
extern u8 gSound3RepeatTracking;
extern u8 gSound3RepeatTimer;
extern u8 gSound3RepeatCount;
extern u16 gSoundIdBySlot[];

u32 G4SE01_getVoicePitch(u8 *p,u8 a,u8 b){
 s16 i=a+48-b;
 if(i<0)i=0; else if(i>=120)i=120;
 if(!*p)return G4SE01_sPitchRatios[i];
 else if(*p==4)return i;
 else return D_02030150[i];
}
