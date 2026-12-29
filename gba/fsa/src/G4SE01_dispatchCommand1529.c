extern u8 D_030014F0[];
extern u8 D_0202FCD0[];
void G4SE01_sub_0202CED4(int);
void G4SE01_sub_0202CF24(int);
void G4SE01_sub_0202D07C(int,int);
#define COMMAND D_030014F0[0x39]
void G4SE01_dispatchCommand1529(void){
 switch(COMMAND){
 case 0:break;
 case 17:G4SE01_sub_0202CED4(0);break;
 case 18:G4SE01_sub_0202CF24(60);break;
 default:if(COMMAND<=16)G4SE01_sub_0202D07C(D_0202FCD0[COMMAND],0);
 }
 COMMAND=0;
}
