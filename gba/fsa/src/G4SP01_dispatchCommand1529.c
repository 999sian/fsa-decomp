extern u8 gClientState[];
extern u8 D_0202F19C[];
void G4SP01_sub_0202C134(int);
void G4SP01_sub_0202C184(int);
void G4SP01_RequestSound(int,int);
#define COMMAND gClientState[0x39]
void G4SP01_dispatchCommand1529(void){
 switch(COMMAND){
 case 0:break;
 case 17:G4SP01_sub_0202C134(0);break;
 case 18:G4SP01_sub_0202C184(60);break;
 default:if(COMMAND<=16)G4SP01_RequestSound(D_0202F19C[COMMAND],0);
 }
 COMMAND=0;
}
