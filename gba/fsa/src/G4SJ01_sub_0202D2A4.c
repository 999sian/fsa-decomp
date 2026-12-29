/* identical to G4SE01_sub_0202CF24 (matched), with its names changed by decompdecomp */
extern u8 D_03000002;
extern s16 D_03000000;
void G4SJ01_sub_0202D298(void){D_03000002=3;}
void G4SJ01_sub_0202D2A4(u16 value){G4SJ01_sub_0202EC58(4,value);G4SJ01_sub_0202D298();}
void G4SE01_sub_0202CF04(s16 value){D_03000002=1;D_03000000=value;}
int G4SE01_sub_0202CF3C(void){if(D_03000002)return D_03000000;return -1;}
