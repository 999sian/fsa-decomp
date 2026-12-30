extern u8 gClientState[];
extern u8 D_0202FCD0[];
void G4SE01_sub_0202CED4(int);
void G4SE01_sub_0202CF24(int);
void G4SE01_RequestSound(int,int);
#define COMMAND gClientState[0x39]
void G4SE01_dispatchCommand1529(void){
 switch(COMMAND){
 case 0:break;
 case 17:G4SE01_sub_0202CED4(0);break;
 case 18:G4SE01_sub_0202CF24(60);break;
 default:if(COMMAND<=16)G4SE01_RequestSound(D_0202FCD0[COMMAND],0);
 }
 COMMAND=0;
}
