/* identical to C_00_sub_0201A168 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0xc04];u16 timer,gap[8],state,unknown;u8 owner;} View;
extern u8 D_03003950[];
#define SLOT(i) ((View*)(base+(i)*60))
typedef struct {u8 pad[126];u16 ticks;u8 gap[326],a,b,c,more[78],mode,tail[56],count,end[7];} Actor;
extern Actor D_03002FF0[];
extern void (*D_020284C0[])(u16,u16);
void C_00_sub_02025F80(u16,u16,void (*)(u16,u16));
void C_00_sub_0201A110(u16 i){
 u8 *base=D_03003950;
 u16 j=SLOT(i)->owner;
 u16 state;
 D_03002FF0[j].ticks++;
 state=SLOT(i)->state;
 C_00_sub_02025F80(i,j,D_020284C0[state]);
}
u16 C_01_sub_0201A158(int i,u16 mode){
 if(mode<6){
 if(++D_03002FF0[i].count>=6){
 D_03002FF0[i].count=0;
 D_03002FF0[i].mode=22;
 mode=22;
 }
 }else D_03002FF0[i].count=0;
 return mode;
}
