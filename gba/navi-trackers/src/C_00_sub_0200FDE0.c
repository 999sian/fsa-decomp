extern void (*const D_02026CD4[])(void);
void C_00_CallViaR0(void (*fn)(void));
void C_00_sub_0200FDE0(u16 i){ C_00_CallViaR0(D_02026CD4[i]); }
