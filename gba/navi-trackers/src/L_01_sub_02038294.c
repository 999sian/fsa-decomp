extern u8 D_0203AD65[],D_0203AD6D[];
void L_01_sub_02038100(u16 *p){u16 zero;int t=p[18]+1;zero=0;p[18]=t;if((u16)t>=D_0203AD65[p[20]]){p[18]=zero;if(++p[20]>7)p[20]=zero;p[19]=D_0203AD6D[p[20]];}}
extern u8 D_0203ADC1[];extern struct {u8 pad[50],data[256];} D_03002D40;
int L_01_sub_02038294(u16 off,u8 i){u16 v=D_03002D40.data[i];if((u16)(v-25)<=4){D_03002D40.data[i]+=41;*(u16*)(0x600b000+off)=0xf100|D_0203ADC1[D_03002D40.data[i]-46];return 1;}return 0;}
