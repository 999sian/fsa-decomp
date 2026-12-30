extern u8 D_03000002,D_020300E0[];
extern s16 D_03000000;
#define status D_03000002
#define value D_03000000
void G4SJ01_sub_0202D20C(void){
switch(status){
case 0:break;
case 1: if(G4SJ01_IsSequenceSlotActive(4))status=2;break;
case 2:case 3:if(!G4SJ01_IsSequenceSlotActive(4)){status=0;value=-1;}break;
}}
