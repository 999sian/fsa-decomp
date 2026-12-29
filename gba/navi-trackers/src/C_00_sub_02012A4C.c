extern void (*D_02026F18[])(u16);
extern u8 D_03003950[];
void C_00_sub_02012A4C(u16 i){void (**table)(u16)=D_02026F18; u8 *base=D_03003950; C_00_sub_02025F7C(i,table[*(u16 *)(base+164*i+552)]);}
