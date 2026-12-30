extern u8 gClientState[];
extern u8 D_02030098[];
void G4SJ01_sub_0202D254(int);
void G4SJ01_sub_0202D2A4(int);
void G4SJ01_RequestSound(int,int);
#define COMMAND gClientState[0x39]
void G4SJ01_dispatchCommand1529(void){
 switch(COMMAND){
 case 0:break;
 case 17:G4SJ01_sub_0202D254(0);break;
 case 18:G4SJ01_sub_0202D2A4(60);break;
 default:if(COMMAND<=16)G4SJ01_RequestSound(D_02030098[COMMAND],0);
 }
 COMMAND=0;
}
