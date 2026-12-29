/* identical to G4SE01_sub_02028078 (matched), with its names changed by decompdecomp */
void G4SP01_sub_0202E2C8(const void *, void *, u32);
typedef struct {u8 pad[70];u8 bits:4,other:4;u8 low:6,flip:1,high:1;} State;
extern State D_030014F0;
void G4SP01_sub_02027040(void);
#define COPY(dst) G4SP01_sub_0202E2C8((void*)0x3004900,(void*)dst,256)
void G4SP01_sub_020272D8(void){D_030014F0.flip=0;G4SP01_sub_02027040();COPY(0x7000000);COPY(0x3001f60);COPY(0x30038a0);}
void G4SE01_sub_020280C8(void){if(D_030014F0.flip)COPY(0x3001f60);else COPY(0x30038a0);D_030014F0.flip^=1;}
typedef struct {u8 pad[3];u8 a:4,b:2,c:2;u32 d;} Item;
extern Item D_030046C0[];
int G4SE01_sub_02028210(int i){Item *p=&D_030046C0[i];if(((D_030014F0.bits>>p->b)&1)==((D_030014F0.bits>>*((u8*)D_030046C0+44))&1))return p->c;return -1;}
