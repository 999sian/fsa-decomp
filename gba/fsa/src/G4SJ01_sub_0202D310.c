extern u8 D_03000014[],D_0300001C[],D_03000021,D_03000022,D_03000023;
extern u16 D_03000008[];
void G4SJ01_sub_0202F3EC(const void*, void*, u32);
void G4SJ01_sub_0202D310(void){int i;volatile u16 fill;
for(i=0;i<5;i++){D_03000014[i]=0;D_0300001C[i]=0;}
D_03000021=0;D_03000022=0;D_03000023=0;
fill=0xffff;
G4SJ01_sub_0202F3EC(&fill,D_03000008,0x1000005);}
