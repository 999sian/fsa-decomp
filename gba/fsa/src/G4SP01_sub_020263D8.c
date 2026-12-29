/* identical to G4SE01_sub_02027178 (matched), with its names changed by decompdecomp */
typedef struct {u32 a;u16 value,count;u8 pad[36],x,y,b[25],flags;} State;
extern State D_030014F0;
#define S D_030014F0
extern vu8 D_03002560;
u16 G4SP01_sub_020263D8(u16 n){
if(S.flags&3){
if((S.flags&12)||S.count>10)n&=0xfbff;
S.value=236;if(S.count<16)S.count++;
}else if(D_03002560){
if(S.flags&12)n&=0xfbff;
S.value=236;S.count=4;
}else if((S.flags&12)==4){
S.value=0x3844;S.x=8;S.y=15;S.count=0;
}else if((S.flags&12)==8){
S.value=0x3844;S.x=0;S.y=14;S.count=0;
}else if(S.count)S.count--;
else{S.value=0x2c40;S.x=9;S.y=7;}
return n;}
