typedef struct {u32 x,y;u8 pad[24];u16 a,b,c,frame,d,busy,done,state,flags,target,e,timer,rest[10];} Slot;
extern struct Loader {Slot slots[24];u8 pad[24];u16 keys;} D_03003080;
extern void (*D_0203D31C[])(u8);
extern void (*D_0203E008)(int,int);
u8 L_01_sub_02039DC4(u8);

void L_01_sub_0203A7B4(u8 i){
 struct Loader *base;
 if(!L_01_sub_02039DC4(i))return;
 base=&D_03003080;
 if((base->keys&1) && !base->slots[i].busy){
 L_01_sub_02039CAC((u16)(base->slots[i].x>>12),(u16)(base->slots[i].y>>12),0);
 base->slots[i].busy=1;
 L_01_sub_0203A098(i,0);
 L_01_sub_0203ABC8(30,0,D_0203E008);
 }}
