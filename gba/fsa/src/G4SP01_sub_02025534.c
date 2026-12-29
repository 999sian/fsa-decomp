void G4SP01_sub_02025580(int offset,u16 *a,u16 *b,int n){u16 *x=(u16*)(0x600a000+offset),*y=(u16*)(0x600a040+offset);if(n>0)do{*x++=*a++;*y++=*b++;}while(--n);}
void G4SP01_sub_02025534(u8 *offset){u16 *x=(u16*)(0x600a000+offset),*y=(u16*)(0x600a040+offset);*x++=0x334;*x=0x335;*y++=0x336;*y=0x337;}
