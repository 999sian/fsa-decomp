extern void (*D_02026A40[])(void);void C_05_sub_02025CE4(void (*fn)(void));void C_05_sub_0200FD8C(u16 i){C_05_sub_02025CE4(D_02026A40[i]);}
extern u8 D_020268AA[];extern NTPlayerRecord D_03002FF0[];void C_05_sub_020207A8(u16);void C_05_sub_0200FA6C(int n,int i){NTPlayerRecord *p=D_03002FF0+i;u8 j=D_020268AA[n];if(j!=255){((u8*)p+430)[j]=0;if((unsigned)(j-12)>1)C_05_sub_020207A8(i);}}
extern struct {u8 pad[0x1e0];struct {u16 unknown,state;u8 rest[160];} entries[16];u8 gap[0x2287-0x1e0-16*164];u8 id;} D_03003950;
extern u8 D_03000C60[];
extern void (*D_02026C08[])(void);
void C_05_sub_02010530(void){u16 state=D_03002FF0[D_03003950.id].state;if(state<=6 && D_03003950.id==D_03000C60[0x1833]) C_05_sub_02025CE4(D_02026C08[state]);}
void C_05_sub_02025CE8(u16, void (*)(u16));
extern void (*D_0202838C[])(u16);
void C_05_sub_0201084C(u16 i) {
    C_05_sub_02025CE8(i, D_0202838C[D_03003950.entries[i].state]);
}
