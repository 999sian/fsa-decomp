extern u8 D_03003950[];
void C_00_sub_02021E60(void){u16 i;for(i=0;i<4;i++){u8 *p=D_03003950+i*76;if(!p[72]){p[72]=1;*(u16*)(p+18)=1;}}}
void C_00_sub_02021E28(void){u16 i;D_03003950[0x22d4]=1;for(i=0;i<4;i++)D_03003950[i*76+72]=0;}
void C_00_sub_02021DF0(void){}
void C_00_sub_02021DEC(void){}
