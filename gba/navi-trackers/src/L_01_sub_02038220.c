extern u8 D_03002D40[],D_0203ADC1[];
int L_01_sub_02038220(u16 off,u8 i){
 u8 *base=D_03002D40;
 u8 *table=base+50;
 u8 *p=table+i;
 u16 v=*p;
 if((u16)(v-5)<=14){*p+=41;
 *(u16*)(0x600B000+off)=0xf100|D_0203ADC1[*p-46];
 }
 else if((u16)(v-25)<=4){*p+=36;
 *(u16*)(0x600B000+off)=0xf100|D_0203ADC1[*p-46];
 }
 else return 0;

 return 1;
}
