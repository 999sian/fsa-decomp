void G4SJ01_CpuFastSet(const void *, void *, u32);
typedef struct {u8 pad[70];u8 bits:4,other:4;u8 low:6,flip:1,high:1;} State;
extern State gClientState;
#define COPY(dst) G4SJ01_CpuFastSet((void*)0x3004900,(void*)dst,256)

void G4SJ01_sub_020280C4(void){if(gClientState.flip)COPY(0x3001f60);else COPY(0x30038a0);gClientState.flip^=1;}
