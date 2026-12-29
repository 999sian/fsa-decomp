/* identical to G4SE01_sub_02025E34 (matched), with its names changed by decompdecomp */
extern u8 D_030059D0[];
typedef struct {u8 pad[6];vu8 d:8;u8 x,y,z;vu32 code,w,id;u8 data[4];u32 tick,pad2,rom;u8 rest[48];u32 buffers[3];} Client;
#define J (*(Client*)0x3005a40)
void G4SJ01_sub_02025E34(void){
u16 ime=*(vu16*)0x4000208;unsigned i;u8 b;
*(vu16*)0x4000208=0;
for(i=0;i<100;i++)((u8*)&J)[i]=0;
J.d=1;G4SJ01_sub_02025DB0();*(vu16*)0x4000200|=128;
b=*(u8*)0x20000c4;
if(b){J.code=*(u32*)0x20000ac;J.id=J.code;J.data[0]=b;J.data[1]=*(u8*)0x20000c5;J.data[3]=1;J.tick=*(u32*)0x20000c8;}
else {J.code=*(u32*)0x80000ac;J.id=*(u32*)0x202f774;}
J.data[2]=*(u16*)0x80000b2;J.rom=*(u32*)0x80000ac;*(vu32*)0x3004d00=1;J.z=26;J.buffers[0]=0x3005ab0;J.buffers[1]=(u32)D_030059D0;J.buffers[2]=0x3005830;*(vu32*)0x3005aa4=0;*(vu16*)0x4000208=ime;}
