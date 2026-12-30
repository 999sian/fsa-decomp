void G4SP01_CopyBg0TilemapRows(int offset,u16 *a,u16 *b,int n){u16 *x=(u16*)(0x600a000+offset),*y=(u16*)(0x600a040+offset);if(n>0)do{*x++=*a++;*y++=*b++;}while(--n);}
