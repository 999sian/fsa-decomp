/* identical to G4SE01_sub_0202CF04 (matched), with its names changed by decompdecomp */
extern u8 D_03000002;
extern s16 D_03000000;
void G4SE01_sub_0202CF18(void){D_03000002=3;}
void G4SE01_sub_0202CF24(u16 value){G4SE01_sub_0202E8D8(4,value);G4SE01_sub_0202CF18();}
void G4SJ01_sub_0202D284(s16 value){D_03000002=1;D_03000000=value;}
int G4SE01_sub_0202CF3C(void){if(D_03000002)return D_03000000;return -1;}
