extern u8 D_03003950[];
extern void (*D_02026EFC[])(void);
void C_00_sub_020128E0(void){u8 *p=D_03003950;if(p[0x22d9]) C_00_CallViaR0(D_02026EFC[p[0x22da]]);}
void C_00_sub_02012914(u16 i){u8 *base=D_03003950; C00RecordA4 *a=(void*)(base+436); u16 *v=(void*)(base+i*164+488); *v-=4;if(*v<0xffd0)*v=0xffd0; a[i].unk00+=a[i].speed34<<4;}
