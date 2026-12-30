extern u8 D_030002A4[];
void G4SJ01_ClearTrackTempoAndVoicePointers(void){
 u8 *p=D_030002A4;
 int i; int zero=0;
 p+=8;
 for(i=0;i<24;p+=84,i++){
 p[0]=zero; p[1]=zero; p[2]=zero; p[3]=zero; p[4]=zero; p[5]=zero; p[6]=zero; p[7]=zero;
 }
}
