/* identical to L_01_sub_02038C08 (matched), with its names changed by decompdecomp */
extern u8 D_0203AD82[],D_0203AD84[];
extern u32 D_0203ADF4[];
void L_01_sub_0203ABC4(u16 *,u32);
void L_01_sub_02038994(void){}
void L_01_sub_02038990(u16 *p){p[19]=0xffff;}
void L_01_sub_0203899C(u16 *p){
 if(p[33]!=2){
 if(++p[18]>=(u32)D_0203AD82[p[20]]){p[20]=(p[20]+1)&1;p[18]=0;}
 p[19]=D_0203AD84[p[20]];}
 if(p[28])p[28]--;
 L_01_sub_0203ABC4(p,D_0203ADF4[p[23]]);
}
void L_04_sub_02038C60(u16 *p){
 if(++p[18]>5){p[20]=(p[20]+1)&3;p[19]=p[20]+12;p[18]=0;}
}
