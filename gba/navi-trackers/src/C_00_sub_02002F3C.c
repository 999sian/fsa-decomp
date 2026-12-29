extern u8 D_03003950[],D_03000C60[];
extern u16 D_03002FF0[][300];
extern void (*D_0202616C[])(u16 *);
void C_00_sub_02020B04(int,int,int);
void C_00_sub_02003A5C(u8 *p){
u8 i=D_03003950[0x2287];if(i==D_03000C60[0x1833])C_00_sub_02020B04(0x245,i,1);
p[0x1c4]++;}
void C_00_sub_020031AC(void){}
void C_00_sub_02003088(void){
 u16 *p=D_03002FF0[D_03003950[0x2287]];
 ((void (*)(u16 *, void (*)(u16 *)))C_00_sub_02025F7C)(p,D_0202616C[p[170]]);
}
void C_00_sub_02002F3C(u16 *p){
if(p[202])p[202]--;else{p[176]=0;p[170]=0;p[124]++;}}
