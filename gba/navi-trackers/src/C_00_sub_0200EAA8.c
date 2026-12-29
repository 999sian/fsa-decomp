extern C00Record D_03002FF0[];
extern u8 D_03003950[],D_0202B010[],D_0202B41C[],D_0202B528[],D_0202BC80[];
void C_00_sub_0200FE04(void);
void C_00_sub_0200FDF8(void);
void C_00_sub_0200E930(void);
void C_00_CpuSet(const void *,void *,u32);
void C_00_sub_02025F50(const void *,void *);
void C_00_sub_02025F54(const void *,void *);
void C_00_sub_0200EAA8(void){
 if(D_03002FF0[D_03003950[0x2287]].unk1C5[0x1f8-0x1c5]!=29){
 C_00_sub_0200FE04();
 C_00_sub_0200FDF8();
 C_00_sub_0200E930();
 if(!D_03003950[0x22ae]){
 u16 zero=0;
 C_00_CpuSet(&zero,(void*)0x0600e000,0x1001000);
 }else C_00_sub_02025F50(D_0202B010,(void*)0x0600e000);
 }
 C_00_sub_02025F54(D_0202B41C,(void*)0x02039000);
 C_00_sub_02025F54(D_0202B528,(void*)0x02039800);
 C_00_sub_02025F54(D_0202BC80,(void*)0x0203a000);
}
