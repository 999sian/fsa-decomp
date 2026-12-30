extern u8 gSound3RepeatTracking,gSound3RepeatTimer,gSound3RepeatCount,D_03000014[],gSoundRepeatCounts[];
extern u16 gSoundIdBySlot[];
int G4SJ01_sub_0202EB40(int);
void G4SJ01_sub_0202D378(void){
 int i;
 if(gSound3RepeatTracking==1){
  if(++gSound3RepeatTimer>70){gSound3RepeatTracking=0;gSound3RepeatTimer=0;gSound3RepeatCount=0;}
 }else gSound3RepeatTimer=0;
 for(i=0;i<5;i++){
  if(D_03000014[i])D_03000014[i]=0;
  else if(!G4SJ01_sub_0202EB40(i)){gSoundIdBySlot[i]=0xffff;gSoundRepeatCounts[i]=0;}
 }
}
