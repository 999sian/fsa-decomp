/* identical to G4SE01_sub_02028210 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[70];u8 bits:4,other:4;u8 low:6,flip:1,high:1;} State;
extern State D_030014F0;
typedef struct {u8 pad[3];u8 a:4,b:2,c:2;u32 d;} Item;
extern Item D_030046C0[];
int G4SJ01_sub_0202820C(int i){if(((D_030014F0.bits>>D_030046C0[i].b)&1)!=((D_030014F0.bits>>*((u8*)D_030046C0+44))&1))return -1;return D_030046C0[i].c;}
