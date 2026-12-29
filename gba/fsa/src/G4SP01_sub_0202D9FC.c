/* identical to G4SE01_sub_0202E79C (matched), with its names changed by decompdecomp */
typedef struct {u16 type;u32 a,b;} Entry;
extern Entry *D_03000284,*D_03000288,*D_0300028C,*D_03000290,D_03000050[];
#define head D_03000284
#define tail D_03000288
typedef struct {u8 pad[60];u8 flag:1;u8 gap[5],state,rest[5];} Slot;
extern Slot D_03000C64[];
extern u32 D_03000048,D_0300004C;
int G4SE01_sub_0202E7C0(int i){return D_03000C64[i].state;}
void G4SE01_sub_0202E7D4(void){if(++tail==D_03000290)tail=D_03000050;}
void G4SP01_sub_0202D9FC(int i,u8 v){D_03000C64[i].flag=v;}
void G4SE01_sub_0202E7FC(void){
head=D_03000050;tail=D_03000050;D_0300028C=D_03000050;
D_03000290=D_03000050+46;
D_03000048=0;D_0300004C=0;
}
