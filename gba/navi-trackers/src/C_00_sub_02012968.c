extern u8 D_03003950[];
extern void (*D_02026EFC[])(void);
void C_00_sub_020128E0(void){u8 *p=D_03003950;if(p[0x22d9]) D_02026EFC[p[0x22da]]();}
void C_00_sub_02012914(u16 i){u8 *p=D_03003950+i*164; u16 *v=(u16*)(p+488); *v-=4;if(*v<0xffd0)*v=0xffd0; *(int*)(p+436)+=(s16)*v<<4;}
void C_00_sub_02012964(void){}
void C_00_sub_02012968(void){}
