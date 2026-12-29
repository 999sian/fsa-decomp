extern void *D_020285D8[];
extern u8 D_03003950[];
void C_00_sub_02013068(u16 i){
 void **table=D_020285D8; u8 *base=D_03003950; u8 *p=base+i*0xA4;
 C_00_sub_02025F7C(i,table[*(u16 *)(p+0x1E2)]);
 *(u16 *)(p+0x1E8)=0; *(u16 *)(p+0x228)+=1; *(u16 *)(p+0x21C)=50; C_00_sub_02011B68(i);
}
