/* identical to C_00_sub_02003A5C (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03000C60[];
extern u16 D_03002FF0[][300];
extern void (*D_0202616C[])(u16 *);
void C_05_sub_02003A5C(u8 *p){
u8 i=D_03003950[0x2287];if(i==D_03000C60[0x1833])C_05_sub_02020AA0(0x245,i,1);
p[0x1c4]++;}

void C_00_sub_02003088(void){
 u16 *p=D_03002FF0[D_03003950[0x2287]];
 u16 state=p[170];
 ((void (*)(u16 *, void (*)(u16 *)))C_00_sub_02025F7C)(p,D_0202616C[state]);
}
