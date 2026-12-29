/* identical to C_00_sub_02014870 (matched), with its names changed by decompdecomp */
extern void (*D_020271E4[])(u16*,u16);
extern u8 D_03003950[];
extern u16 D_02027000[];
void C_00_sub_02014850(u16 *p,u16 i){
 C_00_sub_02025F80(p,i,D_020271E4[p[61]]);
}
void C_05_sub_0201480C(u16 *p){
 if(!p[64]){p[68]=3;p[34]=0;p[35]=0;p[12]=0;p[19]=0;}
}
void C_00_sub_02014894(u16 *p){
 if(!p[62]){
 p[68]=1;p[19]=0;
 if(D_03003950[0x22F7]>10)p[13]=D_02027000[10];
 else p[13]=D_02027000[D_03003950[0x22F7]];
 }
}
void C_00_sub_02014794(u16 *p){if(!p[62])p[61]++;}
