void G4SJ01__call_via_r1(u32,void (*)(u32));
typedef struct { u16 cmd; void (*cb)(u32); u32 arg; } Packet;
Packet *G4SJ01_sub_0202EBBC(void);
extern void (*D_02030548[])(Packet*);
extern void (*D_0300004C)(u32),(*D_03000048)(u32);

extern u8 D_02030648[];
u8 G4SJ01_getNoiseRegisterValue(u16 i){
 if(i>119)i=119;
 return D_02030648[i];
}
