/* identical to G4SE01_sub_0202CE5C (matched), with its names changed by decompdecomp */
extern u8 D_03000002,D_020300E0[];
extern s16 D_03000000;
#define status D_03000002
#define value D_03000000
void G4SP01_sub_0202C0BC(void){G4SP01_sub_0202DB80(0x7FFFF,0);}
void G4SE01_sub_0202CE70(void){status=0;value=-1;}
void G4SE01_sub_0202CE8C(void){
switch(status){
case 1: if(G4SE01_sub_0202E7C0(4))status=2;break;
case 2:case 3:if(!G4SE01_sub_0202E7C0(4)){status=0;value=-1;}break;
}}
void G4SE01_sub_0202CED4(u16 id){if((s16)G4SE01_sub_0202CF3C()!=id){G4SE01_sub_0202E88C(4,D_020300E0[id*2]);G4SE01_sub_0202CF04(id);}}
