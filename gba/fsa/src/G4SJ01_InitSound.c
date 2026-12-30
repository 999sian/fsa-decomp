void G4SJ01_InitSoundDriver(void *);
void G4SJ01_ResetSoundSlotTracking(void);
void G4SJ01_sub_0202D1F0(void);
void G4SJ01_InitSound(void){
 G4SJ01_InitSoundDriver((void*)0x020304CC);
 G4SJ01_ResetSoundSlotTracking();
 G4SJ01_sub_0202D1F0();
}
