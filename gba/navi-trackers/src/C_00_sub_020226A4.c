extern void (*D_0202AA80[])(void);
void C_00_CallViaR0(void (*)(void));
void C_00_sub_020226A4(u16 n){if(!n)return; if(n>98)return; C_00_CallViaR0(D_0202AA80[n-1]);}
